#include <vector>
#include <string>
#include <iostream>

class Scatola{
        int dimensioni[3];
        int peso;
    public:
        std::string colore;
        Scatola(int dimensioni[3], int peso, std::string colore): peso(peso), colore(colore){
            for(int i = 0; i < 3; i++){
                this->dimensioni[i] = dimensioni[i];
            }
        }
    };
std::ostream& operator<<(std::ostream& os, const Scatola& scatola){
    os << "Scatola di colore: " << scatola.colore << std::endl;
    return os;
}

int main(){
    std::vector<Scatola> s = {};
    int dimensioni[3] = {1,2,3};
    s.push_back(Scatola(dimensioni, 10, "rosso"));
    s.emplace_back(dimensioni, 20, "blu");
    for(auto& scatola : s){
        std::cout << "Scatola di colore: " << scatola.colore << std::endl;
    }
    std::cout << s;
}