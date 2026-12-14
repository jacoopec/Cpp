// una reference (riferimento) è un alias di una variabile già esistente. Permette di accedere e modificare la variabile originale attraverso un altro nome, senza crearne una copia.
// È particolarmente utile quando si passano oggetti di grandi dimensioni a una funzione, evitando il costo della copia.
// Lvalue reference (&): utilizzata tipicamente per riferirsi a oggetti già esistenti.
// Rvalue reference (&&): utilizzata principalmente nelle move semantics e nel perfect forwarding.
// prvalue e xvalue appartengono entrambi alla categoria degli rvalue.

// Passaggio per valore
void passByValue(int value) {
    value++;
}

// Passaggio per l value reference
void passByLValRef(int& value) {
    value++;
}

// Accetta sia lvalue sia rvalue, senza permettere di modificare l'oggetto attraverso il riferimento.
// Passaggio per const lvalue reference
void passByConstLValRef(const int& value) {
    std::cout << value;
}


// Passaggio per rvalue reference
// Accetta solamente rvalue non const. È utilizzato principalmente nelle move semantics, quando è possibile trasferire le risorse di un oggetto anziché copiarle.
void passByRValRef(int&& value) {
    value++;
}

// Attenzione: std::move() non sposta direttamente nulla, ma converte l'espressione in un xvalue, consentendo di utilizzare le operazioni di move.

// Permette di accedere a un oggetto senza copiarlo e senza poterlo modificare attraverso il riferimento.
const int& getValue(const int& value) {
    return value;
}



#include <iostream>
int main(){
    int v = 3;
    const int x = 9;
    int& ref = v; // ref è una reference a v
    //---
    passByValue(v); // v non viene modificato
    passByValue(ref); // v viene modificato attraverso la reference
    //---
    passByLValRef(v); // v viene modificato
    //---
    passByConstLValRef(v);
    passByConstLValRef(x);
    passByConstLValRef(ref);
    passByConstLValRef(5);
    passByConstLValRef(std::move(v)); // std::move(v) è un rvalue, ma può essere passato a una const lvalue reference
    //---
    passByRValRef(5); // 5 è un rvalue, quindi può essere passato a una rvalue reference
    passByRValRef(x+3);
    passByRValRef(std::move(v)); // std::move(v) è un rvalue, quindi può essere passato a una rvalue reference

    //---
    std::cout << " Value of v: " << v << std::endl;
    std::cout << " Value of ref: " << ref << std::endl;
}