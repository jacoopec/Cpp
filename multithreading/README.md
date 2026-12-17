La libreria <thread> del C++ permette di creare e gestire thread, cioè flussi di esecuzione indipendenti all'interno dello stesso processo.

---
# std::async
permette di eseguire una funzione in maniera asincrona e di recuperarne il risultato attraverso uno std::future, senza dover gestire esplicitamente la creazione di un thread o utilizzare una std::promise.
---
Un **processo** è un programma in esecuzione, dotato di un proprio spazio di memoria virtuale e delle proprie risorse.

Un **thread** è un'unità di esecuzione all'interno di un processo.

I thread dello stesso processo condividono alcune risorse, ma mantengono separato il proprio stato di esecuzione.

![alt text](image.png)

Il sistema operativo può distribuire i thread su core differenti della CPU, permettendo una vera esecuzione parallela.

**Concorrenza**: più attività progrediscono nello stesso intervallo di tempo, anche alternandosi su un singolo core.

**Parallelismo**: più attività vengono effettivamente eseguite nello stesso istante, su core differenti.

comprendere che creare thread è relativamente semplice, mentre coordinare correttamente l'accesso alle risorse condivise è la vera difficoltà della programmazione concorrente.

- Concorrenza: più attività progrediscono alternandosi o simultaneamente.
- Parallelismo: più attività vengono effettivamente eseguite nello stesso istante.
- Asincronia: un'attività viene avviata senza doverne attendere immediatamente il risultato.


Strumento	Funzione
std::thread	Creazione di un thread
std::jthread	Gestione automatica del join e supporto alla cancellazione cooperativa (C++20)
std::mutex	Accesso esclusivo a una risorsa condivisa
std::lock_guard	Gestione automatica di un mutex tramite RAII
std::atomic	Operazioni atomiche su dati condivisi
std::condition_variable	Sincronizzazione tra thread tramite notifiche
std::async	Avvio di un'attività potenzialmente asincrona
std::future	Accesso al risultato di un'attività
std::promise	Trasmissione di un risultato a un future
std::semaphore	Limitazione degli accessi concorrenti (C++20)

---

 - std::thread offre un'interfaccia relativamente essenziale per creare e gestire un thread. La sincronizzazione e la comunicazione devono essere organizzate utilizzando altri strumenti della libreria standard.

 - QThread aggiunge un'integrazione con l'architettura Qt, specialmente con QObject, signals e slots ed event loop, facilitando la comunicazione asincrona tra componenti.



Non esiste un sistema di signals e slots integrato nella classe std::thread. Se vuoi comunicare il risultato a un altro thread, devi scegliere un meccanismo appropriato, come std::promise, std::future o una variabile condivisa opportunamente sincronizzata.

**std::mutex** protegge un'intera sezione di codice.
Garantisce la mutua esclusione: quando un thread acquisisce il mutex, gli altri thread che tentano di acquisire lo stesso mutex devono attendere che venga rilasciato.
È particolarmente utile quando bisogna proteggere più operazioni o più variabili contemporaneamente.
**std::atomic** garantisce l'atomicità di singole operazioni su una variabile condivisa.
Garantisce che una singola operazione atomica sia indivisibile rispetto agli altri thread, senza acquisire esplicitamente un mutex.


Un **semaforo** (semaphore) è un meccanismo di sincronizzazione che, a differenza di un mutex, permette di controllare l'accesso a una risorsa da parte di un numero limitato di thread contemporaneamente.


Internamente mantiene un contatore che rappresenta il numero di permessi disponibili.
- *acquire()* — decrementa il contatore, bloccando il thread se non ci sono permessi disponibili.
- *release()* — incrementa il contatore, rendendo disponibile un permesso.
- *try_acquire()* — tenta di acquisire un permesso senza bloccarsi.

un semaforo binario è simile a un mutex, ma presenta una differenza fondamentale: un mutex deve essere rilasciato dallo stesso thread che lo ha acquisito, mentre un semaforo può essere rilasciato anche da un altro thread.

- Mutex: proteggere una struttura dati condivisa, ad esempio un std::vector.
- Atomic: aggiornare un contatore o un flag condiviso.
- Semaforo: limitare il numero di connessioni a un database, gestire un pool di risorse oppure sincronizzare produttori e consumatori.
