#include <list>
#include <iostream>

int main(){
    std::list<int> l = {10, 20, 30};
    
    l.push_front(5);
    l.push_back(40);
    l.remove(20);
    std::list<int>::iterator it = l.begin();
    while(it != l.end()){
        std::cout << *it << " ";
        ++it;
    }
}
