/*! \file primes.cpp
 * calculates prime numbers.
 */
#include <iostream>
#include <string>
using namespace std::literals;

// Calculate whether a given integer n is a prime number.
// To do this, we check all integers between 2 and (n-1)
// because every integer is divisible by 1 and itself,
// but no integer is divisible by a greater integer.

bool is_prime(int n) {
    if (n <= 1) { // the smallest prime number is 2.
        return false;
    }
    auto i {2};
    while (i < n) {
        if (n % i == 0) {
            return false;
        }
        i = i + 1;
    }
    return true;
}


// Note that this is not the most efficient version to check for prime numbers.
// A simple but important improvement is the following observation:
// If n is divisible by some i, it is also divisible by j = n / i.
// i and j can't both be greater than the square root of n,
// so every non-prime has a divisor i that is smaller than its square root.
// Therefore, instead of `while(i < n)`, we can write `while(i * i < n)`,
// which is means the loop gets executed far fewer times.


// In the main function, we check each integer between 0 and 100 with is_prime.
// If they are prime, we print them out.
// Note that there are more efficient ways to do this, but we won't discuss them here.

int main() {
    auto i {0};
    while (i <= 100) {
        if (is_prime(i)) {
            std::cout << i << std::endl;
        }
        i = i + 1;
    }
    return 0;
}
