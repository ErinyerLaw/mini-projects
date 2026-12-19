#include "connected_components.hpp"

#include <exception>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: connected_components FILE\n";
        return 1;
    }

    try {
        std::ifstream input(argv[1]);
        if (!input) {
            throw std::runtime_error("cannot open input file");
        }
        long long raw_vertices, raw_edges;
        if (!(input >> raw_vertices >> raw_edges) || raw_vertices < 0 || raw_edges < 0) {
            throw std::runtime_error("expected non-negative vertex and edge counts");
        }
        const auto vertex_count = static_cast<std::size_t>(raw_vertices);
        const auto edge_count = static_cast<std::size_t>(raw_edges);
        std::vector<std::pair<std::size_t, std::size_t>> edges;
        for (std::size_t i = 0; i < edge_count; ++i) {
            long long first, second;
            if (!(input >> first >> second) || first < 1 || second < 1 ||
                first > raw_vertices || second > raw_vertices) {
                throw std::runtime_error("expected a valid pair of vertex numbers");
            }
            edges.emplace_back(static_cast<std::size_t>(first - 1),
                               static_cast<std::size_t>(second - 1));
        }
        std::string extra;
        if (input >> extra) {
            throw std::runtime_error("unexpected data after the edge list");
        }
        if (input.bad()) {
            throw std::runtime_error("failed to read input file");
        }

        for (const auto& group : connected_components(vertex_count, edges)) {
            for (std::size_t i = 0; i < group.size(); ++i) {
                if (i != 0) {
                    std::cout << ' ';
                }
                std::cout << group[i] + 1;
            }
            std::cout << '\n';
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
