![alt text](image.png)

Il std::mutex garantisce che un solo thread alla volta possa accedere a una sezione critica del codice.
Se un altro thread prova ad acquisire un mutex già occupato, viene bloccato fino al suo rilascio.

Per evitare di dover acquisire e rilasciare manualmente il mutex, C++ mette a disposizione due classi.
-*std::lock_guard*: Acquisisce il mutex nel costruttore e lo rilascia automaticamente nel distruttore, quando esce dallo scope. Si basa sul principio RAII.
-*std::unique_lock*: Funziona in maniera simile a lock_guard, ma offre maggiore flessibilità, permettendo di acquisire e rilasciare il mutex durante la sua esistenza.


Una *std::condition_variable* permette a un thread di sospendere la propria esecuzione in attesa che si verifichi una determinata condizione, evitando il busy waiting.

I suoi tre metodi principali sono:
- wait(): sospende il thread in attesa.
- notify_one(): risveglia uno dei thread in attesa.
- notify_all(): risveglia tutti i thread in attesa.

Il funzionamento di wait() è particolarmente importante:
1. Controlla la condizione specificata dalla lambda.
2. Se la condizione è falsa, rilascia atomicamente il mutex e sospende il thread.
3. Quando viene risvegliato, riacquisisce il mutex.
4. Controlla nuovamente la condizione.
5. Se la condizione è vera, prosegue l'esecuzione.

Il producer acquisisce il mutex, inserisce un elemento, rilascia il mutex e notifica il consumer.

![alt text](image-1.png)

Perché non utilizzare solamente un mutex?
Utilizzando solamente un mutex, il consumer potrebbe controllare continuamente se la coda contiene elementi:
while (true) {
    std::lock_guard<std::mutex> lock(mtx);

    if (!buffer.empty()) {
        // Read element
    }
}


Questo approccio prende il nome di busy waiting e comporta un inutile consumo di risorse della CPU.

- Mutex: garantisce l'accesso esclusivo alla risorsa.
- Lock: gestisce l'acquisizione e il rilascio del mutex.
- Condition variable: permette ai thread di attendere efficientemente il verificarsi di una condizione.
