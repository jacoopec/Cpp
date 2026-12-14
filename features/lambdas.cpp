#include <iostream>

// A cosa serve mutable?
// Per impostazione predefinita, una lambda che cattura variabili per valore non può modificare le proprie copie delle variabili catturate.

int main(){
    int x = 6;
    auto f = [=]() mutable{
        std::cout << x << std::endl;
    };
    f();

}