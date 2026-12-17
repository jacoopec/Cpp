#include <iostream>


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

std::ostream& operator<<(std::ostream& stream, const vector2& v2){
    stream << "x: " << v2.x << "y: " << v2.y;
    return stream;
}

int main() {
    vector2 v1(3,4);
    vector2 v2(4,2);
    vector2 v3 = v1 + v2;
    std::cout << v3 << std::endl;
}