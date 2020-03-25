/*! \file calculator.cpp
 * implements a simple calculator
 */

#include <iostream>
#include <string>
using namespace std::literals;


int main() {
    // initialise the variables with some value,
    // because they are accessed before actual initialization
    auto first_operand {0};

    auto operation {""s}; // use the empty string as default value
    auto second_operand {0.0};

    while (operation != "q"s) { // a while loop that continues as long as the character we read below is not 'q'
        std::cin >> first_operand >> operation >> second_operand; // input

        // here we find a pattern
        // we always check if our loaded character is something
        // then we execute the respective operation
        if (operation == "+"s) {
            std::cout << first_operand + second_operand << std::endl;
        } else if (operation == "-"s) { // we put the if directly after the else to shorten our code
            std::cout << first_operand - second_operand << std::endl;
        } else if (operation == "*"s) {
            std::cout << first_operand * second_operand << std::endl;
        } else if (operation == "/"s) {
            std::cout << first_operand / second_operand << std::endl;
        }
    }

    return 0;
}
