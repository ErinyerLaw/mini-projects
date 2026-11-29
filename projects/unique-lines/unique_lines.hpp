#ifndef UNIQUE_LINES_HPP
#define UNIQUE_LINES_HPP

#include <cstddef>
#include <istream>
#include <ostream>

std::size_t write_unique_lines(std::istream& input, std::ostream& output,
                               bool ignore_case = false);

#endif
