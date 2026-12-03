#include "tsv_select.hpp"

#include <exception>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Использование: tsv_select <файл> <столбец> [столбец ...]\n";
        return 1;
    }
    std::ifstream file(argv[1], std::ios::binary);
    if (!file) {
        std::cerr << "Не удалось открыть файл.\n";
        return 1;
    }
    const std::vector<std::string> names(argv + 2, argv + argc);
    try {
        std::cout << select_columns(file, names);
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
