/*! \file students.cpp
 * \brief additionally allow grading students
 */

#include <iostream>
#include <map>
#include <string>
#include <exception>
using namespace std::literals;

class Student {
private:
    std::string name_;
    std::string address_;
    std::string birthday_;

public:
    Student(std::string name, std::string address, std::string birthday) :
            name_ {name}, address_ {address}, birthday_ {birthday} {}

    std::string get_name() const { return name_; }
    std::string get_address() const { return address_; }
    std::string get_birthday() const { return birthday_; }

    void change_name(std::string new_name) {
        name_ = new_name;
    }
    void change_address(std::string new_address) {
        address_ = new_address;
    }
};

std::ostream &operator<<(std::ostream &stream, Student s) {
    return stream << "Student("s << s.get_name() << ", " << s.get_address() <<
            ", " << s.get_birthday() << ")"s;
}

// For this example, Grades should really be
// Outstanding, Exceeds Expectations, Acceptable,
// Poor, Dreadful and Troll.

enum class Grade { NOT_IN_COURSE, NOT_YET_GRADED, A, B, C, D, F };

std::ostream &operator<<(std::ostream &stream, Grade g) {
    auto str {""s};
    switch (g) {
    case Grade::NOT_IN_COURSE: str = "not in course"s; break;
    case Grade::NOT_YET_GRADED: str = "not yet graded"s; break;
    case Grade::A: str = "A"s; break;
    case Grade::B: str = "B"s; break;
    case Grade::C: str = "C"s; break;
    case Grade::D: str = "D"s; break;
    case Grade::F: str = "F"s; break;
    }
    return stream << "Grade("s << str << ")"s;
}

// If you try to turn matriculation numbers back into Students inside the Course class, you run into a problem:
// Course needs to appear before University because University has a map to Courses as members,
// but this means you can't use anything from University in the Course class.
// One possible solution (we'll learn about another one in a few chapters) is to declare a free function
// that turns matr. numbers into students and define it after University. Then, if you store a reference
// to the University as a member of the Course class, you can use it to turn matr. numbers back into Students.
class Course {
private:
    std::map<int, Grade> grades_;

public:
    bool is_enrolled(int matriculation_number) const {
        // find if std::map contains a value, C++17-style
        // for C++20, just write
        // return enrolled_students_.contains(s);
        return grades_.count(matriculation_number) > 0;
    }

    Grade get_grade(int matriculation_number) const {
        if (!is_enrolled(matriculation_number)) {
            return Grade::NOT_IN_COURSE;
        }
        return grades_.at(matriculation_number);
    }

    Course& add_student(int matriculation_number) {
        if (is_enrolled(matriculation_number)) {
            std::cout << matriculation_number << " has already been enrolled" << std::endl;
        } else {
            grades_.insert({matriculation_number, Grade::NOT_YET_GRADED});
        }
        return *this;
    }

    Course& grade(int matriculation_number, Grade grade) {
        if (!is_enrolled(matriculation_number)) {
            std::cout << "no student with matriculation number "s
                      << matriculation_number << " is enrolled in the course" << std::endl;
        } else {
            grades_.at(matriculation_number) = grade;
        }
        return *this;
    }

    Course& remove_student(int matriculation_number) {
        if (!is_enrolled(matriculation_number)) {
            std::cout << "Could not remove "s << matriculation_number << " because he/she is not enrolled"s << std::endl;
        } else {
            grades_.erase(matriculation_number);
        }
        return *this;
    }

    void print_all_students() {
        std::cout << "This course contains these students: ["s;
        for (auto student_grade : grades_) {
            std::cout << student_grade.first;
            if (student_grade.second != Grade::NOT_YET_GRADED) {
                std::cout << " with " << student_grade.second;
            }
            std::cout << ", "s;
        }
        std::cout << "]" << std::endl;
    }

};

enum class Subject { DEFENSE_AGAINST_THE_DARK_ARTS, TRANSFIGURATION, POTIONS };

class University {
    std::map<Subject, Course> courses_;
    std::map<int, Student> students_;
    int next_matriculation_number_;

public:
    University() {
        courses_.insert({Subject::DEFENSE_AGAINST_THE_DARK_ARTS, Course {}});
        courses_.insert({Subject::TRANSFIGURATION, Course {}});
        courses_.insert({Subject::POTIONS, Course {}});
        next_matriculation_number_ = 1;
    }

    Student& get_student(int matriculation_number) {
        if (students_.count(matriculation_number) == 0) {
            std::cout << "There is no student with matriculation number " << matriculation_number << std::endl;
            std::terminate();
        }
        return students_.at(matriculation_number);
    }
    const Student& get_student(int matriculation_number) const {
        if (students_.count(matriculation_number) == 0) {
            std::cout << "There is no student with matriculation number " << matriculation_number << std::endl;
            std::terminate();
        }
        return students_.at(matriculation_number);
    }

    Course& get_course(Subject subject) {
        return courses_.at(subject);
    }
    const Course& get_course(Subject subject) const {
        return courses_.at(subject);
    }

    int add_student(Student student) {
        students_.insert({next_matriculation_number_, student});
        return next_matriculation_number_++;
    }
};


int main() {
    auto hogwarts {University {}};
    auto& dada {hogwarts.get_course(Subject::DEFENSE_AGAINST_THE_DARK_ARTS)};
    auto harry {hogwarts.add_student(Student {"Harry James Potter"s, "Number Four, Privet Drive, Little Whinging"s, "31.06.1980"s})};
    auto hermione {hogwarts.add_student(Student {"Hermione Jean Granger"s, "???", "19.09.1979"s})};
    auto ginny {hogwarts.add_student(Student {"Ginevra Molly Weasley"s, "The Burrow"s, "11.08.1981"s})};
    dada.add_student(harry);
    dada.add_student(hermione);

    dada.print_all_students();

    // error message
    dada.add_student(harry);
    // error message
    dada.remove_student(ginny);

    hogwarts.get_course(Subject::POTIONS).add_student(harry).grade(harry, Grade::A);
    // Snape, Snape, Severus Snape
    dada.grade(harry, Grade::F);

    std::cout << dada.get_grade(harry) << " "
              << dada.get_grade(hermione) << " "
              << dada.get_grade(ginny) << std::endl;

    dada.grade(hermione, Grade::A);
    dada.print_all_students();
    std::cout << "The potion grade of "s << hogwarts.get_student(harry).get_name() << " is "
        << hogwarts.get_course(Subject::POTIONS).get_grade(harry) << std::endl;
    return 0;
}
