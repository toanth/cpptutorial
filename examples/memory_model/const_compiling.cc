/*! \file const_compiling.cc
 * shows some examples of const
 */

#include <iostream>

int main() {
    int initial             = 3;
    const int by_assignment = 5;
    const int by_parenthesis(initial);
    const int by_curly {by_assignment};

    int changable {by_curly};
    initial = by_assignment;

    const int calculations   = by_assignment + by_curly;
    int other_calculations   = initial + by_parenthesis;
    int literal_calculations = 5 + by_assignment;

    std::cout << "guess the values of the variables!" << std::endl;
    std::cout << "they are : (initial: " << initial << "), (by_assignment: " << by_assignment
              << "), (by_parenthesis: " << by_parenthesis << "), (by_curly: " << by_curly
              << "), (changable: " << changable << "), (calculations: " << calculations
              << "), (other_calculations: " << other_calculations
              << "), (literal_calculations: " << literal_calculations << ")" << std::endl;

    return 0;
}