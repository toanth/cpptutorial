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
double divide(double dividend, double divisor) {
    return dividend / divisor;
}

int main() {
    // the operands
    auto first_operand {0.0};
    auto second_operand {0.0};

    auto operation {""s}; // use empty string as default value

    std::cin >> first_operand; // read the first operand here, so we can loop over the others

    // a while loop that continues as long as the character we read below is not 'q'
    while (true) {
        std::cin >> operation;
        if (operation == "q"s) {
            // print last result and terminate program
            std::cout << "the result is: "s << first_operand << std::endl;
            return 0;
        } else if (operation == "n"s) {
            // print last result and restart
            std::cout << "the result is: "s << first_operand << std::endl
                      << "please enter next line: "s << std::endl;
            std::cin >> first_operand >> operation;
        }
        std::cin >> second_operand;
        // use if-pattern from first calculator, but now keep old value in first_operand
        if (operation == "+"s) {
            first_operand = add(first_operand, second_operand);
        } else if (operation == "-"s) {
            first_operand = subtract(first_operand, second_operand);
        } else if (operation == "*"s) {
            first_operand = multiply(first_operand, second_operand);
        } else if (operation == "/"s) {
            first_operand = divide(first_operand, second_operand);
        } else if (operation == "^"s) {
            first_operand = power(first_operand, second_operand);
        } else {
            std::cout << "did not recognize this operator, failing"s << std::endl;
            return 0;
        }
    }
    std::cout << "the result is: " << first_operand <<  std::endl;

    return 0;
}
