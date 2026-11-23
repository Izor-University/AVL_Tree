#include "MyString.hpp"

MyString::MyString() : characters(1) {
    characters[0] = '\0';
}

MyString::MyString(const char* text) : MyString() {
    if (text) {
        while (*text) {
            Append(*text++);
        }
    }
}

std::size_t MyString::Size() const {
    return characters.Empty() ? 0 : characters.Size() - 1;
}
std::size_t MyString::GetLength() const {
    return Size();
}
bool MyString::IsEmpty() const {
    return Size() == 0;
}
const char* MyString::CStr() const {
    return characters.Empty() ? "" : characters.begin();
}

char MyString::operator[](std::size_t index) const {
    if (index >= Size()) {
        throw IndexOutOfRange("Error: String index out of range!");
    }
    return characters[index];
}

void MyString::Append(char value) {
    if (characters.Empty()) {
        characters.PushBack('\0');
    }
    std::size_t index = Size();
    characters.PushBack('\0');
    characters[index] = value;
}

bool MyString::operator<(const MyString& other) const {
    std::size_t length = Size() < other.Size() ? Size() : other.Size();
    for (std::size_t i = 0; i < length; ++i) {
        unsigned char left = static_cast<unsigned char>((*this)[i]);
        unsigned char right = static_cast<unsigned char>(other[i]);
        if (left != right) {
            return left < right;
        }
    }
    return Size() < other.Size();
}

bool MyString::operator>(const MyString& other) const {
    return other < *this;
}
bool MyString::operator==(const MyString& other) const {
    return !(*this < other) && !(other < *this);
}
bool MyString::operator!=(const MyString& other) const {
    return !(*this == other);
}

MyString MyString::operator+(const MyString& other) const {
    MyString result(*this);
    for (std::size_t i = 0; i < other.Size(); ++i) {
        result.Append(other[i]);
    }
    return result;
}

MyString& MyString::operator+=(const MyString& other) {
    *this = *this + other;
    return *this;
}

std::ostream& operator<<(std::ostream& out, const MyString& text) {
    return out.write(text.CStr(), static_cast<std::streamsize>(text.Size()));
}
