#include <algorithm>
#include <iostream>
#include <optional>
#include <vector>

class AverageAccumulator {
public:
    void operator()(int value) {
        sum_ += value;
        ++count_;
    }

    std::optional<double> average() const {
        return count_ == 0
                   ? std::optional<double>{}
                   : std::optional<double>{static_cast<double>(sum_) /
                                          static_cast<double>(count_)};
    }

private:
    double sum_ = 0.0;
    std::size_t count_ = 0;
};

int main() {
    std::vector<int> numbers{2, 4, 6, 8};

    AverageAccumulator accumulator =
        std::for_each(numbers.begin(), numbers.end(), AverageAccumulator{});

    std::optional<double> functorAverage = accumulator.average();
    std::cout << "Functor average: "
              << (functorAverage ? std::to_string(*functorAverage) : "none")
              << '\n';

    double lambdaSum = 0.0;
    std::size_t lambdaCount = 0;
    std::for_each(numbers.begin(), numbers.end(),
                  [&lambdaSum, &lambdaCount](int value) {
                      lambdaSum += value;
                      ++lambdaCount;
                  });
    std::optional<double> lambdaAverage =
        lambdaCount == 0
            ? std::optional<double>{}
            : std::optional<double>{lambdaSum /
                                    static_cast<double>(lambdaCount)};

    std::cout << "Lambda average: "
              << (lambdaAverage ? std::to_string(*lambdaAverage) : "none")
              << '\n';

    std::vector<int> empty;
    AverageAccumulator emptyAccumulator =
        std::for_each(empty.begin(), empty.end(), AverageAccumulator{});
    std::cout << "Empty functor result: "
              << (emptyAccumulator.average() ? "present" : "none") << '\n';
}
