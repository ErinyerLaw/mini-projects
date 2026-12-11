#include "sliding_minimum.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: sliding_minimum WINDOW FILE\n";
        return 1;
    }

    try {
        const std::string argument = argv[1];
        if (argument.empty() || argument.find_first_not_of("0123456789") != std::string::npos) {
            throw std::invalid_argument("WINDOW must be a positive integer");
        }
        const std::size_t window = std::stoull(argument);

        std::ifstream input(argv[2]);
        if (!input) {
            throw std::runtime_error("Cannot open input file");
        }
        std::vector<long long> values;
        long long value;
        while (input >> value) {
            values.push_back(value);
        }
        if (!input.eof()) {
            throw std::runtime_error("Input file must contain only integers");
        }

        const auto result = sliding_minimum(values, window);
        for (std::size_t i = 0; i < result.size(); ++i) {
            if (i != 0) {
                std::cout << ' ';
            }
            std::cout << result[i];
        }
        std::cout << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
