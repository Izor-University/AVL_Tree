#ifndef PERSON_HPP
#define PERSON_HPP

#include "MyString.hpp"
#include "Serialization.hpp"
#include <stdexcept>

inline bool IsValidDate(int date) {
    int year = date / 10000;
    int month = date / 100 % 100;
    int day = date % 100;
    if (year < 1 || month < 1 || month > 12 || day < 1) {
        return false;
    }
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))) {
        ++days[1];
    }
    return day <= days[month - 1];
}

class Person {
protected:
    int id;
    MyString firstName;
    MyString middleName;
    MyString lastName;
    int birthDate;

public:
    Person() : id(0), birthDate(20000101) {}
    Person(int id, const MyString& first, const MyString& middle, const MyString& last, int date)
        : id(id), firstName(first), middleName(middle), lastName(last), birthDate(date) {
        Validate();
    }
    virtual ~Person() = default;
    void Validate() const {
        if (id < 0 || firstName.IsEmpty() || lastName.IsEmpty() || !IsValidDate(birthDate)) {
            throw std::invalid_argument("Invalid person ID, name or birth date");
        }
    }
    int GetID() const {
        return id;
    }
    int GetBirthDate() const {
        return birthDate;
    }
    const MyString& GetFirstName() const {
        return firstName;
    }
    const MyString& GetMiddleName() const {
        return middleName;
    }
    const MyString& GetLastName() const {
        return lastName;
    }
    bool operator<(const Person& other) const {
        Validate();
        other.Validate();
        return id < other.id;
    }
    bool operator==(const Person& other) const {
        return id == other.id;
    }
};

class Student : public Person {
private:
    MyString group;

public:
    Student() = default;
    Student(int id, const MyString& first, const MyString& middle, const MyString& last, int date,
            const MyString& group)
        : Person(id, first, middle, last, date), group(group) {}
    const MyString& GetGroup() const {
        return group;
    }
};

class Teacher : public Person {
private:
    MyString department;

public:
    Teacher() = default;
    Teacher(int id, const MyString& first, const MyString& middle, const MyString& last, int date,
            const MyString& department)
        : Person(id, first, middle, last, date), department(department) {}
    const MyString& GetDepartment() const {
        return department;
    }
};

inline void WritePerson(std::ostream& out, const Person& person, const MyString& extra) {
    person.Validate();
    out << person.GetID() << ' ' << person.GetBirthDate() << ' ';
    WriteValue(out, person.GetFirstName());
    WriteValue(out, person.GetMiddleName());
    WriteValue(out, person.GetLastName());
    WriteValue(out, extra);
}
inline void ReadPerson(std::istream& in, int& id, int& date, MyString& first, MyString& middle,
                       MyString& last, MyString& extra) {
    if (!(in >> id >> date)) {
        throw std::invalid_argument("Invalid person data");
    }
    first = ReadValue(in);
    middle = ReadValue(in);
    last = ReadValue(in);
    extra = ReadValue(in);
}
inline std::ostream& operator<<(std::ostream& out, const Student& student) {
    WritePerson(out, student, student.GetGroup());
    return out;
}
inline std::istream& operator>>(std::istream& in, Student& student) {
    int id, date;
    MyString first, middle, last, group;
    ReadPerson(in, id, date, first, middle, last, group);
    student = Student(id, first, middle, last, date, group);
    return in;
}
inline std::ostream& operator<<(std::ostream& out, const Teacher& teacher) {
    WritePerson(out, teacher, teacher.GetDepartment());
    return out;
}
inline std::istream& operator>>(std::istream& in, Teacher& teacher) {
    int id, date;
    MyString first, middle, last, department;
    ReadPerson(in, id, date, first, middle, last, department);
    teacher = Teacher(id, first, middle, last, date, department);
    return in;
}

#endif // PERSON_HPP
