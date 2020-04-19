/*! \file wordcount_file.cpp
 * \brief count number of words in input file "words.txt"
 */

#include <fstream>
#include <iostream>
#include <map>
#include <string>
using namespace std::literals;


int main() {
    auto word {""s};
    auto wordmap {std::map<std::string, int> {}};

    // create a stream object
    auto stream {std::ifstream {"words.txt"s}};

    // use stream like std::cin (see wordcount.cpp) for differences
    while (stream >> word) {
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
