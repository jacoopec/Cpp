#include <iostream>
#include <memory>
#include <vector>

class Sensor {
public:
    virtual double read() const = 0;

    virtual ~Sensor() = default;
};

class TemperatureSensor : public Sensor {
public:
    double read() const override {
        return 25.5;
    }
};

int main(){
    std::vector<std::unique_ptr<TemperatureSensor>> sensors;
    sensors.push_back(std::make_unique<TemperatureSensor>());
}