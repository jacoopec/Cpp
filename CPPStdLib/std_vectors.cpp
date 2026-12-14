#include <map>
#include <vector>
#include <iostream>
#include <unordered_map>
#include <cstdint>

struct cityRecord{
    std::string name;
    uint64_t population;
    double lat, longit;
};

int main(){
    std::vector<cityRecord> cities;

    cities.emplace_back("Ramiola", 2000,3.4,2.4);
    cities.emplace_back("Fornovo", 4000,5.4,2.4);
    cities.emplace_back("bo", 1000,0.4,4.4);

    for(const auto& city :cities){
        if(city.name == "Ramiola"){
            city.population;
            break;
        }
    }

}