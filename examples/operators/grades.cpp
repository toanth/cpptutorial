/*! \file students.cpp
 * \brief implement a short class that allows inserting students into courses
 */

#include <iostream>
#include <set>
#include <string>
#include <exception>
using namespace std::literals;

class Student {
private:
    int matriculation_number_;

    // just some additional data
    std::string name_;

public:
    Student(int matriculation_number, std::string name) :
            matriculation_number_ {matriculation_number}, name_ {name} {}

    int get_matriculation_number() { return matriculation_number_; }
    std::string get_name() { return name_; }
};

std::ostream &operator<<(std::ostream &stream, Student s) {
    return stream << "Student("s << s.get_matriculation_number() << ", "s << s.get_name() << ")"s;
}

// sort by matriculation_number
bool operator<(Student a, Student b) {
    return a.get_matriculation_number() < b.get_matriculation_number();
}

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

class StudentCourseGrade {
private:
    int matriculation_number_;
    Grade grade_;

public:
    StudentCourseGrade(int matriculation_number, Grade grade) :
            matriculation_number_ {matriculation_number}, grade_ {grade} {}

    int get_matriculation_number() { return matriculation_number_; }
    Grade get_grade() { return grade_; }
};

bool operator<(StudentCourseGrade a, StudentCourseGrade b) {
    return a.get_matriculation_number() < b.get_matriculation_number();
}


class Course {
private:
    std::set<Student> enrolled_students_;
    std::set<StudentCourseGrade> grades_;

public:
    bool is_enrolled(Student s) {
        // find if set contains a value, C++17-style
        // for C++20, just write
        // return enrolled_students_.contains(s);
        return enrolled_students_.count(s) > 0;
    }
    bool is_graded(int matriculation_number) {
        StudentCourseGrade grade_for_matr_num {matriculation_number, Grade::NOT_YET_GRADED};
        return grades_.count(grade_for_matr_num) > 0;
    }

    Student find_student(int matriculation_number) {
        auto student_for_matr_num {Student {matriculation_number, ""s}};
        if (!is_enrolled(student_for_matr_num)) {
            std::cout << "can't find a student with matriculation_number "s << matriculation_number
                      << std::endl;
            // we do not know a better way yet.
            std::terminate();
        }
        // use find to get iterator and * to get value
        return *(enrolled_students_.find(student_for_matr_num));
    }

    StudentCourseGrade find_grade(int matriculation_number) {
        if (!is_graded(matriculation_number)) {
            std::cout << "can't find a student with matriculation_number "s << matriculation_number
                      << std::endl;
            // we do not know a better way yet.
            std::terminate();
        }
        auto grade_for_matr_num {StudentCourseGrade {matriculation_number, Grade::NOT_YET_GRADED}};
        return *(grades_.find(grade_for_matr_num));
    }

    void add_student(Student s) {
        if (is_enrolled(s)) {
            std::cout << s << " has already been enrolled" << std::endl;
        } else {
            enrolled_students_.insert(s);
        }
    }

    void grade(StudentCourseGrade g) {
        auto student_for_grade {Student {g.get_matriculation_number(), ""s}};
        if (!is_enrolled(student_for_grade)) {
            std::cout << "can't find a student with matriculation_number "s
                      << g.get_matriculation_number() << std::endl;
        } else if (is_graded(g.get_matriculation_number())) {
            std::cout << find_student(g.get_matriculation_number()) << " has already been graded"s << std::endl;
        } else {
            grades_.insert(g);
        }
    }
    void remove_student(Student s) {
        if (!is_enrolled(s)) {
            std::cout << "Could not remove "s << s << " because he/she was never enrolled"s << std::endl;
        } else {
            enrolled_students_.erase(s);
            if (is_graded(s.get_matriculation_number())) {
                grades_.erase(StudentCourseGrade {s.get_matriculation_number(), Grade::NOT_YET_GRADED});
            }
        }
    }
    void print_all_students() {
        std::cout << "This course contains these: ["s;
        for (auto student : enrolled_students_) {
            std::cout << student;
            if (is_graded(student.get_matriculation_number())) {
                std::cout << " with " << find_grade(student.get_matriculation_number()).get_grade();
            }
            std::cout << ", "s;
        }
        std::cout << "] students" << std::endl;
    }

    Grade get_grade(int matriculation_number) {
        if (!is_enrolled(Student {matriculation_number, ""s})) return Grade::NOT_IN_COURSE;
        if (!is_graded(matriculation_number)) return Grade::NOT_YET_GRADED;
        return find_grade(matriculation_number).get_grade();
    }
};

int main() {
    auto defense_against_the_dark_arts {Course {}};
    auto harry {Student {5, "Harry Potter"s}};
    auto hermine {Student {2, "Hermine Granger"s}};
    auto ginny {Student {15, "Ginny Weasley"}};
    defense_against_the_dark_arts.add_student(harry);
    defense_against_the_dark_arts.add_student(hermine);

    defense_against_the_dark_arts.print_all_students();

    // error message
    defense_against_the_dark_arts.add_student(harry);
    // error message
    defense_against_the_dark_arts.remove_student(ginny);

    auto s = defense_against_the_dark_arts.find_student(5);
    std::cout << "we found "s << s << " again!"s << std::endl;

    // Snape, Snape, Severus Snape
    defense_against_the_dark_arts.grade(StudentCourseGrade {5, Grade::F});

    std::cout << defense_against_the_dark_arts.get_grade(harry.get_matriculation_number()) << " "
              << defense_against_the_dark_arts.get_grade(hermine.get_matriculation_number()) << " "
              << defense_against_the_dark_arts.get_grade(ginny.get_matriculation_number()) << std::endl;

    defense_against_the_dark_arts.grade(StudentCourseGrade {2, Grade::A});
    defense_against_the_dark_arts.print_all_students();
}
