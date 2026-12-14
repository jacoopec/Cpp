#include <iostream>
#include <utility>
#include <memory>

int main(){
    auto ptr1 = std::make_unique<int>(42);
    auto ptr2 = std::move(ptr1);
}