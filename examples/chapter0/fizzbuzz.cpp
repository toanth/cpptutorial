/*! \file fizzbuzz.cpp
 * plays fizzbuzz up to one hundred
 */

// There are different ways to accomplish this task.
// One of them is printed below.

#include <iostream>

int main() {
    auto i {1}; // we start at the value one
    while (i < 100) {   // we go until 100
        // make sure you write the else-blocks, too
        if (i % 15 == 0) {
            std::cout << "fizzbuzz";
        } else {
            if (i % 5 == 0) {
                std::cout << "buzz";
            } else {
                if (i % 3 == 0) {
                    std::cout << "fizz";
                } else { // normal number
                    std::cout << i;
                }
            }
        }
        std::cout << std::endl; // end line
        i = i + 1;  // don't forget to count up our number
    }
    return 0;
}
