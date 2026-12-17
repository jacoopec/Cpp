#include <iostream>
#include <string>
#include <memory>
#include <vector>


class PrintName {
    public:
        virtual void getName()=0;
};

class getPen {
    public:
        virtual void pen()=0;
};


class master : public PrintName, getPen
{
    int b;
    protected:
        std::string N_name;
    public:
        master(std::string name) {N_name = name;}
        void teach(int o){return;}
        void getName() override {  //generate the Vtable for this function, so if it is overwritten you can point to the correct function
            std::cout << "Prof" << N_name << std::endl; 
        }
        void pen() override {
            std::cout << "master pen" << std::endl;
        }
        master(){}
        //virtual void learn() = 0;
};


class student1 : public master
{
    int h;
    public:
        student1(int h){this->h = h;}
        student1(std::string name){N_name = name;}
        void getName() override {
            std::cout << "Student1" << N_name << std::endl; 
        }

        void pen() override {
            std::cout << "student1 pen" << std::endl;
        }
        //void learn(int g)override{std::cout << "learn student" << std::endl;}
};


class student2 : public master
{
    int y;
    public:
    student2(int y) {this->y = y;}
    void getName() override {
            std::cout << "Student2" << N_name << std::endl; 
        }
    void pen() override {
            std::cout << "student2 pen" << std::endl;
        }
    //void learn(int g)override{ std::cout << "learn student" << std::endl; return;}
};


void Print(int& t)
{
    return;
}

void Print2(int* t)
{
    return;
}


void Print3(void* ptr, char type)
{
    switch(type)
    {
        case 'i' : ((int*)ptr); break;
        case 'c' : ((char*)ptr); break;
    }
}


void returnMultipleValues(int& first, int& second)
{
    first = 2;
    second = 4;
}


std::ostream& operator << (std::ostream& stream, const int numbers[])
{
    stream << numbers[0] <<", " << numbers[1] <<  std::endl;
    return stream;
}

int main()
{
    char op;
    int u =3;
    int numbers[3];
    numbers[0] = 12;
    numbers[1] = 13;
    numbers[2] = 14;
    int* another = new int[5];
    int size = sizeof(numbers)/sizeof(int);
    std::cout << "Welcome in class" << std::endl;

    master* Piero = new master(" Piero");
    master* Gianni = new master(" Gianni");
    student1* Alberico = new student1(" Alberico");
    master* Propotto = Alberico;
    Piero -> getName();
    Gianni-> getName();
    Alberico-> getName();
    Propotto-> getName();


    //student1 uno(6);
    //student2 due(3);
   // master* primo = &uno;
    //master* secondo = &due;

    //primo->teach(2);
    //secondo->teach(3);
    //Print(u);
    //Print2(&u);
    //std::cout << numbers << std::endl;
    //returnMultipleValues(numbers[0], numbers[1]);
    //std::cout << numbers << std::endl;
    //master* m = new student1(3);
    //m->teach(3);
    

    delete[] another;
    return 0;

}