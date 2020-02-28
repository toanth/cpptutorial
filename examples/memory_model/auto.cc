#include <iostream>
#include <typeinfo>

int main() {
    // auto first; ill-formed
    auto second  = 1;
    auto third   = 'a';
    auto fourth  = 4.5;
    auto fifth   = 6.F;
    auto sixth   = 6l;
    auto seventh = 6.L;
    auto eigth   = 6ULL;
    auto ninth   = eigth;

    std::cout << "the types are:\n"
              << "second:  " << typeid(second).name() << "\n"
              << "third:   " << typeid(third).name() << "\n"
              << "fourth:  " << typeid(fourth).name() << "\n"
              << "fifth:   " << typeid(fifth).name() << "\n"
              << "sixth:   " << typeid(sixth).name() << "\n"
              << "seventh: " << typeid(seventh).name() << "\n"
              << "eigth:   " << typeid(eigth).name() << "\n"
              << "ninth:   " << typeid(ninth).name() << "\n"
              << std::endl;
}