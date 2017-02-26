#include <iostream>


int main() {
    int    first_operand  = 0;
    char   operation      = '\0';
    double second_operand = 0.0;

    while(operation != 'q') {
        std::cin >> first_operand >> operation >> second_operand;

        if(operation == '+')
            std::cout << first_operand + second_operand  << "\n";
        if(operation == '-')
            std::cout << first_operand - second_operand  << "\n";
        if(operation == '*')
            std::cout << first_operand * second_operand  << "\n";
        if(operation == '/')
            std::cout << first_operand / second_operand  << "\n";
    }

    return 0;
}
