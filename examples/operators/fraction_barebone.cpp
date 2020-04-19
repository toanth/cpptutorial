/*! \file fraction_barebone.cpp
 * \brief first fraction sample code showing only the most important parts
 */

#include <iostream>
#include <string>
using namespace std::literals;

// not yet perfect
class Fraction {
    int numerator_;
    int denominator_;

public:
    Fraction(int numerator, int denominator = 1) :
            numerator_ {numerator}, denominator_ {denominator} {}

    int numerator() const { return numerator_; }
    int denominator() const { return denominator_; }

    std::string to_string() const {
        return std::to_string(numerator()) + "/"s + std::to_string(denominator());
    }
};

Fraction operator*(Fraction left, Fraction right) {
    auto new_numerator {left.numerator() * right.numerator()};
    auto new_denominator {left.denominator() * right.denominator()};
    return Fraction {new_numerator, new_denominator};
}

// more operators to follow

int main() {
    Fraction x {2};
    Fraction y {1, 4};
    std::cout << (x * y).to_string() << std::endl;
    std::cout << (x * 21).to_string() << std::endl;
    return 0;
}
