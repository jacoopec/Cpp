#pragma once
//#pragma once impedisce che l'header venga incluso più volte nella stessa unità di compilazione.

#include <string>

class Nazione {
    public:
        std::string nomeN;
        std::string lingua;
        virtual void getName()=0;

        Nazione(const std::string& nome, const std::string& lingua);

        std::string getNome() const ;
        std::string getLingua() const ;
};