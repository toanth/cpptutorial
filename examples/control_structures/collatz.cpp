#include <iostream>
#include <string>
using namespace std::literals;

bool odd(int number) {
    return number % 2 == 1;
}

// if we reach 1 for all numbers, we return.
// Therefore, returning means success while an infinite loop means failure
// (Though we don't want to detect that.)
void test_collatz(int maxvalue) {
    for (auto i {1}; i < maxvalue; i = i + 1) {
        auto testvalue {i};
        while (testvalue > 1) { // use overlow-"safer" variant
            if (odd(testvalue)) {
                testvalue = testvalue * 3 + 1;
            } else {
                testvalue = testvalue / 2;
            }
        }
    }
}

int main() {
    auto safe_maxval {113382};
    std::cout << "if you see another output, all numbers until " << safe_maxval
              << " fulfill the collatz conjecture" << std::endl;
    test_collatz(safe_maxval);
    std::cout << "it was successful" << std::endl;
}
