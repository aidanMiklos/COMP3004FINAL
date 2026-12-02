#include "pickuplist.h"

void PickupList::addOrder(Order *order)
{
    if(order == nullptr){
        return;
    }
    if(order->status()!= "Completed"){
        return;
    }
    for(Order *existing : m_orders){
        if(existing->orderId() == order->orderId()){
            return;
        }
    }
    m_orders.append(order);
}

QVector<Order*> PickupList::orders()const{
    return m_orders;
}

bool PickupList::removeOrder(int orderId){
    for(int i=0; i<m_orders.size(); i++){
        if(m_orders[i]->orderId()==orderId){
            m_orders.removeAt(i);
            return true;
        }
    }
    return false;
}
int PickupList::size()const{
    return m_orders.size();
}

