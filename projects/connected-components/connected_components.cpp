#include "connected_components.hpp"

#include <numeric>
#include <stdexcept>

std::vector<std::vector<std::size_t>> connected_components(
    std::size_t vertex_count,
    const std::vector<std::pair<std::size_t, std::size_t>>& edges) {
    std::vector<std::size_t> parent(vertex_count);
    std::vector<std::size_t> size(vertex_count, 1);
    std::iota(parent.begin(), parent.end(), 0);

    auto find_root = [&](std::size_t vertex) {
        while (parent[vertex] != vertex) {
            parent[vertex] = parent[parent[vertex]];
            vertex = parent[vertex];
        }
        return vertex;
    };

    for (const auto& edge : edges) {
        if (edge.first >= vertex_count || edge.second >= vertex_count) {
            throw std::invalid_argument("edge has an unknown vertex");
        }
        std::size_t first_root = find_root(edge.first);
        std::size_t second_root = find_root(edge.second);
        if (first_root == second_root) {
            continue;
        }
        if (size[first_root] < size[second_root]) {
            std::swap(first_root, second_root);
        }
        parent[second_root] = first_root;
        size[first_root] += size[second_root];
    }

    std::vector<std::vector<std::size_t>> groups;
    std::vector<std::size_t> group_for_root(vertex_count, vertex_count);
    for (std::size_t vertex = 0; vertex < vertex_count; ++vertex) {
        const std::size_t root = find_root(vertex);
        if (group_for_root[root] == vertex_count) {
            group_for_root[root] = groups.size();
            groups.emplace_back();
        }
        groups[group_for_root[root]].push_back(vertex);
    }
    return groups;
}
