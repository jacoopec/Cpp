#include <iostream>
#include <array>
#include <string>

//function pointer: assign a function to a variable
//functions can be assigned to a variable and can be passed to other functions 
//as parameters
//a function is a simbol that we can call when we want something to happen

void Hello(){
    std::cout << "Hello" << std::endl;
    return;
}

void Message(std::string message){
    std::cout << message << std::endl;
    return;
}

int numero(int y){
    return y;
}

int main(){
    //---------------
    std::array<int, 2> data;
    data[0] = 2;
    data[1] = 3; 
    std::cout << data.size() << std::endl;
    //---------------
    auto fun2 = &Hello; 
    auto fun = Hello; //we're getting the function pointer
    //we're getting the memory address of that function
    //calling the function
    fun();
    fun2();
    //--------------
    std::string ba = "messaggio";
    int(*beg)(int) = numero;
    void(*ma)(std::string);
    void(*mu)();
    int(*mi)(int);

    beg = numero;
    ma = Message;
    mu = Hello;
    mi = numero;
    beg(6);
    ma("jiojo");
    mu();
    mi(9);
    //----------------
    typedef int(*dsfa)(int);
    dsfa babababa = numero;
    babababa(8);
    //----------------
    void(*fun3)(std::string) = Message;
    auto fun4 = Message;
    
}