#include <algorithm>
#include <iostream>
#include <vector>

std::vector<int> make() {
    return {3, 1, 4};
}

int main() {
    std::vector<int> values = make();
    auto it = std::ranges::max_element(values);

    std::cout << "Maximum: " << *it << '\n';
}
