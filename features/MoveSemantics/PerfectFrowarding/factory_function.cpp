#include <memory>
#include <utility>
#include <string>

class Sensor {
public:
    std::string name;
    int frequency;

    Sensor(std::string n, int f)
        : name(std::move(n)), frequency(f) {}
};

template <typename T, typename... Args>
std::unique_ptr<T> create(Args&&... args) {
    return std::unique_ptr<T>(
        new T(std::forward<Args>(args)...)
    );
}

int main() {
    auto sensor = create<Sensor>("Camera", 60);
}