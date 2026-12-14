#include <iostream>
#include <thread>
#include <future>
#include <utility>

void calculate(std::promise<int> p, int x) {
    int result = x * x;

    p.set_value(result);
}

int main() {
    std::promise<int> p;
    std::future<int> f = p.get_future();

    std::thread t(calculate, std::move(p), 5);

    std::cout << "Main thread is working\n";

    int result = f.get();

    std::cout << result; // 25

    t.join();
}