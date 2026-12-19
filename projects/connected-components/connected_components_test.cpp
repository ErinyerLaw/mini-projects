#include "connected_components.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>
#include <vector>

void expect_groups(
    std::size_t vertex_count,
    const std::vector<std::pair<std::size_t, std::size_t>>& edges,
    const std::vector<std::vector<std::size_t>>& expected) {
    if (connected_components(vertex_count, edges) != expected) {
        throw std::runtime_error("unexpected components");
    }
}

int main() {
    expect_groups(6, {{0, 1}, {1, 2}, {4, 5}}, {{0, 1, 2}, {3}, {4, 5}});
    expect_groups(3, {}, {{0}, {1}, {2}});
    expect_groups(3, {{0, 1}, {1, 2}, {2, 0}}, {{0, 1, 2}});
    expect_groups(2, {{0, 1}, {0, 1}}, {{0, 1}});
    expect_groups(0, {}, {});

    try {
        connected_components(2, {{0, 2}});
        throw std::runtime_error("unknown vertex was accepted");
    } catch (const std::invalid_argument&) {
    }
    std::cout << "6 tests passed\n";
}
