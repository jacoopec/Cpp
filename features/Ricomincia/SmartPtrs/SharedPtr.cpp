#include <iostream>
#include <memory>


class Sensor{
    public:
        Sensor(){
            std::cout << "Sensor constructor\n";
        }

        void print(){
            std::cout << "Sensor print\n";
        }
        ~Sensor(){
            std::cout << "Sensor destructor\n";
        }
};

int main(){
    
    std::shared_ptr<Sensor> sensor1 = std::make_shared<Sensor>();
    
    std::cout << "sensor1 use count: " << sensor1.use_count() << std::endl;
    
    {
        std::shared_ptr<Sensor> sensor2 = sensor1; // shared ownership
        sensor2->print();
        std::cout << "sensor2 use count: " << sensor2.use_count() << std::endl;
        std::cout << "sensor1 use count: " << sensor1.use_count() << std::endl;
    }

    sensor1->print();

    std::cout << "sensor1 use count: " << sensor1.use_count() << std::endl;

    return 0;
}