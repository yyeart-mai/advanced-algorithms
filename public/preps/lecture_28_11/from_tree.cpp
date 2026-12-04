#include <iostream>
#include <string>

#include "suffix_array.hpp"

int main() {
    std::string text;
    std::getline(std::cin, text);
    for (std::size_t position : suffixArrayFromTree(text))
        std::cout << position << ' ';
    std::cout << '\n';
}
