#include <iostream>

int main(){
    int* another = new int[5];
    another[0] = 1;
    another[1] = 2;
    std::array<int, 5> bo  = {};
    std::cout << bo.size();
    static constexpr int size = 5;
    int ex[size];
    delete[] another;
    std::cout << "another[0]: " << another <<" "<< sizeof(another) << std::endl;
}
