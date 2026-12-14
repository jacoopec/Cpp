La libreria <thread> del C++ permette di creare e gestire thread, cioè flussi di esecuzione indipendenti all'interno dello stesso processo.

Un **processo** è un programma in esecuzione, dotato di un proprio spazio di memoria virtuale e delle proprie risorse.

Un **thread** è un'unità di esecuzione all'interno di un processo.

I thread dello stesso processo condividono alcune risorse, ma mantengono separato il proprio stato di esecuzione.

![alt text](image.png)

Il sistema operativo può distribuire i thread su core differenti della CPU, permettendo una vera esecuzione parallela.

**Concorrenza**: più attività progrediscono nello stesso intervallo di tempo, anche alternandosi su un singolo core.

**Parallelismo**: più attività vengono effettivamente eseguite nello stesso istante, su core differenti.

comprendere che creare thread è relativamente semplice, mentre coordinare correttamente l'accesso alle risorse condivise è la vera difficoltà della programmazione concorrente.

---

 - std::thread offre un'interfaccia relativamente essenziale per creare e gestire un thread. La sincronizzazione e la comunicazione devono essere organizzate utilizzando altri strumenti della libreria standard.

 - QThread aggiunge un'integrazione con l'architettura Qt, specialmente con QObject, signals e slots ed event loop, facilitando la comunicazione asincrona tra componenti.



Non esiste un sistema di signals e slots integrato nella classe std::thread. Se vuoi comunicare il risultato a un altro thread, devi scegliere un meccanismo appropriato, come std::promise, std::future o una variabile condivisa opportunamente sincronizzata.