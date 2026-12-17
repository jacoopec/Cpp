#include <map>
#include <string>
#include <iostream>

int main(){
    std::map<std::string, int> ages;
    
    ages["Mario"] = 25;
    ages["Luca"] = 30;
    
    int age = ages.at("Mario");
    
    for (const auto& [key, value] : ages) {
        std::cout << key << ": " << value << '\n';
    }

}