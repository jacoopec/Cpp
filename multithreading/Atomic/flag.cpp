#include <atomic>
#include <thread>


std::atomic<bool> running{true};

// Il thread principale può comunicare al thread secondario di terminare la propria attività senza generare una data race.

void worker() {
    while (running.load()) {
        // Esegui elaborazioni
    }
}

int main() {
    std::thread t(worker);

    // Altre operazioni del main thread

    running.store(false);
    t.join();
}