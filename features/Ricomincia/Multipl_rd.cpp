#include <iostream>

class Printer {
public:
    void print() {
        std::cout << "Printing\n";
    }
};

class Scanner {
public:
    void scan() {
        std::cout << "Scanning\n";
    }
};

class MultifunctionDevice :
    public Printer,
    public Scanner {
};

int main(){
    MultifunctionDevice mfd;
    mfd.print();
    mfd.scan();
}