#ifndef RECIPE_H
#define RECIPE_H

#include <QString>
#include <QVector>
#include <QStringList>
#include <QJsonArray>
#include <QJsonObject>
#include "Ingredient.h"
#include "MealType.h"
#include "CourseType.h"

class Recipe {
public:
    Recipe();
    Recipe(const QString &title,
           MealType meal,
           CourseType course,
           const QVector<Ingredient> &ingredients,
           const QStringList &steps);
    Recipe(const QString &title, MealType meal, CourseType course);

    QString             getTitle() const;
    void                setTitle(const QString &title);

    MealType            getMealType() const;
    void                setMealType(MealType type);

    CourseType          getCourseType() const;
    void                setCourseType(CourseType type);

    QVector<Ingredient> getIngredients() const;
    void                setIngredients(const QVector<Ingredient> &ingredients);

    QStringList         getSteps() const;
    void                setSteps(const QStringList &steps);

    QString             getMealTypeAsString() const;
    QString             getCourseTypeAsString() const;
    QString             getInstructionsAsString() const;

    void                addIngredient(const Ingredient &ing);
    void                addStep(const QString &step);

    QString             getIngredientsAsCsvString() const;
    void                loadIngredientsFromCsvString(const QString &csv);

    QJsonArray          getIngredientsAsJsonArray() const;
    void                loadIngredientsFromJsonArray(const QJsonArray &array);

    QJsonArray          getStepsAsJsonArray() const;
    void                loadStepsFromJsonArray(const QJsonArray &array);

    QJsonObject         toJson() const;
    void                fromJson(const QJsonObject &obj);

private:
    QString              m_title;
    MealType             m_mealType;
    CourseType           m_courseType;
    QVector<Ingredient>  m_ingredients;
    QStringList          m_steps;
};

#endif // RECIPE_H
