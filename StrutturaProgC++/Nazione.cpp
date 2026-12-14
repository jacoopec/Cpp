#include "nazione.h"

Nazione::Nazione(const std::string& nome, const std::string& lingua)
    : nomeN(nome), lingua(lingua) {}

std::string Nazione::getNome() const {
            return nomeN;
        }

std::string Nazione::getLingua() const {
            return lingua;
        }