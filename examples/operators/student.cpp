/*! \file students.cpp
 * \brief implement a short class that allows inserting students into courses
 */

#include <iostream>
#include <set>
#include <string>
using namespace std::literals;

class Student {
private:
    int matriculation_number_;

    // just some additional data
    std::string name_;
public:

    Student(int matriculation_number, std::string name) :
        matriculation_number_{matriculation_number}, name_{name} {}

    int get_matriculation_number() {
        return matriculation_number_;
    }
    std::string get_name() {
        return name_;
    }
};

std::ostream &operator<<(std::ostream& stream, Student s) {
    return stream << "Student("s << s.get_matriculation_number() << ", "s << s.get_name() << ")"s;
}

// sort by matriculation_number
bool operator<(Student a, Student b) {
    return a.get_matriculation_number() < b.get_matriculation_number();
}


class Course {
private:
    std::set<Student> enrolled_students_;
public:
    bool is_enrolled(Student s) {
        // find if set contains a value, C++17-style
        // for C++20, just write
        // return enrolled_students_.contains(s);
        return enrolled_students_.count(s) > 0;
    }
    void add_student(Student s) {
        if(is_enrolled(s)) {
            std::cout << s << " has already been enrolled" << std::endl;
        }else {
           enrolled_students_.insert(s);
        }
    }
    void remove_student(Student s) {
        if(!is_enrolled(s)) {
            std::cout << "Could not remove "s << s << " because he/she was never enrolled"s << std::endl;
        } else {
            enrolled_students_.erase(s);
        }
    }
    void print_all_students() {
        std::cout << "This course contains these: ["s;
        for(auto student : enrolled_students_) {
            std::cout << student << ", "s;
        }
        std::cout << "] students" << std::endl;
    }
};


int main() {
    auto defense_against_the_dark_arts {Course {}};
    auto harry{Student{5, "Harry Potter"s}};
    auto hermine{Student {2, "Hermine Granger"s}};
    auto ginny{Student {15, "Ginny Weasley"}};
    defense_against_the_dark_arts.add_student(harry);
    defense_against_the_dark_arts.add_student(hermine);

    defense_against_the_dark_arts.print_all_students();

    // error message
    defense_against_the_dark_arts.add_student(harry);
    // error message
    defense_against_the_dark_arts.remove_student(ginny);

}
