#ifndef MY_STRING_HPP
#define MY_STRING_HPP

#include "DynamicArray.hpp"
#include <ostream>

class MyString {
private:
    DynamicArray<char> characters;

public:
    // --- Конструкторы ---
    MyString();
    MyString(const char* text);

    // --- Декомпозиция ---
    std::size_t Size() const;
    std::size_t GetLength() const;
    bool IsEmpty() const;
    const char* CStr() const;
    char operator[](std::size_t index) const;

    // --- Операции и сравнение ---
    void Append(char value);
    MyString operator+(const MyString& other) const;
    MyString& operator+=(const MyString& other);
    bool operator<(const MyString& other) const;
    bool operator>(const MyString& other) const;
    bool operator==(const MyString& other) const;
    bool operator!=(const MyString& other) const;
};

std::ostream& operator<<(std::ostream& out, const MyString& text);

#endif // MY_STRING_HPP
