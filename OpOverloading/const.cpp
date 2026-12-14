#include <iostream>
//operators are just functions


void printPerson(const person& p);  //occorre dichiararla qui se si vuole usarla dentro allo struct person
//ma non può essere definita qui perchè person non esiste ancora



struct person{
    float age, height;
    person operator+(person& pers) const {
        
        return add(pers);
    }


    person add(person& pers) const{
        pers.age += age;
        pers.height += height;
        return pers;
    }

    bool operator ==(const person& per)const{
        return (age == per.age && height == per.height);
    }

    person(float age, float height){
        person* p=this;
        p->age =age;        //(*this).age = age;
        p->height =height; // (*this).height = height;
        printPerson(p);   //printPerson(this);
    }
    person(float m_age, float m_height)
        : age(m_age), height(m_height) {}
    
};

void printPerson(const person& p){

}


std::ostream& operator<<(std::ostream& stream, person p1){
    stream << "age: " << p1.age << "  height: " << p1.height << std::endl;
}

struct vector2{
    float x,y;

    vector2(int X, int Y)
        : x(X), y(Y) {}

    vector2 add(const vector2& v2) const{
        //return *this + v2;
         return vector2(v2.x + x, v2.y + y);
    }

    vector2 multiply(const vector2& v2) const{
        //return *this + v2;
         return vector2(v2.x * x, v2.y * y);
    }

    vector2 operator+(const vector2& v2) const{
        return add(v2);
    }

    vector2 operator*(const vector2& v2) const{
        return multiply(v2);
    }

    vector2 addb(const vector2& v2) const{
        return *this + v2;
        //return operator+(v2);
    }
    vector2 operator,(const vector2& v2) const{
        return vector2(v2.x + x, v2.y + y);
    }
    
};

    std::ostream& operator<<(std::ostream& stream, const vector2& v2)
    {
        stream << "x: " << v2.x << "y: " << v2.y;
        return stream;
    }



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
    const int MAX = 2;
    int t = 3;
    int u = 4;
    int* ptr = &t;
    const int* cptr = &t;
    std::cout << cptr << std::endl;
    cptr = &u;
    std::cout << cptr << std::endl;  // const è prima o dopo *?
    int* const ptrc = &t;
    std::cout << *ptrc << std::endl;
    *ptrc = u;
    std::cout << *ptrc << std::endl;
    const int* const cptrc = &t;
    //--------------------CLASS------------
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
    vector2 v1(3,4);
    vector2 v2(4,2);
    vector2 v3 = v1 + v2;
    std::cout << v3 << std::endl;
    person p1(3.0,4);
    person p2(4.0,2);
    person p3 = p1 + p2;
    std::cout << p3 << std::endl;
    std::cout << (p1 ==p2) << std::endl;



}