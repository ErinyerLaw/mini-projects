#include "max_subarray.hpp"

#include <limits>
#include <stdexcept>

std::optional<Subarray> maximum_subarray(const std::vector<long long>& numbers) {
    if (numbers.empty()) {
        return std::nullopt;
    }

    Subarray best{numbers[0], 0, 0};
    long long current_sum = numbers[0];
    std::size_t current_begin = 0;

    for (std::size_t index = 1; index < numbers.size(); ++index) {
        const long long value = numbers[index];
        if (current_sum < 0) {
            current_sum = value;
            current_begin = index;
        } else {
            if (value > 0 && current_sum > std::numeric_limits<long long>::max() - value) {
                throw std::overflow_error("Сумма выходит за допустимые пределы");
            }
            current_sum += value;
        }
        if (current_sum > best.sum) {
            best = {current_sum, current_begin, index};
        }
    }
    return best;
}
