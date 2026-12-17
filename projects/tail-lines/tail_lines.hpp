#pragma once

#include <cstddef>
#include <istream>
#include <string>
#include <vector>

std::vector<std::string> tail_lines(std::istream& input, std::size_t count);
