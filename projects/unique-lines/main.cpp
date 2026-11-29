#include "unique_lines.hpp"

#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    bool ignore_case = false;
    const char* path = nullptr;
    if (argc == 2) {
        path = argv[1];
    } else if (argc == 3 && std::string(argv[1]) == "--ignore-case") {
        ignore_case = true;
        path = argv[2];
    } else {
        std::cerr << "Использование: unique_lines [--ignore-case] <файл>\n";
        return 1;
    }

    std::ifstream file(path, std::ios::binary);
    if (!file) {
        std::cerr << "Не удалось открыть файл.\n";
        return 1;
    }
    write_unique_lines(file, std::cout, ignore_case);
    if (file.bad() || !std::cout) {
        std::cerr << "Ошибка чтения или записи.\n";
        return 1;
    }
}
