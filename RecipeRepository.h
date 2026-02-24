#ifndef RECIPE_REPOSITORY_H
#define RECIPE_REPOSITORY_H

#include <QString>
#include <QVector>
#include "Recipe.h"


class RecipeRepository {
public:
    virtual ~RecipeRepository() = default;

    virtual void addRecipe(const Recipe& recipe) = 0;
    virtual void removeRecipe(const QString& title) = 0;
    virtual void updateRecipe(const QString& title, const Recipe& updatedRecipe) = 0;
    virtual QVector<Recipe> getAll() const = 0;

    virtual void load() = 0;

    virtual void save() const = 0;
};

#endif // RECIPE_REPOSITORY_H
