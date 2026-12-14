#include <iostream>
#include <ostream>
#include <fstream>
#include <map>
#include <unordered_map>
//it is an hash map. 
#include <vector>
#include <string>
#include "functions.h"
#include "Entity.h"

struct recording{
    std::string pop;
    uint64_t num;
    double bo;
};

//ctrl + 0
int main (){
    /*
    std::ofstream writingFile;
    writingFile.open ("example.txt");
    writingFile << "Writing this to a file.\n";
    writingFile.close();
    */          
    std::map<std::string, recording> pagesMap;

    std::vector<recording> pages;

    pagesMap["aaaa"] = recording{"aaaa", 34, 34.48};
    pagesMap["bbbb"] = recording{"bbbb", 23, 32.34};
    pagesMap["cccc"] = recording{"cccc", 38, 34.56};
    pagesMap["dddd"] = recording{"dddd", 23, 53.34};
    pagesMap["eeee"] = recording{"eeee", 98, 52.72};

    recording& aaaa = pagesMap["aaaa"];
    std::cout << aaaa.bo << std::endl;
    std::cout << aaaa.num << std::endl;
    std::cout << aaaa.pop << std::endl;

    //-------R L values
    getNum() = 2;
    //---------------------------------------

    std::unordered_map<std::string, int> umap;
    umap["formaggio"] = 3;
    umap["caciotta"] = 5;
    umap["panzerotto"] = 7;

    std::vector<int> val={1,2,3,4,5};
    //iterators
    printVecWithFor(val);
    printWithIter(val);
    
    printUMap2(umap);
    printUMap3(umap);
    printUMap4(umap);

    //-----------------
    std::vector<Entity> list;
    Entity uno = Entity(1,2,"jiosj");
    Entity due = Entity(32,4,"ebrves");
    Entity tre = Entity(34,64,"dvsfv");
    list.push_back(uno);
    list.push_back(due);
    list.push_back(tre);
    findName(list, "dvsfv");

}


//MAPS for retriving specific element from a vector