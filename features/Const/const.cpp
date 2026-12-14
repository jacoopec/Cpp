#include <iostream>
//operators are just functions

// const prima del tipo restituito
// Significa che la funzione restituisce un riferimento a un intero costante.
// Il chiamante può leggere il valore, ma non modificarlo attraverso quel riferimento.
// se il tipo restituito fosse semplicemente const int (senza &), il const avrebbe generalmente poca utilità, perché il risultato verrebbe restituito per valore.
// const nei parametri
// Significa che la funzione non può modificare il parametro value attraverso quel riferimento.
// const T& è particolarmente comune quando si passano oggetti di grandi dimensioni, perché evita la copia e impedisce modifiche accidentali.
// const dopo i parametri della funzione
// il metodo non può modificare direttamente lo stato non mutable dell'oggetto su cui viene chiamato.
//è utile per i metodi getters, che dovrebbero solo leggere lo stato dell'oggetto senza modificarlo.

const int& getValue(const int& value) const {
    return value;
}

int main(){
    const int MAX = 2;
    int t = 3;
    int u = 4;
    int* ptr = &t;
    //puntatore a intero costante, non posso modificare il valore puntato ma posso modificare il puntatore stesso
    const int* cptr = &t;
    std::cout << cptr << std::endl;
    cptr = &u;
    std::cout << cptr << std::endl;  // const è prima o dopo *?
    //il puntatore stesso è costante, non posso modificare il puntatore ma posso modificare il valore puntato
    int* const ptrc = &t;
    std::cout << *ptrc << std::endl;
    *ptrc = u;
    std::cout << *ptrc << std::endl;
    const int* const cptrc = &t;

 
}