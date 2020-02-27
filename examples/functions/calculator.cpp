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
double power(double value, double exponent, double initial = 1) {
    if (exponent <= 0) return initial;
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
    // the operands
    auto first_operand {0.0};
    auto second_operand {0.0};

    auto operation {""s}; // use empty string as default value

    std::cin >> first_operand; // read the first operand here, so we can loop over the others

    // a while loop that continues as long as the character we read below is not 'q'
    while (std::cin >> operation >> second_operand) {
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
