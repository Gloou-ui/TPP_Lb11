#include <cstddef>
#include <iostream>
#include <optional>
#include <ranges>

template <class R>
requires std::ranges::range<R>
std::optional<double> average(R&& r) {
    double sum = 0.0;
    std::size_t n = 0;
    for (auto x : r) {
        sum += x;
        ++n;
    }
    return n == 0 ? std::optional<double>{}
                  : std::optional<double>{sum / static_cast<double>(n)};
}

int main() {
    auto r = std::views::iota(1, 31)
           | std::views::filter([](int x) { return x % 3 == 0; })
           | std::views::transform([](int x) { return x * x; });

    std::optional<double> result = average(r);
    std::cout << "Average: "
              << (result ? std::to_string(*result) : "none") << '\n';

    auto empty =
        std::views::iota(1, 2)
        | std::views::filter([](int) { return false; });
    std::optional<double> emptyResult = average(empty);
    std::cout << "Empty average: "
              << (emptyResult ? "present" : "none") << '\n';
}
