#include "MainWindow.h"
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMessageBox>

#include "TitleContainsFilter.h"
#include "MealTypeFilter.h"
#include "CourseTypeFilter.h"
#include "CompositeFilter.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),

      manager(std::make_unique<JsonRecipeRepository>("D:/projectsQtOOP/DigitalRecipeOrganizer/recipes.json"))
{
    setupUi();

    QList<Recipe> all = QList<Recipe>::fromVector(manager.getAllRecipes());
    refreshRecipeList(all);
}

void MainWindow::setupUi() {
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    recipeListWidget = new QListWidget;
    connect(recipeListWidget, &QListWidget::itemClicked,
            this, &MainWindow::onRecipeSelected);


    recipeDetailsTextEdit = new QTextEdit;
    recipeDetailsTextEdit->setReadOnly(true);

    titleSearchEdit = new QLineEdit;
    titleSearchEdit->setPlaceholderText("Search by title...");
    searchButton = new QPushButton("Search");
    connect(searchButton, &QPushButton::clicked,
            this, &MainWindow::onSearchByTitle);

    mealTypeComboBox = new QComboBox;
    mealTypeComboBox->addItem("All");
    mealTypeComboBox->addItem("Breakfast");
    mealTypeComboBox->addItem("Brunch");
    mealTypeComboBox->addItem("Lunch");
    mealTypeComboBox->addItem("Dinner");
    connect(mealTypeComboBox, &QComboBox::currentTextChanged,
            this, &MainWindow::onFilterChanged);

    courseTypeComboBox = new QComboBox;
    courseTypeComboBox->addItem("All");
    courseTypeComboBox->addItem("Starter");
    courseTypeComboBox->addItem("Main");
    courseTypeComboBox->addItem("Dessert");
    connect(courseTypeComboBox, &QComboBox::currentTextChanged,
            this, &MainWindow::onFilterChanged);

    QHBoxLayout* filterLayout = new QHBoxLayout;
    filterLayout->addWidget(titleSearchEdit);
    filterLayout->addWidget(searchButton);
    filterLayout->addWidget(new QLabel("Meal:"));
    filterLayout->addWidget(mealTypeComboBox);
    filterLayout->addWidget(new QLabel("Course:"));
    filterLayout->addWidget(courseTypeComboBox);


    loadJsonButton = new QPushButton("Load JSON");
    connect(loadJsonButton, &QPushButton::clicked,
            this, &MainWindow::onLoadJson);

    loadCsvButton = new QPushButton("Load CSV");
    connect(loadCsvButton, &QPushButton::clicked,
            this, &MainWindow::onLoadCsv);

    filterLayout->addStretch();
    filterLayout->addWidget(loadJsonButton);
    filterLayout->addWidget(loadCsvButton);


    addButton    = new QPushButton("Add");
    removeButton = new QPushButton("Remove");
    updateButton = new QPushButton("Update");
    undoButton   = new QPushButton("Undo");
    redoButton   = new QPushButton("Redo");

    connect(addButton,    &QPushButton::clicked, this, &MainWindow::onAddRecipe);
    connect(removeButton, &QPushButton::clicked, this, &MainWindow::onRemoveRecipe);
    connect(updateButton, &QPushButton::clicked, this, &MainWindow::onUpdateRecipe);
    connect(undoButton,   &QPushButton::clicked, this, &MainWindow::onUndo);
    connect(redoButton,   &QPushButton::clicked, this, &MainWindow::onRedo);

    QHBoxLayout* buttonLayout = new QHBoxLayout;
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(removeButton);
    buttonLayout->addWidget(updateButton);
    buttonLayout->addStretch();
    buttonLayout->addWidget(undoButton);
    buttonLayout->addWidget(redoButton);

    // ── Splitter: left list, right details ──
    QSplitter* splitter = new QSplitter;
    splitter->addWidget(recipeListWidget);
    splitter->addWidget(recipeDetailsTextEdit);
    splitter->setStretchFactor(0, 1);
    splitter->setStretchFactor(1, 2);

    QVBoxLayout* mainLayout = new QVBoxLayout;
    mainLayout->addLayout(filterLayout);
    mainLayout->addWidget(splitter);
    mainLayout->addLayout(buttonLayout);

    centralWidget->setLayout(mainLayout);
}

void MainWindow::refreshRecipeList(const QList<Recipe>& list) {
    recipeListWidget->clear();
    for (const Recipe& r : list) {
        recipeListWidget->addItem(r.getTitle());
    }
    recipeDetailsTextEdit->clear();
}

void MainWindow::onRecipeSelected(QListWidgetItem* item) {
    if (!item) return;
    QString title = item->text();
    Recipe recipe = manager.findRecipeByTitle(title);
    if (recipe.getTitle().isEmpty()) return;

    QString info;
    info += QString("Title: %1\n").arg(recipe.getTitle());
    info += QString("Meal: %1\n").arg(recipe.getMealTypeAsString());
    info += QString("Course: %1\n").arg(recipe.getCourseTypeAsString());

    info += "\nIngredients:\n";
    for (const Ingredient& ing : recipe.getIngredients()) {
        info += " • " + ing.toString() + "\n";
    }

    info += "\nInstructions:\n";
    info += recipe.getInstructionsAsString();

    recipeDetailsTextEdit->setPlainText(info);
}

void MainWindow::onFilterChanged() {
    if (!titleSearchEdit->text().trimmed().isEmpty()) {
        onSearchByTitle();
        return;
    }

    QString selectedMeal = mealTypeComboBox->currentText();
    QString selectedCourse = courseTypeComboBox->currentText();

    QList<std::shared_ptr<RecipeFilter>> subFilters;

    if (selectedMeal != "All") {
        MealType mt;
        if (selectedMeal == "Breakfast") mt = MealType::Breakfast;
        else if (selectedMeal == "Brunch") mt = MealType::Brunch;
        else if (selectedMeal == "Lunch")   mt = MealType::Lunch;
        else                                 mt = MealType::Dinner;
        subFilters.append(std::make_shared<MealTypeFilter>(mt));
    }

    if (selectedCourse != "All") {
        CourseType ct;
        if (selectedCourse == "Starter") ct = CourseType::Starter;
        else if (selectedCourse == "Main")   ct = CourseType::Main;
        else                                  ct = CourseType::Dessert;
        subFilters.append(std::make_shared<CourseTypeFilter>(ct));
    }

    std::shared_ptr<RecipeFilter> finalFilter;
    if (subFilters.isEmpty()) {
        class AlwaysFilter : public RecipeFilter {
        public:
            bool matches(const Recipe&) const override { return true; }
        };
        finalFilter = std::make_shared<AlwaysFilter>();
    }
    else if (subFilters.size() == 1) {
        finalFilter = subFilters.first();
    }
    else {
        auto comp = std::make_shared<CompositeFilter>(true /* AND */);
        for (auto& f : subFilters) comp->addFilter(f);
        finalFilter = comp;
    }

    QList<Recipe> out = QList<Recipe>::fromVector(
        manager.filterRecipes(finalFilter)
    );
    refreshRecipeList(out);
}

void MainWindow::onSearchByTitle() {
    QString keyword = titleSearchEdit->text().trimmed();
    if (keyword.isEmpty()) {
        onFilterChanged();
        return;
    }
    auto filter = std::make_shared<TitleContainsFilter>(keyword);
    QList<Recipe> out = QList<Recipe>::fromVector(
        manager.filterRecipes(filter)
    );
    refreshRecipeList(out);
}

void MainWindow::onAddRecipe() {
    AddRecipeDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        Recipe newRecipe = dialog.getRecipe();
        manager.addRecipe(newRecipe);
        QList<Recipe> all = QList<Recipe>::fromVector(manager.getAllRecipes());
        refreshRecipeList(all);
    }
}

void MainWindow::onRemoveRecipe() {
    QListWidgetItem* selectedItem = recipeListWidget->currentItem();
    if (!selectedItem) return;
    QString title = selectedItem->text();
    manager.removeRecipe(title);
    QList<Recipe> all = QList<Recipe>::fromVector(manager.getAllRecipes());
    refreshRecipeList(all);
}

void MainWindow::onUpdateRecipe() {
    QListWidgetItem* selectedItem = recipeListWidget->currentItem();
    if (!selectedItem) return;

    QString title = selectedItem->text();
    Recipe existing = manager.findRecipeByTitle(title);
    if (existing.getTitle().isEmpty()) {
        QMessageBox::warning(this, "Error", "Selected recipe not found.");
        return;
    }

    AddRecipeDialog dialog(existing, this);
    if (dialog.exec() == QDialog::Accepted) {
        Recipe updated = dialog.getRecipe();
        manager.updateRecipe(existing.getTitle(), updated);
        QList<Recipe> all = QList<Recipe>::fromVector(manager.getAllRecipes());
        refreshRecipeList(all);
    }
}

void MainWindow::onUndo() {
    manager.undo();
    QList<Recipe> all = QList<Recipe>::fromVector(manager.getAllRecipes());
    refreshRecipeList(all);
}

void MainWindow::onRedo() {
    manager.redo();
    QList<Recipe> all = QList<Recipe>::fromVector(manager.getAllRecipes());
    refreshRecipeList(all);
}

void MainWindow::onLoadCsv() {
    manager = RecipeManager(
        std::make_unique<CSVRecipeRepository>("D:/projectsQtOOP/DigitalRecipeOrganizer/recipes.csv")
    );
    QList<Recipe> all = QList<Recipe>::fromVector(manager.getAllRecipes());
    refreshRecipeList(all);
}

void MainWindow::onLoadJson() {
    manager = RecipeManager(
        std::make_unique<JsonRecipeRepository>("D:/projectsQtOOP/DigitalRecipeOrganizer/recipes.json")
    );
    QList<Recipe> all = QList<Recipe>::fromVector(manager.getAllRecipes());
    refreshRecipeList(all);
}
