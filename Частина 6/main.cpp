#include <algorithm>
#include <iostream>
#include <numeric>
#include <optional>
#include <ranges>
#include <vector>

std::optional<double> averageSquares(const std::ranges::range auto& values) {
    double sum = std::accumulate(values.begin(), values.end(), 0.0);
    const std::size_t count =
        static_cast<std::size_t>(std::ranges::distance(values));
    return count == 0
               ? std::optional<double>{}
               : std::optional<double>{sum / static_cast<double>(count)};
}

int main() {
    auto pipeline = std::views::iota(1, 101)
                  | std::views::filter([](int value) { return value % 3 == 0; })
                  | std::views::transform([](int value) { return value * value; });

    std::vector<int> squares;
    std::ranges::copy(pipeline, std::back_inserter(squares));

    double sum = std::accumulate(squares.begin(), squares.end(), 0.0);
    std::optional<double> average = averageSquares(squares);

    std::cout << "Sum of squares: " << sum << '\n';
    std::cout << "Average of squares: "
              << (average ? std::to_string(*average) : "none") << '\n';
}
