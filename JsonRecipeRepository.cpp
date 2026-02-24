#include "JsonRecipeRepository.h"

#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QDebug>

JsonRecipeRepository::JsonRecipeRepository(const QString& filePath)
    : filePath(filePath)
{

    load();
}

void JsonRecipeRepository::addRecipe(const Recipe& recipe)
{

    recipes.append(recipe);
    save();
}

void JsonRecipeRepository::removeRecipe(const QString& title)
{

    for (int i = 0; i < recipes.size(); ++i) {
        if (recipes[i].getTitle() == title) {
            recipes.removeAt(i);
            break;
        }
    }
    save();
}

void JsonRecipeRepository::updateRecipe(const QString& title, const Recipe& updatedRecipe)
{

    for (int i = 0; i < recipes.size(); ++i) {
        if (recipes[i].getTitle() == title) {
            recipes[i] = updatedRecipe;
            break;
        }
    }
    save();
}

QVector<Recipe> JsonRecipeRepository::getAll() const
{

    return recipes;
}

void JsonRecipeRepository::load()
{
    recipes.clear();

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isArray()) {

        qWarning() << "JsonRecipeRepository::load(): invalid format (not an array):" << filePath;
        return;
    }

    QJsonArray array = doc.array();
    for (const QJsonValue& value : array) {
        if (!value.isObject()) continue;
        QJsonObject obj = value.toObject();

        Recipe r;
        r.fromJson(obj);
        recipes.append(r);
    }
}

void JsonRecipeRepository::save() const
{

    QJsonArray array;

    for (const Recipe& r : recipes) {

        QJsonObject obj = r.toJson();
        array.append(obj);
    }


    QJsonDocument doc(array);

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "JsonRecipeRepository::save(): could not open file for writing:" << filePath;
        return;
    }

    file.write(doc.toJson());
    file.close();
}
