// Test/test_csvrepository_qt.h
#ifndef TEST_CSVREPOSITORY_QT_H
#define TEST_CSVREPOSITORY_QT_H

#include <QtTest/QtTest> // For Q_OBJECT, QTest, QVERIFY, QCOMPARE, etc.
#include <QObject>      // Base class for Qt Test classes
#include <QFile>        // For file operations used in tests


#include "../CSVRecipeRepository.h"
#include "../Ingredient.h"
#include "../Recipe.h"
#include "../CourseType.h"
#include "../MealType.h"

class TestCsvRepo : public QObject {
    Q_OBJECT

private slots:
    void testAddAndRoundTrip();
    void testRemoveAndUpdate();
};

#endif // TEST_CSVREPOSITORY_QT_H