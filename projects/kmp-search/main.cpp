#include "kmp_search.hpp"

#include <exception>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: kmp_search PATTERN FILE\n";
        return 1;
    }
    try {
        std::ifstream input(argv[2], std::ios::binary);
        if (!input) {
            throw std::runtime_error("cannot open input file");
        }
        const std::string text(std::istreambuf_iterator<char>{input}, {});
        if (input.bad()) {
            throw std::runtime_error("failed to read input file");
        }
        for (const auto position : find_occurrences(text, argv[1])) {
            std::cout << position << '\n';
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
