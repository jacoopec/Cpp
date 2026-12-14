#include "functions.h"
#include "Entity.h"
#include <vector>
#include <iostream>
#include <unordered_map>

using IDontknow = std::unordered_map<std::string, int>;
using constIDontknow = IDontknow::const_iterator;


void printVecWithFor(std::vector<int> vec){
    for(int elem : vec){
        std::cout << elem << std::endl;
    }
}

void printWithIter(std::vector<int> vec){
    for(std::vector<int>::iterator it = vec.begin(); it != vec.end(); it++){
        std::cout << *it << std::endl;
    }
}

void printUMap(std::unordered_map<std::string, int>::const_iterator){
    
}

void printUMap2(IDontknow map ){
    for(constIDontknow it = map.begin(); it != map.end(); it++ ){
        auto& key  = it->first;
        auto& value = it->second;
        std::cout << "key: " << key << "value: " << value << std::endl;
    }
}

void printUMap3(IDontknow map ){
    for(auto kv : map ){
        auto& key  = kv.first;
        auto& value = kv.second;
        std::cout << "key: " << key << "value: " << value << std::endl;
    }
}

void printUMap4(IDontknow map ){

    for(auto [key,value] : map ){
        std::cout << "key: " << key << "value: " << value << std::endl;
    }
}

void findName(std::vector<Entity> ent, const char* names){
    for(size_t i; i < ent.size(); i++){
        auto ba = ent.size();
        
        if(ent[i].getName() == names){
            std::cout << "Found " << std::endl;
        }
        else{
            std::cout << " not found";
        }
        
    }
}

int& getNum(){
    static int y = 10;
    return y;
}

//iterators are used to iterate over a collection of element