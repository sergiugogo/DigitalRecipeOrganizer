#ifndef CSVREPOSITORY_H
#define CSVREPOSITORY_H

#include <QString>
#include <QVector>
#include "Recipe.h"
#include "RecipeRepository.h"  // ← include the base interface

class CSVRecipeRepository : public RecipeRepository {
public:
    explicit CSVRecipeRepository(const QString& filePath);
    ~CSVRecipeRepository() override = default;

    void addRecipe(const Recipe& recipe) override;
    void removeRecipe(const QString& title) override;
    void updateRecipe(const QString& title, const Recipe& updatedRecipe) override;
    QVector<Recipe> getAll() const override;

    void load() override;
    void save() const override;

private:
    QString filePath;
    QVector<Recipe> recipes;
};

#endif // CSVREPOSITORY_H
