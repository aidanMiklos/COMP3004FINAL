#include "cashiercontroller.h"

#include <QVector>

#include "cafedatastore.h"
#include "customer.h"
#include "menuitem.h"
#include "order.h"
#include "orderitem.h"
#include "pickuplist.h"

const QString DATE_FORMAT = "yyyy-MM-dd:HH:mm";
const QString STATUS_PICKED_UP = "Picked Up";

static QString customerName(CafeDataStore &store, const Order &order)
{
    const Customer *customer = dynamic_cast<Customer *>(store.findUser(order.customerUsername()));
    if (!customer)
        return QString();
    return customer->name();
}

static QStringList itemLines(const Order &order)
{
    QStringList lines;
    for (const OrderItem &item : order.items())
        lines.append(QString::number(item.quantity()) + " x " + item.menuItem()->name());
    return lines;
}

static Order *findReadyOrder(CafeDataStore &store, int orderId)
{
    for (Order *order : store.pickupList().orders()) {
        if (order->orderId() == orderId && order->canPickup())
            return order;
    }
    return nullptr;
}

CashierController::CashierController()
    : store(CafeDataStore::instance())
{
}

QList<PickupEntry> CashierController::readyOrders() const
{
    QList<PickupEntry> result;
    for (const Order *order : store.pickupList().orders()) {
        if (!order->canPickup())
            continue;

        PickupEntry entry;
        entry.orderId = order->orderId();
        entry.customerName = customerName(store, *order);
        entry.items = itemLines(*order);
        entry.placedAt = order->placedAt().toString(DATE_FORMAT);
        result.append(entry);
    }
    return result;
}

bool CashierController::markPickedUp(int orderId)
{
    Order *order = findReadyOrder(store, orderId);
    if (!order)
        return false;

    if (!store.removeFromPickupList(orderId))
        return false;

    order->setStatus(STATUS_PICKED_UP);
    return store.saveOrder(order);
}
