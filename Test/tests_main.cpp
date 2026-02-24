#include <QtTest/QTest>

#include "test_csvrepository_qt.h"
#include "test_jsonrepository_qt.h"
#include "test_recipemanager_qt.h"

int main(int argc, char *argv[]) {
    int status = 0;


    {
        TestCsvRepo tc;
        status |= QTest::qExec(&tc, argc, argv);
    }

    {
        TestJsonRepo tj;
        status |= QTest::qExec(&tj, argc, argv);
    }

    {
        TestRecipeManager trm;
        status |= QTest::qExec(&trm, argc, argv);
    }


    return status;
}