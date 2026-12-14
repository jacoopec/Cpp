#include <iostream>
#include <future>

int calculate(int x) {
    return x * x;
}

int main() {
    std::future<int> result = std::async(
        std::launch::async, calculate, 5
    );

    std::cout << "Main thread is working\n";

    int value = result.get();

    std::cout << value; // 25
}