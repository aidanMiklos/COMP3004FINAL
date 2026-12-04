/*
 * OrderController -- implementation
 *
 * TODO:
 *   - Before starting or submitting, check whether the customer already has
 *     a current order. [D1 p.3-4 Business Rules]
 *   - Submit: take points and credit from the Customer, set the amount
 *     charged, mark it paid, set In Progress and the date/time, add it to
 *     the OrderQueue, and make it the customer's current order. [D1 p.3-4
 *     Business Rules; Overview sec. 3]
 *   - The pricing maths lives in Order (see order.cpp), not here.
 */

#include "ordercontroller.h"

#include <QDateTime>
#include <QList>
#include <QVector>

#include "accountcontroller.h"
#include "cafedatastore.h"
#include "customer.h"
#include "menuitem.h"
#include "order.h"
#include "orderitem.h"
#include "orderqueue.h"

const QString STATUS_IN_PROGRESS = "In Progress";
const QString STATUS_COMPLETED = "Completed";
const QString STATUS_CANCELLED = "Cancelled";
const QString TYPE_ONLINE = "Online";

static Order *findOpenOrder(const Customer &customer)
{
    for (Order *order : customer.orderHistory()) {
        if (order->isCurrent())
            return order;
    }
    return nullptr;
}

static bool hasOpenOrder(const Customer &customer)
{
    return findOpenOrder(customer) != nullptr;
}

static Order withCurrentPrices(const Order &draft)
{
    Order priced(draft.orderId());
    for (const OrderItem &line : draft.items())
        priced.addItem(OrderItem(line.menuItem(), line.quantity()));
    return priced;
}

static void refundOrder(Customer &customer, const Order &order, bool pointsWereCredited)
{
    customer.setCreditCents(customer.creditCents() + order.cancellationCreditCents());
    customer.addLoyaltyPoints(order.pointsUsed());

    if (pointsWereCredited)
        customer.useLoyaltyPoints(qMin(order.pointsEarned(), customer.loyaltyPoints()));
}

OrderController::OrderController(AccountController &accounts)
    : store(CafeDataStore::instance()), accounts(accounts)
{
}

OrderController::~OrderController()
{
}

bool OrderController::canPlaceOrder() const
{
    const Customer *customer = currentCustomer();
    return customer && !hasOpenOrder(*customer);
}

int OrderController::availablePoints() const
{
    const Customer *customer = currentCustomer();
    return customer ? customer->loyaltyPoints() : 0;
}

int OrderController::availableCreditCents() const
{
    const Customer *customer = currentCustomer();
    return customer ? customer->creditCents() : 0;
}

int OrderController::maxPointsAllowed() const
{
    const Customer *customer = currentCustomer();
    if (!customer || !ownsDraft())
        return 0;
    return qMin(customer->loyaltyPoints(), withCurrentPrices(*draftOrder).maxRedeemablePoints());
}

int OrderController::maxCreditAllowedCents(int points) const
{
    const Customer *customer = currentCustomer();
    if (!customer || !ownsDraft())
        return 0;
    return qMin(customer->creditCents(), withCurrentPrices(*draftOrder).maxCreditCents(points));
}

bool OrderController::startOrder()
{
    if (!canPlaceOrder())
        return false;

    draftOrder = std::make_unique<Order>(store.nextOrderId());
    draftUsername = accounts.currentUsername();
    return true;
}

bool OrderController::addItem(const QString &menuItemName, int quantity)
{
    if (!draftOrder || quantity <= 0)
        return false;

    for (MenuItem *item : store.menuItems()) {
        if (item->name() == menuItemName) {
            draftOrder->addItem(OrderItem(item, quantity));
            return true;
        }
    }
    return false;
}

void OrderController::cancelOrder()
{
    draftOrder.reset();
    draftUsername.clear();
}

PriceBreakdown OrderController::breakdown(int points, int creditCents) const
{
    const Customer *customer = currentCustomer();
    if (!customer || !ownsDraft())
        return PriceBreakdown();

    Order preview = withCurrentPrices(*draftOrder);

    PriceBreakdown result;
    result.subtotalCents = preview.subtotalCents();
    result.taxCents = preview.taxCents();
    result.totalCents = preview.totalCents();

    const bool canAfford = points <= customer->loyaltyPoints()
                           && creditCents <= customer->creditCents();
    if (!canAfford || !preview.calculatePayment(points, creditCents))
        return result;

    result.isValid = true;
    result.pointsUsed = preview.pointsUsed();
    result.creditUsedCents = preview.creditUsedCents();
    result.amountChargedCents = preview.amountChargedCents();
    return result;
}

bool OrderController::submitOrder(int points, int creditCents)
{
    Customer *customer = currentCustomer();
    if (!customer || !ownsDraft() || draftOrder->items().isEmpty() || hasOpenOrder(*customer))
        return false;

    *draftOrder = withCurrentPrices(*draftOrder);
    if (!customer->payForOrder(*draftOrder, points, creditCents))
        return false;

    draftOrder->setStatus(STATUS_IN_PROGRESS);
    draftOrder->setOrderType(TYPE_ONLINE);
    draftOrder->setPlacedAt(QDateTime::currentDateTime());
    draftOrder->setCustomerUsername(draftUsername);

    Order *placed = store.addOrder(std::move(draftOrder));
    draftUsername.clear();
    if (!placed)
        return false;

    store.enqueueOrder(placed);
    customer->placeOrder(placed);
    store.saveCustomer(customer);
    return true;
}

bool OrderController::cancelCurrentOrder()
{
    Customer *customer = currentCustomer();
    if (!customer)
        return false;

    Order *order = findOpenOrder(*customer);
    if (!order || !order->canCancel())
        return false;

    const bool wasCompleted = order->status() == STATUS_COMPLETED;
    const bool removed = wasCompleted ? store.removeFromPickupList(order->orderId())
                                      : store.dequeueOrder(order->orderId());
    if (!removed)
        return false;

    refundOrder(*customer, *order, wasCompleted);
    order->setStatus(STATUS_CANCELLED);

    const bool orderSaved = store.saveOrder(order);
    const bool customerSaved = store.saveCustomer(customer);
    return orderSaved && customerSaved;
}

Customer *OrderController::currentCustomer() const
{
    if (!accounts.isLoggedIn())
        return nullptr;
    return dynamic_cast<Customer *>(store.findUser(accounts.currentUsername()));
}

bool OrderController::ownsDraft() const
{
    return draftOrder && draftUsername == accounts.currentUsername();
}
