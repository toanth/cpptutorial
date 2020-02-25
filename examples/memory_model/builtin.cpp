#include <iostream>
#include <climits>

int main() {
    std::cout << "the number of bits in a char: " << CHAR_BIT << std::endl;
    std::cout << "type        | number of bytes\n"
              << "char        | " << sizeof(char) << "\n"
              << "short       | " << sizeof(short) << "\n"
              << "int         | " << sizeof(int) << "\n"
              << "long        | " << sizeof(long) << "\n"
              << "long long   | " << sizeof(long long) << "\n"
              << std::endl;
    std::cout << "float       | " << sizeof(float) << "\n"
              << "double      | " << sizeof(double) << "\n"
              << "long double | " << sizeof(long double) << std::endl;
}