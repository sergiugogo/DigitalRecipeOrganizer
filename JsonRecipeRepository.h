#ifndef JSONREPOSITORY_H
#define JSONREPOSITORY_H

#include <QString>
#include <QVector>
#include "Recipe.h"
#include "RecipeRepository.h"

class JsonRecipeRepository : public RecipeRepository {
public:
    explicit JsonRecipeRepository(const QString& filePath);
    ~JsonRecipeRepository() override = default;

    // RecipeRepository interface:
    void            addRecipe(const Recipe& recipe)          override;
    void            removeRecipe(const QString& title)        override;
    void            updateRecipe(const QString& title,
                                 const Recipe& updatedRecipe) override;
    QVector<Recipe> getAll() const                             override;

    void load() override;
    void save() const override;

private:
    QString         filePath;
    QVector<Recipe> recipes;
};

#endif // JSONREPOSITORY_H
