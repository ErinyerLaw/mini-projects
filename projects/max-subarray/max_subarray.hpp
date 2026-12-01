#ifndef MAX_SUBARRAY_HPP
#define MAX_SUBARRAY_HPP

#include <cstddef>
#include <optional>
#include <vector>

struct Subarray {
    long long sum;
    std::size_t begin;
    std::size_t end;
};

std::optional<Subarray> maximum_subarray(const std::vector<long long>& numbers);

#endif
