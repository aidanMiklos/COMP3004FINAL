#ifndef ORDERITEM_H
#define ORDERITEM_H
#include "menuitem.h"

class OrderItem
{
public:
    OrderItem(MenuItem *menuItem, int quantity);
    OrderItem(MenuItem *menuItem, int quantity, int unitPriceCents);
    MenuItem* menuItem()const;
    int quantity()const;
    int unitPriceCents()const;
    int subtotalCents() const;
    void setQuantity(int quantity);

private:
    MenuItem *m_menuItem;
    int m_quantity;
    int m_unitPriceCents;   // price when the item was ordered, so later price changes don't affect it
};

#endif // ORDERITEM_H
