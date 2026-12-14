// quando una classe base deve essere utilizzata polimorficamente e i suoi oggetti possono essere distrutti attraverso un puntatore alla base, il distruttore deve essere virtuale
// Il problema si presenta quando creiamo un oggetto della classe derivata, ma lo distruggiamo attraverso un puntatore alla classe base.

#include <iostream>
#include <string>

class Animal {
    int age;
public:
    Animal() {
        std::cout << "Animal constructor\n";
    }
    virtual ~Animal() {
        std::cout << "Animal destructor\n";
    }
};

class Dog : public Animal {
    std::string name;
    int*  toys;

public:
    Dog() {
        toys = new int[10]; // Allocazione dinamica di un array di interi
        std::cout << "Dog constructor\n";
    }
    ~Dog() override {
        delete[] toys; // Liberazione della memoria allocata
        std::cout << "Dog destructor\n";
    }
};

int main() {
    Animal* animal = new Dog();
    Dog* doggo = new Dog();
    std::string* str = new std::string("Hello, World!");
    std::cout << sizeof(*animal) << std::endl; // Stampa la dimensione dell'oggetto a cui punta il puntatore
    std::cout << sizeof(*doggo) << std::endl; // Stampa la dimensione dell'oggetto a cui punta il puntatore
    std::cout << sizeof(*str) << std::endl; // Stampa la dimensione dell'oggetto a cui punta il puntatore
    delete animal;  // PROBLEMA!
    delete doggo;
    delete str;
}