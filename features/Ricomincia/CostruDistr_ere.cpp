#include <string>
#include <iostream>

class Base{
        int x;
    public:
        virtual void stampaInfo() = 0;
        Base() {
            std::cout << "Base constructor\n";
        }

        ~Base() {
            std::cout << "Base destructor\n";
        }
};

class Derivata:  public Base{
    private:
        std::string nome;
        int eta;
    public:
        Derivata(std::string n, int e) : nome(n), eta(e){}
        void stampaInfo() {
            std::cout << "Nome: " << nome << ", Età: " << eta << std::endl;
        }
        Derivata() {
            std::cout << "Derived constructor\n";
        }

        ~Derivata() {
            std::cout << "Derived destructor\n";
        }
};

int main(){
    Derivata d("Alice", 30);
    d.stampaInfo();
}