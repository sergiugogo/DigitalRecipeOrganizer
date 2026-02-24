#ifndef TEST_RECIPEMANAGER_QT_H
#define TEST_RECIPEMANAGER_QT_H

#include <QtTest/QtTest>
#include <QObject>
#include <memory>
#include "../RecipeManager.h"
#include "../TitleContainsFilter.h"
#include "../MealTypeFilter.h"
#include "../CourseTypeFilter.h"
#include "../CompositeFilter.h"
#include "../RecipeRepository.h"
#include "../Recipe.h"
#include "../Ingredient.h"
#include "../CourseType.h"
#include "../MealType.h"

class InMemoryRepo : public RecipeRepository {
public:
    ~InMemoryRepo() override = default;
    void addRecipe(const Recipe& r) override {
        data.append(r);
    }
    void removeRecipe(const QString& title) override {
        for (int i = 0; i < data.size(); ++i) {
            if (data[i].getTitle() == title) {
                data.removeAt(i);
                break;
            }
        }
    }
    void updateRecipe(const QString& title, const Recipe& newR) override {
        for (int i = 0; i < data.size(); ++i) {
            if (data[i].getTitle() == title) {
                data[i] = newR;
                break;
            }
        }
    }
    QVector<Recipe> getAll() const override {
        return data;
    }
    void load() override {}
    void save() const override {}

private:
    QVector<Recipe> data;
};

class TestRecipeManager : public QObject {
    Q_OBJECT

private slots:
    void testAddRemoveUndoRedo();
    void testUpdateUndoRedo();
    void testFilterRecipes();
};

#endif // TEST_RECIPEMANAGER_QT_H