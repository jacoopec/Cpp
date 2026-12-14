#include <iomanip>
#include <iostream>
#include <sstream>
#include <any>
#include <string>
#include <string_view>
#include <fstream>
#include <iostream>
#include <thread>
#include <mutex>

// Ogni thread possiede un proprio stack, program counter e registri, ma condivide lo spazio di memoria del processo con gli altri thread.

void hello(int id){
    std::cout << "Hello, thread " << id << "!" << std::endl;
}

int main(){
    int id = 1;
    std::thread t(hello, std::ref(id)); // Crea un nuovo thread che esegue la funzione hello con l'argomento 1
    t.join(); // Attende che il thread t finisca l'esecuzione prima di terminare il main
}