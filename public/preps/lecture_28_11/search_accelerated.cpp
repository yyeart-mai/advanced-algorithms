#include <iostream>
#include <string>

#include "suffix_array.hpp"

int main() {
    std::string text, pattern;
    std::getline(std::cin, text);
    std::getline(std::cin, pattern);
    const auto sa = suffixArrayRadix(text);
    for (std::size_t position :
         findWithSuffixArrayAccelerated(text, sa, pattern))
        std::cout << position << ' ';
    std::cout << '\n';
}
