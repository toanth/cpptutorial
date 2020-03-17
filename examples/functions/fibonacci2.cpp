/*! \file fibonacci2.cpp
 * calculates fibonacci numbers more efficiently in 2 different ways
 */
#include <iostream>
#include <string>
using namespace std::literals;

// This is the non-recursive version.
// We use a loop from 2 to n to calculate the ith fibonacci number by using the (i-1)th and (i-2) fibonacci number.
// Because this loop is never executed more than n times, we calculate fibonacci numbers much more efficiently
// than with the simple recursive version.
// The reason behind this is that we store fib(n-2) and don't need to recalculate it for fib(n-1).
int fibonacci1(int n) {
    if (n <= 1) { return n; }
    auto fib_i_minus1 {1};
    auto fib_i_minus2 {0};
    auto i {2};
    while (i < n) {
        auto fib_n {fib_i_minus1 + fib_i_minus2};
        fib_i_minus2 = fib_i_minus1;
        fib_i_minus1 = fib_n;
        i            = i + 1;
    }
    return fib_i_minus1 + fib_i_minus2;
}


// This is the recursive version.
// It is essentially the same as the non-recursive version,
// but we have used recursion instead of a loop.
// This is only here to show that you can always exchange loops with recursion,
// but we recommend using loops because that code is much clearer to most programmers.
// One additional problem of recursion is that on many systems, your program will often crash
// if you call a function recursively too often.
// Notice that we only call ourselves recursively one time instead of 2 times like in the simple version.
// At each recursive invocation, i increases by 1 up to n, so there can never be more than n recursive calls.
// We could also have omitted n and used i to count down from n-2 to 0, but that would have been harder to understand.

int fibonacci_recursive(int i, int n, int fib_i_minus1, int fib_i_minus2) {
    if (i == n) {
        return fib_i_minus1 + fib_i_minus2;
    } else {
        return fibonacci_recursive(i + 1, n, fib_i_minus1 + fib_i_minus2, fib_i_minus1);
    }
}

// Because the recursive function takes some additional parameters
// that callers of fibonacci2 shouldn't need to worry about,
// we provide this function that essentially only calls fibonacci_recursive with correct parameters.

int fibonacci2(int n) {
    if (n <= 1) {
        return n;
    } else {
        return fibonacci_recursive(2, n, 1, 0);
    }
}

// We ask the user to enter a non-negative number n and print the nth fibonacci number,
// calculated in 2 different but efficient ways.
// You should be able to notice that even executing both functions is significantly faster
// than the  simple function from the last exercise.
// Note that there are even more efficient ways to calculate fibonacci numbers, but we won't show
// them here. In a real program, you should probably check that n is indeed non-negative.

int main() {
    while (true) {
        auto n {0};
        std::cout << "Please enter a non-negative number or ctrl+c to stop:" << std::endl;
        std::cin >> n;
        std::cout << fibonacci1(n) << " "s << fibonacci2(n) << std::endl;
    }
    return 0;
}
