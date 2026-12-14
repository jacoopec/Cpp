#include <iostream>


class Number{
    private:
        int value;

    public:
        explicit Number(int v) : value(v){
            std::cout << "Number constructor called with value: " << value << std::endl;
        }
        Number(const Number& other): value(other.value){
            std::cout << "Number copy constructor called with value: " << value << std::endl;
        }
        Number(Number&& other) noexcept : value(other.value){
            std::cout << "Number move constructor called with value: " << value << std::endl;
            other.value = 0; // Reset the moved-from object
        }
        
}