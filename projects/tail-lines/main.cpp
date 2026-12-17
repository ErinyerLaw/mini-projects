#include "tail_lines.hpp"

#include <exception>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: tail_lines COUNT FILE\n";
        return 1;
    }

    try {
        const std::string argument = argv[1];
        if (argument.empty() || argument.find_first_not_of("0123456789") != std::string::npos) {
            throw std::invalid_argument("COUNT must be a positive integer");
        }
        const std::size_t count = std::stoull(argument);
        std::ifstream input(argv[2]);
        if (!input) {
            throw std::runtime_error("cannot open input file");
        }
        for (const auto& line : tail_lines(input, count)) {
            std::cout << line << '\n';
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
