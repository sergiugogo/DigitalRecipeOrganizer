#include "Recipe.h"
#include <QJsonObject>

Recipe::Recipe()
    : m_title(QString()),
      m_mealType(MealType::Breakfast),
      m_courseType(CourseType::Starter),
      m_ingredients(),
      m_steps()
{
}

Recipe::Recipe(const QString &title,
               MealType meal,
               CourseType course,
               const QVector<Ingredient> &ingredients,
               const QStringList &steps)
    : m_title(title),
      m_mealType(meal),
      m_courseType(course),
      m_ingredients(ingredients),
      m_steps(steps)
{
}

Recipe::Recipe(const QString &title, MealType meal, CourseType course)
    : m_title(title),
      m_mealType(meal),
      m_courseType(course),
      m_ingredients(),
      m_steps()
{
}

QString Recipe::getTitle() const {
    return m_title;
}

void Recipe::setTitle(const QString &title) {
    m_title = title;
}

MealType Recipe::getMealType() const {
    return m_mealType;
}

void Recipe::setMealType(MealType type) {
    m_mealType = type;
}

CourseType Recipe::getCourseType() const {
    return m_courseType;
}

void Recipe::setCourseType(CourseType type) {
    m_courseType = type;
}

QVector<Ingredient> Recipe::getIngredients() const {
    return m_ingredients;
}

void Recipe::setIngredients(const QVector<Ingredient> &ingredients) {
    m_ingredients = ingredients;
}

QStringList Recipe::getSteps() const {
    return m_steps;
}

void Recipe::setSteps(const QStringList &steps) {
    m_steps = steps;
}

void Recipe::addIngredient(const Ingredient &ing) {
    m_ingredients.append(ing);
}

void Recipe::addStep(const QString &step) {
    m_steps.append(step);
}

QString Recipe::getMealTypeAsString() const {
    switch (m_mealType) {
        case MealType::Breakfast: return "Breakfast";
        case MealType::Brunch:    return "Brunch";
        case MealType::Lunch:     return "Lunch";
        case MealType::Dinner:    return "Dinner";
    }
    return "";
}

QString Recipe::getCourseTypeAsString() const {
    switch (m_courseType) {
        case CourseType::Starter: return "Starter";
        case CourseType::Main:    return "Main";
        case CourseType::Dessert: return "Dessert";
    }
    return "";
}

QString Recipe::getInstructionsAsString() const {
    return m_steps.join("\n");
}

QString Recipe::getIngredientsAsCsvString() const {
    QStringList parts;
    for (const Ingredient &ing : m_ingredients) {
        parts.append(QString("%1|%2|%3")
                         .arg(ing.getName())
                         .arg(ing.getQuantity())
                         .arg(ing.getUnit()));
    }
    return parts.join(";");
}

void Recipe::loadIngredientsFromCsvString(const QString &csv) {
    m_ingredients.clear();
    for (const QString &chunk : csv.split(";", Qt::SkipEmptyParts)) {
        QStringList fields = chunk.split("|");
        if (fields.size() == 3) {
            QString name   = fields.at(0);
            double quantity = fields.at(1).toDouble();
            QString unit   = fields.at(2);
            m_ingredients.append(Ingredient(name, quantity, unit));
        }
    }
}

QJsonArray Recipe::getIngredientsAsJsonArray() const {
    QJsonArray array;
    for (const Ingredient &ing : m_ingredients) {
        QJsonObject obj;
        obj["name"]     = ing.getName();
        obj["quantity"] = ing.getQuantity();
        obj["unit"]     = ing.getUnit();
        array.append(obj);
    }
    return array;
}

void Recipe::loadIngredientsFromJsonArray(const QJsonArray &array) {
    m_ingredients.clear();
    for (const QJsonValue &value : array) {
        QJsonObject o = value.toObject();
        Ingredient ing(
            o["name"].toString(),
            o["quantity"].toDouble(),
            o["unit"].toString()
        );
        m_ingredients.append(ing);
    }
}

QJsonArray Recipe::getStepsAsJsonArray() const {
    QJsonArray array;
    for (const QString &s : m_steps) {
        array.append(s);
    }
    return array;
}

void Recipe::loadStepsFromJsonArray(const QJsonArray &array) {
    m_steps.clear();
    for (const QJsonValue &value : array) {
        m_steps.append(value.toString());
    }
}

QJsonObject Recipe::toJson() const {
    QJsonObject root;
    root["title"]      = m_title;
    root["mealType"]   = getMealTypeAsString();
    root["courseType"] = getCourseTypeAsString();
    root["ingredients"] = getIngredientsAsJsonArray();
    root["steps"]       = getStepsAsJsonArray();
    return root;
}

void Recipe::fromJson(const QJsonObject &obj) {
    m_title = obj["title"].toString();

    QString mealStr = obj["mealType"].toString();
    if      (mealStr == "Breakfast") m_mealType = MealType::Breakfast;
    else if (mealStr == "Brunch")    m_mealType = MealType::Brunch;
    else if (mealStr == "Lunch")     m_mealType = MealType::Lunch;
    else                              m_mealType = MealType::Dinner;

    QString courseStr = obj["courseType"].toString();
    if      (courseStr == "Starter") m_courseType = CourseType::Starter;
    else if (courseStr == "Main")    m_courseType = CourseType::Main;
    else                              m_courseType = CourseType::Dessert;

    loadIngredientsFromJsonArray(obj["ingredients"].toArray());
    loadStepsFromJsonArray(obj["steps"].toArray());
}
