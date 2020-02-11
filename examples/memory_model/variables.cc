/*! \file variables.cc
 * demonstrates initialization
 */

#include <iostream>

int main() {
    int initialized_by_assignment = 42;
    int initialized_by_parenthesis(-2);
    int initialized_by_curly_bracket{11};

    std::cout << "This variable was initialized by assignment: " <<
        initialized_by_assignment <<
        "This variable was initialized by parenthesis" <<
        initialized_by_parenthesis <<
        "And this by curly brackets " << initialized_by_curly_bracket << std::endl;
}