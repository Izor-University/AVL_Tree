#ifndef VALUE_PROFILE_HPP
#define VALUE_PROFILE_HPP

#include "Complex.hpp"
#include "FunctionValue.hpp"
#include "Person.hpp"
#include "Serialization.hpp"
#include <iostream>
#include <limits>
#include <stdexcept>

template <class T>
struct ValueProfile;

template <>
struct ValueProfile<int> {
    static int Read() {
        int value;
        std::cout << "Integer: ";
        if (!(std::cin >> value)) {
            throw std::invalid_argument("Expected integer");
        }
        return value;
    }
    static int Map(int value) {
        if (value > std::numeric_limits<int>::max() / 2 || value < std::numeric_limits<int>::min() / 2) {
            throw std::overflow_error("Integer overflow");
        }
        return value * 2;
    }
    static bool Where(int value) {
        return value % 2 == 0;
    }
    static int Generate(int value) {
        return value;
    }
    static void CallFunction() {
        std::cout << "Available only for functions\n";
    }
};

template <>
struct ValueProfile<double> {
    static double Read() {
        double value;
        std::cout << "Real number: ";
        if (!(std::cin >> value)) {
            throw std::invalid_argument("Expected real number");
        }
        DoubleCompare()(value, value);
        return value;
    }
    static double Map(double value) {
        double result = value * 2;
        DoubleCompare()(result, result);
        return result;
    }
    static bool Where(double value) {
        return value >= 0;
    }
    static double Generate(int value) {
        return static_cast<double>(value);
    }
    static void CallFunction() {
        std::cout << "Available only for functions\n";
    }
};

template <>
struct ValueProfile<Complex> {
    static Complex Read() {
        double real, imaginary;
        std::cout << "Real and imaginary parts: ";
        if (!(std::cin >> real >> imaginary)) {
            throw std::invalid_argument("Expected two numbers");
        }
        return Complex(real, imaginary);
    }
    static Complex Map(const Complex& value) {
        return Complex(value.GetReal() * 2, value.GetImaginary() * 2);
    }
    static bool Where(const Complex& value) {
        return value.GetReal() >= 0;
    }
    static Complex Generate(int value) {
        return Complex(value, 0);
    }
    static void CallFunction() {
        std::cout << "Available only for functions\n";
    }
};

template <>
struct ValueProfile<std::string> {
    static std::string Read() {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Text (whole line): ";
        return ReadLine(std::cin);
    }
    static std::string Map(std::string value) {
        value.push_back('!');
        return value;
    }
    static bool Where(const std::string& value) {
        return !value.empty();
    }
    static std::string Generate(int value) {
        std::ostringstream out;
        out << "item " << value;
        return out.str();
    }
    static void CallFunction() {
        std::cout << "Available only for functions\n";
    }
};

template <>
struct ValueProfile<FunctionValue> {
    static FunctionValue Read() {
        int id;
        std::cout << "Function: 1 identity, 2 half, 3 sign: ";
        if (!(std::cin >> id)) {
            throw std::invalid_argument("Expected function ID");
        }
        return FunctionValue(id);
    }
    static FunctionValue Map(const FunctionValue& value) {
        return FunctionValue(value.GetID() % 3 + 1);
    }
    static bool Where(const FunctionValue& value) {
        return value.GetID() != 2;
    }
    static FunctionValue Generate(int value) {
        int id = value % 3;
        return FunctionValue((id < 0 ? id + 3 : id) + 1);
    }
    static void CallFunction() {
        FunctionValue value = Read();
        int argument;
        std::cout << "Argument: ";
        if (!(std::cin >> argument)) {
            throw std::invalid_argument("Expected integer");
        }
        std::cout << "Result: " << value.Apply(argument) << '\n';
    }
};

inline void ReadPersonInput(int& id, int& date, std::string& first, std::string& middle, std::string& last,
                            std::string& extra) {
    std::cout << "ID and date of birth (YYYYMMDD): ";
    if (!(std::cin >> id >> date)) {
        throw std::invalid_argument("Expected ID and date");
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "First name: ";
    first = ReadLine(std::cin);
    std::cout << "Middle name: ";
    middle = ReadLine(std::cin);
    std::cout << "Last name: ";
    last = ReadLine(std::cin);
    std::cout << "Group or department: ";
    extra = ReadLine(std::cin);
}

template <>
struct ValueProfile<Student> {
    static Student Read() {
        int id, date;
        std::string first, middle, last, group;
        ReadPersonInput(id, date, first, middle, last, group);
        return Student(id, first, middle, last, date, group);
    }
    static Student Map(const Student& value) {
        return Student(value.GetID(), value.GetFirstName(), value.GetMiddleName(), value.GetLastName(),
                       value.GetBirthDate(), value.GetGroup() + std::string("!"));
    }
    static bool Where(const Student& value) {
        return value.GetID() % 2 == 0;
    }
    static Student Generate(int value) {
        return Student(value, "Auto", "", "Student", 20000101, "Group");
    }
    static void CallFunction() {
        std::cout << "Available only for functions\n";
    }
};

template <>
struct ValueProfile<Teacher> {
    static Teacher Read() {
        int id, date;
        std::string first, middle, last, department;
        ReadPersonInput(id, date, first, middle, last, department);
        return Teacher(id, first, middle, last, date, department);
    }
    static Teacher Map(const Teacher& value) {
        return Teacher(value.GetID(), value.GetFirstName(), value.GetMiddleName(), value.GetLastName(),
                       value.GetBirthDate(), value.GetDepartment() + std::string("!"));
    }
    static bool Where(const Teacher& value) {
        return value.GetID() % 2 == 0;
    }
    static Teacher Generate(int value) {
        return Teacher(value, "Auto", "", "Teacher", 20000101, "Department");
    }
    static void CallFunction() {
        std::cout << "Available only for functions\n";
    }
};

template <class T>
void ShowValue(const T& value) {
    std::cout << value;
}
inline void ShowValue(const Student& value) {
    std::cout << "ID=" << value.GetID() << " " << value.GetLastName() << " " << value.GetFirstName() << " "
              << value.GetMiddleName() << " date=" << value.GetBirthDate() << " group=" << value.GetGroup();
}
inline void ShowValue(const Teacher& value) {
    std::cout << "ID=" << value.GetID() << " " << value.GetLastName() << " " << value.GetFirstName() << " "
              << value.GetMiddleName() << " date=" << value.GetBirthDate()
              << " department=" << value.GetDepartment();
}

#endif // VALUE_PROFILE_HPP
