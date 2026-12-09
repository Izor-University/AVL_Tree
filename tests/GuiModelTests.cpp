#include <gtest/gtest.h>
#include <string>
#include "GuiModel.hpp"

TEST(GuiModelTests, TreeActionsAndFailedLoadPreserveState) {
    GuiModel<int> model;
    std::string fields[6] = {"10"};
    EXPECT_EQ(std::string(model.Execute(0, GuiAction::Add, TraversalOrder::LeftRootRight, fields, "").c_str()),
              "Элемент добавлен.");
    fields[0] = "5";
    model.Execute(0, GuiAction::Add, TraversalOrder::LeftRootRight, fields, "");
    std::string saved = model.Execute(0, GuiAction::Save, TraversalOrder::LeftRootRight, fields, "");
    EXPECT_THROW(model.Execute(0, GuiAction::Load, TraversalOrder::LeftRootRight, fields, "bad"), std::invalid_argument);
    EXPECT_EQ(std::string(model.Execute(0, GuiAction::Save, TraversalOrder::LeftRootRight, fields, "").c_str()),
              std::string(saved.c_str()));
    model.Execute(1, GuiAction::Load, TraversalOrder::LeftRootRight, fields, saved);
    EXPECT_EQ(std::string(model.Execute(1, GuiAction::Show, TraversalOrder::LeftRootRight, fields, "").c_str()),
              "5\r\n10\r\n");
}

TEST(GuiModelTests, SetOperationsDoNotModifyInputs) {
    GuiModel<int> model;
    std::string fields[6] = {"1"};
    model.Execute(2, GuiAction::Add, TraversalOrder::LeftRootRight, fields, "");
    fields[0] = "2";
    model.Execute(3, GuiAction::Add, TraversalOrder::LeftRootRight, fields, "");
    EXPECT_EQ(std::string(model.Execute(2, GuiAction::Union, TraversalOrder::LeftRootRight, fields, "").c_str()),
              "1\r\n2\r\n");
    EXPECT_EQ(std::string(model.Execute(2, GuiAction::Show, TraversalOrder::LeftRootRight, fields, "").c_str()),
              "1\r\n");
    EXPECT_THROW(model.Execute(2, GuiAction::Traversal, TraversalOrder::LeftRootRight, fields, ""), std::invalid_argument);
}

TEST(GuiModelTests, PersonInputAndFunctionCall) {
    GuiModel<Student> students;
    std::string fields[6] = {"17", "20000101", "Анна", "", "Иванова", "Б25"};
    students.Execute(0, GuiAction::Add, TraversalOrder::LeftRootRight, fields, "");
    std::string shown = students.Execute(0, GuiAction::Show, TraversalOrder::LeftRootRight, fields, "").c_str();
    EXPECT_NE(shown.find("Иванова"), std::string::npos);
    fields[1] = "20251301";
    EXPECT_THROW(students.Execute(0, GuiAction::Add, TraversalOrder::LeftRootRight, fields, ""), std::invalid_argument);
    GuiModel<FunctionValue> functions;
    fields[0] = "2";
    fields[1] = "10";
    EXPECT_EQ(std::string(functions.Execute(0, GuiAction::CallFunction, TraversalOrder::LeftRootRight, fields, "").c_str()),
              "Результат: 5");
}

TEST(GuiModelTests, TextWithSpacesCanBeSavedAndRestored) {
    GuiModel<std::string> model;
    std::string fields[6] = {"Привет мир"};
    model.Execute(0, GuiAction::Add, TraversalOrder::LeftRootRight, fields, "");
    std::string saved = model.Execute(0, GuiAction::Save, TraversalOrder::LeftRootRight, fields, "");
    model.Execute(1, GuiAction::Load, TraversalOrder::LeftRootRight, fields, saved);
    EXPECT_EQ(model.Execute(1, GuiAction::Show, TraversalOrder::LeftRootRight, fields, ""), "Привет мир\r\n");
}
