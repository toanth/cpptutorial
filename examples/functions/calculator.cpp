/*! \file calculator.cpp
 * implements a simple calculator
 */

#include <iostream>
#include <string>
using namespace std::literals;

/*! \brief computes "value" to the "exponent"
 * \param value base
 * \param exponent exponent
 * \param initial the value in which the values are multiplied up in
 * \return value to the exponent
 */
double power(double value, int exponent, double initial = 1) {
    if (exponent == 0) return initial;
    return power(value, exponent - 1, initial * value);
}

/*! \brief adds two numbers
 * \param fst first summand
 * \param snd second summand
 * \return fst + snd
 */
double add(double fst, double snd) {
    return fst + snd;
}

/*! \brief subtracts two numbers
 * \param minuend the minuend
 * \param subtrahend the subtrahend
 * \return fst + snd
 */
double subtract(double minuend, double subtrahend) {
    return minuend - subtrahend;
}

/*! \brief multiplies two numbers
 * \param fst first factor
 * \param snd second factor
 * \return fst + snd
 */
double multiply(double fst, double snd) {
    return fst * snd;
}

/*! \brief divides two numbers
 * \param dividend the dividend
 * \param divisor the divisor
 * \return fst + snd
 */
double division(double dividend, double divisor) {
    return dividend / divisor;
}

int main() {
    // initialise the variables with a value,
    // because they are accessed before actual initialization
    auto first_operand {0};
    // make sure to use std::string instead of auto here. The reason follows later.
    auto operation {""s}; // use empty string as default value
    auto second_operand {0.0};

    while (operation != "q"s) { // a while loop that continues as long as the character we read below is not 'q'
        std::cin >> first_operand >> operation >> second_operand; // input

        // here we find a pattern
        // we always check if our loaded character is something
        // then we execute the respective operation
        if (operation == "+"s) {
            std::cout << first_operand + second_operand << std::endl;
        } else if (operation == "-"s) { // we can put an if directly after an else , to shorten our code
            std::cout << first_operand - second_operand << std::endl;
        } else if (operation == "*"s) {
            std::cout << first_operand * second_operand << std::endl;
        } else if (operation == "/"s) {
            std::cout << first_operand / second_operand << std::endl;
        }
    }

    return 0;
}
