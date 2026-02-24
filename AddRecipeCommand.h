#pragma once

#include "Command.h"
#include "RecipeRepository.h"
#include "Recipe.h"

class AddRecipeCommand : public Command {
private:
    RecipeRepository& repo;
    Recipe recipe;

public:
    AddRecipeCommand(RecipeRepository& repo, const Recipe& recipe);
    void execute() override;
    void undo() override;
};
