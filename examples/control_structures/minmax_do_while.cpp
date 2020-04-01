#include <iostream>
#include <string>
#include <vector>
using namespace std::literals;

int minimum(std::vector<int> vec) {
    if (vec.empty()) return 0;
    if (vec.size() == 1) return vec.at(0);
    auto min = vec.at(0);
    auto i {0};
    do {
        if (min > vec.at(i)) min = vec.at(i);
        i = i + 1;
    } while (i < vec.size());
    return min;
}

int maximum(std::vector<int> vec) {
    if (vec.empty()) return 0;
    if (vec.size() == 1) return vec.at(0);
    auto max = vec.at(0);
    auto i {0};
    do {
        if (max < vec.at(i)) max = vec.at(i);
        i = i + 1;
    } while (i < vec.size());
    return max;
}

void print_vector(std::vector<int> vec) {
    if (vec.empty()) {
        std::cout << "[]"s << std::endl;
        return;
    }
    // some stuff to avoid [1, 2, ] as a print
    std::cout << "["s << vec.at(0);
    for (auto i {1}; i < vec.size(); i = i + 1) { std::cout << ", "s << vec.at(i); }
    std::cout << "]"s;
}

int main() {
    auto testcases {std::vector {
        std::vector<int> {},
        std::vector<int> {1},
        std::vector<int> {1, 1, 1, 1, 1},
        std::vector<int> {-2, -1, 0, 1, 2},
        std::vector<int> {0, 1, -1, 1, -2, 2, 1},
    }};
    auto expected_results_minimum {std::vector {0, 1, 1, -2, -2}};
    auto expected_results_maximum {std::vector {0, 1, 1, 2, 2}};

    if (testcases.size() != expected_results_minimum.size()) {
        std::cout << "something in the testcases has gone horribly wrong"s << std::endl;
        return 0;
    }

    if (testcases.size() != expected_results_maximum.size()) {
        std::cout << "something in the testcases has gone horribly wrong"s << std::endl;
        return 0;
    }

    for (auto i {0}; i < testcases.size(); ++i) {
        if (minimum(testcases.at(i)) != expected_results_minimum.at(i)) {
            std::cout << "we failed the minimum here: "s;
            print_vector(testcases.at(i));
            std::cout << " we expected " << expected_results_minimum.at(i) << " but got "
                      << minimum(testcases.at(i)) << std::endl;
        }
        if (maximum(testcases.at(i)) != expected_results_maximum.at(i)) {
            std::cout << "we failed the maximum here: "s;
            print_vector(testcases.at(i));
            std::cout << " we expected " << expected_results_maximum.at(i) << " but got "
                      << maximum(testcases.at(i)) << std::endl;
        }
    }
}