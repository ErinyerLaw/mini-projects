#include "tsv_select.hpp"

#include <sstream>
#include <stdexcept>
#include <unordered_map>

namespace {
std::vector<std::string> split_tsv(const std::string& line) {
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (true) {
        const std::size_t separator = line.find('\t', start);
        if (separator == std::string::npos) {
            fields.push_back(line.substr(start));
            return fields;
        }
        fields.push_back(line.substr(start, separator - start));
        start = separator + 1;
    }
}

void remove_cr(std::string& line) {
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
}
}  // namespace

std::string select_columns(std::istream& input, const std::vector<std::string>& names) {
    if (names.empty()) {
        throw std::invalid_argument("Укажите хотя бы один столбец");
    }
    std::string line;
    if (!std::getline(input, line)) {
        throw std::invalid_argument("Файл пуст");
    }
    remove_cr(line);
    const std::vector<std::string> header = split_tsv(line);
    std::unordered_map<std::string, std::size_t> positions;
    for (std::size_t index = 0; index < header.size(); ++index) {
        if (header[index].empty() || !positions.emplace(header[index], index).second) {
            throw std::invalid_argument("Заголовки должны быть непустыми и уникальными");
        }
    }

    std::vector<std::size_t> selected;
    for (const std::string& name : names) {
        const auto found = positions.find(name);
        if (found == positions.end()) {
            throw std::invalid_argument("Нет столбца: " + name);
        }
        selected.push_back(found->second);
    }

    std::ostringstream result;
    for (std::size_t index = 0; index < names.size(); ++index) {
        if (index != 0) result << '\t';
        result << names[index];
    }
    result << '\n';

    std::size_t line_number = 1;
    while (std::getline(input, line)) {
        ++line_number;
        remove_cr(line);
        const std::vector<std::string> fields = split_tsv(line);
        if (fields.size() != header.size()) {
            throw std::invalid_argument("Неверное число полей в строке " +
                                        std::to_string(line_number));
        }
        for (std::size_t index = 0; index < selected.size(); ++index) {
            if (index != 0) result << '\t';
            result << fields[selected[index]];
        }
        result << '\n';
    }
    if (input.bad()) {
        throw std::runtime_error("Ошибка чтения файла");
    }
    return result.str();
}
