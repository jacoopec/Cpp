#include <iostream>
#include <thread>
#include <chrono>

void worker() {
    for (int i = 0; i < 5; ++i) {
        std::cout << "Working...\n";

        std::this_thread::sleep_for(
            std::chrono::seconds(1)
        );
    }
}

int main() {
    std::thread t(worker);
    t.join();
}