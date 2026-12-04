#include "sqlitestorage.h"

#include <QDateTime>
#include <QDebug>
#include <QFile>
#include <QHash>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include <QtAlgorithms>

#include "cashier.h"
#include "customer.h"
#include "ingredient.h"
#include "kitchenstaff.h"
#include "manager.h"
#include "menuitem.h"
#include "orderitem.h"
#include "orderqueue.h"
#include "pickuplist.h"
#include "recipeingredient.h"
#include "staff.h"
#include "systemadministrator.h"
#include "user.h"

const QString DB_DATE_FORMAT = "yyyy-MM-dd:HH:mm";

SQLiteStorage::SQLiteStorage(const QString &databasePath)
    : connectionName("dragonEndPOS"), opened(false), kitchenQueue(new OrderQueue),
      readyForPickup(new PickupList)
{
    // Opening a missing file would create an empty database, so check first.
    if (!QFile::exists(databasePath)) {
        qCritical() << "Database file not found:" << databasePath;
        return;
    }

    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", connectionName);
    db.setDatabaseName(databasePath);
    if (!db.open()) {
        qCritical() << "Could not open database:" << db.lastError().text();
        return;
    }

    QSqlQuery pragma(db);
    pragma.exec("PRAGMA foreign_keys = ON");

    opened = loadIngredients() && loadMenuItems() && loadUsers()
             && loadOrders() && loadOrderQueue() && loadPickupList();
    if (!opened)
        qCritical() << "Could not load data from" << databasePath;
}

SQLiteStorage::~SQLiteStorage(){
    delete kitchenQueue;
    delete readyForPickup;
    qDeleteAll(users);
    qDeleteAll(menu);
    qDeleteAll(ingredients);

    if (QSqlDatabase::contains(connectionName)) {
        {
            QSqlDatabase db = QSqlDatabase::database(connectionName, false);
            db.close();
        }
        QSqlDatabase::removeDatabase(connectionName);
    }
}

bool SQLiteStorage::isOpen() const{
    return opened;
}

bool SQLiteStorage::run(QSqlQuery &query) const{
    if (!query.exec()) {
        qWarning() << "SQL error:" << query.lastError().text();
        return false;
    }
    return true;
}

// ---------------------------------------------------------------- loading

bool SQLiteStorage::loadIngredients(){
    QSqlQuery query(QSqlDatabase::database(connectionName));
    query.prepare("SELECT name, stock_quantity FROM ingredients ORDER BY id");
    if (!run(query))
        return false;

    while (query.next()) {
        ingredients.append(new Ingredient(query.value(0).toString(),
                                          query.value(1).toInt()));
    }
    return true;
}

bool SQLiteStorage::loadMenuItems(){
    QSqlQuery query(QSqlDatabase::database(connectionName));
    query.prepare("SELECT name, category, price_cents, available FROM menu_items ORDER BY id");
    if (!run(query))
        return false;

    while (query.next()) {
        MenuItem *item = new MenuItem(query.value(0).toString(),
                                      query.value(1).toString(),
                                      query.value(2).toInt());
        item->setAvaliable(query.value(3).toInt() != 0);
        menu.append(item);
    }

    QSqlQuery recipe(QSqlDatabase::database(connectionName));
    recipe.prepare("SELECT m.name, i.name, mi.quantity "
                   "FROM menu_item_ingredients mi "
                   "JOIN menu_items m ON m.id = mi.menu_item_id "
                   "JOIN ingredients i ON i.id = mi.ingredient_id "
                   "ORDER BY m.id, mi.rowid");
    if (!run(recipe))
        return false;

    while (recipe.next()) {
        MenuItem *item = findMenuItem(recipe.value(0).toString());
        Ingredient *ingredient = findIngredient(recipe.value(1).toString());
        if (item != nullptr && ingredient != nullptr)
            item->addIngredient(RecipeIngredient(ingredient, recipe.value(2).toInt()));
    }
    return true;
}

bool SQLiteStorage::loadUsers(){
    QSqlQuery query(QSqlDatabase::database(connectionName));
    query.prepare("SELECT u.username, u.name, u.role, "
                  "c.loyalty_number, c.email, c.home_address, c.loyalty_points, c.credit_cents, "
                  "s.staff_id "
                  "FROM users u "
                  "LEFT JOIN customers c ON c.username = u.username "
                  "LEFT JOIN staff s ON s.username = u.username "
                  "ORDER BY u.rowid");
    if (!run(query))
        return false;

    while (query.next()) {
        const QString username = query.value(0).toString();
        const QString name = query.value(1).toString();
        const QString role = query.value(2).toString();
        const QString staffId = query.value(8).toString();

        // The role column decides which User subclass the row becomes.
        User *user = nullptr;
        if (role == "Customer") {
            Customer *customer = new Customer(name, username,
                                              query.value(4).toString(),
                                              query.value(6).toInt());
            customer->setLoyaltyNumber(query.value(3).toString());
            customer->setHomeAddress(query.value(5).toString());
            customer->setCreditCents(query.value(7).toInt());
            user = customer;
        } else if (role == "Kitchen Staff") {
            user = new KitchenStaff(name, username, staffId);
        } else if (role == "Cashier") {
            user = new Cashier(name, username, staffId);
        } else if (role == "Manager") {
            user = new Manager(name, username, staffId);
        } else if (role == "System Administrator") {
            user = new SystemAdministrator(name, username, staffId);
        }

        if (user != nullptr)
            users.append(user);
        else
            qWarning() << "Unknown role for user" << username << ":" << role;
    }
    return true;
}

bool SQLiteStorage::loadOrders(){
    QSqlQuery query(QSqlDatabase::database(connectionName));
    query.prepare("SELECT order_id, customer_username, order_type, status, placed_at, "
                  "points_used, credit_used_cents, amount_charged_cents, points_earned, "
                  "picked_up_at, cancelled_at "
                  "FROM orders ORDER BY placed_at, order_id");
    if (!run(query))
        return false;

    QHash<int, Order*> byId;
    while (query.next()) {
        auto order = std::make_unique<Order>(query.value(0).toInt());
        order->setCustomerUsername(query.value(1).toString());
        order->setOrderType(query.value(2).toString());
        if(!order->restoreStatus(query.value(3).toString())){
            return false;
        }
        order->setPlacedAt(QDateTime::fromString(query.value(4).toString(), DB_DATE_FORMAT));
        order->setPayment(query.value(5).toInt(),
                          query.value(6).toInt(),
                          query.value(7).toInt(),
                          query.value(8).toInt());
        // Empty unless the order was picked up or cancelled.
        if (!query.value(9).toString().isEmpty())
            order->setPickedUpAt(QDateTime::fromString(query.value(9).toString(), DB_DATE_FORMAT));
        if (!query.value(10).toString().isEmpty())
            order->setCancelledAt(QDateTime::fromString(query.value(10).toString(), DB_DATE_FORMAT));
        byId.insert(order->orderId(), order.get());
        storedOrders.push_back(std::move(order));
    }

    QSqlQuery items(QSqlDatabase::database(connectionName));
    items.prepare("SELECT oi.order_id, m.name, oi.quantity, oi.unit_price_cents "
                  "FROM order_items oi "
                  "JOIN menu_items m ON m.id = oi.menu_item_id "
                  "ORDER BY oi.order_id, oi.line_number");
    if (!run(items))
        return false;

    while (items.next()) {
        Order *order = byId.value(items.value(0).toInt(), nullptr);
        MenuItem *item = findMenuItem(items.value(1).toString());
        if (order != nullptr && item != nullptr)
            order->addItem(OrderItem(item, items.value(2).toInt(), items.value(3).toInt()));
    }

    // Orders were loaded oldest first, so each history keeps that order.
    for (const auto &order : storedOrders) {
        Customer *customer = dynamic_cast<Customer*>(findUser(order->customerUsername()));
        if (customer == nullptr)
            continue;
        customer->addOrder(order.get());
        if(order->isCurrent()){
            customer->setCurrentOrder(order.get());
        }
    }
    return true;
}

bool SQLiteStorage::loadOrderQueue(){
    QSqlQuery query(QSqlDatabase::database(connectionName));
    query.prepare("SELECT order_id FROM order_queue ORDER BY position");
    if (!run(query))
        return false;

    while (query.next()) {
        Order *order = findOrder(query.value(0).toInt());
        if (order != nullptr)
            kitchenQueue->addOrder(order);
    }
    return true;
}

bool SQLiteStorage::loadPickupList(){
    QSqlQuery query(QSqlDatabase::database(connectionName));
    query.prepare("SELECT order_id FROM pickup_list ORDER BY position");
    if (!run(query))
        return false;

    while (query.next()) {
        Order *order = findOrder(query.value(0).toInt());
        if (order != nullptr)
            readyForPickup->addOrder(order);
    }
    return true;
}

// A date column's value: a date that isn't set is saved as NULL.
static QVariant dateValue(const QDateTime &dateTime){
    if (!dateTime.isValid())
        return QVariant();
    return dateTime.toString(DB_DATE_FORMAT);
}

// ---------------------------------------------------------------- lookups

User* SQLiteStorage::findUser(const QString &nameOrUsername){
    for (User *user : users){
        if (user->username() == nameOrUsername
            || user->name() == nameOrUsername){
            return user;
        }
        // The ID number also works: loyalty number or staff ID.
        Customer *customer = dynamic_cast<Customer*>(user);
        if (customer != nullptr && customer->loyaltyNumber() == nameOrUsername)
            return user;
        Staff *staff = dynamic_cast<Staff*>(user);
        if (staff != nullptr && staff->staffId() == nameOrUsername)
            return user;
    }
    return nullptr;
}

QList<MenuItem*> SQLiteStorage::menuItems() const{
    return menu;
}

const OrderQueue& SQLiteStorage::orderQueue() const{
    return *kitchenQueue;
}

const PickupList& SQLiteStorage::pickupList() const{
    return *readyForPickup;
}

Ingredient* SQLiteStorage::findIngredient(const QString &name) const{
    for (Ingredient *ingredient : ingredients){
        if (ingredient->name() == name)
            return ingredient;
    }
    return nullptr;
}

MenuItem* SQLiteStorage::findMenuItem(const QString &name) const{
    for (MenuItem *item : menu){
        if (item->name() == name)
            return item;
    }
    return nullptr;
}

Order* SQLiteStorage::findOrder(int orderId) const{
    for (const auto &order : storedOrders){
        if (order->orderId() == orderId)
            return order.get();
    }
    return nullptr;
}

int SQLiteStorage::nextOrderId() const{
    int highest = 0;
    for (const auto &order : storedOrders)
        highest = qMax(highest, order->orderId());
    return highest + 1;
}

// ---------------------------------------------------------------- changes
// Each change is written to the database first and only applied in memory
// if the write worked, so the two never disagree.

Order* SQLiteStorage::addOrder(std::unique_ptr<Order> order){
    if (!opened || !order || findOrder(order->orderId()) != nullptr)
        return nullptr;

    QSqlDatabase db = QSqlDatabase::database(connectionName);
    db.transaction();

    QSqlQuery insert(db);
    insert.prepare("INSERT INTO orders (order_id, customer_username, order_type, status, placed_at, "
                   "points_used, credit_used_cents, amount_charged_cents, points_earned, "
                   "picked_up_at, cancelled_at) "
                   "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)");
    insert.addBindValue(order->orderId());
    insert.addBindValue(order->customerUsername());
    insert.addBindValue(order->orderType());
    insert.addBindValue(order->status());
    insert.addBindValue(order->placedAt().toString(DB_DATE_FORMAT));
    insert.addBindValue(order->pointsUsed());
    insert.addBindValue(order->creditUsedCents());
    insert.addBindValue(order->amountChargedCents());
    insert.addBindValue(order->pointsEarned());
    insert.addBindValue(dateValue(order->pickedUpAt()));
    insert.addBindValue(dateValue(order->cancelledAt()));
    bool ok = run(insert);

    int lineNumber = 1;
    for (const OrderItem &item : order->items()) {
        if (!ok)
            break;
        QSqlQuery line(db);
        line.prepare("INSERT INTO order_items (order_id, line_number, menu_item_id, quantity, unit_price_cents) "
                     "VALUES (?, ?, (SELECT id FROM menu_items WHERE name = ?), ?, ?)");
        line.addBindValue(order->orderId());
        line.addBindValue(lineNumber++);
        line.addBindValue(item.menuItem() != nullptr ? item.menuItem()->name() : QString());
        line.addBindValue(item.quantity());
        line.addBindValue(item.unitPriceCents());
        ok = run(line);
    }

    if (!ok) {
        db.rollback();
        return nullptr;
    }
    db.commit();

    Order *result = order.get();
    storedOrders.push_back(std::move(order));
    return result;
}

bool SQLiteStorage::saveOrder(const Order *order){
    if (!opened || order == nullptr)
        return false;

    QSqlQuery update(QSqlDatabase::database(connectionName));
    update.prepare("UPDATE orders SET order_type = ?, status = ?, placed_at = ?, "
                   "points_used = ?, credit_used_cents = ?, amount_charged_cents = ?, points_earned = ?, "
                   "picked_up_at = ?, cancelled_at = ? "
                   "WHERE order_id = ?");
    update.addBindValue(order->orderType());
    update.addBindValue(order->status());
    update.addBindValue(order->placedAt().toString(DB_DATE_FORMAT));
    update.addBindValue(order->pointsUsed());
    update.addBindValue(order->creditUsedCents());
    update.addBindValue(order->amountChargedCents());
    update.addBindValue(order->pointsEarned());
    update.addBindValue(dateValue(order->pickedUpAt()));
    update.addBindValue(dateValue(order->cancelledAt()));
    update.addBindValue(order->orderId());
    return run(update);
}

bool SQLiteStorage::saveCustomer(const Customer *customer){
    if (!opened || customer == nullptr)
        return false;

    QSqlDatabase db = QSqlDatabase::database(connectionName);
    db.transaction();

    QSqlQuery user(db);
    user.prepare("UPDATE users SET name = ? WHERE username = ?");
    user.addBindValue(customer->name());
    user.addBindValue(customer->username());

    QSqlQuery details(db);
    details.prepare("UPDATE customers SET loyalty_number = ?, email = ?, home_address = ?, "
                    "loyalty_points = ?, credit_cents = ? WHERE username = ?");
    details.addBindValue(customer->loyaltyNumber());
    details.addBindValue(customer->email());
    details.addBindValue(customer->homeAddress());
    details.addBindValue(customer->loyaltyPoints());
    details.addBindValue(customer->creditCents());
    details.addBindValue(customer->username());

    if (!run(user) || !run(details)) {
        db.rollback();
        return false;
    }
    return db.commit();
}

bool SQLiteStorage::enqueueOrder(Order *order){
    if (!opened || order == nullptr)
        return false;
    for (const Order *queued : kitchenQueue->orders()) {
        if (queued->orderId() == order->orderId())
            return false;
    }

    QSqlQuery insert(QSqlDatabase::database(connectionName));
    insert.prepare("INSERT INTO order_queue (order_id) VALUES (?)");
    insert.addBindValue(order->orderId());
    if (!run(insert))
        return false;

    kitchenQueue->addOrder(order);
    return true;
}

bool SQLiteStorage::dequeueOrder(int orderId){
    if (!opened)
        return false;

    QSqlQuery remove(QSqlDatabase::database(connectionName));
    remove.prepare("DELETE FROM order_queue WHERE order_id = ?");
    remove.addBindValue(orderId);
    if (!run(remove))
        return false;

    return kitchenQueue->removeOrder(orderId);
}

bool SQLiteStorage::addToPickupList(Order *order){
    if (!opened || order == nullptr)
        return false;
    for (const Order *ready : readyForPickup->orders()) {
        if (ready->orderId() == order->orderId())
            return false;
    }

    QSqlQuery insert(QSqlDatabase::database(connectionName));
    insert.prepare("INSERT INTO pickup_list (order_id) VALUES (?)");
    insert.addBindValue(order->orderId());
    if (!run(insert))
        return false;

    readyForPickup->addOrder(order);
    return true;
}

bool SQLiteStorage::removeFromPickupList(int orderId){
    if (!opened)
        return false;

    QSqlQuery remove(QSqlDatabase::database(connectionName));
    remove.prepare("DELETE FROM pickup_list WHERE order_id = ?");
    remove.addBindValue(orderId);
    if (!run(remove))
        return false;

    return readyForPickup->removeOrder(orderId);
}

// The manager can change only the price of a menu item. [D2 Feature 12]
bool SQLiteStorage::saveMenuItem(const MenuItem *item){
    if (!opened || item == nullptr)
        return false;

    QSqlQuery update(QSqlDatabase::database(connectionName));
    update.prepare("UPDATE menu_items SET price_cents = ? WHERE name = ?");
    update.addBindValue(item->priceCents());
    update.addBindValue(item->name());
    if (!run(update))
        return false;
    return update.numRowsAffected() == 1;
}
