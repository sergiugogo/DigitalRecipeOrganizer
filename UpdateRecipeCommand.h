#pragma once
#include "Command.h"
#include "RecipeRepository.h"
#include "Recipe.h"

class UpdateRecipeCommand : public Command {
private:
    RecipeRepository& repo;
    QString title;
    Recipe newRecipe;
    Recipe oldRecipe;

public:
    UpdateRecipeCommand(RecipeRepository& repo, const QString& title, const Recipe& updated);
    void execute() override;
    void undo() override;
};
