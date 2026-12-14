#include "header.h"

int retrieveVal(std::vector<int> vec, int ind){
    int val;
    for(int i = 0; i < 6; i++){
        if(i % 2 == 0){
            if(i == ind){
                val = vec[i];
            }
        } else {
            continue;
        }
    }
    return val;
}
