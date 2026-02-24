#ifndef ADDRECPEDIALOG_H
#define ADDRECPEDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QTextEdit>
#include <QTableWidget>
#include <QPushButton>
#include "Recipe.h"
#include "MealType.h"
#include "CourseType.h"

class AddRecipeDialog : public QDialog {
    Q_OBJECT

public:
    // Constructor for adding a new recipe
    explicit AddRecipeDialog(QWidget *parent = nullptr);

    // Constructor for updating an existing recipe (pre-fills fields)
    explicit AddRecipeDialog(const Recipe& existing, QWidget *parent = nullptr);

    // Returns the Recipe constructed from dialog inputs
    Recipe getRecipe() const;

private slots:
               // (No custom slots; QDialog::accept is used)

private:
    void setupUi();
    void loadFromRecipe(const Recipe& r);

    QLineEdit* titleEdit;
    QComboBox* mealTypeCombo;
    QComboBox* courseTypeCombo;
    QTableWidget* ingredientsTable;
    QTextEdit* stepsEdit;
    QPushButton* okButton;
    QPushButton* cancelButton;
};

#endif // ADDRECPEDIALOG_H
