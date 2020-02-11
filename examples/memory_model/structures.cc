#include <iostream>

struct vector_3d; // declaration

/* reasonable types:
 double: vectors mostly consist of real or rational numbers
 float:  can also represent rational numbers,
    should only be used if the performance or space is needed
 you should not use integer types here because they can't represent fractions
 */
struct vector_3d { // definition
    double x; // first  coordinate
    double y; // second coordinate
    double z; // third  coordinate
};


int main() {
    vector_3d first = {0, 0, 0};
    vector_3d second = {0, 0, 0};
    std::cout << "type in the first vector\n";
    std::cin >> first.x >> first.y >> first.z;
    std::cout << "type in the second vector\n";
    std::cin >> second.x >> second.y >> second.z;

    // add vectors:
    std::cout << "the sum of the vectors is: [" <<
        first.x + second.x << ", " <<
        first.y + second.y << ", " <<
        first.z + second.z << "]\n";
    // and the dot product:
    std::cout << "<first, second> = " <<
        first.x * second.x +
        first.y * second.y +
        first.z * second.z << std::endl;
}