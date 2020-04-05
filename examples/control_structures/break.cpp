#include <vector>
#include <iostream>
int main() {
    auto vec {std::vector {1, 2, 3, 4, 5}};
    for (auto &el : vec) {
        // go to line 13, terminating the loop
        if (el > 3) {
            goto behind_the_loop;
        }

        // will not be executed after the goto was taken once
        el = 3;
    }
// jump here from line 7, skipping the remaining executions of the loop altogether
behind_the_loop:;
    // printing
    for (auto el : vec) std::cout << el << " ";
    std::cout << std::endl;
}
