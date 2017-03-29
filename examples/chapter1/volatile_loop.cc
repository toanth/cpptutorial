#include <iostream>

int main() {
	volatile int counter = 0;
	for(int i = 0; i < 1000000000; ++i)
		++counter;
	std::cout << counter << std::endl;
}
