/*! \file calculator.cc
 * implements a simple calculator
 */

#include <iostream>


int main() {
    // initialise the variables with a value,
    // because they are accessed before actual initialization
    int    first_operand  = 0;
    char   operation      = '\0';
    double second_operand = 0.0;

    while(operation != 'q') { // a while loop, that continues as long as the caracter we read below is not 'q'
        std::cin >> first_operand >> operation >> second_operand; // input

        // here we find a pattern
        // we always check if our loaded character is something
        // then we execute the respective operation
        if(operation == '+')
            std::cout << first_operand + second_operand  << "\n";
        else if(operation == '-') // we can put an if directly after an else , to shorten our code
            std::cout << first_operand - second_operand  << "\n";
        else if(operation == '*')
            std::cout << first_operand * second_operand  << "\n";
        else if(operation == '/')
            std::cout << first_operand / second_operand  << "\n";
    }

    return 0;
}
