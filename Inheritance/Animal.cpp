#include <iostream>
class Animal{
    public:
        virtual void drink(){
            std::cout << "Animal drink" << std::endl;
        }
        virtual void eat(){
            std::cout << "Animal eat" << std::endl;
        }
        virtual void sleep(){
            std::cout << "Animal sleep" << std::endl;
        }
        virtual ~Animal(){}
        virtual void sound(){
            std::cout << "Animal sound" << std::endl;
        }

};

class Flyable{
    public:
        virtual void fly() = 0;
};

class Swimmable{
    public:
        virtual void swim() = 0;
};

class Duck: public Animal, public Flyable, public Swimmable{
    private:
        int age;
        std::string name;
    public:
        Duck(int a, const std::string& n) : age(a), name(n) {}
        void  drink() override{
            std::cout << "Duck drink" << std::endl;
        }
        void  eat() override{
            std::cout << "Duck       eat" << std::endl;
        }
        void  sleep() override{
            std::cout << "Duck sleep" << std::endl;
        }
        void  sound() override{
            std::cout << "Quack" << std::endl;
        }
        void fly() override{
            std::cout << "Duck fly" << std::endl;
        }
        void swim() override{
            std::cout << "Duck swim" << std::endl;
        }
};

class Person: public Animal{
    private:
        std::string name;
        Animal* animal;
    public:
        Person(const std::string& n, Animal a) : name(n), animal(&a) {}
        Person() : name(""), animal(nullptr) {}
        void washing(){
            std::cout << "Person washing" << std::endl;
        }
};


class Cat: public Animal{
    private:
        int age;
        std::string name;
    public:
        Cat(int a, const std::string& n) : age(a), name(n) {}
        void  drink() override{
            std::cout << "Cat drink" << std::endl;
        }
        void  eat() override{
            std::cout << "Cat eat" << std::endl;
        }
        void  sleep() override{
            std::cout << "Cat sleep" << std::endl;
        }
        void  sound() override{
            std::cout << "Meow" << std::endl;
        }
};

int main(){
            std::cout << "inheritance" << std::endl;
        Person("Robert", Cat(5,"jerry"));
        Person p;
        Animal a;
        Cat c(3,"wishkrs");
        Animal* p1 = &p;
        Animal* p2 = &c;
        p1->drink();
        p1->eat();
        p1->sleep();
        p.washing();
        p2->drink();
        p2->eat();
        p2->sleep();
        c.sound();
}