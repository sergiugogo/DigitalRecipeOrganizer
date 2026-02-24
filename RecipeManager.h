#pragma once
#include "RecipeRepository.h"
#include "Command.h"
#include <QStack>
#include <memory>

class RecipeManager {
private:
    std::unique_ptr<RecipeRepository> repository;
    QStack<std::shared_ptr<Command>> undoStack;
    QStack<std::shared_ptr<Command>> redoStack;

public:
    RecipeManager(std::unique_ptr<RecipeRepository> repo);
    Recipe findRecipeByTitle(const QString& title) const;

    void addRecipe(const Recipe& recipe);
    void removeRecipe(const QString& title);
    void updateRecipe(const QString& title, const Recipe& updatedRecipe);

    QVector<Recipe> getAllRecipes() const;
    QVector<Recipe> filterRecipes(std::shared_ptr<class RecipeFilter> filter) const;

    void undo();
    void redo();
};
