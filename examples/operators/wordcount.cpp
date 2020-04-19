/*! \file wordcount.cpp
 * \brief count number of words in an input
 */

#include <iostream>
#include <map>
#include <string>
using namespace std::literals;


int main() {
    auto word {""s};
    auto wordmap {std::map<std::string, int> {}};
    while (std::cin >> word) {
        if (wordmap.count(word) == 0) {
            wordmap.insert({word, 1});
        } else {
            wordmap.at(word) += 1;
        }
    }
    for (auto pair : wordmap) {
        std::cout << "word '"s << pair.first << "' was in the input ["s << pair.second << "] times"s
                  << std::endl;
    }
}
