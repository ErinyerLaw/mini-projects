#pragma once

#include <cstddef>
#include <utility>
#include <vector>

std::vector<std::vector<std::size_t>> connected_components(
    std::size_t vertex_count,
    const std::vector<std::pair<std::size_t, std::size_t>>& edges);
