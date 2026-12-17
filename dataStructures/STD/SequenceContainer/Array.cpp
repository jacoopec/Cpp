#include <array>




int main(){
    std::array<int, 4> a = {10, 20, 30, 40};
    
    a[0] = 50;
    a.fill(0);

}