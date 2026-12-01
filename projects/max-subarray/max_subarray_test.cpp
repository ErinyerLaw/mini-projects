#include "max_subarray.hpp"

#include <cassert>
#include <limits>
#include <stdexcept>

int main() {
    const auto example = maximum_subarray({-2, 1, -3, 4, -1, 2, 1, -5, 4});
    assert(example && example->sum == 6);
    assert(example->begin == 3 && example->end == 6);

    const auto negative = maximum_subarray({-5, -2, -7});
    assert(negative && negative->sum == -2);
    assert(negative->begin == 1 && negative->end == 1);

    const auto tied = maximum_subarray({1, -1, 1});
    assert(tied && tied->sum == 1);
    assert(tied->begin == 0 && tied->end == 0);

    const auto zero = maximum_subarray({0});
    assert(zero && zero->sum == 0);
    assert(!maximum_subarray({}));

    bool overflow_rejected = false;
    try {
        maximum_subarray({std::numeric_limits<long long>::max(), 1});
    } catch (const std::overflow_error&) {
        overflow_rejected = true;
    }
    assert(overflow_rejected);
}
