#include <iostream>
//a string is an array of characters

int main() {
    char name[] = "bbbbbb";
    std::cout << name << std::endl;
    name[2] = 'a';
    std::cout << name << std::endl;
    std::string name3 = "cccccc";
    std::string name4 = "eccccc";
    std::string name5 = std::string("cccccc") + "ffff";
    name4 += "dddddd";
    char name2[6] = {'a','b','c'};
    const wchar_t* name7 = L"ffff";
    const char16_t* name8 =  u"rrrrr";
    const char32_t* name9 = U"tttttt";
    std::cout << name2 << std::endl;
    std::cout << name4 << std::endl;
    std::cout << name5 << std::endl;
    std::cout << name4.find("c") << std::endl;
    name[2]= 'a';
    std::cout << name2 << std::endl;

    using namespace std::string_literals;
}