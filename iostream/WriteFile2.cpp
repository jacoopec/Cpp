#include <iostream>
#include <fstream>
//input only alphabetic chars or spaces. If anything else is encountered it will be rejected.

int main(){
    std::ofstream outf;
    outf.open("file5.txt", std::ofstream::app);
    if(outf.fail()){
        std::cout << "Error opening the file." << std::endl;
        return -1;
    }
    outf << "Content "  << std::endl;
    std::cout << outf.tellp() << std::endl;
    outf.close();
    return 0;
}