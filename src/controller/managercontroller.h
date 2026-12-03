#ifndef MANAGERCONTROLLER_H
#define MANAGERCONTROLLER_H

#include <QList>
#include <QString>
#include <QStringList>

class CafeDataStore;
class MenuItem;

struct ManagerMenuEntry
{
    QString name;
    QString category;
    int priceCents = 0;
    QStringList ingredients;
};

struct PriceChangeResult
{
    bool isSaved = false;
    QString message;
};

class ManagerController
{
public:
    ManagerController();

    QStringList categories() const;
    QList<ManagerMenuEntry> itemsIn(const QString &category) const;
    PriceChangeResult changePrice(const QString &itemName, const QString &priceText);

private:
    MenuItem *findItem(const QString &itemName) const;

    CafeDataStore &store;
};

#endif
