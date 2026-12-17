#include <iostream>
#include <thread>

void worker(int num) {
    for(int j = 0; j < num; ++j) {
        std::cout << std::this_thread::get_id() << ": " << j << std::endl;
    }
}

int main() {
    int num = 50;
    std::thread t(worker, num);

    for(int j = 0; j < num; ++j) {
        std::cout << std::this_thread::get_id() << ": " << j << std::endl;
    }

    t.join();

    return 0;
}