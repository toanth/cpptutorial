/*! \file fibonacci.cpp
 * calculates fibonacci numbers in a simple but inefficient way
 */
 #include <iostream>
#include <string>
using namespace std::literals;

// This is the definition of fibonacci numbers, expressed as C++ code.

int fibonacci(int n) {
    if (n <= 1) {
        return n;
    } else {
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
}

// We ask the user to input a number n and print the nth fibonacci number.
// Notice that this calculation can take quite a while if n is too big.
// Also, the returned values will be incorrect, but this is due to a problem called overflow
// that  we will explain in detail later.
// Your next challenge will be to implement this without recursion.

int main() {
    std::cout << "Please enter a non-negative integer:" << std::endl;
    int n {0};
    std::cin >> n;
    std::cout << fibonacci(n) << std::endl;
    return 0;
}
