#include "unique_lines.hpp"

#include <string>
#include <unordered_set>

std::size_t write_unique_lines(std::istream& input, std::ostream& output,
                               bool ignore_case) {
    std::unordered_set<std::string> seen;
    std::size_t removed = 0;
    std::string line;
    while (std::getline(input, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        std::string key = line;
        if (ignore_case) {
            for (char& character : key) {
                if (character >= 'A' && character <= 'Z') {
                    character = static_cast<char>(character - 'A' + 'a');
                }
            }
        }
        if (seen.insert(key).second) {
            output << line << '\n';
        } else {
            ++removed;
        }
    }
    return removed;
}
