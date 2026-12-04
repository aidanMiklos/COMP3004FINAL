#ifndef DATASTORAGE_H
#define DATASTORAGE_H
#include <QString>
#include <QList>
#include <memory>
#include "order.h"
class User;
class Customer;
class MenuItem;
class OrderQueue;
class PickupList;

// Every data request from CafeDataStore goes through this interface, so the
// storage behind it can change (in memory in D1, SQLite in D2) without the
// controllers knowing.


class DataStorage
{
public:
    virtual ~DataStorage() = default;

    virtual User* findUser(const QString &nameOrUsername) = 0;

    virtual QList<MenuItem*> menuItems()const =0;

    // The queue can be read here, but only changed through enqueue/dequeue
    // so the storage always knows about the change.
    virtual const OrderQueue& orderQueue() const = 0;
    virtual bool enqueueOrder(Order *order) = 0;
    virtual bool dequeueOrder(int orderId) = 0;

    virtual const PickupList& pickupList() const = 0;
    virtual bool addToPickupList(Order *order) = 0;
    virtual bool removeFromPickupList(int orderId) = 0;

    virtual Order* addOrder(std::unique_ptr<Order> order) = 0;
    virtual int nextOrderId() const = 0;

    // Call after changing an object so the change is saved.
    virtual bool saveOrder(const Order *order) = 0;
    virtual bool saveCustomer(const Customer *customer) = 0;
    virtual bool saveMenuItem(const MenuItem *item) = 0;

};

#endif // DATASTORAGE_H
