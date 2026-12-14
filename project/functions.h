#ifndef _FUNCS
#define _FUNCS
#include <vector>
#include <unordered_map>
#include <string>
#include "Entity.h"


using IDontknow = std::unordered_map<std::string, int>;

void printVecWithFor(std::vector<int>);
void printWithIter(std::vector<int>);
void printUMap2(IDontknow );
void printUMap3(IDontknow );
void printUMap4(IDontknow );
void findName(std::vector<Entity>, const char*);
int& getNum();


#endif