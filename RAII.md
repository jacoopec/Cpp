RAII (Resource Acquisition Is Initialization).

In C++ moderno, quando possibile, si preferiscono oggetti che gestiscono automaticamente la propria memoria, come gli smart ptrs.

RAII è una tecnica di programmazione che permette di gestire automaticamente le risorse (memoria, file, mutex, connessioni) sfruttando il ciclo di vita degli oggetti.
Come funziona?
Il principio è semplice:
1. Costruttore: acquisisce una risorsa quando viene creato l'oggetto.
2. Utilizzo: la risorsa rimane disponibile durante la vita dell'oggetto.
3. Distruttore: rilascia automaticamente la risorsa quando l'oggetto esce dal proprio scope.

RAII è uno dei principi fondamentali del C++ moderno. Collega la durata delle risorse alla durata degli oggetti, rendendo il codice più sicuro e facile da mantenere.

