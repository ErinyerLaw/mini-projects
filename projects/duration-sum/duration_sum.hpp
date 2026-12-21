#pragma once

#include <cstdint>
#include <istream>
#include <string>

std::uint64_t sum_durations(std::istream& input);
std::string format_duration(std::uint64_t seconds);
