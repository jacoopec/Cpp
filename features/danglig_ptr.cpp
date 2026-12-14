#include <iostream>

int  main(){
    int* p;
    {
        int y = 5;
        p = &y;
    }
    std::cout << *p;
    //puntatoredangling derefferenziato che produce undefined behaivoiur
    
}