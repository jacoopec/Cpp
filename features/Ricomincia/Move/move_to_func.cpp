#include <iostream>
#include <memory>


void process(std::unique_ptr<int> ptr ){
    std::cout << "Value: " << *ptr << std::endl;
}

int main(){
    std::unique_ptr<int> ptr1 = std::make_unique<int>(32);
    process(std::move(ptr1));
}

// Quando process() termina, il parametro ptr viene distrutto e libera automaticamente la memoria.