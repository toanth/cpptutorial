#include <iostream>
#include <string>
#include <vector>
using namespace std::literals;

int main() {
    auto vec {std::vector {1, 2, 3, 4, 5, 6, 7}};
    for (auto el : vec) {
        switch (el) {
        case 0: {
            // you can add cases you know will never be reached
            std::cout << "never reached"s << std::endl;
            break;
        }
        case 1: {
            std::cout << 1 << std::endl;
            // execution "falls through" here, if you see that warning
        }
        case 2: {
            std::cout << 2 << std::endl;
            break;
        }
        default: {
            // default case does not need to be last case
            // (but it's a common thing to do)

            // yes you can use the variable that you switch over in the block
            std::cout << "default case with "s << el << std::endl;
            if (el < 6) break;
            // break CAN be conditional, as in loops.
            // that's why 7 is printed twice
        }
        case 3: // cases can be empty, curly braces are not needed
        case 4: // there can be as many explicit cases as you want, they don't need to be contiguous
        case 6: {
            std::cout << el << std::endl;
            // technically, no break needed at the end
        }
        };
        std::cout << "finished one loop iteration"s << std::endl;
    }
}
