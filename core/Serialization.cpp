#include "Serialization.hpp"
#include <limits>
#include <locale>

StringOutputBuffer::int_type StringOutputBuffer::overflow(int_type value) {
    if (!traits_type::eq_int_type(value, traits_type::eof())) {
        text.Append(traits_type::to_char_type(value));
    }
    return traits_type::not_eof(value);
}

const MyString& StringOutputBuffer::GetText() const {
    return text;
}

StringOutput::StringOutput() : std::ostream(nullptr) {
    rdbuf(&buffer);
    imbue(std::locale::classic());
}
MyString StringOutput::GetText() const {
    return buffer.GetText();
}

StringInputBuffer::StringInputBuffer(const MyString& text) {
    char* first = const_cast<char*>(text.CStr());
    setg(first, first, first + text.Size());
}
StringInput::StringInput(const MyString& text) : std::istream(nullptr), buffer(text) {
    rdbuf(&buffer);
    imbue(std::locale::classic());
}

void DecodeValue(const MyString& text, MyString& value) {
    value = text;
}

MyString ReadLine(std::istream& in) {
    MyString result;
    char value;
    while (in.get(value) && value != '\n') {
        if (value != '\r') {
            result.Append(value);
        }
    }
    return result;
}

void WriteValue(std::ostream& out, const MyString& text) {
    out << text.Size() << ' ';
    out.write(text.CStr(), static_cast<std::streamsize>(text.Size()));
    out << ' ';
}

std::size_t ReadSize(std::istream& in) {
    in >> std::ws;
    int next = in.peek();
    if (next < '0' || next > '9') {
        throw std::invalid_argument("Expected nonnegative size");
    }
    std::size_t result = 0;
    while ((next = in.peek()) >= '0' && next <= '9') {
        std::size_t digit = static_cast<std::size_t>(in.get() - '0');
        if (result > (std::numeric_limits<std::size_t>::max() - digit) / 10) {
            throw std::invalid_argument("Size is too large");
        }
        result = result * 10 + digit;
    }
    return result;
}

MyString ReadValue(std::istream& in) {
    std::size_t length = ReadSize(in);
    char separator;
    if (!in.get(separator) || separator != ' ') {
        throw std::invalid_argument("Invalid value length");
    }
    MyString result;
    for (std::size_t i = 0; i < length; ++i) {
        char value;
        if (!in.get(value)) {
            throw std::invalid_argument("Truncated value");
        }
        result.Append(value);
    }
    if (in.peek() == std::char_traits<char>::eof() && in.eof()) {
        return result;
    }
    if (!in.get(separator) || separator != ' ') {
        throw std::invalid_argument("Missing value separator");
    }
    return result;
}
