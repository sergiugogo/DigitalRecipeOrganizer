#ifndef SIMPLEFILTER_H
#define SIMPLEFILTER_H

#include "RecipeFilter.h"
#include "Recipe.h"
#include <QString>

class SimpleFilter : public RecipeFilter {
public:
    SimpleFilter(const QString &mealType, const QString &courseType);
    bool matches(const Recipe &recipe) const override;

private:
    QString mealType;
    QString courseType;
};

#endif // SIMPLEFILTER_H
