#include "CSVRecipeRepository.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>

CSVRecipeRepository::CSVRecipeRepository(const QString& filePath)
    : filePath(filePath)
{
    load();
}

void CSVRecipeRepository::addRecipe(const Recipe& recipe) {
    recipes.append(recipe);
    save();
}

void CSVRecipeRepository::removeRecipe(const QString& title) {
    for (int i = 0; i < recipes.size(); ++i) {
        if (recipes[i].getTitle() == title) {
            recipes.removeAt(i);
            break;
        }
    }
    save();
}

void CSVRecipeRepository::updateRecipe(const QString& title, const Recipe& updatedRecipe) {
    for (int i = 0; i < recipes.size(); ++i) {
        if (recipes[i].getTitle() == title) {
            recipes[i] = updatedRecipe;
            break;
        }
    }
    save();
}

QVector<Recipe> CSVRecipeRepository::getAll() const {
    return recipes;
}

void CSVRecipeRepository::load() {
    recipes.clear();
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {

        return;
    }

    QTextStream in(&file);
    bool firstLine = true;
    while (!in.atEnd()) {
        QString line = in.readLine();
        if (firstLine) {
            firstLine = false;
            if (line.startsWith("Title,MealType")) {
                // skip header
                continue;
            }
        }

        QStringList parts;
        QString buffer;
        for (int i = 0; i < line.size(); ++i) {
            if (line[i] == '\\' && (i + 1 < line.size()) && line[i + 1] == ',') {
                buffer += ",";
                i++;
            } else if (line[i] == ',') {
                parts.append(buffer);
                buffer.clear();
            } else {
                buffer += line[i];
            }
        }
        parts.append(buffer);

        if (parts.size() < 5) {
            continue;
        }

        QString title = parts[0];
        MealType meal = static_cast<MealType>(parts[1].toInt());
        CourseType course = static_cast<CourseType>(parts[2].toInt());

        Recipe r(title, meal, course);
        r.loadIngredientsFromCsvString(parts[3]);


        for (const QString& step : parts[4].split('|', Qt::SkipEmptyParts)) {
            r.addStep(step.trimmed());
        }

        recipes.append(r);
    }

    file.close();
}

void CSVRecipeRepository::save() const {
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "Could not open CSV file for writing:" << filePath;
        return;
    }

    QTextStream out(&file);
    out << "Title,MealType,CourseType,Ingredients,Steps\n";

    for (const Recipe& r : recipes) {
        QString titleEsc = r.getTitle().replace(",", "\\,");
        QString mealStr = QString::number(static_cast<int>(r.getMealType()));
        QString courseStr = QString::number(static_cast<int>(r.getCourseType()));

        QString ingredientsCsv = r.getIngredientsAsCsvString().replace(",", "\\,");
        QString stepsCsv = r.getInstructionsAsString().replace(",", "\\,").replace("\n", "|");

        out << titleEsc << ","
            << mealStr << ","
            << courseStr << ","
            << ingredientsCsv << ","
            << stepsCsv << "\n";
    }

    file.close();
}
