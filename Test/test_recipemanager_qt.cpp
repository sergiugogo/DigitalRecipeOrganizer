#include "test_recipemanager_qt.h"
#include "../RecipeManager.h"
#include "../TitleContainsFilter.h"
#include "../MealTypeFilter.h"
#include "../CourseTypeFilter.h"
#include "../CompositeFilter.h"
#include "../Recipe.h"
#include "../Ingredient.h"
#include "../CourseType.h"
#include "../MealType.h"
#include <memory>

void TestRecipeManager::testAddRemoveUndoRedo() {
    auto repo = std::make_unique<InMemoryRepo>();
    RecipeManager mgr(std::move(repo));

    Recipe r("Omelette", MealType::Breakfast, CourseType::Main);
    mgr.addRecipe(r);
    auto all1 = mgr.getAllRecipes();
    QCOMPARE(all1.size(), 1u);
    QCOMPARE(all1[0].getTitle(), QString("Omelette"));

    mgr.undo();
    QCOMPARE(mgr.getAllRecipes().size(), 0u);

    mgr.redo();
    auto all2 = mgr.getAllRecipes();
    QCOMPARE(all2.size(), 1u);
    QCOMPARE(all2[0].getTitle(), QString("Omelette"));

    mgr.removeRecipe("Omelette");
    QCOMPARE(mgr.getAllRecipes().size(), 0u);

    mgr.undo();
    QCOMPARE(mgr.getAllRecipes().size(), 1u);
    QCOMPARE(mgr.getAllRecipes()[0].getTitle(), QString("Omelette"));

    mgr.redo();
    QCOMPARE(mgr.getAllRecipes().size(), 0u);
}

void TestRecipeManager::testUpdateUndoRedo() {
    auto repo = std::make_unique<InMemoryRepo>();
    RecipeManager mgr(std::move(repo));

    Recipe r("Soup", MealType::Lunch, CourseType::Starter);
    mgr.addRecipe(r);

    Recipe updated("Soup", MealType::Lunch, CourseType::Main);
    updated.addStep("Simmer veggies.");
    mgr.updateRecipe("Soup", updated);

    auto all1 = mgr.getAllRecipes();
    QCOMPARE(all1.size(), 1u);
    QCOMPARE(all1[0].getCourseType(), CourseType::Main);
    QCOMPARE(all1[0].getSteps().size(), 1u);

    mgr.undo();
    auto all2 = mgr.getAllRecipes();
    QCOMPARE(all2.size(), 1u);
    QCOMPARE(all2[0].getCourseType(), CourseType::Starter);

    mgr.redo();
    auto all3 = mgr.getAllRecipes();
    QCOMPARE(all3.size(), 1u);
    QCOMPARE(all3[0].getCourseType(), CourseType::Main);
}

void TestRecipeManager::testFilterRecipes() {
    auto repo = std::make_unique<InMemoryRepo>();
    RecipeManager mgr(std::move(repo));

    Recipe a("Apple Pie", MealType::Brunch, CourseType::Dessert);
    Recipe b("Banana Bread", MealType::Breakfast, CourseType::Dessert);
    Recipe c("Chicken Salad", MealType::Lunch, CourseType::Starter);

    mgr.addRecipe(a);
    mgr.addRecipe(b);
    mgr.addRecipe(c);

    auto titleFilter = std::make_shared<TitleContainsFilter>("Pie");
    auto matched1 = mgr.filterRecipes(titleFilter);
    QCOMPARE(matched1.size(), 1u);
    QCOMPARE(matched1[0].getTitle(), QString("Apple Pie"));

    auto mealFilter = std::make_shared<MealTypeFilter>(MealType::Breakfast);
    auto matched2 = mgr.filterRecipes(mealFilter);
    QCOMPARE(matched2.size(), 1u);
    QCOMPARE(matched2[0].getTitle(), QString("Banana Bread"));

    auto dessertFilter = std::make_shared<CourseTypeFilter>(CourseType::Dessert);
    auto starterFilter = std::make_shared<CourseTypeFilter>(CourseType::Starter);
    auto orFilter = std::make_shared<CompositeFilter>(false /* OR logic */);
    orFilter->addFilter(dessertFilter);
    orFilter->addFilter(starterFilter);

    auto matched3 = mgr.filterRecipes(orFilter);
    QCOMPARE(matched3.size(), 3u);

    auto lunchFilter = std::make_shared<MealTypeFilter>(MealType::Lunch);
    auto andFilter = std::make_shared<CompositeFilter>(true /* AND logic */);
    andFilter->addFilter(lunchFilter);
    andFilter->addFilter(starterFilter);

    auto matched4 = mgr.filterRecipes(andFilter);
    QCOMPARE(matched4.size(), 1u);
    QCOMPARE(matched4[0].getTitle(), QString("Chicken Salad"));
}
