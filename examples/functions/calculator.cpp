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
 * This calculates the power as if exponent where rounded up to the next natural number.
 * It would also make sense to use int as the type of the exponent.
 * Keep in mind that this is the solution to a beginner's exercise;
 * some parts could be done better: Our power function is actually rather inefficient,
 * and in a real program, you should use the function std::pow to calculate the power.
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
 * \param minuend the minuend, i.e. the argument before the - sign
 * \param subtrahend the subtrahend, i.e. the argument after the - sign
 * \return minuend - subtrahend
 */
double subtract(double minuend, double subtrahend) {
    return minuend - subtrahend;
}

/*! \brief multiplies two numbers
 * \param fst first factor
 * \param snd second factor
 * \return fst * snd
 */
double multiply(double fst, double snd) {
    return fst * snd;
}

/*! \brief divides two numbers
 * \param dividend the dividend, i.e. the argument before the division sign
 * \param divisor the divisor, i.e. the argument after the division sign
 * \return divident / divisor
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
                      << "please enter the next line: "s << std::endl;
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
            std::cout << "(result so far: "s << first_operand << ")"s << std::endl;
            return 0;
        }
    }
    return 0;
}
