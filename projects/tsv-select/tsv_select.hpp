#ifndef TSV_SELECT_HPP
#define TSV_SELECT_HPP

#include <istream>
#include <string>
#include <vector>

std::string select_columns(std::istream& input, const std::vector<std::string>& names);

#endif
