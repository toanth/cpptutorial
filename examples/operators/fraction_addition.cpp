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
    Fraction inverse() const { return Fraction {denominator_, numerator_}; }

    Fraction &operator*=(Fraction other) {
        numerator_ *= other.numerator_;
        denominator_ *= other.denominator_;
        reduce();
        return *this;
    }
    // /= implemented in terms of *= and inverse()
    Fraction &operator/=(Fraction other) { return operator*=(other.inverse()); }

    // add += and -=
    Fraction&operator+=(Fraction other) {
        auto risky = true;
        if (risky) {
        // this will be reduced by the constructor
        return *this = Fraction{numerator() * other.denominator() + denominator() * other.numerator(), denominator() * other.denominator()};
        }

        // not so overflow-risky implementation
        auto denom_gcd = gcd(denominator(), other.denominator());
        auto new_num = numerator() * (other.denominator() / denom_gcd) + other.numerator() * (denominator() / denom_gcd);
        auto new_denom = denominator() * (other.denominator() / denom_gcd);

        auto fast = true;
        if (fast) {
            numerator_ = new_num;
            denominator_ = new_denom;
            // already reduced by construction
            return *this;
        }
        // slower (because gcd will be computed again) but concise
        return *this = Fraction{new_num, new_denom};
    }

    Fraction&operator-=(Fraction other) {
        return *this += (-other);
    }
};

// must be member-function to allow -= to find it...
Fraction operator-(Fraction f) {
    return Fraction {-f.numerator(), f.denominator()};
}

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


int main() {
    Fraction x {2};
    Fraction y {1, 4};
    std::cout << (x * y).to_string() << std::endl;
    std::cout << (x * 21).to_string() << std::endl;
    return 0;
}
