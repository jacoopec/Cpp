#include <iostream>
#include <fstream>
#include <string>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

int main() {
    // Apertura del file
    std::ifstream file("config.json");

    if (!file.is_open()) {
        std::cerr << "Errore apertura file\n";
        return 1;
    }

    // Parsing JSON
    json data = json::parse(file);

    // Inizializzazione variabili
    std::string name = data.at("name").get<std::string>();
    int age = data.at("age").get<int>();
    double height = data.at("height").get<double>();
    bool active = data.at("active").get<bool>();

    // Array JSON -> vector C++
    std::vector<std::string> skills =
        data.at("skills").get<std::vector<std::string>>();

    std::cout << name << " " << age << " " << height << '\n';
    std::cin >> active;

    return 0;
}