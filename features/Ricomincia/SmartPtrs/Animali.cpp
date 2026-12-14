#include <iostream>
#include <string>       
#include <memory>
#include <vector>
class Animal{
    public:
    virtual void  speak() const = 0;
    virtual ~Animal() = default;
};

class Dog : public Animal{
    public:
    void speak() const override {
        std::cout << "Woof!" << std::endl;
        }
        ~Dog() override = default;
};

class Cat: public Animal{
    public:
        void speak() const override {
            std::cout << "Meow!" << std::endl;
        }
        ~Cat() override = default;
};

// Utilizzare l'oggetto senza acquisirne la proprietà:
void useWithoutTransfer(const Animal& animal) {
    animal.speak();
}

// Trasferire la proprietà:
void takeOwnership(std::unique_ptr<Animal> animal) {
    animal->speak();
}

// Condividere la proprietà:
void shareOwnership(std::shared_ptr<Animal> animal) {
    animal->speak();
}

int main(){
    std::vector<std::unique_ptr<Animal>> animals;

    animals.push_back(std::make_unique<Dog>());
    animals.push_back(std::make_unique<Cat>());

    for(const auto& animal: animals){
        animal->speak();
    }

    auto dog = std::make_unique<Dog>();

    useWithoutTransfer(*dog);

    takeOwnership(std::move(dog));

    auto dog2 = std::make_shared<Dog>();
    shareOwnership(dog2);

}