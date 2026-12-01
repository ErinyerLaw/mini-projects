#include "max_subarray.hpp"

#include <exception>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Использование: max_subarray <файл>\n";
        return 1;
    }
    std::ifstream file(argv[1]);
    if (!file) {
        std::cerr << "Не удалось открыть файл.\n";
        return 1;
    }

    std::vector<long long> numbers;
    std::string token;
    while (file >> token) {
        try {
            std::size_t parsed = 0;
            const long long value = std::stoll(token, &parsed);
            if (parsed != token.size()) {
                throw std::invalid_argument("extra characters");
            }
            numbers.push_back(value);
        } catch (const std::exception&) {
            std::cerr << "Файл должен содержать только целые числа.\n";
            return 1;
        }
    }
    if (file.bad()) {
        std::cerr << "Ошибка чтения файла.\n";
        return 1;
    }

    try {
        const auto result = maximum_subarray(numbers);
        if (!result) {
            std::cout << "Файл не содержит чисел.\n";
            return 0;
        }
        std::cout << "Максимальная сумма: " << result->sum << '\n';
        std::cout << "Позиции: " << result->begin + 1 << '-' << result->end + 1 << '\n';
        std::cout << "Числа:";
        for (std::size_t index = result->begin; index <= result->end; ++index) {
            std::cout << ' ' << numbers[index];
        }
        std::cout << '\n';
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
