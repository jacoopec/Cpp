#include <iostream>
#include <utility>


class Buffer{
    private:
        int* data;
        size_t size;
    public:
        explicit Buffer(size_t n) : data(new int[n]{}), size(n) {
            std::cout << "Buffer constructor called with size: " << size << std::endl;
        }
        Buffer(const Buffer& other) : data(new int[other.size]), size(other.size) {
            std::copy(other.data, other.data + size, data);
            std::cout << "Buffer copy constructor called with size: " << size << std::endl;
        }
        Buffer(Buffer&& other) noexcept : data(std::exchange(other.data, nullptr)), size(std::exchange(other.size, 0)) {
            std::cout << "Buffer move constructor called with size: " << size << std::endl;
            other.data = nullptr; // Reset the moved-from object
            other.size = 0;
        }
        ~Buffer() {
            delete[] data;
            std::cout << "Buffer destructor called for size: " << size << std::endl;
        }
};