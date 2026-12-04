/*
 * SQLiteStorage -- Model subsystem
 *
 * The DataStorage implementation used in D2. It replaces InMemoryStorage
 * behind the same interface, so CafeDataStore and the controllers don't
 * change.
 *
 * Every table is read once when the program starts and each row becomes an
 * object of the class it represents (a customers row becomes a Customer,
 * and so on). After that, every change goes through this class and is
 * written to the database straight away, so nothing is lost when the
 * program closes.
 *
 * Spec notes:
 *   - Default data is loaded from the SQLite database, not created in code.
 *     [D2 Persistent Data Storage Requirements]
 *   - Every record retrieved creates an object of the class it represents.
 *     [D2 Object-Relational Mapping]
 *   - Dates are stored as text, YYYY-MM-DD:HH:MM. [D2 Database Requirements]
 *   - All data, including the kitchen queue and the cashier's pickup list,
 *     is restored on restart.
 *     [D2 Database Requirements]
 */

#ifndef SQLITESTORAGE_H
#define SQLITESTORAGE_H

#include <QList>
#include <QString>
#include <memory>
#include <vector>

#include "datastorage.h"
#include "order.h"

class Customer;
class Ingredient;
class MenuItem;
class OrderQueue;
class PickupList;
class QSqlQuery;
class User;

class SQLiteStorage : public DataStorage
{
public:
    explicit SQLiteStorage(const QString &databasePath);
    ~SQLiteStorage() override;

    SQLiteStorage(const SQLiteStorage &) = delete;
    SQLiteStorage &operator=(const SQLiteStorage &) = delete;

    bool isOpen() const;

    User* findUser(const QString &nameOrUsername) override;
    QList<MenuItem*> menuItems() const override;

    const OrderQueue& orderQueue() const override;
    bool enqueueOrder(Order *order) override;
    bool dequeueOrder(int orderId) override;

    const PickupList& pickupList() const override;
    bool addToPickupList(Order *order) override;
    bool removeFromPickupList(int orderId) override;

    Order* addOrder(std::unique_ptr<Order> order) override;
    bool saveOrder(const Order *order) override;
    bool saveCustomer(const Customer *customer) override;
    bool saveMenuItem(const MenuItem *item) override;
    int nextOrderId() const override;

private:
    // Each load reads one table and creates the objects for its rows.
    // Order matters: menu items need ingredients, orders need menu items
    // and customers, the queue and pickup list need orders.
    bool loadIngredients();
    bool loadMenuItems();
    bool loadUsers();
    bool loadOrders();
    bool loadOrderQueue();
    bool loadPickupList();

    Ingredient* findIngredient(const QString &name) const;
    MenuItem* findMenuItem(const QString &name) const;
    Order* findOrder(int orderId) const;
    bool run(QSqlQuery &query) const;

    QString connectionName;
    bool opened;

    QList<User*> users;
    QList<MenuItem*> menu;
    QList<Ingredient*> ingredients;
    OrderQueue *kitchenQueue;
    PickupList *readyForPickup;
    std::vector<std::unique_ptr<Order>> storedOrders;
};

#endif // SQLITESTORAGE_H
