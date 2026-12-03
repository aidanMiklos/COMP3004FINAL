#ifndef CAFEDATASTORE_H
#define CAFEDATASTORE_H
#include  <QString>
#include <QList>
#include <memory>
#include "order.h"

class DataStorage;
class Customer;
class User;
class MenuItem;
class OrderQueue;
class PickupList;

class CafeDataStore
{
public:
    static QString databasePath();

    static CafeDataStore &instance();
    CafeDataStore(const CafeDataStore &) = delete;
    CafeDataStore &operator=(const CafeDataStore &) = delete;

    User* findUser(const QString &nameOrUsername);
    QList<MenuItem*> menuItems() const;
    const OrderQueue& orderQueue() const;
    bool enqueueOrder(Order *order);
    bool dequeueOrder(int orderId);
    const PickupList& pickupList() const;
    bool addToPickupList(Order *order);
    bool removeFromPickupList(int orderId);
    Order* addOrder(std::unique_ptr<Order> order);
    int nextOrderId() const;
    bool saveOrder(const Order *order);
    bool saveCustomer(const Customer *customer);
    bool saveMenuItem(const MenuItem *item);

private:
    CafeDataStore();
    ~CafeDataStore();
    DataStorage *storage;

};

#endif // CAFEDATASTORE_H
