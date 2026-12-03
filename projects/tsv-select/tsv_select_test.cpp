#include "tsv_select.hpp"

#include <cassert>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

bool rejects(const std::string& content, const std::vector<std::string>& names) {
    std::istringstream input(content);
    try {
        select_columns(input, names);
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

int main() {
    std::istringstream example("name\tage\tcity\nAnna\t21\tKazan\nBoris\t19\tMoscow\n");
    assert(select_columns(example, {"city", "name"}) ==
           "city\tname\nKazan\tAnna\nMoscow\tBoris\n");

    std::istringstream empty_field("a\tb\r\nx\t\r\n");
    assert(select_columns(empty_field, {"b"}) == "b\n\n");

    assert(rejects("a\tb\n1\t2\n", {"missing"}));
    assert(rejects("a\tb\n1\n", {"a"}));
    assert(rejects("a\ta\n1\t2\n", {"a"}));
    assert(rejects("", {"a"}));
    assert(rejects("a\n1\n", {}));
}
