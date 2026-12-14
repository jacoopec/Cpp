# 1. Preprocessing
Handles #include, #define, and conditional compilation (#ifdef)
Literally copies the content of .h or .hpp files into your .cpp where #include is used
No code is compiled yet, just text substitution

# 2. Compilation
Each .cpp file is compiled individually into an object file (.o or .obj)
The compiler checks syntax, generates machine code, and stores it in an intermediate format

# 3. Linking
The linker takes all .o files and combines them into a single executable
It resolves function references across files 



How #include Works
When you write:

#include "NeuralNetwork.h"
You’re saying:

"Take everything inside that header file and paste it here before compiling."

This is why you usually:

Put function declarations (prototypes) and class interfaces in .h

Put actual function definitions in .cpp

💡 Best Practices
Include headers only when necessary (to reduce compile time)

Use include guards or #pragma once to prevent double inclusion:

#ifndef NEURALNETWORK_H
#define NEURALNETWORK_H
...
#endif
Separate interface (.h/.hpp) and implementation (.cpp)

Edit
g++ -c main.cpp             # compiles to main.o
g++ -c NeuralNetwork.cpp    # compiles to NeuralNetwork.o
g++ -o my_program main.o NeuralNetwork.o  # links them into executable
Or in one line:


g++ main.cpp NeuralNetwork.cpp -o my_program