/*! \file input.cpp
 * reads to variables, multiplies them and prints the result
 */

#include <iostream>
#include <string>
using namespace std::literals;

int main() {
    auto val {0.0};     // initialise a fractional variable
    auto other_val {0}; // initialise an integer variable
    std::cout << "What variables do you want to multiply?"s << std::endl
              << "Enter a fractional and an integer number."s << std::endl; // output string
    std::cin >> val >> // input the variable val
        other_val;     // and the variable other_val
    std::cout << val << " times "s << other_val << " is "s << val * other_val << "!"s << std::endl; // a lot of output

    return 0;
}
