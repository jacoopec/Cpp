#include <iostream>
#include <vector>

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


int main(){

    person p1(3.0,4);
    person p2(4.0,2);
    person p3 = p1 + p2;
    std::cout << p3 << std::endl;
    std::cout << (p1 ==p2) << std::endl;
}