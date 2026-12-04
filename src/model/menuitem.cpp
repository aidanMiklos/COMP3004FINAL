#include "menuitem.h"

MenuItem::MenuItem(const QString &name, const QString &category, int priceCents):
    m_name(name), m_category(category),
    m_priceCents(priceCents >= 0? priceCents :0), m_avaliable(true)
{
}

QString MenuItem::name() const
{
    return m_name;
}

QString MenuItem::category() const{
    return m_category;
}
int MenuItem::priceCents() const
{
    return m_priceCents;
}

bool MenuItem::setPriceCents(int priceCents){
    if(priceCents <= 0){
        return false;
    }
    m_priceCents = priceCents;
    return true;
}
bool MenuItem::avaliable()const
{
    if(!m_avaliable){
        return false;
    }
    for(const RecipeIngredient &recipe : m_ingredients){
        Ingredient *ingredient = recipe.ingredient();
        if(ingredient == nullptr){
            return false;
        }
        if(ingredient->stockQuantity() < recipe.quantity()){
            return false;
        }
    }
    return true;
}

void MenuItem::setAvaliable(bool avaliable)
{
    m_avaliable = avaliable;
}

void MenuItem::addIngredient(const RecipeIngredient &ingredient){
    m_ingredients.append(ingredient);
}

QVector<RecipeIngredient> MenuItem::ingredients()const{
    return m_ingredients;
}
