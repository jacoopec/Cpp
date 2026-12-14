#ifndef ANIM
#define ANIM

class Animal{
    public:
        virtual void eat();
        virtual void sleep();
        virtual void drink();
        // void washing();
        Animal();
        ~Animal();
};

#endif