#include <iostream>
#include <memory>

class Sensor {
public:
    Sensor() {
        std::cout << "Sensore creato\n";
    }

    ~Sensor() {
        std::cout << "Sensore distrutto\n";
    }

    void read() {
        std::cout << "Lettura del sensore\n";
    }
};

//utilizzare l'oggetto senza trasferirne la proprietà
void process(Sensor& sensor) {
    sensor.read();
}

int main() {
    std::unique_ptr<Sensor> ptr = std::make_unique<Sensor>();

    ptr->read();

    // auto ptr2 = ptr1;  // Errore di compilazione

    auto ptr2 = std::move(ptr);

    return 0;
}