#include <iostream>
#include <thread>
#include <future>
#include <chrono>
#include <utility>

void factorial(int n, std::promise<int> p) {
    int result = 1;

    for (int i = n; i > 1; i--) {
        result *= i;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    p.set_value(result);
}

int main() {
    std::promise<int> p;
    std::future<int> f = p.get_future();

    std::thread t(factorial, 5, std::move(p));

    std::cout << "Main thread is doing other work...\n";

    std::this_thread::sleep_for(std::chrono::seconds(2));

    std::cout << "Waiting for result...\n";

    int result = f.get();

    std::cout << "Result: " << result << std::endl;

    t.join();
}


