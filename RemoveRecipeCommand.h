#pragma once
#include "Command.h"
#include "RecipeRepository.h"
#include "Recipe.h"

class RemoveRecipeCommand : public Command {
private:
    RecipeRepository& repo;
    QString title;
    Recipe backup;

public:
    RemoveRecipeCommand(RecipeRepository& repo, const QString& title);
    void execute() override;
    void undo() override;
};
