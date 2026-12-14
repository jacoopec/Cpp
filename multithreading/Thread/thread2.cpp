#include <thread>
#include <iostream>

static bool s_Finished = false;
static bool s_Finished2 = false;

void DoWork(){  //funzione che svolge quello che vogliamo su un altro thread
    using namespace std::literals::chrono_literals;
    std::cout << "Started thread id=" << std::this_thread::get_id << std::endl;
    while(!s_Finished){
        std::cout <<"work" << std::endl;
        std::this_thread::sleep_for(1s);
    }
}

void DoWork2(){  //funzione che svolge quello che vogliamo su un altro thread
    using namespace std::literals::chrono_literals;
    std::cout << "Started thread id=" << std::this_thread::get_id << std::endl;
    while(!s_Finished2){
        std::cout <<"work2" << std::endl;
        std::this_thread::sleep_for(1s);
    }
}

int main(){
    std::thread worker(DoWork); // the parameter is a function pointer
    //viene eseguito questo altro thread
    std::cin.get();
    s_Finished = true;
    worker.join();  //modo per aspettare che un thread finisca
    //blocca il thread corrente fino a che altro non ha finito
    //on the main thread aspetta the il thread 
    //worker abbia finito l'esecuzione prima di continuare
    //con il  main thread
    std::cin.get(); //non verrà mandata in esecuzione fino a che tutto
    //cio che è nel thread worker non avrà finito
    std::thread worker2(DoWork2);
    std::cin.get();
    s_Finished2 = true;
    worker2.join();//block the current until this other thread is completed
    std::cin.get();
}