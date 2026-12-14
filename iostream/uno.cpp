#include <iostream>


int main(){
    std::string cosa;
    std::string altracosa;
    int number;
    std::cout << "scrivi qualcosa";
    std::cin >> cosa;
    std::cout << "scrivi qualcos'altro";
    std::cin >> altracosa;
    if (std::cin >> number) {
        std::cout << "Numero valido: " << number << '\n';
    } else {
        std::cerr << "Errore: input non valido\n";
    }
    std::cout << "ora pulisco" << std::flush;
}