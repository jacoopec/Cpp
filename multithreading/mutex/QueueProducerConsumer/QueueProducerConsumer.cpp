// - The worker thread inserts elements into a std::queue.
// - The main thread reads and removes elements.
// - A std::mutex protects the shared queue.
// - A std::condition_variable allows the main thread to wait until data is available, without busy waiting.

#include <iostream>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <chrono>

struct data {
    int value;
    data(int v) : value(v) {}
    friend std::ostream& operator<<(std::ostream& os, const data& d) {
        os << "Data value: " << d.value;
        return os;
    }
};
std::queue<data> buffer;
std::mutex mtx;
std::condition_variable cv;



void producer() {
    for (int i = 0; i < 10; i++) {
        {
            std::lock_guard<std::mutex> lock(mtx);
            buffer.push(data(i));
        }

        cv.notify_one();

        std::this_thread::sleep_for(
            std::chrono::milliseconds(500)
        );
    }
}

int main() {
    std::thread t(producer);

    for (int i = 0; i < 12; i++) {
        std::unique_lock<std::mutex> lock(mtx);

        cv.wait(lock, [] {
            std::cout << "empty buffer" << std::endl;
            return !buffer.empty();
        });

        data value = buffer.front();
        buffer.pop();

        lock.unlock();

        std::cout << "Received: " << value << std::endl;
    }
    
    t.join();

    return 0;
}