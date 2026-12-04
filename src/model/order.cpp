#include "order.h"

Order::Order(int orderId):
    m_orderId(orderId), m_status("Pending"), m_orderType("Online"),
    m_pointsUsed(0), m_creditUsedCents(0), m_amountChargedCents(0), m_pointsEarned(0),
    m_placedAt(QDateTime::currentDateTime())
{
}

int Order::orderId() const{
    return m_orderId;
}

void Order::addItem(const OrderItem &item){
    m_items.append(item);
}

QVector<OrderItem> Order::items()const{
    return m_items;
}

int Order::subtotalCents() const{
    int subtotal =0;
    for(const OrderItem &item : m_items){
        subtotal += item.subtotalCents();
    }
    return subtotal;
}

int Order::taxCents()const{
    return(subtotalCents()*15 + 50)/100;
}

int Order::totalCents()const{
    return subtotalCents()+ taxCents();
}

QString Order::status() const{
    return m_status;
}

bool Order::setStatus(const QString &status){
    if(m_status == status){
        return true;
    }
    bool valid = false;

    if(m_status == "Pending"){
        valid = (status == "In Progress");
    }
    else if(m_status == "In Progress"){
        valid = (status == "Completed"|| status == "Cancelled");
    }
    else if (m_status == "Completed"){
        valid = (status =="Picked Up" || status == "Cancelled");
    }
    if(!valid){
        return false;
    }
    if(status == "Cancelled" && !canCancel()){
        return false;
    }
    if(status == "Cancelled" && m_status == "In Progress"){
            restoreInventory();}
    m_status = status;
    if(status == "Picked Up"){
        m_pickedUpAt = QDateTime::currentDateTime();
    }
    else if(status == "Cancelled"){
        m_cancelledAt = QDateTime::currentDateTime();
    }
    return true;
}

bool Order::restoreStatus(const QString &status){
    if(status != "Pending" && status != "In Progress" &&
       status != "Completed" && status != "Picked Up" &&
       status != "Cancelled"){
        return false;
    }
    m_status = status;
    return true;
}

QString Order::orderType() const{
    return m_orderType;
}

void Order::setOrderType(const QString &type){
    m_orderType = type;
}
int Order::pointsUsed() const{
    return m_pointsUsed;
}

int Order::creditUsedCents()const{
    return m_creditUsedCents;
}
int Order::amountChargedCents() const{
    return m_amountChargedCents;
}
int Order::pointsEarned()const{
    return m_pointsEarned;
}
void Order::setPayment(int points, int creditCents, int chargedCents, int earned){
    m_pointsUsed = points;
    m_creditUsedCents = creditCents;
    m_amountChargedCents = chargedCents;
    m_pointsEarned = earned;
}

QDateTime Order::placedAt() const{
    return m_placedAt;
}
void Order::setPlacedAt(const QDateTime &dateTime){
    m_placedAt = dateTime;
}

QDateTime Order::pickedUpAt() const{
    return m_pickedUpAt;
}

QDateTime Order::cancelledAt() const{
    return m_cancelledAt;
}

void Order::setPickedUpAt(const QDateTime &dateTime)
{   m_pickedUpAt = dateTime;
}

void Order::setCancelledAt(const QDateTime &dateTime)
{   m_cancelledAt = dateTime;
}

QString Order:: customerUsername() const{
    return m_customerUsername;
}

void Order::setCustomerUsername(const QString &username){
    m_customerUsername = username;
}

int Order::maxRedeemablePoints() const{
    return (subtotalCents()/2) / 100;

}

int Order::maxCreditCents(int points) const{
    return qMax(0, totalCents() - points  * 100);
}
bool Order::calculatePayment(int points, int creditCents){

    if (points < 0 || points > maxRedeemablePoints() || creditCents < 0)
        return false;

    int remaining = maxCreditCents(points);
    if (creditCents > remaining)
        return false;
    m_pointsUsed = points;
    m_creditUsedCents = creditCents;
    m_amountChargedCents = remaining - creditCents;
    if(points > 0){
        m_pointsEarned = 0;
    }
    else{
        m_pointsEarned = m_amountChargedCents / 300;
    }
    return true;
}

bool Order::isCurrent() const{
    return m_status == "In Progress"||m_status == "Completed";
}

bool Order::isTerminal() const{
    return m_status == "Picked Up"||m_status == "Cancelled";
}

bool Order::canCancel() const{
    return m_orderType == "Online" && isCurrent();
}

bool Order::canPickup() const{
    return m_status == "Completed";
}

int Order::cancellationCreditCents() const{
    return m_creditUsedCents + m_amountChargedCents;
}

QMap<Ingredient*, int> Order::requiredIngredients() const{
    QMap<Ingredient*, int> required;

    for(const OrderItem &item : m_items){
        MenuItem *menuItem = item.menuItem();
        if(menuItem == nullptr){
            continue;
        }
        for(const RecipeIngredient &recipe : menuItem->ingredients()){
            required[recipe.ingredient()] +=
                    recipe.quantity() * item.quantity();

        }
    }
    return required;
}

bool Order::hasEnoughStock() const{
    if(m_items.isEmpty()){
        return false;
    }

    QMap<Ingredient*, int> required = requiredIngredients();
    for(auto it = required.constBegin();
        it != required.constEnd(); ++it){
        if(it.key() == nullptr || it.value()<= 0 || it.key()->stockQuantity()< it.value()){
            return false;
        }

    }
    return true;

    }

bool Order::deductInventory(){
    if(m_inventoryDeducted){
        return false;
    }
    if(!hasEnoughStock()){
        return false;
    }
    QMap<Ingredient*, int> required = requiredIngredients();

    for(auto it = required.constBegin();
        it != required.constEnd();++it){
        it.key()->useStock(it.value());

    }
    m_inventoryDeducted = true;
    return true;
}

void Order::restoreInventory(){
    if(!m_inventoryDeducted){
        return;
    }
    QMap<Ingredient*, int> required = requiredIngredients();

    for(auto it = required.constBegin();
        it != required.constEnd();++it){
        it.key()->addStock(it.value());
    }
    m_inventoryDeducted = false;
}
