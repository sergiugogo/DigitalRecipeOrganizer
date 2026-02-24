# Digital Recipe Organizer

A Qt 6 desktop application for managing cooking recipes with support for persistent storage, undo/redo operations, and flexible filtering.

## Features

- **Add, update, and remove** recipes through a clean GUI
- **Undo/redo** for all mutating operations
- **Filter recipes** by title (substring match), meal type, and course type using composable AND/OR filters
- **Dual persistence backends** — switch between CSV and JSON storage at runtime
- **Unit tested** using the Qt Test framework with CTest integration

## Screenshots

> _Add screenshots here once available._

## Architecture & Design Patterns

| Pattern | Implementation |
|---|---|
| **Command** | `AddRecipeCommand`, `RemoveRecipeCommand`, `UpdateRecipeCommand` encapsulate mutations, enabling undo/redo via `QStack` |
| **Repository** | Abstract `RecipeRepository` interface decouples business logic from storage; concrete `CSVRecipeRepository` and `JsonRecipeRepository` handle persistence |
| **Strategy** | Interchangeable filter classes (`TitleContainsFilter`, `MealTypeFilter`, `CourseTypeFilter`) implement the `RecipeFilter` interface |
| **Composite** | `CompositeFilter` aggregates multiple `RecipeFilter` instances with configurable AND/OR logic |
| **Dependency Inversion** | `RecipeManager` depends on the `RecipeRepository` abstraction, not any concrete implementation |

## Project Structure

```
DigitalRecipeOrganizer/
├── main.cpp                     # Application entry point
├── mainwindow.h / .cpp / .ui    # Main Qt window (View/Controller)
├── AddRecipeDialog.h / .cpp     # Dialog for creating and editing recipes
│
├── recipe.h / .cpp              # Recipe entity (title, ingredients, steps, enums)
├── Ingredient.h / .cpp          # Ingredient value type (name, quantity, unit)
├── MealType.h                   # Enum class: Breakfast, Brunch, Lunch, Dinner
├── CourseType.h                 # Enum class: Starter, Main, Dessert
│
├── RecipeManager.h / .cpp       # Business logic; owns undo/redo stacks
├── RecipeRepository.h           # Abstract repository interface
├── CSVRecipeRepository.h / .cpp # CSV persistence backend
├── JsonRecipeRepository.h / .cpp# JSON persistence backend
│
├── Command.h                    # Abstract command interface (execute / undo)
├── AddRecipeCommand.h / .cpp
├── RemoveRecipeCommand.h / .cpp
├── UpdateRecipeCommand.h / .cpp
│
├── RecipeFilter.h               # Abstract filter interface
├── CompositeFilter.h            # AND/OR composition of filters
├── TitleContainsFilter.h        # Case-insensitive title substring filter
├── MealTypeFilter.h             # Filter by MealType enum
├── CourseTypeFilter.h           # Filter by CourseType enum
├── SimpleFilter.h / .cpp        # String-based meal/course type filter
│
├── recipes.csv                  # Default CSV data file
├── recipes.json                 # Default JSON data file
│
├── Test/
│   ├── tests_main.cpp
│   ├── test_recipemanager_qt.h / .cpp   # Tests: CRUD, undo/redo, filters
│   ├── test_csvrepository_qt.h / .cpp   # Tests: CSV persistence round-trips
│   └── test_jsonrepository_qt.h / .cpp  # Tests: JSON persistence round-trips
│
└── CMakeLists.txt
```

## Prerequisites

| Requirement | Version |
|---|---|
| Qt | 6.9.0 or later |
| CMake | 3.16 or later |
| C++ Standard | C++17 |
| Compiler | MinGW 64-bit (Windows) or compatible |

## Building

### Using Qt Creator (recommended)

1. Open `CMakeLists.txt` in Qt Creator.
2. Select the **Desktop Qt 6.x MinGW 64-bit** kit.
3. Click **Build** (Ctrl+B).

### Using CMake from the command line

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

The build step automatically copies the required Qt runtime DLLs and the `qwindows.dll` platform plugin into the output directory.

## Running

After building, launch the executable from the build output directory:

```
build/DigitalRecipeOrganizer.exe
```

Use the **Load CSV** or **Load JSON** buttons in the UI to select a storage backend. Both `recipes.csv` and `recipes.json` are copied into the build directory automatically.

## Running Tests

```bash
cd build
ctest --output-on-failure
```

Or build and run the test executable directly:

```
build/DigitalRecipeOrganizerTests.exe
```

### Test Coverage

| Test Class | What Is Tested |
|---|---|
| `TestRecipeManager` | Add/remove with undo/redo, update with undo/redo, composite filter logic |
| `TestCsvRepo` | Add, round-trip persistence, remove, update via CSV |
| `TestJsonRepo` | Add, round-trip persistence, remove, update via JSON |

Tests use an `InMemoryRepo` mock (no file I/O) for `RecipeManager` tests, ensuring fast and isolated unit tests.

## Data Formats

### CSV (`recipes.csv`)

Recipes are stored as delimited flat text. Ingredients are serialized within a single field using a secondary delimiter via `getIngredientsAsCsvString()`.

### JSON (`recipes.json`)

Recipes are stored as a JSON array of objects. Ingredients and steps are stored as nested JSON arrays using `Recipe::toJson()` / `Recipe::fromJson()`.

Example JSON entry:
```json
{
  "title": "Pasta Carbonara",
  "mealType": "Dinner",
  "courseType": "Main",
  "ingredients": [
    { "name": "spaghetti", "quantity": 200, "unit": "g" },
    { "name": "eggs", "quantity": 2, "unit": "pcs" }
  ],
  "steps": [
    "Boil pasta.",
    "Mix eggs and cheese.",
    "Combine and serve."
  ]
}
```

## OOP Concepts Demonstrated

- **Abstraction** — Pure abstract base classes (`RecipeRepository`, `RecipeFilter`, `Command`)
- **Polymorphism** — Runtime dispatch through virtual methods
- **Encapsulation** — Private data members with getters/setters in `Recipe`
- **Composition** — `RecipeManager` owns repository and command stacks via smart pointers
- **Smart pointers** — `std::unique_ptr` for ownership, `std::shared_ptr` for shared lifetime (commands, filters)
- **Value semantics for undo** — Commands store `Recipe` copies, not pointers, ensuring safe undo restoration
- **Open/Closed Principle** — New repository backends or filter types can be added without modifying existing classes

## License

_No license specified._
