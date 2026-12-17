#include <iostream>
//operators are just functions

class conster{
    int m_x,m_y;
    mutable int var;
    int* m_z;
    public:

        int getX() const{
            var = 2; //grazie a mutable questo is può fare
            std::cout << m_x << std::endl;
            return m_x;
        }

        int getY() const{
            std::cout << m_y << std::endl;
            return m_y;
        }
        const int* const getZ1() const{
            std::cout << m_z << std::endl;
            return m_z;
        }
        int* const getZ2() const{
            std::cout << m_z << std::endl;
            return m_z;
        }
        const int*  getZ3() const{
            std::cout << m_z << std::endl;
            return m_z;
        }

        conster(int a, int b, int* c)
            : m_x(a), m_y(b), m_z(c) {}

        conster(){}

        conster(const char* name){}

        conster(int g){}

        explicit conster(std::string ji){}
};


void printConster(const conster& c) {
    //c = conster();  non si può fare
}

int main(){
    //--------------------CLASS------------
    int t = 5;
    conster a = conster(2,3,&t);
    int* p = a.getZ2();
    //-----------------mutable with lambdas------

    int x = 6;
    auto f = [=]() mutable
    {
        std::cout << x << std::endl;
    };
    f();
    //----------------implicit conversion/construction
    //explicit indica che il costruttore non può essere chiamato con la conversione implicita
    conster bu = 3;
    conster nr = "ijjo";
    conster nb = (conster)(std::string)"ijjo"; //doppio casting!!
    printConster(34);
    printConster(conster(33));

}