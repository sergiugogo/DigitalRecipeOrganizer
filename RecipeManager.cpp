#include "RecipeManager.h"
#include "AddRecipeCommand.h"
#include "RemoveRecipeCommand.h"
#include "UpdateRecipeCommand.h"
#include "RecipeFilter.h"

RecipeManager::RecipeManager(std::unique_ptr<RecipeRepository> repo)
    : repository(std::move(repo)) {}

void RecipeManager::addRecipe(const Recipe& recipe) {
    auto cmd = std::make_shared<AddRecipeCommand>(*repository, recipe);
    cmd->execute();
    undoStack.push(cmd);
    redoStack.clear();
}

void RecipeManager::removeRecipe(const QString& title) {
    auto cmd = std::make_shared<RemoveRecipeCommand>(*repository, title);
    cmd->execute();
    undoStack.push(cmd);
    redoStack.clear();
}

void RecipeManager::updateRecipe(const QString& title, const Recipe& updatedRecipe) {
    auto cmd = std::make_shared<UpdateRecipeCommand>(*repository, title, updatedRecipe);
    cmd->execute();
    undoStack.push(cmd);
    redoStack.clear();
}

Recipe RecipeManager::findRecipeByTitle(const QString& title) const {
    auto all = repository->getAll();
    for (const auto& r : all) {
        if (r.getTitle() == title) {
            return r;
        }
    }
    return Recipe(); // or throw exception if preferred
}



QVector<Recipe> RecipeManager::getAllRecipes() const {
    return repository->getAll();
}

QVector<Recipe> RecipeManager::filterRecipes(std::shared_ptr<RecipeFilter> filter) const {
    QVector<Recipe> results;
    for (const auto& r : repository->getAll()) {
        if (filter->matches(r)) {
            results.append(r);
        }
    }
    return results;
}

void RecipeManager::undo() {
    if (!undoStack.isEmpty()) {
        auto cmd = undoStack.pop();
        cmd->undo();
        redoStack.push(cmd);
    }
}

void RecipeManager::redo() {
    if (!redoStack.isEmpty()) {
        auto cmd = redoStack.pop();
        cmd->execute();
        undoStack.push(cmd);
    }
}
