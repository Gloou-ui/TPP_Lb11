#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> numbers{1, 3, 6, 8, 9, 12, -3, 14};
    std::vector<int> multiples;

    std::copy_if(numbers.begin(), numbers.end(), std::back_inserter(multiples),
                 [](int value) { return value % 3 == 0; });

    std::cout << "Numbers divisible by 3: ";
    std::for_each(multiples.begin(), multiples.end(),
                  [](int value) { std::cout << value << ' '; });
    std::cout << '\n';
}
