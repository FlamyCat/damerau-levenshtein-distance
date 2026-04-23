#include <iostream>
#include "damerau_levenshtein.hpp"

void find_from_input() {
    std::string s1, s2;

    std::getline(std::cin, s1);
    s1.pop_back();

    std::getline(std::cin, s2);
    s2.pop_back();

    std::cout << damerau_levenshtein(s1, s2) << std::endl;
}

int main() {
    find_from_input();
}