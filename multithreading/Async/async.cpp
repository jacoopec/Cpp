#include <iostream>
#include <future>
#include <thread>
#include <chrono>

int factorial(int n) {
    std::this_thread::sleep_for(std::chrono::seconds(3));

    int result = 1;

    for (int i = n; i > 1; i--)
        result *= i;

    return result;
}

int main() {
    std::future<int> f = std::async(
        std::launch::async, factorial, 5
    );

    std::cout << "Main thread is working...\n";

    std::this_thread::sleep_for(std::chrono::seconds(1));

    std::cout << "Waiting for result...\n";

    int result = f.get();

    std::cout << "Result: " << result << std::endl;

    auto f2 = std::async(std::launch::async, [](int x, int y) {
        return x * y;
    }, 10, 20);

    std::cout << f2.get();  // 200
}