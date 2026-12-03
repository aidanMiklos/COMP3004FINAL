#ifndef CASHIERCONTROLLER_H
#define CASHIERCONTROLLER_H

#include <QList>
#include <QString>
#include <QStringList>

class CafeDataStore;

struct PickupEntry
{
    int orderId = 0;
    QString customerName;
    QStringList items;
    QString placedAt;
};

class CashierController
{
public:
    CashierController();

    QList<PickupEntry> readyOrders() const;
    bool markPickedUp(int orderId);

private:
    CafeDataStore &store;
};

#endif
