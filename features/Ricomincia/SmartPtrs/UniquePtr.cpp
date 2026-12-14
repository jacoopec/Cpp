#include <iostream>
#include <memory>

// Un unique_ptr non può essere copiato, perché la proprietà dell'oggetto è esclusiva.
// Può però essere trasferita con move, che trasferisce la proprietà dell'oggetto da un unique_ptr a un altro.

class Sensor {
public:
    void read() {
        std::cout << "Reading sensor\n";
    }

    ~Sensor() {
        std::cout << "Sensor destroyed\n";
    }
};

int main() {
    auto sensor = std::make_unique<Sensor>();
    auto sensor2 = sensor;
    sensor->read();
}