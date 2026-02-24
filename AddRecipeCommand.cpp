#include "AddRecipeCommand.h"

AddRecipeCommand::AddRecipeCommand(RecipeRepository& repo, const Recipe& recipe)
    : repo(repo), recipe(recipe) {}

void AddRecipeCommand::execute() {
    repo.addRecipe(recipe);
}

void AddRecipeCommand::undo() {
    repo.removeRecipe(recipe.getTitle());
}
