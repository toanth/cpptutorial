/*! \file fraction_barebone_gcd.cpp
 * \brief second fraction sample code with gcd and reduce, completed to a whole program
 */

#include <iostream>
#include <string>
using namespace std::literals;

// new header
#include <exception>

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

bool operator==(Fraction left, Fraction right) {
    return left.numerator() == right.numerator() && left.denominator() == right.denominator();
}
bool operator!=(Fraction left, Fraction right) {
    return !(left == right);
}

bool operator<(Fraction left, Fraction right) {
    return left.numerator() * right.denominator() < right.numerator() * left.denominator();
}
bool operator>(Fraction left, Fraction right) {
    return right < left;
}
bool operator<=(Fraction left, Fraction right) {
    return !(left > right);
}
bool operator>=(Fraction left, Fraction right) {
    return !(left < right);
}

// output
std::ostream &operator<<(std::ostream &os, Fraction fraction) {
    return os << fraction.to_string();
}
// input
std::istream &operator>>(std::istream &is, Fraction &fraction) {
    auto numerator {0};
    auto denominator {0};
    is >> numerator >> denominator;
    fraction = Fraction {numerator, denominator};
    return is;
}

// literal operator
Fraction operator"" _f(unsigned long long int value) {
    auto as_int {static_cast<int>(value)};
    return Fraction {as_int, 1};
}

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

    std::cout << std::boolalpha << "x == y? "s << (x == y) << " "s
              << " x < y? "s << (x < y) << " "s
              << " y < x? "s << (y < x) << std::endl;

    std::cout << std::boolalpha << "x == y? "s << (x == y) << " "s
              << " x != y? "s << (x != y) << " "s
              << " x < y? "s << (x < y) << " "s
              << " x <= y? "s << (x <= y) << " "s
              << " x >= y? "s << (x >= y) << " "s
              << " x > y? "s << (y > x) << std::endl;

    auto four {4_f};
    auto three_quarters {(3_f / 4)}; // fancy maths
    std::cout << four << " "s << three_quarters << std::endl;
    std::cout << "type in new value!"s << std::endl;
    std::cin >> four;
    std::cout << "four is now "s << four << std::endl;
    return 0;
}
