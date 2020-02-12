/*! \file input.cpp
 * reads to variables, multiplies them and prints the result
 */

#include <iostream>

int main() {
    double val;     // initialise a double variable
    int other_val;  // initialise an int variable
    std::cout << "What variables do want to multiply? Enter a fractional and an integer number." << std::endl; // output string
    std::cin  >> val >> // input the variable val
        other_val;  // and the variable other_val
    std::cout << val << " times " << other_val << " is " << val * other_val << "!" << std::endl; // a lot of output

    return 0;
}
