#include <algorithm>
#include <cstddef>
#include <utility>

class Resource {
    int*  data = nullptr;
    std::size_t size = 0;


public:

    explicit Resource(std::size_t n) : data(new int[n]{}), size(n){}
    ~Resource(){
        delete data;
    };                               // 1

    Resource(const Resource& other) : Resource(other.size){
        std::copy(other.data, other.data+size, data);
    };          // 2

    Resource& operator=(const Resource& other){

    }

    Resource(Resource&& other) noexcept
        : data(std::exchange(other.data, nullptr)),
          size(std::exchange(other.size, 0)) {}

    Resource& operator=(Resource&& other) noexcept {
        if (this != &other) {
            delete[] data;

            data = std::exchange(other.data, nullptr);
            size = std::exchange(other.size, 0);
        }

        return *this;
    }

    void swap(Resource& other) noexcept {
        std::swap(data, other.data);
        std::swap(size, other.size);
    }                          // 5
};


int main(){
    Resource a(100);
    Resource b = a;             // Copy constructor

    Resource c(50);
    c = a;                    // Copy assignment

    Resource d = std::move(a);  // Move constructor

    Resource e(20);
    e = std::move(b);         // Move assignment
}
