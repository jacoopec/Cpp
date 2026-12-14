#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include <stdbool.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>
//NULL pointer is generic, it can point to anything.
//fork and exec: fork clona un processo. Avere più processi da 2 benefici.
//cuncurrency:  i processi possono lavorare su cose diversi allo stesso tempo
//isolation: se un processo termina l'altro continua, perchè sono seprati. ANche la memoria è diversa.
//I threads permettono di avere solo la concorrenza, senza isolamento. Il processo è unico.
//threads hanno diverse chiamate allo stack ma sono enllo stesso spazio di memoria. Uno può scrivere nella memoria dell'altro.
//questo facilita la comunicazione.
//pthreads_create richiede un puntatore al codice da eseguire(puntatore alla funzione da eseguire)
//race condition, due threads si contendono una risorsa, il risultato è incerto
//operazione atomica, non può essere interrotta.
//perchè due threads possano essere eseguiti in parallelo occorre avere più cores

#define counter 1000000L
uint32_t counter = 0;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void* uno(void* p){
    for(uint32_t i = 0; i < BIG; i++{
        pthread_mutex_lock(&lock);
        counter++;
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

void due(){
    int counter = 0;
    for(uint32_t i = 0; i < BIG; i++{
        pthread_mutex_lock(&lock);
        counter++;
        pthread_mutex_unlock(&lock);
    }
    return;
}

int main(){
    int* p;
    pthread_t newThread;
    int v = 3;
    pthread_create(&newThread, NULL,uno, &v);
    due();
    pthread_join(newThread, (void*)&p);
    printf("thread returns: %i", *p);
}