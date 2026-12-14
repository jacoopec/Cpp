#include <iomanip>
#include <iostream>
#include <sstream>
#include <fstream>
#include <iostream>
#include <thread>
// A differenza di std::thread, std::jthread effettua automaticamente il join() alla distruzione, se necessario, e supporta la cancellazione cooperativa attraverso std::stop_token.
// Attenzione: distruggere un oggetto std::thread ancora joinable() provoca la chiamata a std::terminate().
// Inoltre, std::thread è una classe non copiabile ma spostabile (move-only), poiché rappresenta la proprietà esclusiva di un thread di esecuzione.

void increment(int& x) {
    x++;
}

int main() {
    int value = 10;

    std::jthread t(increment, std::ref(value));
    t.join();

    std::cout << value; // 11
}