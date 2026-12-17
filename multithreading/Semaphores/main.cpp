#include <iostream>
#include <thread>
#include <semaphore>
#include <chrono>

std::counting_semaphore<2> sem(2);

void task(int id) {
    sem.acquire();

    std::cout << "Thread " << id << " attivo\n";

    std::this_thread::sleep_for(
        std::chrono::seconds(2)
    );

    sem.release();
}

int main() {
    std::thread t1(task, 1);
    std::thread t2(task, 2);
    std::thread t3(task, 3);

    t1.join();
    t2.join();
    t3.join();
}