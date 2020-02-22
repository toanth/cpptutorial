/*! \file loop.cc
 * contains a loop over a counter,
 * where the counter is volatile
 */

#include <iostream>

int main() {
    volatile int counter = 0;
    for (int i = 0; i < 1000000000; ++i)
        ++counter;
    std::cout << counter << std::endl;
}
