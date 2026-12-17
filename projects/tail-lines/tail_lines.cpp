#include "tail_lines.hpp"

#include <deque>
#include <stdexcept>

std::vector<std::string> tail_lines(std::istream& input, std::size_t count) {
    if (count == 0) {
        throw std::invalid_argument("line count must be positive");
    }

    std::deque<std::string> lines;
    std::string line;
    while (std::getline(input, line)) {
        if (lines.size() == count) {
            lines.pop_front();
        }
        lines.push_back(line);
    }
    if (input.bad()) {
        throw std::runtime_error("failed to read input");
    }
    return {lines.begin(), lines.end()};
}
