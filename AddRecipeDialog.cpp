#include "AddRecipeDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QHeaderView>
#include <QTableWidgetItem>

AddRecipeDialog::AddRecipeDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Add New Recipe");
    setupUi();
}

AddRecipeDialog::AddRecipeDialog(const Recipe& existing, QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Update Recipe");
    setupUi();
    loadFromRecipe(existing);
    okButton->setText("Save");
}

void AddRecipeDialog::setupUi() {
    titleEdit = new QLineEdit(this);
    mealTypeCombo = new QComboBox(this);
    courseTypeCombo = new QComboBox(this);
    stepsEdit = new QTextEdit(this);

    // Populate mealTypeCombo
    mealTypeCombo->addItem("Breakfast", static_cast<int>(MealType::Breakfast));
    mealTypeCombo->addItem("Brunch", static_cast<int>(MealType::Brunch));
    mealTypeCombo->addItem("Lunch", static_cast<int>(MealType::Lunch));
    mealTypeCombo->addItem("Dinner", static_cast<int>(MealType::Dinner));

    // Populate courseTypeCombo
    courseTypeCombo->addItem("Starter", static_cast<int>(CourseType::Starter));
    courseTypeCombo->addItem("Main", static_cast<int>(CourseType::Main));
    courseTypeCombo->addItem("Dessert", static_cast<int>(CourseType::Dessert));

    // Ingredients table: columns = Name, Quantity, Unit
    ingredientsTable = new QTableWidget(0, 3, this);
    QStringList headers = {"Name", "Quantity", "Unit"};
    ingredientsTable->setHorizontalHeaderLabels(headers);
    ingredientsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ingredientsTable->verticalHeader()->setVisible(false);
    ingredientsTable->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::SelectedClicked);
    ingredientsTable->setSelectionBehavior(QAbstractItemView::SelectRows);

    QPushButton* addIngredientBtn = new QPushButton("Add Ingredient", this);
    QPushButton* removeIngredientBtn = new QPushButton("Remove Ingredient", this);

    connect(addIngredientBtn, &QPushButton::clicked, [this]() {
        int row = ingredientsTable->rowCount();
        ingredientsTable->insertRow(row);
        ingredientsTable->setItem(row, 0, new QTableWidgetItem("")); // name
        QTableWidgetItem* qtyItem = new QTableWidgetItem("0");
        qtyItem->setFlags(qtyItem->flags() | Qt::ItemIsEditable);
        ingredientsTable->setItem(row, 1, qtyItem);
        ingredientsTable->setItem(row, 2, new QTableWidgetItem(""));
    });
    connect(removeIngredientBtn, &QPushButton::clicked, [this]() {
        int row = ingredientsTable->currentRow();
        if (row >= 0)
            ingredientsTable->removeRow(row);
    });

    okButton = new QPushButton("Add", this);
    cancelButton = new QPushButton("Cancel", this);

    QVBoxLayout* mainLayout = new QVBoxLayout;
    mainLayout->addWidget(new QLabel("Title:"));
    mainLayout->addWidget(titleEdit);
    mainLayout->addWidget(new QLabel("Meal Type:"));
    mainLayout->addWidget(mealTypeCombo);
    mainLayout->addWidget(new QLabel("Course Type:"));
    mainLayout->addWidget(courseTypeCombo);

    // Ingredient section
    mainLayout->addWidget(new QLabel("Ingredients:"));
    {
        QHBoxLayout* ingBtnLayout = new QHBoxLayout;
        ingBtnLayout->addWidget(addIngredientBtn);
        ingBtnLayout->addWidget(removeIngredientBtn);
        mainLayout->addLayout(ingBtnLayout);
        mainLayout->addWidget(ingredientsTable);
    }

    mainLayout->addWidget(new QLabel("Steps (one per line):"));
    mainLayout->addWidget(stepsEdit);

    QHBoxLayout* buttonLayout = new QHBoxLayout;
    buttonLayout->addWidget(okButton);
    buttonLayout->addWidget(cancelButton);
    mainLayout->addLayout(buttonLayout);

    setLayout(mainLayout);
    connect(okButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

void AddRecipeDialog::loadFromRecipe(const Recipe& r) {
    titleEdit->setText(r.getTitle());

    // Select mealType in combo
    for (int i = 0; i < mealTypeCombo->count(); ++i) {
        if (mealTypeCombo->itemData(i).toInt() == static_cast<int>(r.getMealType())) {
            mealTypeCombo->setCurrentIndex(i);
            break;
        }
    }
    // Select courseType in combo
    for (int i = 0; i < courseTypeCombo->count(); ++i) {
        if (courseTypeCombo->itemData(i).toInt() == static_cast<int>(r.getCourseType())) {
            courseTypeCombo->setCurrentIndex(i);
            break;
        }
    }

    // Populate ingredientsTable
    const auto& ings = r.getIngredients();
    for (const auto& ing : ings) {
        int row = ingredientsTable->rowCount();
        ingredientsTable->insertRow(row);
        ingredientsTable->setItem(row, 0, new QTableWidgetItem(ing.getName()));
        ingredientsTable->setItem(row, 1, new QTableWidgetItem(QString::number(ing.getQuantity())));
        ingredientsTable->setItem(row, 2, new QTableWidgetItem(ing.getUnit()));
    }

    // Populate steps
    stepsEdit->clear();
    for (const QString& step : r.getSteps()) {
        stepsEdit->append(step);
    }
}

Recipe AddRecipeDialog::getRecipe() const {
    QString title = titleEdit->text();
    MealType mtype = static_cast<MealType>(mealTypeCombo->currentData().toInt());
    CourseType ctype = static_cast<CourseType>(courseTypeCombo->currentData().toInt());
    Recipe r(title, mtype, ctype);

    // Read ingredients
    for (int row = 0; row < ingredientsTable->rowCount(); ++row) {
        QString name = ingredientsTable->item(row, 0)->text();
        double qty = ingredientsTable->item(row, 1)->text().toDouble();
        QString unit = ingredientsTable->item(row, 2)->text();
        r.addIngredient(Ingredient(name, qty, unit));
    }

    // Read steps (one per line)
    for (const QString& step : stepsEdit->toPlainText().split('\n', Qt::SkipEmptyParts)) {
        r.addStep(step.trimmed());
    }
    return r;
}
