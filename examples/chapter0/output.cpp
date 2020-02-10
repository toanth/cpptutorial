/*! \file output.cc
 * prints out "4.2 times 10 is 42!"
 */

#include <iostream>

int main() {
    double val = 4.2; // initialise a variable called "val" of type double with the value 4.2
    std::cout << val << // output ... val
        " times " <<    // the string " times "
        10 <<           // the numerical value 10
        " is " <<       // the string " is "
        val * 10 <<     // the result of the calculation val * 10 (42)
        "!" <<          // the string "!"
        std::endl;      // and end the the statement by printing a linebreak

    return 0; // return from the function with the exit code 0
}