#include <future>
#include <iostream>
#include <chrono>


int factorial(int n){
    int res = 1;

    for(int i = n; i>1; i--){
        res *= i;
    }
    
    std::this_thread::sleep_for(std::chrono::seconds(1));
    return res;
}

int main(){
    int x;
    std::future<int> f = std::async(factorial, 4);  //create another thread
    std::cout << "Waiting for result..." << std::endl;
    x = f.get(); //the future is used to pass a value from the child to the parent
    std::cout << "Result is " << x << std::endl;
    return 0;
}