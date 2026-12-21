#include "duration_sum.hpp"

#include <exception>
#include <fstream>
#include <iostream>
#include <stdexcept>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: duration_sum FILE\n";
        return 1;
    }
    try {
        std::ifstream input(argv[1]);
        if (!input) {
            throw std::runtime_error("cannot open input file");
        }
        std::cout << format_duration(sum_durations(input)) << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
