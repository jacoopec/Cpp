template <typename T>
void wrapper(T&& value) {
    process(std::forward<T>(value));
}

int main() {
    int x = 10;

    wrapper(x);   // Lvalue
    wrapper(42);  // Rvalue
}