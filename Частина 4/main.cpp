#include <algorithm>
#include <iostream>
#include <numeric>
#include <optional>
#include <ranges>
#include <vector>

std::optional<double> average(const std::vector<int>& values) {
    if (values.empty()) {
        return std::nullopt;
    }
    double sum = std::accumulate(values.begin(), values.end(), 0.0);
    return sum / static_cast<double>(values.size());
}

std::optional<double> classicPipeline(const std::vector<int>& values) {
    std::optional<double> mean = average(values);
    if (!mean) {
        return std::nullopt;
    }

    std::vector<int> greater;
    std::copy_if(values.begin(), values.end(), std::back_inserter(greater),
                 [mean](int value) { return value > *mean; });

    std::vector<int> multiplied;
    std::transform(greater.begin(), greater.end(),
                   std::back_inserter(multiplied),
                   [](int value) { return value * 3; });

    return std::optional<double>{
        static_cast<double>(std::accumulate(multiplied.begin(),
                                            multiplied.end(), 0.0))};
}

std::optional<double> rangesPipeline(const std::vector<int>& values) {
    std::optional<double> mean = average(values);
    if (!mean) {
        return std::nullopt;
    }

    auto selected = values
                  | std::views::filter([mean](int value) { return value > *mean; })
                  | std::views::transform([](int value) { return value * 3; });

    return std::optional<double>{
        static_cast<double>(std::accumulate(selected.begin(), selected.end(), 0.0))};
}

int main() {
    std::vector<int> numbers{1, 4, 7, 10, 13};

    std::optional<double> classic = classicPipeline(numbers);
    std::optional<double> ranges = rangesPipeline(numbers);

    std::cout << "Classic: " << (classic ? std::to_string(*classic) : "none") << '\n';
    std::cout << "Ranges:  " << (ranges ? std::to_string(*ranges) : "none") << '\n';

    std::vector<int> empty;
    std::cout << "Empty classic: "
              << (classicPipeline(empty) ? "present" : "none") << '\n';
    std::cout << "Empty ranges:  "
              << (rangesPipeline(empty) ? "present" : "none") << '\n';
}
