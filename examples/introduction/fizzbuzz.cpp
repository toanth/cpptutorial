/*! \file fizzbuzz.cpp
 * plays fizzbuzz up to one hundred
 */

// There are different ways to accomplish this task.
// One of them is printed below.

#include <iostream>
#include <string>
using namespace std::literals;

int main() {
    auto i{1};        // we start at the value one
    while (i < 100) { // we go until 100
        // make sure you write the else-blocks, too
        if (i % 15 == 0) { // plain if
            std::cout << "fizzbuzz"s;
        } else { // plain else
            if (i % 5 == 0) {
                std::cout << "buzz"s;
            } else if (i % 3 == 0) { // else if
                std::cout << "fizz"s;
            } else { // normal number
                std::cout << i;
            }
        }
        std::cout << std::endl; // end line
        i = i + 1;              // don't forget to count up our number
    }
    return 0;
}
