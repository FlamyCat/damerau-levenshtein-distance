#include <iostream>
#include "damerau_levenshtein.hpp"

void find_from_input() {
    std::string s1, s2;

    std::getline(std::cin, s1);
    std::getline(std::cin, s2);

    std::cout << damerau_levenshtein(s1, s2) << std::endl;
}

int main() {
    find_from_input();
}