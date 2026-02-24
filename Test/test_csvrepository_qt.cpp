#include "test_csvrepository_qt.h" // Include its own header for class declaration

// Include specific headers for any classes whose methods are *called* in this .cpp.
// These are often the same as in the header, but ensure all dependencies are met.
#include "../CSVRecipeRepository.h"
#include "../Ingredient.h"
#include "../Recipe.h"
#include "../CourseType.h"
#include "../MealType.h"
#include <QFile> // QFileInfo is in here, and QFile::remove
#include <QDebug> // Good for debugging test output if needed


void TestCsvRepo::testAddAndRoundTrip() {
    QString path = "temp_qt_recipes.csv";
    QFile::remove(path);

    CSVRecipeRepository repo(path);
    QVERIFY(repo.getAll().isEmpty());

    Recipe r("Pancakes", MealType::Breakfast, CourseType::Main);
    r.addIngredient(Ingredient("Flour", 2.0, "cups"));
    r.addIngredient(Ingredient("Milk", 1.5, "cups"));
    r.addStep("Mix flour and milk.");
    r.addStep("Cook on griddle.");

    repo.addRecipe(r);

    auto list1 = repo.getAll();
    QCOMPARE(list1.size(), 1u);
    QCOMPARE(list1[0].getTitle(), QString("Pancakes"));
    QCOMPARE(list1[0].getIngredients().size(), 2);
    QCOMPARE(list1[0].getSteps().at(1), QString("Cook on griddle."));

    CSVRecipeRepository repo2(path);
    auto list2 = repo2.getAll();
    QCOMPARE(list2.size(), 1u);
    QCOMPARE(list2[0].getTitle(), QString("Pancakes"));
    QCOMPARE(list2[0].getIngredients().size(), 2);
    QCOMPARE(list2[0].getSteps().at(0), QString("Mix flour and milk."));

    QFile::remove(path);
}

void TestCsvRepo::testRemoveAndUpdate() {
    QString path = "temp_qt_recipes2.csv";
    QFile::remove(path);

    CSVRecipeRepository repo(path);
    Recipe r("Salad", MealType::Lunch, CourseType::Starter);
    r.addIngredient(Ingredient("Lettuce", 1.0, "head"));
    r.addStep("Wash lettuce.");
    repo.addRecipe(r);

    QCOMPARE(repo.getAll().size(), 1u);

    repo.removeRecipe("Salad");
    QVERIFY(repo.getAll().isEmpty());

    repo.addRecipe(r);
    Recipe updated("Salad Deluxe", MealType::Lunch, CourseType::Starter);
    updated.addIngredient(Ingredient("Lettuce", 1.0, "head"));
    updated.addIngredient(Ingredient("Tomatoes", 2.0, "pcs"));
    updated.addStep("Wash veggies.");
    updated.addStep("Toss together.");

    repo.updateRecipe("Salad", updated);
    auto list = repo.getAll();
    QCOMPARE(list.size(), 1u);
    QCOMPARE(list[0].getTitle(), QString("Salad Deluxe"));
    QCOMPARE(list[0].getIngredients().size(), 2);
    QCOMPARE(list[0].getSteps().size(), 2);

    QFile::remove(path);
}
