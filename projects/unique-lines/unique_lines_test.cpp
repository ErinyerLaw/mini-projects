#include "unique_lines.hpp"

#include <cassert>
#include <sstream>
#include <string>

int main() {
    const std::string sample = "Apple\nbanana\nApple\napple\n";
    std::istringstream normal_input(sample);
    std::ostringstream normal_output;
    assert(write_unique_lines(normal_input, normal_output) == 1);
    assert(normal_output.str() == "Apple\nbanana\napple\n");

    std::istringstream folded_input(sample);
    std::ostringstream folded_output;
    assert(write_unique_lines(folded_input, folded_output, true) == 2);
    assert(folded_output.str() == "Apple\nbanana\n");

    std::istringstream blank_input("\n\nx\nx\n");
    std::ostringstream blank_output;
    assert(write_unique_lines(blank_input, blank_output) == 2);
    assert(blank_output.str() == "\nx\n");

    std::istringstream crlf_input("one\r\none\r\n");
    std::ostringstream crlf_output;
    assert(write_unique_lines(crlf_input, crlf_output) == 1);
    assert(crlf_output.str() == "one\n");

    std::istringstream empty_input("");
    std::ostringstream empty_output;
    assert(write_unique_lines(empty_input, empty_output) == 0);
    assert(empty_output.str().empty());
}
