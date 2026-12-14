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

    std::map<std::string, cityRecord> cityMap;
    cityMap["babbiola"] = cityRecord{"babbiola", 1002,3.4,2.4};
    cityMap["Ramiola"] = cityRecord{"Ramiola", 2000,3.4,2.4};
    cityMap["Fornovo"] = cityRecord{"Fornovo", 4000,5.4,2.4};
    cityMap["bo"] = cityRecord{"bo", 1000,0.4,4.4};

    cityRecord& babbiolaData = cityMap["babbiola"];
    babbiolaData.population;
}