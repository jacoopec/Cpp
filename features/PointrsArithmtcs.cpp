#include <iostream>

int main(){
    int* ptrNum = numbers;
    std::cout << "Array" << std::endl;
    std::cout << "Addresses" << std::endl;
    std::cout << "[0]" << "ptrNum"    << "  " << ptrNum     << *(ptrNum+0) << std::endl;
    std::cout << "[1]" << "ptrNum+1"  << "  " << (ptrNum+1) << *(ptrNum+1) << std::endl;
    std::cout << "[2]" << "ptrNum+2"  << "  " << (ptrNum+2) << *(ptrNum+2) << std::endl;
    std::cout << "[0]" << "*(ptrNum+4*((char*)0)) "  << "  " << *(int*)(((char*)ptrNum)) << std::endl;
    std::cout << "[1]" << "*(ptrNum+4*((char*)1)) "  << "  " << *(int*)(((char*)ptrNum+4)) << std::endl;
    std::cout << "size: " << size << std::endl;

}