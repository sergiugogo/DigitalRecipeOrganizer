#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QTextEdit>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QSplitter>
#include "RecipeManager.h"
#include "AddRecipeDialog.h"
#include "CSVRecipeRepository.h"
#include "JsonRecipeRepository.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() = default;

    private slots:
        void onRecipeSelected(QListWidgetItem* item);
    void onFilterChanged();
    void onSearchByTitle();
    void onAddRecipe();
    void onRemoveRecipe();
    void onUpdateRecipe();
    void onUndo();
    void onRedo();


    void onLoadCsv();
    void onLoadJson();

private:
    void setupUi();

    void refreshRecipeList(const QList<Recipe>& list);

    QWidget*       centralWidget;
    QListWidget*   recipeListWidget;
    QTextEdit*     recipeDetailsTextEdit;
    QComboBox*     mealTypeComboBox;
    QComboBox*     courseTypeComboBox;
    QLineEdit*     titleSearchEdit;
    QPushButton*   searchButton;
    QPushButton*   addButton;
    QPushButton*   removeButton;
    QPushButton*   updateButton;
    QPushButton*   undoButton;
    QPushButton*   redoButton;

    // Buttons for “Load CSV” / “Load JSON”
    QPushButton*   loadCsvButton;
    QPushButton*   loadJsonButton;

    RecipeManager  manager;
};

#endif // MAINWINDOW_H
