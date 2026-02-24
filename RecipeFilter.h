#ifndef RECIPEFILTER_H
#define RECIPEFILTER_H

#include "Recipe.h"

class RecipeFilter {
public:
    virtual ~RecipeFilter() = default;
    virtual bool matches(const Recipe& recipe) const = 0;
};

#endif // RECIPEFILTER_H
