#include "tail_lines.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

void expect_lines(const std::string& data, std::size_t count,
                  const std::vector<std::string>& expected) {
    std::istringstream input(data);
    if (tail_lines(input, count) != expected) {
        throw std::runtime_error("unexpected lines");
    }
}

int main() {
    expect_lines("one\ntwo\nthree\nfour\n", 2, {"three", "four"});
    expect_lines("one\ntwo\n", 5, {"one", "two"});
    expect_lines("one\n\nthree\n", 2, {"", "three"});
    expect_lines("one\ntwo", 1, {"two"});
    expect_lines("", 3, {});

    std::istringstream input("one\n");
    try {
        tail_lines(input, 0);
        throw std::runtime_error("zero line count was accepted");
    } catch (const std::invalid_argument&) {
    }
    std::cout << "6 tests passed\n";
}
