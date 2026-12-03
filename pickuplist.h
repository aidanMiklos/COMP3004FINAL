#ifndef PICKUPLIST_H
#define PICKUPLIST_H

#include "order.h"
#include <QVector>

class PickupList
{
public:
    void addOrder(Order *order);
    QVector<Order*> orders()const;
    bool removeOrder(int orderId);
    int size()const;


private:
    QVector<Order*> m_orders;
};
#endif // PICKUPLIST_H
