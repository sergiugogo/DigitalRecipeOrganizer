#include "RemoveRecipeCommand.h"

RemoveRecipeCommand::RemoveRecipeCommand(RecipeRepository& repo, const QString& title)
    : repo(repo), title(title) {
    auto all = repo.getAll();
    for (const auto& r : all) {
        if (r.getTitle() == title) {
            backup = r;
            break;
        }
    }
}

void RemoveRecipeCommand::execute() {
    repo.removeRecipe(title);
}

void RemoveRecipeCommand::undo() {
    repo.addRecipe(backup);
}
