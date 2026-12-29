#include "kmp_search.hpp"

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

void expect_positions(const std::string& text, const std::string& pattern,
                      const std::vector<std::size_t>& expected) {
    if (find_occurrences(text, pattern) != expected) {
        throw std::runtime_error("unexpected match positions");
    }
}

int main() {
    expect_positions("ababa abababa", "aba", {0, 2, 6, 8, 10});
    expect_positions("aaaaa", "aaa", {0, 1, 2});
    expect_positions("abcabc", "abc", {0, 3});
    expect_positions("abc", "xyz", {});
    expect_positions("abc", "abcd", {});
    expect_positions("", "a", {});
    expect_positions("aabaacaaba", "aaba", {0, 6});
    try {
        find_occurrences("abc", "");
        throw std::runtime_error("empty pattern was accepted");
    } catch (const std::invalid_argument&) {
    }
    std::cout << "8 tests passed\n";
}
