#ifndef SQLITESTORAGE_H
#define SQLITESTORAGE_H

#include <QSqlDatabase>
#include "datastorage.h"
#include "pickuplist.h"
#include "orderqueue.h"

class SqLiteStorage : public DataStorage
{

public:
    SqLiteStorage(const QString &dbPath);
    ~SqLiteStorage() = default;

    User* findUser(const QString &nameOrUsername) override;

    QList<MenuItem*> menuItems()const override;

    // The queue can be read here, but only changed through enqueue/dequeue
    // so the storage always knows about the change.
    const OrderQueue& orderQueue() const override;
    bool enqueueOrder(Order *order) override;
    bool dequeueOrder(int orderId) override;

    const PickupList& pickupList() const override;
    bool addToPickupList(Order *order) override;
    bool removeFromPickupList(int orderId) override;

    Order* addOrder(std::unique_ptr<Order> order) override;
    int nextOrderId() const override;

    // Call after changing an object so the change is saved.
    bool saveOrder(const Order *order) override;
    bool saveCustomer(const Customer *customer) override;
    bool saveMenuItem(const MenuItem *item) override;

private:
    QSqlDatabase database;
    QList<User*> users;                         // loaded from the users table
    QList<MenuItem*> menu;                      // loaded from menu items
    QList<Order*> orders; // loaded from orders (+ their items)
    OrderQueue orderQueueObj;                      // rebuilt from orders by status
    PickupList pickupListObj;                      // rebuilt from orders by status
    int valNextOrderId = 1;

};

#endif // SQLITESTORAGE_H
