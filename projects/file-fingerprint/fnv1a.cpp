#include "fnv1a.hpp"

#include <stdexcept>

std::uint64_t fnv1a64(std::istream& input) {
    std::uint64_t hash = 14695981039346656037ULL;
    constexpr std::uint64_t prime = 1099511628211ULL;
    char byte;
    while (input.get(byte)) {
        hash ^= static_cast<unsigned char>(byte);
        hash *= prime;
    }
    if (input.bad()) {
        throw std::runtime_error("failed to read input");
    }
    return hash;
}
