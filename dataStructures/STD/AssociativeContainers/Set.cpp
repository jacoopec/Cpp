#include <set>


int main(){
    std::set<int> s = {30, 10, 20, 10};
    
    s.insert(40);
    s.erase(20);
    
    bool exists = s.contains(30); // C++20

}