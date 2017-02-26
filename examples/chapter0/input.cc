#include <iostream>

int main() {
    double val;
    int other_val;
    std::cout << "What variables do want to multiply? enter a double and an int.\n";
    std::cin  >> val >> other_val;
    std::cout << val << " times " << other_val << " is " << val * other_val << "!" << std::endl;

    return 0;
}
