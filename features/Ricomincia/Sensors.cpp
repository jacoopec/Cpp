#include <iostream>
#include <memory>
#include <vector>

class Sensor {
public:
    virtual void read() const = 0;

    virtual ~Sensor() = default;
};

class TemperatureSensor : public Sensor {
public:
    void read() const override {
        std::cout << "Reading temperature\n";
    }
};

class PressureSensor : public Sensor {
public:
    void read() const override {
        std::cout << "Reading pressure\n";
    }
};




int main() {
    std::vector<std::unique_ptr<Sensor>> sensors;

    sensors.push_back(
        std::make_unique<TemperatureSensor>()
    );

    sensors.push_back(
        std::make_unique<PressureSensor>()
    );

    for (const auto& sensor : sensors) {
        sensor->read();
    }
}