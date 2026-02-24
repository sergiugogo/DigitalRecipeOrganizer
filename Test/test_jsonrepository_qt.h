#ifndef TEST_JSONREPOSITORY_QT_H
#define TEST_JSONREPOSITORY_QT_H

#include <QtTest/QtTest>
#include <QObject>
#include <QFile>

#include "../JsonRecipeRepository.h"
#include "../Ingredient.h"
#include "../Recipe.h"
#include "../CourseType.h"
#include "../MealType.h"

class TestJsonRepo : public QObject {
    Q_OBJECT

private slots:
    void testAddAndRoundTrip();
    void testRemoveAndUpdate();
};

#endif