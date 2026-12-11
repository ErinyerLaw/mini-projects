#include "sliding_minimum.hpp"

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

void expect_invalid(const std::vector<long long>& values, std::size_t window) {
    try {
        sliding_minimum(values, window);
    } catch (const std::invalid_argument&) {
        return;
    }
    throw std::runtime_error("Expected invalid_argument");
}

int main() {
    assert((sliding_minimum({4, 2, 12, 3, 5, 1}, 3) ==
            std::vector<long long>{2, 2, 3, 1}));
    assert((sliding_minimum({3, 3, 2, 2}, 2) ==
            std::vector<long long>{3, 2, 2}));
    assert((sliding_minimum({-1, 0, -2}, 2) ==
            std::vector<long long>{-1, -2}));
    assert((sliding_minimum({-1, 0, -2}, 1) ==
            std::vector<long long>{-1, 0, -2}));
    assert((sliding_minimum({5, 4, 3}, 3) ==
            std::vector<long long>{3}));
    expect_invalid({1, 2}, 0);
    expect_invalid({1, 2}, 3);
    expect_invalid({}, 1);
    std::cout << "8 tests passed\n";
}
