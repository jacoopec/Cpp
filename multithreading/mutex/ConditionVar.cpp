#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>

std::mutex m;
std::condition_variable c;
bool ready = false;

void factorial(int n, int& x) {
    int res = 1;

    for (int i = n; i > 1; i--) {
        res *= i;
    }

    {
        std::lock_guard<std::mutex> lock(m);
        x = res;
        ready = true;
    }

    c.notify_one();
}

int main() {
    int x;

    std::thread t1(factorial, 4, std::ref(x));

    std::unique_lock<std::mutex> lock(m);

    c.wait(lock, [] {
        return ready;
    });

    std::cout << "Result is " << x << std::endl;

    lock.unlock();

    t1.join();
}