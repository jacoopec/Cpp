#include <stack>
#include <map>
#include <string>
#include <vector>
#include <unordered_map>
#include <iostream>
#include <stdio.h>

// std::vector<int> retrieveVec(std::vector<std::string[]> uno, std::vector<std::string[]> due){
//     std::vector<int> output;
//     for(int i = 0)
//     return output;
// }


// std::vector<std::string> gettingNamesList(std::vector<std::string> names1,std::vector<std::string> names2){
//     std::vector<std::string> names;
//     for( int i = 0; i < 4; i++){
//         if(names[i])
//     }
//     for( int i = 0; i < 4; i++){
//         if(names[i])
//     }
//     names1.
//     return names;
// }


int main(){
    // std::vector<std::string> names1 = {"io","lui","loro","lei"};
    int x = 0, y = 0;
    FILE *fp = NULL;
    FILE *gnupipe = NULL;
    char *GnuCommands[]  = {"set title \"Demo\"", "plot 'data.tmp'"};
    fp =fopen("data.tmp", "w");
    gnupipe = _popen("gnuplot -persistent", "w");

    for(int i = 0; i< 11; i++){
        fprintf(fp,"%d %d\n", x, y);
        x++; 
        y++;
    }
    for(int i = 0; i < 2; i++){
        fprintf(gnupipe, "%s\n", GnuCommands[i]);
    }
    std::vector<int> names2;
    names2.push_back(4);
    names2.push_back(3);
    names2.push_back(1);
    std::cout << "ioj";
    // std::vector<std::string> names = gettingNamesList(names1, names2); 
    
    std::cin.get();
}