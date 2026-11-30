#include <algorithm>
#include <iostream>
#include <vector>

std::vector<int> takeFirst(const std::vector<int>& source, std::size_t n) {
    const std::size_t count = std::min(n, source.size());
    std::vector<int> result;
    result.reserve(count);
    std::copy_n(source.begin(), count, std::back_inserter(result));
    return result;
}

void print(const std::vector<int>& values) {
    std::for_each(values.begin(), values.end(),
                  [](int value) { std::cout << value << ' '; });
}

int main() {
    std::vector<int> numbers{10, 20, 30, 40, 50};

    std::cout << "Before: ";
    print(numbers);
    std::cout << '\n';

    std::vector<int> firstThree = takeFirst(numbers, 3);
    std::vector<int> all = takeFirst(numbers, 100);
    std::vector<int> fromEmpty = takeFirst({}, 3);

    std::cout << "After: ";
    print(numbers);
    std::cout << "\nFirst 3: ";
    print(firstThree);
    std::cout << "\nAll when n is too large: ";
    print(all);
    std::cout << "\nEmpty vector result: ";
    print(fromEmpty);
    std::cout << '\n';
}
