#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> original{1, -2, 3, -4, 5};

    std::vector<int> beforeFix = original;
    auto logicalEnd =
        std::remove_if(beforeFix.begin(), beforeFix.end(),
                       [](int value) { return value < 0; });
    (void)logicalEnd;
    std::cout << "Original: size=" << beforeFix.size() << " values=";
    for (int value : beforeFix) {
        std::cout << value << ' ';
    }

    std::vector<int> corrected{1, -2, 3, -4, 5};
    corrected.erase(std::remove_if(corrected.begin(), corrected.end(),
                                   [](int value) { return value < 0; }),
                    corrected.end());

    std::cout << "\nCorrected: size=" << corrected.size() << " values=";
    for (int value : corrected) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}
