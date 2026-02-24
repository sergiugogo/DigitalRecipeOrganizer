#include "test_jsonrepository_qt.h"

#include "../JsonRecipeRepository.h"
#include "../Ingredient.h"
#include "../Recipe.h"
#include "../CourseType.h"
#include "../MealType.h"
#include <QFile>
#include <QDebug>

void TestJsonRepo::testAddAndRoundTrip() {
    QString path = "temp_qt_recipes.json";
    QFile::remove(path);

    JsonRecipeRepository repo(path);
    QVERIFY(repo.getAll().isEmpty());

    Recipe r("Smoothie", MealType::Breakfast, CourseType::Main);
    r.addIngredient(Ingredient("Banana", 2.0, "pcs"));
    r.addIngredient(Ingredient("Milk", 1.0, "cup"));
    r.addStep("Peel bananas.");
    r.addStep("Blend with milk.");

    repo.addRecipe(r);

    auto list1 = repo.getAll();
    QCOMPARE(list1.size(), 1u);
    QCOMPARE(list1[0].getTitle(), QString("Smoothie"));
    QCOMPARE(list1[0].getIngredients().at(0).getName(), QString("Banana"));
    QCOMPARE(list1[0].getSteps().at(1), QString("Blend with milk."));

    JsonRecipeRepository repo2(path);
    auto list2 = repo2.getAll();
    QCOMPARE(list2.size(), 1u);
    QCOMPARE(list2[0].getTitle(), QString("Smoothie"));
    QCOMPARE(list2[0].getIngredients().size(), 2);

    QFile::remove(path);
}

void TestJsonRepo::testRemoveAndUpdate() {
    QString path = "temp_qt_recipes2.json";
    QFile::remove(path);

    JsonRecipeRepository repo(path);
    Recipe r("Soup", MealType::Lunch, CourseType::Starter);
    r.addIngredient(Ingredient("Water", 2.0, "L"));
    r.addStep("Boil water.");
    repo.addRecipe(r);

    QCOMPARE(repo.getAll().size(), 1u);

    repo.removeRecipe("Soup");
    QVERIFY(repo.getAll().isEmpty());

    repo.addRecipe(r);
    Recipe updated("Soup Supreme", MealType::Lunch, CourseType::Starter);
    updated.addIngredient(Ingredient("Water", 2.0, "L"));
    updated.addIngredient(Ingredient("Vegetables", 3.0, "cups"));
    updated.addStep("Boil water with vegetables.");

    repo.updateRecipe("Soup", updated);
    auto list = repo.getAll();
    QCOMPARE(list.size(), 1u);
    QCOMPARE(list[0].getTitle(), QString("Soup Supreme"));
    QCOMPARE(list[0].getIngredients().size(), 2);

    QFile::remove(path);
}

