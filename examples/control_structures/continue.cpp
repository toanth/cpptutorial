#include <vector>
#include <iostream>
int main() {
    auto vec {std::vector {1, 2, 3, 4, 5}};
    for (auto &el : vec) {
        if (el < 3) {
            // jump to line 13, skipping line 10
            goto end_of_loop_body;
        }
        el = 3;

    // goto jumps here from line 6
    end_of_loop_body:;
    }
    // printing
    for (auto el : vec) std::cout << el << " ";
    std::cout << std::endl;
}
