#include <iostream>
#include <vector>
#include <string>

int main() {
    std::vector<std::string> cities = {
        "Roma", "Milano", "Bologna"
    };

    for (const auto& city : cities) {
        std::cout << city << '\n';
    }

    return 0;
}


//const auto& è una scelta molto comune nel C++ moderno perché permette di leggere gli elementi di un contenitore senza copiarli e senza rischiare di modificarli accidentalmente.