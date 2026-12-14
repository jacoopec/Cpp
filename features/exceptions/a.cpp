#include <iostream>

int main(){
    try{
        int m = 32;
        int n = 3;
        if( n > m ){
            throw 20;
        }else{
            throw "cjoido";
        }
    } catch(...){
        std::cout << "m can't be less than n.";
    }
}