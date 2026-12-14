#include <iostream>
#include <vector>

int main() {
    std::vector<int> numbers = {10, 20, 30};

    numbers.at(1) = 99;

    for (const auto& n : numbers) {
        std::cout << n << '\n';
    }
}