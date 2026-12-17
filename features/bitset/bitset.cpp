#include <iostream>
#include <bitset>

#define BIT_NUM 4
int main(){
    int a = 0b00111;
    int b = 0b00010;
    //b <<=2;
    int somma = a | b;
    int molt = a & b;
    int shiftl = a <<= 2;
    int shiftr = a >>= 2;
    int invert = ~a;
    int icsor = a^b;
    std::cout << "a               " << std::bitset<BIT_NUM>(a) << std::endl;
    std::cout << "b               " << std::bitset<BIT_NUM>(b) << std::endl;
    std::cout << "moltiplicazione " << std::bitset<BIT_NUM>(molt) << std::endl;
    std::cout << "somma           " <<  std::bitset<BIT_NUM>(somma) << std::endl;
    std::cout << ">>=2            " <<  std::bitset<BIT_NUM>(shiftr) << std::endl;
    std::cout << "<<=2            " <<  std::bitset<BIT_NUM>(shiftl) << std::endl;
    std::cout << "invert          " <<  std::bitset<BIT_NUM>(invert) << std::endl;
    std::cout << "ixor            " <<  std::bitset<BIT_NUM>(icsor) << std::endl;
}