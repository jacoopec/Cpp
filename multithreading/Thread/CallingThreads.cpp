#include <thread>
#include <iostream>


// Tipologia	Creazione del thread
// Lambda	std::thread t(lambda, 20);
// Funzione libera	std::thread t(func, 20);
// Metodo statico	std::thread t(&Base::run, 20);
// Functor	std::thread t(b, 20);
// Functor per riferimento	std::thread t(std::ref(b), 20);
// Metodo non statico	std::thread t(&Base::execute, &b, 20);


class Base{
    public:
        void operator()(int x){
            while(x-->0){std::cout << x << std::endl;}
        }
        static void run(int x){
            while(x-->0){std::cout << x << std::endl;}
        }
        void execute(int x) {
            while (x-- > 0) {
                std::cout << x << std::endl;
            }
        }
};

int main(){
    std::thread t([](int x){while(x >0){ std::cout << "x--" << x-- << " x " << x << " --x" << --x << std::endl;}}, 20);
    t.join();
    //-------------------------------
    std::thread t2(&Base::run,  20);
    t2.join();
    // L'oggetto b è un functor, ovvero un oggetto invocabile come una funzione grazie all'overloading di operator().
    Base b;
    int y = 20;
    std::thread t3(b, y);
    t3.join();
    //
    std::thread t4(&Base::operator(), &b, y);
    t4.join();
    //
    Base b2;
    std::thread t5(&Base::execute, &b, 20);
    t5.join();
    system("pause>nul");
}