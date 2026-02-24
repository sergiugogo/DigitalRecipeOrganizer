#include "Ingredient.h"

Ingredient::Ingredient(const QString& name, double quantity, const QString& unit)
    : name(name), quantity(quantity), unit(unit) {}

QString Ingredient::getName() const { return name; }
double Ingredient::getQuantity() const { return quantity; }
QString Ingredient::getUnit() const { return unit; }

QString Ingredient::toString() const {
    return QString::number(quantity) + " " + unit + " of " + name;
}
