#include <iostream>
void Log(const char* message)
{
    std::cout << message << std::endl;
}
// const char* allows the function to read the supplied string without modifying its characters.
// a pointer to a constant character (char).
// It is commonly used to represent C-style strings, which are sequences of characters
// terminated by a null character ('\0').
// const char* is useful because it allows you to access a sequence of characters without 
// copying it, while preventing modifications through that pointer.
// It avoids copying string
// 