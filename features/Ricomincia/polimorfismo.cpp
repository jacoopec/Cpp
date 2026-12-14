#include <iostream>

class Base {
public:
    virtual void print() {
        std::cout << "Base\n";
    }
};

class Derived : public Base {
public:
    void print() {
        std::cout << "Derived\n";
    }
};

int main(){
    Base* basePtr = new Derived();
    basePtr->print(); // Output: Base

    delete basePtr;

    Derived temp;

    Base* s = &temp;

    Base& s2 = temp;

    s->print();
    s2.print();
}