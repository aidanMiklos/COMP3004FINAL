#include "customer.h"

Customer::Customer(const QString &name, const QString &username, const QString &email, int loyaltyPoints)
    :User(name,username),m_email(email), m_loyaltyPoints(loyaltyPoints),m_creditCents(0)
{

}
QString Customer::roleName() const{
    return "Customer";
}

QString Customer::email() const{
    return m_email;
}
void Customer::setEmail(const QString &email){
    m_email = email;
}

int Customer::loyaltyPoints() const{
    return m_loyaltyPoints;
}
void Customer::addLoyaltyPoints(int points){
    if (points > 0){
        m_loyaltyPoints += points;
    }
}

bool Customer::useLoyaltyPoints(int points){
        if (points < 0 || points > m_loyaltyPoints){
            return false;
        }
        m_loyaltyPoints -= points;
        return true;
    }

int Customer::creditCents()const{
    return m_creditCents;
}

void Customer::setCreditCents(int credit){
    if(credit >= 0){
        m_creditCents = credit;
    }
}

void Customer::addOrder(Order* order){
    if(order == nullptr){
        return;
    }
    for(Order *existing:m_orderHistory){
        if(existing->orderId() == order->orderId()){{
                return;
            }
    }
        m_orderHistory.append(order);
}
}

QVector<Order*> Customer::orderHistory()const{
    return m_orderHistory;
}

QString Customer::loyaltyNumber() const{
    return m_loyaltyNumber;
}

QString Customer::homeAddress() const{
    return m_homeAddress;
}

void Customer::setLoyaltyNumber(const QString &number){
    m_loyaltyNumber = number;
}

void Customer::setHomeAddress(const QString &address){
    m_homeAddress = address;
}
bool Customer::updateOrderStatus(int orderId, const QString &status){
    if(m_currentOrder ==nullptr){
        return false;
    }
    if(m_currentOrder->orderId() != orderId){
        return false;
    }
    if(status == "Completed"){
        return completeOrder();
    }
    if(status == "Cancelled"){
        return cancelOrder();
    }
    if(status == "Picked Up"){
        return pickupOrder();
    }
    return false;
}

bool Customer::useCredit(int amountCents){
    if(amountCents < 0 ||amountCents > m_creditCents)
        return false;
    m_creditCents -= amountCents;
    return true;
}

bool Customer::usePoints(int points){
    if(points < 0 || points > m_loyaltyPoints)
        return false;
    m_loyaltyPoints-= points;
    return true;
}

void Customer::earnPoints(int points)
{
    if(points > 0)
        m_loyaltyPoints += points;
}

bool Customer::payForOrder(Order &order, int points, int creditCents){
    if (points > m_loyaltyPoints || creditCents > m_creditCents)
        return false;
    if(!order.calculatePayment(points, creditCents))
        return false;
    if(!order.deductInventory()){
        return false;
    }
    if(!usePoints(points) || !useCredit(creditCents)){
        order.restoreInventory();
        return false;
    }
    return true;
}

bool Customer::placeOrder(Order* order){
    if(order == nullptr || order->items().isEmpty()){
        return false;
    }
    for(Order *existing: m_orderHistory){
        if(existing->isCurrent()){
            return false;
        }
        if(existing->orderId() == order->orderId()){
            return false;
        }
    }
    if(order->status()!= "Pending"){
        if(!order->setStatus("In Progress")){
          return false;
        }

    }
    if(!order->setStatus("In Progress")){
        return false;
    }
    m_currentOrder = order;
    addOrder(order);
    return true;
}

Order* Customer::currentOrder() const{
    if(m_currentOrder != nullptr && m_currentOrder->isCurrent()){
            return m_currentOrder;
}
    return nullptr;
    }

bool Customer::hasCurrentOrder() const{
    return m_currentOrder != nullptr;
}

bool Customer::setCurrentOrder(Order *order){
    if(order == nullptr || !order->isCurrent()){
        return false;
    }
    if(hasCurrentOrder()){
        return false;
    }
    m_currentOrder = order;
    return true;
}

void Customer::clearCurrentOrder(){
    m_currentOrder = nullptr;
}

bool Customer::completeOrder(){
    if(m_currentOrder == nullptr){
        return false;
    }
    if(m_currentOrder->status() != "In Progress"){
        return false;
    }
    if(!m_currentOrder->setStatus("Completed")){
        return false;
    }
    addLoyaltyPoints(m_currentOrder->pointsEarned());

    return true;

}

bool Customer::cancelOrder(){
    if(m_currentOrder == nullptr){
        return false;
    }
    if(!m_currentOrder->canCancel()){
        return false;
    }

    bool wasCompleted =
            m_currentOrder->status()=="Completed";
    if(!m_currentOrder->setStatus("Cancelled")){
        return false;
    }
    if(!wasCompleted){
        m_currentOrder->restoreInventory();
    }
    if(wasCompleted){
        m_loyaltyPoints -= m_currentOrder->pointsEarned();
    }
    addLoyaltyPoints(m_currentOrder->pointsUsed());

    m_creditCents += m_currentOrder->cancellationCreditCents();
    addOrder(m_currentOrder);
    clearCurrentOrder();
    return true;
}

bool Customer::pickupOrder(){
    if(m_currentOrder == nullptr){
        return false;
    }
    if(!m_currentOrder->canPickup()){
        return false;
    }
    if(!m_currentOrder->setStatus("Picked Up")){
        return false;
    }
    addOrder(m_currentOrder);
    clearCurrentOrder();
    return true;
}
