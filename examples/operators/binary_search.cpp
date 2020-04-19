/*! \file binary_search.cpp
 * \brief implement recursive binary searching
 */

#include <iostream>
#include <vector>
#include <string>
using namespace std::literals;


int binary_search(double element, const std::vector<double> &vec, int begin_index, int end_index) {
    if (begin_index == end_index) return -1;
    // as long as begin_index < end_index => mid_index < end_index.
    // so we never access end_index
    auto mid_index {(begin_index + end_index) / 2};
    if (auto value {vec.at(mid_index)}; value == element) {
        return mid_index;
    } else if (value < element) {
        // we already checked mid_index, so lets start at mid_index + 1
        return binary_search(element, vec, mid_index + 1, end_index);
    } else {
        // we will never access something that is stored into end_index.
        // as we already checked mid_index, we can use it as a new end
        return binary_search(element, vec, begin_index, mid_index);
    }
}

// use a shortcut so we do not mess up the parameters
int binary_search(double element, const std::vector<double> &vec) {
    return binary_search(element, vec, 0, static_cast<int>(vec.size()));
}

int main() {
    auto sorted_fibonacci {std::vector {0.0, 1.0, 1.0, 2.0, 3.0, 5.0, 8.0, 13.0, 21.0}};
    std::cout << std::boolalpha;

    std::cout << "0 is the "s << binary_search(0.0, sorted_fibonacci) << ". fibonacci number."s << std::endl;
    std::cout << "is 4 a fibonacci number? "s << (binary_search(4.0, sorted_fibonacci) != -1) << std::endl;
    if (auto index_of_one {binary_search(1.0, sorted_fibonacci)}; index_of_one == 1 || index_of_one == 2) {
        std::cout << "we found one of the possible indices of 1"s << std::endl;
    } else {
        std::cout << "something went wrong"s << std::endl;
    }
}
