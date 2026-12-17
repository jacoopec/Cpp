#include <iostream>
//operators are just functions


class MyClass {
public:
    const int& getValue(const int& value) const {
        return value;
    }
};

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