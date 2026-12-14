#include <iostream>
#include <utility>

void process(int& x) {
    std::cout << "Lvalue\n";
}

void process(int&& x) {
    std::cout << "Rvalue\n";
}

template <typename T>
void wrapper(T&& value) {
    process(std::forward<T>(value));
}

int main() {
    int x = 10;

    wrapper(x);
    wrapper(42);
    wrapper(std::move(x));
}