#ifndef SERIALIZATION_HPP
#define SERIALIZATION_HPP

#include "MyString.hpp"
#include <istream>
#include <ostream>
#include <streambuf>
#include <stdexcept>

// Буферы позволяют читать и записывать свои строки через обычные потоки C++.
class StringOutputBuffer : public std::streambuf {
private:
    MyString text;

protected:
    int_type overflow(int_type value) override;

public:
    const MyString& GetText() const;
};

class StringOutput : public std::ostream {
private:
    StringOutputBuffer buffer;

public:
    StringOutput();
    MyString GetText() const;
};

class StringInputBuffer : public std::streambuf {
public:
    explicit StringInputBuffer(const MyString& text);
};

class StringInput : public std::istream {
private:
    StringInputBuffer buffer;

public:
    explicit StringInput(const MyString& text);
};

void DecodeValue(const MyString& text, MyString& value);
template <class T>
void DecodeValue(const MyString& text, T& value) {
    StringInput in(text);
    if (!(in >> value)) {
        throw std::invalid_argument("Invalid value");
    }
    in >> std::ws;
    if (!in.eof()) {
        throw std::invalid_argument("Trailing characters in value");
    }
}

MyString ReadLine(std::istream& in);
void WriteValue(std::ostream& out, const MyString& text);
std::size_t ReadSize(std::istream& in);
MyString ReadValue(std::istream& in);

#endif // SERIALIZATION_HPP
