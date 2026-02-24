#ifndef MEALTYPEFILTER_H
#define MEALTYPEFILTER_H

#include "RecipeFilter.h"

class MealTypeFilter : public RecipeFilter {
public:
    explicit MealTypeFilter(MealType meal) : meal(meal) {}
    bool matches(const Recipe& recipe) const override {
        return recipe.getMealType() == meal;
    }

private:
    MealType meal;
};

#endif // MEALTYPEFILTER_H
