#include <deque>


int main(){
    std::deque<int> d = {10, 20, 30};
    
    d.push_front(5);
    d.push_back(40);
    
    d.pop_front();
    d.pop_back();
}