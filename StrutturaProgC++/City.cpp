#include <iostream>
#include "city.h"
  
#define INTEGER inte

double multiply(double,double);
int array[100];
static void Log2()   //this log function is only declared for this translation unit
{return;}

static int y=3; //this variable is only going ot be linked internally inside this translation unit
extern int u;
//a void pointer can point to variables of any data type
//a void pointer can't be dereferenced directly, first we have to cast it iin a specific data type

enum Example: unsigned char
{
    A,B,C =3
};




class city : public nazione{
    public:
        int nBuildings;
        const char* name;
        double xCoord, yCoord;
        std::string m_name;

        enum Altitude
        {
            Mare, Pianura, Collina, Montagna
        };

        const static int bu = 1;
    private:
        double bo;
        Altitude height;
    protected:
        double ni;

    public:
        void SetName(const char* name)
        {
            nomeN = name; 
        }

        void SetLingua(const char* parlato)
        {
            lingua = parlato; 
        }

        std::string getLingua() const
        {
            const city* ci = this;
            return this->lingua;
        }

        const char[] getLingua() const
        {
            city* ci = this;
            return (char[])(this->lingua);
        }

        

        void SetAltitude(Altitude height)
        {
            this.height = height; 
        }

        std::string getName()
        {
            return nomeN;
        }

        city(int nBuildings, const char* name, double xCoord, yCoord,
        std::string m_name, std::string nomeN,
        std::string lingua)
        {
            std::cout << "Create new city" << std::endl;
            city* ci = this;
            (*ci).nBuildings  = nBuildings;
            ci -> name = name;
            this -> xCoord;
            (*this).yCoord = yCoord;


        }

        city()
        {
            std::cout << "city created" << std::endl;
        }

        city(const std::string& name)
            : m_name(name){}

        ~city()
        {
            std::cout << "city distructed" << std::endl;
        }
};


class building 
{
};

class house : public building 
{
};

struct Fish2{
    static int si,ai;
};

int Fish2::si;
int Fish2::ai;

void fillArray(int i)
{
    int number = 0;
    for(; number < i ; number++)
    {
        array[i]= number;
    }
}

void Increment(double j)
{
    j++;
}

void Increment2(double& j)
{
    j++;
}

void Increment(double* j)
{
    (*j)++;
}


int main (){
    Log("enter a number:");
    Log("1. play with variables sizes");
    Log("2. other");
    Log("3. For loop");
    Log("4. Pointers");
    Log("5. Casting");
    Log("6. Buffer");
    Log("7. Fish");
    Log("8. Playing with logs");
    int g;
    std::cin >> g;
    if(g==0)
    {
        Log("Write a number:");
        int i;
        std::cin >> i;
        fillArray(i);

        for(int u=0; u < i; u++)
        {
            if (i % 2 == 0)
                continue;
            else
    
                Log("bau");
            
        }

    }

    else if( g== 1)
    {
        messageQ("booo");
        unsigned int op;
        unsigned char uSignChar;
        char onebyte;
        short twobytes;
        int fourbytes;
        bool onebytea; //there is no way to address single bit, only bytes. that's why
        long also4bytes;
        char useone = 20;
        char usetwo = 'A';
        std::cout <<  "'A': " << usetwo  << std::endl;
        char usethree =65;
        std::cout << "65: " <<  usethree  << std::endl;
        int o = 'e';
        int x = 5;
        bool comparison = x ==5; //this operator is overloaded
        std::cout <<  "o: " << o  << std::endl;
        std::cout << "char(o) " <<  char(o)  << std::endl;
        std::cout <<  "size of short " << sizeof(twobytes) << " byte" << std::endl;
        std::cout <<  "size of char " << sizeof(onebyte)  << " byte" << std::endl;
        std::cout <<  "size of int " << sizeof(fourbytes) << " byte" << std::endl;
        std::cout <<  "size of bool " << sizeof(onebytea)  << " byte" << std::endl;
        std::cout <<  "size of long " << sizeof(also4bytes) << " byte"  << std::endl;
        std::cout << &onebytea  << std::endl;

    }
    else if(g == 4)
    {
        int gu = 3;
        double doublegu = (double)gu;
        void* vptr;
        void* vptr2 = nullptr;
        void* vptr3 = &gu;
        double* vptr4 = (double*)&gu;
        double** vptr5 = &vptr4;
        int& ref = gu;
        Increment(ref);
        Increment(&doublegu);
        Increment(vptr4);
        Increment2(doublegu);
        std::cout << "Size of void ptr: " << sizeof(vptr)  << std::endl;
        std::cout << vptr << std::endl;
        std::cout << "This is the memory address of an int" << vptr3 << std::endl;
        std::cout << "pointer to pointer" << vptr5 << std::endl;
    }
    else if(g == 5)
    {
        int gint = 1;
        int gdo = 3;
        double gu = (double)gdo;
        std::cout << "gint: " << gint  << std::endl;
        std::cout << "gdo: " << gdo << std::endl;
        std::cout << "gu: " << gu << std::endl;
    }
    else if(g == 6)
    {
        char* buffer = new char[1];
        std::cout << "buffer: " << buffer << std::endl;
        std::cout << "Size of buffer: " << sizeof(buffer)  << std::endl;
        //memset(buffer,0,1);
    }
    else if(g == 7)
    {
        Fish fisher = Fish();
        fisher.Move(3,3);
    }
    else if(g == 8)
    {
        Fish fisher = Fish();
        fisher.SetLevel(Fish::LevelWarning);
        fisher.Warn("warn");
        fisher.Error("error");
        fisher.Info("info");
        Fish2 fisher2 = Fish2();
        Fish2::si =2;
        Fish2::ai = 5;
        littleFish fishy = littleFish();
        fishy.caught();

    }
    else if(g == 9)
    {
        Example val = B;
        std::cout << val << std::endl;
    }
    else{
        
        char op;
        std::cin >> op;
        switch(op)
        {
            case 'a' : std::cout << "a"  << std::endl; break;
            case 'b' : std::cout << "b" << std::endl; break;
            case 'c' : std::cout << "c" << std::endl; break;
            case 'd' : std::cout << "d" << std::endl; break;
        }
    }
    
}