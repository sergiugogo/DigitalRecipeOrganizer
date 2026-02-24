#pragma once
#include <QString>

class Ingredient {
private:
    QString name;
    double quantity;
    QString unit;

public:
    Ingredient(const QString& name, double quantity, const QString& unit);

    QString getName() const;
    double getQuantity() const;
    QString getUnit() const;
    QString toString() const;
};
