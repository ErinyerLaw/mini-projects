#include "duration_sum.hpp"

#include <algorithm>
#include <exception>
#include <iomanip>
#include <limits>
#include <sstream>
#include <stdexcept>

namespace {

bool digits_only(const std::string& value) {
    return !value.empty() &&
           std::all_of(value.begin(), value.end(), [](char ch) {
               return ch >= '0' && ch <= '9';
           });
}

std::uint64_t parse_duration(const std::string& line) {
    const auto first = line.find(':');
    const auto second = line.find(':', first == std::string::npos ? 0 : first + 1);
    if (first == std::string::npos || second == std::string::npos ||
        line.find(':', second + 1) != std::string::npos) {
        throw std::invalid_argument("expected H:MM:SS");
    }
    const auto hours_text = line.substr(0, first);
    const auto minutes_text = line.substr(first + 1, second - first - 1);
    const auto seconds_text = line.substr(second + 1);
    if (!digits_only(hours_text) || minutes_text.size() != 2 ||
        seconds_text.size() != 2 || !digits_only(minutes_text) ||
        !digits_only(seconds_text)) {
        throw std::invalid_argument("expected H:MM:SS");
    }
    const auto hours = std::stoull(hours_text);
    const auto minutes = std::stoul(minutes_text);
    const auto seconds = std::stoul(seconds_text);
    if (minutes > 59 || seconds > 59) {
        throw std::invalid_argument("minutes and seconds must be below 60");
    }
    const std::uint64_t remainder = minutes * 60 + seconds;
    if (hours > (std::numeric_limits<std::uint64_t>::max() - remainder) / 3600) {
        throw std::overflow_error("duration is too large");
    }
    return hours * 3600 + remainder;
}

}  // namespace

std::uint64_t sum_durations(std::istream& input) {
    std::uint64_t total = 0;
    std::string line;
    std::size_t line_number = 0;
    while (std::getline(input, line)) {
        ++line_number;
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.find_first_not_of(" \t") == std::string::npos) {
            continue;
        }
        std::uint64_t duration;
        try {
            duration = parse_duration(line);
        } catch (const std::exception& error) {
            throw std::invalid_argument("line " + std::to_string(line_number) + ": " +
                                        error.what());
        }
        if (total > std::numeric_limits<std::uint64_t>::max() - duration) {
            throw std::overflow_error("sum is too large");
        }
        total += duration;
    }
    if (input.bad()) {
        throw std::runtime_error("failed to read input");
    }
    return total;
}

std::string format_duration(std::uint64_t seconds) {
    std::ostringstream result;
    result << seconds / 3600 << ':' << std::setfill('0') << std::setw(2)
           << (seconds / 60) % 60 << ':' << std::setw(2) << seconds % 60;
    return result.str();
}
