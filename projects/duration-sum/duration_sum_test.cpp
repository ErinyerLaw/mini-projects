#include "duration_sum.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

void expect_sum(const std::string& data, const std::string& expected) {
    std::istringstream input(data);
    if (format_duration(sum_durations(input)) != expected) {
        throw std::runtime_error("unexpected duration sum");
    }
}

void expect_invalid(const std::string& data) {
    std::istringstream input(data);
    try {
        sum_durations(input);
        throw std::runtime_error("invalid duration was accepted");
    } catch (const std::invalid_argument&) {
    }
}

void expect_overflow(const std::string& data) {
    std::istringstream input(data);
    try {
        sum_durations(input);
        throw std::runtime_error("overflow was accepted");
    } catch (const std::overflow_error&) {
    }
}

int main() {
    expect_sum("0:45:30\n1:20:45\n0:10:00\n", "2:16:15");
    expect_sum("\n0:59:59\n0:00:02\n", "1:00:01");
    expect_sum("2:03:04\r\n\t\r\n", "2:03:04");
    expect_sum("", "0:00:00");
    expect_invalid("1:60:00\n");
    expect_invalid("1:02\n");
    expect_invalid("-1:02:03\n");
    expect_invalid("18446744073709551615:00:00\n");
    expect_overflow("1000000000000000:00:00\n1000000000000000:00:00\n"
                    "1000000000000000:00:00\n1000000000000000:00:00\n"
                    "1000000000000000:00:00\n1000000000000000:00:00\n");
    std::cout << "9 tests passed\n";
}
