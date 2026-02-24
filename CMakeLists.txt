cmake_minimum_required(VERSION 3.16)

project(DigitalRecipeOrganizer VERSION 0.1 LANGUAGES CXX)

# ── Point CMake to your Qt installation ───────────────────────────────────────
# IMPORTANT: Make sure this path is correct for your system!
set(CMAKE_PREFIX_PATH "D:/Qt_folder/6.9.0/mingw_64/lib/cmake")

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt modules: Widgets for the application; Test and Core for unit tests
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Test Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Test Core)

# ── Application sources ────────────────────
set(PROJECT_SOURCES
        main.cpp
        MainWindow.cpp
        MainWindow.h

        Recipe.cpp
        Recipe.h

        Ingredient.cpp
        Ingredient.h

        CourseType.h
        MealType.h

        RecipeRepository.h
        CSVRecipeRepository.cpp
        CSVRecipeRepository.h

        JsonRecipeRepository.cpp
        JsonRecipeRepository.h

        TitleContainsFilter.h
        MealTypeFilter.h
        CourseTypeFilter.h
        CompositeFilter.h
        SimpleFilter.cpp
        SimpleFilter.h

        RecipeFilter.h

        Command.h
        AddRecipeCommand.cpp
        AddRecipeCommand.h
        RemoveRecipeCommand.cpp
        RemoveRecipeCommand.h
        UpdateRecipeCommand.cpp
        UpdateRecipeCommand.h

        RecipeManager.cpp
        RecipeManager.h

        AddRecipeDialog.cpp
        AddRecipeDialog.h
)

# ── Build the main GUI application ────────────────────────────────────────────
if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(DigitalRecipeOrganizer
            MANUAL_FINALIZATION
            ${PROJECT_SOURCES}
    )
else()
    if(ANDROID)
        add_library(DigitalRecipeOrganizer SHARED
                ${PROJECT_SOURCES}
        )
    else()
        add_executable(DigitalRecipeOrganizer
                ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(DigitalRecipeOrganizer
        PRIVATE Qt${QT_VERSION_MAJOR}::Widgets
)

# Ensure the compiler can find your headers (which live alongside CMakeLists.txt)
target_include_directories(DigitalRecipeOrganizer
        PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}
)

# Place the .exe in the top‐level build directory
set_target_properties(DigitalRecipeOrganizer PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
)

if(${QT_VERSION} VERSION_LESS 6.1.0)
    set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.DigitalRecipeOrganizer)
endif()
set_target_properties(DigitalRecipeOrganizer PROPERTIES
        ${BUNDLE_ID_OPTION}
        MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
        MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
        MACOSX_BUNDLE TRUE
        WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS DigitalRecipeOrganizer
        BUNDLE DESTINATION .
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(DigitalRecipeOrganizer)
endif()

# ── Post‐build: Deploy Qt DLLs and “platforms” plugin ────────────────────────

# Path to your Qt “bin” folder (contains Qt6Core.dll, Qt6Widgets.dll, etc.)
# IMPORTANT: Verify this path matches your Qt installation.
set(Qt_INSTALL_BIN "D:/Qt_folder/6.9.0/mingw_64/bin")

# Path to your Qt “plugins/platforms” folder (contains qwindows.dll)
# IMPORTANT: Verify this path matches your Qt installation.
set(Qt_INSTALL_PLUGINS "D:/Qt_folder/6.9.0/mingw_64/plugins/platforms")

# Minimum Qt DLLs needed for a Qt Widgets application (these apply to both main app and tests)
set(QUICHO_DLLS
        Qt6Core.dll
        Qt6Gui.dll
        Qt6Widgets.dll
        Qt6Test.dll      # <--- add this so the test EXE can load QtTest at runtime
)

# Copy each Qt DLL into the same folder as the .exe for the main application
foreach(_dll ${QUICHO_DLLS})
    add_custom_command(
            TARGET DigitalRecipeOrganizer POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${Qt_INSTALL_BIN}/${_dll}"
            "$<TARGET_FILE_DIR:DigitalRecipeOrganizer>/${_dll}"
            VERBATIM
    )
endforeach()

# Create “platforms” subfolder and copy qwindows.dll there for the main application
add_custom_command(
        TARGET DigitalRecipeOrganizer POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory
        "$<TARGET_FILE_DIR:DigitalRecipeOrganizer>/platforms"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${Qt_INSTALL_PLUGINS}/qwindows.dll"
        "$<TARGET_FILE_DIR:DigitalRecipeOrganizer>/platforms/qwindows.dll"
        VERBATIM
)

# ── Unit Test target ────────────────────────────────

set(TEST_SOURCES
        Test/tests_main.cpp   # This is now the ONLY file with a 'main' function

        # Include the .cpp files for your test class implementations
        Test/test_csvrepository_qt.cpp
        Test/test_jsonrepository_qt.cpp
        Test/test_recipemanager_qt.cpp

        # CRUCIALLY, include ALL .cpp files for your core application logic
        # that your tests depend on. The linker needs the *definitions* from these.
        Recipe.cpp
        Ingredient.cpp
        CSVRecipeRepository.cpp
        JsonRecipeRepository.cpp
        RecipeManager.cpp
        AddRecipeCommand.cpp
        RemoveRecipeCommand.cpp
        UpdateRecipeCommand.cpp
        SimpleFilter.cpp
        # (Add any other .cpp files containing logic your tests need.)
)

add_executable(DigitalRecipeOrganizerTests
        ${TEST_SOURCES}
)

# Let the test executable find your project headers (e.g. your test headers, and core headers):
target_include_directories(DigitalRecipeOrganizerTests
        PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}
)

# Link the test executable against QtTest and QtCore (so QTest macros resolve)
target_link_libraries(DigitalRecipeOrganizerTests
        PRIVATE
        Qt${QT_VERSION_MAJOR}::Test
        Qt${QT_VERSION_MAJOR}::Core
)

enable_testing()
add_test(NAME RunAllQtTests COMMAND DigitalRecipeOrganizerTests)

# --- Post-build steps for DigitalRecipeOrganizerTests ---

# Copy each Qt DLL into the same folder as the .exe for the tests
foreach(_dll ${QUICHO_DLLS})
    add_custom_command(
            TARGET DigitalRecipeOrganizerTests POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${Qt_INSTALL_BIN}/${_dll}"
            "$<TARGET_FILE_DIR:DigitalRecipeOrganizerTests>/${_dll}"
            VERBATIM
    )
endforeach()

# Create “platforms” subfolder and copy qwindows.dll there for the tests
add_custom_command(
        TARGET DigitalRecipeOrganizerTests POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory
        "$<TARGET_FILE_DIR:DigitalRecipeOrganizerTests>/platforms"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${Qt_INSTALL_PLUGINS}/qwindows.dll"
        "$<TARGET_FILE_DIR:DigitalRecipeOrganizerTests>/platforms/qwindows.dll"
        VERBATIM
)

# IMPORTANT: THIS BLOCK IS OPTIONAL but often necessary to avoid 0xC0000135
# if MinGW’s runtime DLLs are not on the system PATH. Double‐check these paths.
set(MINGW_BIN_DIR "D:/Qt_folder/6.9.0/mingw_64/bin") # <--- ADJUST if needed
set(MINGW_DLLS
        libgcc_s_seh-1.dll
        libstdc++-6.dll
        libwinpthread-1.dll
)
foreach(_mingw_dll ${MINGW_DLLS})
    add_custom_command(
            TARGET DigitalRecipeOrganizerTests POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${MINGW_BIN_DIR}/${_mingw_dll}"
            "$<TARGET_FILE_DIR:DigitalRecipeOrganizerTests>/${_mingw_dll}"
            VERBATIM
    )
endforeach()
