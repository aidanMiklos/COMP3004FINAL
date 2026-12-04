#include "managercontroller.h"

#include <QRegularExpression>

#include "cafedatastore.h"
#include "ingredient.h"
#include "menuitem.h"
#include "recipeingredient.h"

const QString MSG_SAVED = "Price updated.";
const QString MSG_BAD_FORMAT = "Enter a price such as 4.50, with at most two decimal places.";
const QString MSG_NOT_POSITIVE = "The price must be greater than $0.00.";
const QString MSG_NO_ITEM = "That menu item could not be found.";
const QString MSG_NOT_SAVED = "The new price could not be saved.";

static int parsePriceCents(const QString &priceText)
{
    static const QRegularExpression pricePattern("^\\$?(\\d{1,6})(?:\\.(\\d{1,2}))?$");

    const QRegularExpressionMatch match = pricePattern.match(priceText.trimmed());
    if (!match.hasMatch())
        return -1;

    const int dollars = match.captured(1).toInt();
    const int cents = match.captured(2).leftJustified(2, '0').toInt();
    return dollars * 100 + cents;
}

static QStringList ingredientLines(const MenuItem &item)
{
    QStringList lines;
    for (const RecipeIngredient &part : item.ingredients())
        lines.append(part.ingredient()->name() + " x " + QString::number(part.quantity()));
    return lines;
}

static PriceChangeResult failure(const QString &message)
{
    PriceChangeResult result;
    result.message = message;
    return result;
}

ManagerController::ManagerController()
    : store(CafeDataStore::instance())
{
}

QStringList ManagerController::categories() const
{
    QStringList result;
    for (const MenuItem *item : store.menuItems()) {
        if (!result.contains(item->category()))
            result.append(item->category());
    }
    return result;
}

QList<ManagerMenuEntry> ManagerController::itemsIn(const QString &category) const
{
    QList<ManagerMenuEntry> result;
    for (const MenuItem *item : store.menuItems()) {
        if (item->category() != category)
            continue;

        ManagerMenuEntry entry;
        entry.name = item->name();
        entry.category = item->category();
        entry.priceCents = item->priceCents();
        entry.ingredients = ingredientLines(*item);
        result.append(entry);
    }
    return result;
}

PriceChangeResult ManagerController::changePrice(const QString &itemName, const QString &priceText)
{
    const int newPriceCents = parsePriceCents(priceText);
    if (newPriceCents < 0)
        return failure(MSG_BAD_FORMAT);
    if (newPriceCents == 0)
        return failure(MSG_NOT_POSITIVE);

    MenuItem *item = findItem(itemName);
    if (!item)
        return failure(MSG_NO_ITEM);

    const int oldPriceCents = item->priceCents();
    if (!item->setPriceCents(newPriceCents))
        return failure(MSG_NOT_POSITIVE);

    if (!store.saveMenuItem(item)) {
        item->setPriceCents(oldPriceCents);
        return failure(MSG_NOT_SAVED);
    }

    PriceChangeResult result;
    result.isSaved = true;
    result.message = MSG_SAVED;
    return result;
}

MenuItem *ManagerController::findItem(const QString &itemName) const
{
    for (MenuItem *item : store.menuItems()) {
        if (item->name() == itemName)
            return item;
    }
    return nullptr;
}
