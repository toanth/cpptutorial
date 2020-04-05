#include <iostream>
#include <string>
#include <vector>
using namespace std::literals;

int max_cfor(std::vector<int> vec) {
    if (vec.empty()) return 0;
    auto max = vec.at(0);
    for (auto i {0}; i < vec.size(); i = i + 1) {
        if (max < vec.at(i)) {
            max = vec.at(i);
        }
    }
    return max;
}

int max_ranged_for(std::vector<int> vec) {
    if (vec.empty()) return 0;
    auto max = vec.at(0);
    for (auto el : vec) {
        if (max < el) {
            max = el;
        }
    }
    return max;
}

int max_while(std::vector<int> vec) {
    if (vec.empty()) return 0;
    auto max = vec.at(0);
    auto i {0};
    while (i < vec.size()) {
        if (max < vec.at(i)) {
            max = vec.at(i);
        }
        i = i + 1;
    }
    return max;
}

int max_do_while(std::vector<int> vec) {
    if (vec.empty()) return 0;
    auto max = vec.at(0);
    auto i {0};
    do {
        if (max < vec.at(i)) {
            max = vec.at(i);
        }
        i = i + 1;
    } while (i < vec.size());
    return max;
}

int max_recursion(std::vector<int> vec) {
    if (vec.empty()) return 0;
    if (vec.size() == 1) return vec.at(0);
    auto current_value {vec.at(vec.size() - 1)};
    vec.pop_back(); // erases the last element
    auto max_of_rest {max_recursion(vec)};
    if (max_of_rest > current_value) {
        return max_of_rest;
    } else {
        return current_value;
    }
}

// To avoid copying the std::vector at every recursive call, we take it by const reference
int faster_max_recursion_impl(const std::vector<int>& vec, int i, int current_max) {
    if (i >= vec.size()) return current_max;
    if (current_max < vec.at(i)) {
        current_max = vec.at(i);
    }
    return faster_max_recursion_impl(vec, i + 1, current_max);
}

int faster_max_recursion(std::vector<int> vec) {
    if (vec.empty()) return 0;
    return faster_max_recursion_impl(vec, 1, vec.at(0));
}

void print_vector(std::vector<int> vec) {
    if (vec.empty()) {
        std::cout << "[]"s << std::endl;
        return;
    }
    // some stuff to avoid [1, 2, ] as output
    std::cout << "["s << vec.at(0);
    for (auto i {1}; i < vec.size(); i = i + 1) { std::cout << ", "s << vec.at(i); }
    std::cout << "]"s;
}

void test_result(int expected, std::vector<int> testcase, int actual, std::string function) {
    if (expected != actual) {
        std::cout << "Failure in "s << function << ": "s << std::endl << "For this input: "s;
        print_vector(testcase);
        std::cout << ", we expected "s << expected << " but got "s
                  << actual << std::endl;
    }
}

int main() {
    auto testcases {std::vector {
        std::vector<int> {},
        std::vector<int> {-1},
        std::vector<int> {1},
        std::vector<int> {1, 1, 1, 1, 1},
        std::vector<int> {-2, -1, 0, 1, 2},
        std::vector<int> {0, 1, -1, 1, -2, 2, 1},
    }};
    auto expected_results {std::vector {0, -1, 1, 1, 2, 2}};

    if (testcases.size() != expected_results.size()) {
        std::cout << "something in the testcases has gone horribly wrong"s << std::endl;
        return 1;
    }

    for (auto i {0}; i < testcases.size(); ++i) {
        auto expected {expected_results.at(i)};
        auto test {testcases.at(i)};
        test_result(expected, test, max_cfor(test), "max_cfor"s);
        test_result(expected, test, max_ranged_for(test), "max_ranged_for"s);
        test_result(expected, test, max_while(test), "max_while"s);
        test_result(expected, test, max_do_while(test), "max_do_while"s);
        test_result(expected, test, max_recursion(test), "max_recursion"s);
        test_result(expected, test, faster_max_recursion(test), "faster_max_recursion"s);
    }
    return 0;
}
