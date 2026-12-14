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

int main() {
    auto ptr1 = std::make_shared<Sensor>();

    std::shared_ptr<Sensor> ptr2 = ptr1;

    ptr1->read();
    ptr2->read();

    std::cout << ptr1.use_count() << "\n";

    ptr1.reset();

    std::cout << ptr2.use_count() << "\n";

    return 0;
}