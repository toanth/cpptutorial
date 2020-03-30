/*! \file sorting.cpp
 * \brief implement the sorting exercise in chapter 2.4
 */

#include <iostream>
#include <string>
#include <vector>
using namespace std::literals;


// we still need the angular brackets here because the compiler can't deduce the type
bool is_sorted(std::vector<int> vec) {
    // nothing's always sorted
    if (vec.empty()) return true;

    auto compare_against {vec.at(0)};
    auto index {0};
    while (index < vec.size()) {
        // not sorted here
        if (compare_against > vec.at(index)) return false;

        compare_against = vec.at(index);

        index = index + 1;
    }
    return true;
}

// need a reference here because we change the vector
void reverse(std::vector<int> &vec_ref) {
    if (vec_ref.empty()) return;
    auto lower_index {0};
    auto upper_index {vec_ref.size() - 1};
    while (lower_index < upper_index) {
        auto copy               = vec_ref.at(lower_index);
        vec_ref.at(lower_index) = vec_ref.at(upper_index);
        vec_ref.at(upper_index) = copy;

        lower_index = lower_index + 1;
        upper_index = upper_index - 1;
    }
}

int smallest_index_starting_at(std::vector<int> vec, int start) {
    if (start >= vec.size()) return -1;

    auto index {start};
    auto smallest_value {vec.at(start)};
    auto smallest_index {start};
    while (index < vec.size()) {
        if (vec.at(index) < smallest_value) {
            smallest_value = vec.at(index);
            smallest_index = index;
        }
        index = index + 1;
    }

    return smallest_index;
}

void selection_sort(std::vector<int> &vec) {
    auto index {0};
    while (index < vec.size()) {
        auto swap {smallest_index_starting_at(vec, index)};
        auto copy {vec.at(index)};
        vec.at(index) = vec.at(swap);
        vec.at(swap)  = copy;

        index = index + 1;
    }
}

int main() {
    auto value_to_be_read {0};
    auto vec {std::vector<int> {}};

    std::cout << "type in numbers for the vector or -1 to stop" << std::endl;

    std::cin >> value_to_be_read;
    while (value_to_be_read != -1) {
        vec.push_back(value_to_be_read);
        std::cin >> value_to_be_read;
    }

    std::cout << std::boolalpha << "vector is sorted? "s << is_sorted(vec) << std::endl;

    if (!is_sorted(vec)) { selection_sort(vec); }
    std::cout << "the vector now is sorted"s << std::endl;

    auto index {0};
    while (index < vec.size()) {
        std::cout << vec.at(index) << " ";
        index = index + 1;
    }
    std::cout << std::endl;

    reverse(vec);
    std::cout << "the vector is now reversed"s << std::endl;

    index = 0;
    while (index < vec.size()) {
        std::cout << vec.at(index) << " ";
        index = index + 1;
    }
    std::cout << std::endl;
}