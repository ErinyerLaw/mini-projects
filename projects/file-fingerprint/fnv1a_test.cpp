#include "fnv1a.hpp"

#include <cstdint>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

void expect_hash(const std::string& data, std::uint64_t expected) {
    std::istringstream input(data);
    if (fnv1a64(input) != expected) {
        throw std::runtime_error("unexpected FNV-1a hash");
    }
}

int main() {
    expect_hash("", 0xcbf29ce484222325ULL);
    expect_hash("a", 0xaf63dc4c8601ec8cULL);
    expect_hash("hello", 0xa430d84680aabd0bULL);
    expect_hash("hello\n", 0xa9bc80cca21f28b3ULL);
    expect_hash(std::string("\0\xff", 2), 0x0831c907b4ea2b60ULL);
    std::cout << "5 tests passed\n";
}
