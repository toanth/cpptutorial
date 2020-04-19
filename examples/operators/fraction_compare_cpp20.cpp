/*! \file fraction_barebone_gcd.cpp
 * \brief demonstrate the use of the "spaceship" operator <=>
 *
 * \attention: given the lack of a working c++20 compiler when this was written,
 * we could not test the implementation. YMMV
 */

#include <iostream>
#include <string>
using namespace std::literals;

// new header
#include <exception>

// needed for std::strong_ordering
#include <compare>

int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

class Fraction {
    int numerator_;
    int denominator_;

    void reduce() {
        auto divide_by {gcd(numerator_, denominator_)};
        numerator_ /= divide_by;
        denominator_ /= divide_by;
        if (denominator_ < 0) {
            denominator_ *= -1;
            numerator_ *= -1;
        }
    }

public:
    Fraction(int numerator, int denominator = 1) :
            numerator_ {numerator}, denominator_ {denominator} {
        if (denominator == 0) { std::terminate(); }
        reduce();
    }

    int numerator() const { return numerator_; }
    int denominator() const { return denominator_; }

    std::string to_string() const {
        auto res {std::to_string(numerator())};
        if (denominator() != 1) { res += "/"s + std::to_string(denominator()); }
        return res;
    }

    // invert implemented in terms of inverse()
    Fraction &invert() {
        // use that operator= also returns a Fraction&
        return *this = inverse();
    }
    Fraction inverse() const { return Fraction {denominator(), numerator()}; }
    Fraction operator-() const { return Fraction {-numerator(), denominator()}; }


    Fraction &operator*=(Fraction other) {
        numerator_ *= other.numerator();
        denominator_ *= other.denominator();
        reduce();
        return *this;
    }
    // /= implemented in terms of *= and inverse()
    Fraction &operator/=(Fraction other) { return operator*=(other.inverse()); }

    // add += and -=
    Fraction &operator+=(Fraction other) {
        // this will be reduced by the constructor
        return *this = Fraction {numerator() * other.denominator() + denominator() * other.numerator(),
                   denominator() * other.denominator()};
    }

    Fraction &operator-=(Fraction other) { return *this += (-other); }

    // the new additions
    Fraction &operator++() { return *this += 1; }
    Fraction operator++(int) {
        auto copy {*this};
        ++*this;
        return copy;
    }

    Fraction &operator--() { return *this -= 1; }
    Fraction operator--(int) {
        auto copy {*this};
        --*this;
        return copy;
    }

    // clang-format off
    // should be a member function
    std::strong_ordering operator<=>(Fraction other) const {
        return numerator() * other.denominator() <=>
               other.numerator() * denominator();
    }
    // clang-format on
};

Fraction operator*(Fraction left, Fraction right) {
    return left *= right;
}
Fraction operator/(Fraction left, Fraction right) {
    return left /= right;
}

Fraction operator+(Fraction left, Fraction right) {
    return left += right;
}
Fraction operator-(Fraction left, Fraction right) {
    return left -= right;
}

// no operators needed here

int main() {
    Fraction x {2};
    Fraction y {1, 4};
    std::cout << (x * y).to_string() << std::endl;
    std::cout << (x * 21).to_string() << std::endl;
    x += y;
    std::cout << x.to_string() << std::endl;
    x -= y + y - 1;
    std::cout << x.to_string() << std::endl;

    std::cout << x.to_string() << " "s << y.to_string() << ":"s;
    std::cout << (++x).to_string() << " "s << (y++).to_string() << std::endl;
    std::cout << x.to_string() << " "s << y.to_string() << ":"s;
    std::cout << (--x).to_string() << " "s << (y--).to_string() << std::endl;

    // code still works
    std::cout << std::boolalpha << "x == y? "s << (x == y) << " "s
              << " x < y? "s << (x < y) << " "s
              << " y < x? "s << (y < x) << std::endl;

    std::cout << std::boolalpha << "x == y? "s << (x == y) << " "s
              << " x != y? "s << (x != y) << " "s
              << " x < y? "s << (x < y) << " "s
              << " x <= y? "s << (x <= y) << " "s
              << " x >= y? "s << (x >= y) << " "s
              << " x > y? "s << (y > x) << std::endl;
    return 0;
}
