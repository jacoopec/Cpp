#include <iostream>
#include <cstdint>

int  main(){
    std::cout << "sizeof(char) " << sizeof(char) << std::endl;
    std::cout << "sizeof(char*) " << sizeof(char*) << std::endl;
    std::cout << "sizeof(short) " << sizeof(short) << std::endl;
    std::cout << "sizeof(short*) " << sizeof(short*) << std::endl;
    std::cout << "sizeof(int) " << sizeof(int) << std::endl;
    std::cout << "sizeof(int*) " << sizeof(int*) << std::endl;
    std::cout << "sizeof(long) " << sizeof(long) << std::endl;
    std::cout << "sizeof(long*) " << sizeof(long*) << std::endl;
    std::cout << "sizeof(float) " << sizeof(float) << std::endl;
    std::cout << "sizeof(float*) " << sizeof(float*) << std::endl;
    std::cout << "sizeof(double) " << sizeof(double) << std::endl;
    std::cout << "sizeof(double*) " << sizeof(double*) << std::endl;
    uint64_t a = 0b0000000000000000000000000000000000000000000000000000000000011111;
    std::cout << "sizeof(uint64_t) " << sizeof(uint64_t) << std::endl;
    return 0;
}