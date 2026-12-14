#include <iostream>

template<typename T, typename U>
class MyClass {
    T value;
    U otherValue;
    public:
        MyClass(T v, U o) : value(v), otherValue(o){
            std::cout << "MyClass constructor called with value: " << value << " and other value: " << otherValue << std::endl;
        }
        const T& getValue() const{
            return value;
        }

};

template<typename T>
T maximum(T  a, T b){
    if(a > b){
        return a;
    }
    return b;
}

int main(){
    int a = 5;
    int b = 2;
    std::cout << maximum(a, b) << std::endl;
}