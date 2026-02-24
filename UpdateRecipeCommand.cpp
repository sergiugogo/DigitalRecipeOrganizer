#include "UpdateRecipeCommand.h"

UpdateRecipeCommand::UpdateRecipeCommand(RecipeRepository& repo, const QString& title, const Recipe& updated)
    : repo(repo), title(title), newRecipe(updated) {
    for (const auto& r : repo.getAll()) {
        if (r.getTitle() == title) {
            oldRecipe = r;
            break;
        }
    }
}

void UpdateRecipeCommand::execute() {
    repo.updateRecipe(title, newRecipe);
}

void UpdateRecipeCommand::undo() {
    repo.updateRecipe(newRecipe.getTitle(), oldRecipe);
}
