#include <iostream>
#include <string>

class Veicolo{
    private:
        std::string marca;
        std::string modello;
        int anno;
    public:
        Veicolo(std::string m, std::string mod, int a) : marca(m),modello(mod), anno(a) {}
        void stampaInfo() {
            std::cout << "Marca: " << marca << ", Modello: " << modello << ", Anno: " << anno << std::endl;
        }

};

class Motociclo : public Veicolo{
    private:
        int cilindrata;
    public:
        Motociclo(std::string m, std::string mod, int a, int c) : Veicolo(m, mod, a), cilindrata(c) {}
        void stampaInfo() {
            Veicolo::stampaInfo();
            std::cout << "Cilindrata: " << cilindrata << " cc" << std::endl;
        }

};

class Automobile : public Veicolo{
    private:
        int numeroPorte;
    public:
        Automobile(std::string m, std::string mod, int a, int np) : Veicolo(m, mod, a), numeroPorte(np) {}
        void stampaInfo() {
            Veicolo::stampaInfo();
            std::cout << "Numero di porte: " << numeroPorte << std::endl;
        }
};

int main(){
    Motociclo moto("Yamaha",  "MT-07",2021, 689);
    Automobile automobile("Fiat", "Panda", 2020, 5);
    moto.stampaInfo();
    automobile.stampaInfo();
}