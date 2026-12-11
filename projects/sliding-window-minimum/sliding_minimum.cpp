#include "sliding_minimum.hpp"

#include <deque>
#include <stdexcept>

std::vector<long long> sliding_minimum(const std::vector<long long>& values,
                                       std::size_t window) {
    if (window == 0 || window > values.size()) {
        throw std::invalid_argument("window must be between 1 and the number of values");
    }

    std::deque<std::size_t> candidates;
    std::vector<long long> result;
    result.reserve(values.size() - window + 1);

    for (std::size_t i = 0; i < values.size(); ++i) {
        while (!candidates.empty() && i >= window &&
               candidates.front() <= i - window) {
            candidates.pop_front();
        }
        while (!candidates.empty() && values[candidates.back()] >= values[i]) {
            candidates.pop_back();
        }
        candidates.push_back(i);
        if (i + 1 >= window) {
            result.push_back(values[candidates.front()]);
        }
    }
    return result;
}
