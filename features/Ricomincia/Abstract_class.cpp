#include <iostream>
#include <string>
#include <memory>
#include <vector>

class Animal{
    public:
    std::string name;
    std::string breed;
    virtual void  speak() const = 0;
    Animal(std::string n, std::string b) : name{n}, breed{b}{
        std::cout << "Animal constructor called for " << name << std::endl;
    }
    virtual ~Animal(){
        std::cout << "Animal destructor called for " << name << std::endl;
    };
};

class Dog: public Animal{
    bool isTrained;
    public:
    Dog(std::string n, std::string b, bool trained) : Animal{n, b}, isTrained(trained){
        std::cout << "Dog constructor called for " << name << std::endl;
    }
    void speak() const override{
        std::cout << "Woof!" << std::endl;
    }
};

class Cat : public Animal{
    bool isIndoor;
    public:
    Cat(std::string n, std::string b, bool indoor) : Animal{n, b}, isIndoor(indoor){
        std::cout << "Cat constructor called for " << name << std::endl;
    }
    void speak() const override{
        std::cout << "Meow!" << std::endl;
    }
};

int main(){
    // std::vector<Animal> animals;
    // Cat cat1 = Cat("Fluffy", "Persian", true);
    // Dog dog1 = Dog("Buddy", "Golden Retriever", true);
    // {
    //     Cat cat2 = Cat("Whiskers", "Siamese", false);
    //     Dog dog2 = Dog("Max", "Labrador", false);
    // }

    std::vector<Animal*>* animals = new std::vector<Animal*>();
    animals->push_back(new Cat("Fluffy", "Persian", true));
    animals->push_back(new Dog("Buddy", "Golden Retriever", true));
    {
        animals->push_back(new Cat("Whiskers", "Siamese", false));
        animals->push_back(new Dog("Max", "Labrador", false));
    }

    delete animals;

}