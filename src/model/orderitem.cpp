#include "orderitem.h"

OrderItem::OrderItem(MenuItem *menuItem, int quantity): m_menuItem(menuItem),
    m_quantity(quantity > 0 ? quantity: 1),
    m_unitPriceCents(menuItem != nullptr ? menuItem->priceCents() : 0)
{
}

OrderItem::OrderItem(MenuItem *menuItem, int quantity, int unitPriceCents): m_menuItem(menuItem),
    m_quantity(quantity > 0 ? quantity: 1),
    m_unitPriceCents(unitPriceCents >= 0 ? unitPriceCents : 0)
{
}

MenuItem* OrderItem::menuItem()const{
    return m_menuItem;
}

int OrderItem::quantity()const{
    return m_quantity;
}

int OrderItem::unitPriceCents()const{
    return m_unitPriceCents;
}

int OrderItem::subtotalCents() const{
    return m_unitPriceCents*m_quantity;
}

void OrderItem::setQuantity(int quantity){
    if(quantity >0){
        m_quantity = quantity;
    }
}
