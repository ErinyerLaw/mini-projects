#include "kmp_search.hpp"

#include <stdexcept>

std::vector<std::size_t> find_occurrences(const std::string& text,
                                          const std::string& pattern) {
    if (pattern.empty()) {
        throw std::invalid_argument("pattern must not be empty");
    }

    std::vector<std::size_t> prefix(pattern.size(), 0);
    for (std::size_t i = 1, matched = 0; i < pattern.size(); ++i) {
        while (matched > 0 && pattern[i] != pattern[matched]) {
            matched = prefix[matched - 1];
        }
        if (pattern[i] == pattern[matched]) {
            ++matched;
        }
        prefix[i] = matched;
    }

    std::vector<std::size_t> positions;
    for (std::size_t i = 0, matched = 0; i < text.size(); ++i) {
        while (matched > 0 && text[i] != pattern[matched]) {
            matched = prefix[matched - 1];
        }
        if (text[i] == pattern[matched]) {
            ++matched;
        }
        if (matched == pattern.size()) {
            positions.push_back(i + 1 - pattern.size());
            matched = prefix[matched - 1];
        }
    }
    return positions;
}
