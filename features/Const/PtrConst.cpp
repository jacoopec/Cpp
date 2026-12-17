#include <iostream>

int  main(){
    const int MAX = 2;
    int t = 3;
    int u = 4;
    int* ptr = &t;
    const int* cptr = &t;
    std::cout << cptr << std::endl;
    cptr = &u;
    std::cout << cptr << std::endl;  // const è prima o dopo *?
    int* const ptrc = &t;
    std::cout << *ptrc << std::endl;
    *ptrc = u;
    std::cout << *ptrc << std::endl;
    const int* const cptrc = &t;

}