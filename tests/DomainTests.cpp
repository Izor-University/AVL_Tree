#include "AVLTree.hpp"
#include "Complex.hpp"
#include "FunctionValue.hpp"
#include "Person.hpp"
#include "Set.hpp"
#include <gtest/gtest.h>
#include <limits>
#include <stdexcept>

TEST(DomainTests, RealAndComplexNumbers) {
    AVLTree<double, DoubleCompare> real;
    real.Insert(0.125);
    real.Insert(-2.5);
    EXPECT_THROW(real.Insert(std::numeric_limits<double>::quiet_NaN()), std::invalid_argument);
    AVLTree<double> defaultReal;
    EXPECT_THROW(defaultReal.Insert(std::numeric_limits<double>::quiet_NaN()), std::invalid_argument);
    auto restored = AVLTree<double, DoubleCompare>::Deserialize(real.Serialize());
    EXPECT_TRUE(restored.Contains(0.125));
    AVLTree<Complex> complex;
    complex.Insert(Complex(1, 2));
    complex.Insert(Complex(-1, 3));
    auto complexCopy = AVLTree<Complex>::Deserialize(complex.Serialize());
    EXPECT_TRUE(complexCopy.Contains(Complex(1, 2)));
    EXPECT_THROW(Complex(std::numeric_limits<double>::infinity(), 0), std::invalid_argument);
}

TEST(DomainTests, StringsAndFunctionPointers) {
    Set<MyString> text;
    text.Add(MyString(" hello { N # } world "));
    text.Add(MyString(""));
    auto copy = Set<MyString>::Deserialize(text.Serialize());
    EXPECT_TRUE(copy.Contains(MyString(" hello { N # } world ")));
    EXPECT_TRUE(copy.Contains(MyString("")));
    AVLTree<FunctionValue> functions;
    functions.Insert(FunctionValue(2));
    auto restored = AVLTree<FunctionValue>::Deserialize(functions.Serialize());
    EXPECT_EQ(restored.Get(0).GetPointer(), &HalfFunction);
    EXPECT_EQ(restored.Get(0).Apply(10), 5);
    EXPECT_THROW(FunctionValue(9), std::invalid_argument);
}

TEST(DomainTests, StudentsAndTeachers) {
    Student student(12, "Ivan", "Ivanovich", "Ivanov", 20000229, "Group A");
    Teacher teacher(45, "Anna", "", "Petrova", 19840420, "Math department");
    Set<Student> students;
    students.Add(student);
    Set<Teacher> teachers;
    teachers.Add(teacher);
    auto studentCopy = Set<Student>::Deserialize(students.Serialize());
    auto teacherCopy = Set<Teacher>::Deserialize(teachers.Serialize());
    EXPECT_EQ(studentCopy.Get(0).GetID(), 12);
    EXPECT_TRUE(studentCopy.Get(0).GetGroup() == MyString("Group A"));
    EXPECT_TRUE(teacherCopy.Get(0).GetDepartment() == MyString("Math department"));
    EXPECT_THROW(Student(1, "Name", "", "Surname", 20230229, "A"), std::invalid_argument);
}
