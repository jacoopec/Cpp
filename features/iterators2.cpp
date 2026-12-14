#include <iostream> 
#include <vector>
#include <unordered_map>



int main(){
    std::vector<int> values = {1,2,3,4,5,6,7,8,9,10};

    for(int i = 0; i< values.size(); i++){
        std::cout << values[i] << std::endl;
    }

    for (int value : values){
        std::cout << value << std::endl;
    }

    for(std::vector<int>::iterator it = values.begin(); it != values.end(); it++){
        std::cout << *it << std::endl;
    }

    std::unordered_map<std::string, int> map;
    map["Cherno"] = 5;
    map["jciuo"] = 3;

    for (std::unordered_map<std::string, int>::const_iterator it = map.begin(); it != map.end(); it++){
        auto& key =  it ->first;
        auto& value =  it ->second;

        std::cout << key << " = " << value << std::endl;
    }

    for (auto kv : map){
        auto& key   =  kv.first;
        auto& value =  kv.second;
    }

    std::cout << std::endl;

    for(auto [key, value] : map){
        std::cout << key <<" = " << value << std::endl;
    }
}

