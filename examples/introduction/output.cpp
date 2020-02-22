/*! \file output.cpp
 * prints out "4 times 10 plus 2 is 42!"
 */

#include <iostream>
#include <string>
using namespace std::literals;

int main() {
    auto val {4};       // initialize a variable called "val" with the value 4.
    auto summand {2};   // initialize another variable with the value 2.
    std::cout << val << // output ... val
        " times "s <<   // the string " times "
        10 <<           // the numerical value 10
        " plus "s <<    // the string " plus "
        summand <<      // the value stored in the variable called summand
        " is "s <<      // the string " is "
        val * 10 + 2 << // the result of the calculation val * 10 + 2 (42)
        "!"s <<         // the string "!"
        std::endl;      // and end the the statement by printing a linebreak

    return 0; // return from the function with the exit code 0
}
