#ifndef _ENT
#define _ENT

class Entity{
    int x,y;
    const char* name;
    public:
        const char* getName();
        Entity(int, int, const char*);
};
#endif