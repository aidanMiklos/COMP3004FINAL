#ifndef ORDER_H
#define ORDER_H
#include <QVector>
#include <QString>
#include "orderitem.h"
#include <QDateTime>
#include <QMap>

class Order
{
public:
    Order(int orderId);
    int orderId()const;
    void addItem(const OrderItem &item);
    QVector<OrderItem> items()const;
    int subtotalCents()const;
    int taxCents()const;
    int totalCents() const;
    int pointsUsed() const;
    int creditUsedCents()const;
    int amountChargedCents() const;
    QString status()const;
    bool setStatus(const QString &status);
    bool restoreStatus(const QString &status);
    QString orderType()const;
    void setOrderType(const QString &type);
    int pointsEarned() const;
    void setPayment(int points, int creditCents, int chargedCents, int earned);
    QDateTime placedAt()const;
    void setPlacedAt(const QDateTime &dateTime);
    QDateTime pickedUpAt() const;
    QDateTime cancelledAt() const;
    void setPickedUpAt(const QDateTime &dateTime);
    void setCancelledAt(const QDateTime &dateTime);

    bool calculatePayment(int points, int creditCents);
    QString customerUsername()const;
    void setCustomerUsername(const QString &username);
    int maxRedeemablePoints() const;
    int maxCreditCents(int points) const;
    bool isCurrent()const;
    bool isTerminal()const;
    bool canCancel()const;
    bool canPickup()const;
    int cancellationCreditCents()const;

    QMap<Ingredient*, int> requiredIngredients()const;
    bool hasEnoughStock() const;
    bool deductInventory();
    void restoreInventory();

private:
    int m_orderId;
    QVector<OrderItem> m_items;
    QString m_status;
    QString m_orderType;
    int m_pointsUsed;
    int m_creditUsedCents;
    int m_amountChargedCents;
    int m_pointsEarned;
    QDateTime m_placedAt;
    QDateTime m_pickedUpAt;
    QDateTime m_cancelledAt;
    bool m_inventoryDeducted = false;
    QString m_customerUsername;
};

#endif // ORDER_H
