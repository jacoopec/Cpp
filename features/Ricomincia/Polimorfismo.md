Polimorfismo statico (compile-time): il compilatore determina quale funzione utilizzare durante la compilazione.

Polimorfismo dinamico (runtime): il metodo da eseguire viene determinato durante l'esecuzione, attraverso le funzioni virtuali.

**virtual**: permette la risoluzione dinamica del metodo.
**override**: indica che il metodo ridefinisce una funzione virtuale della classe base.

senza virtual, il metodo viene selezionato in base al tipo statico del puntatore
Il polimorfismo viene spesso utilizzato insieme alle classi astratte.
Una classe astratta definisce un'interfaccia che le classi derivate devono implementare.

# vtabl
Il polimorfismo dinamico viene comunemente implementato dai compilatori attraverso una virtual table (vtable).

Ogni classe polimorfica dispone normalmente di una tabella contenente riferimenti alle implementazioni delle proprie funzioni virtuali.

Gli oggetti contengono generalmente un puntatore interno chiamato vptr, che permette di individuare la tabella corretta.


In C++, per sfruttare il polimorfismo dinamico, normalmente devi utilizzare un puntatore oppure un riferimento alla classe base.

Vediamo la differenza.
1. Assegnazione per valore: NO polimorfismo dinamico

Sensor s = TemperatureSensor();


Se Sensor è una classe concreta, questa istruzione può compilare, ma si verifica il fenomeno dell'**object slicing**.

Significa che viene copiata soltanto la parte Sensor dell'oggetto TemperatureSensor, perdendo la parte specifica della classe derivata.

Regola fondamentale: il polimorfismo dinamico in C++ funziona attraverso puntatori o riferimenti alla classe base e metodi virtuali.

Se assegni un oggetto derivato a un oggetto base per valore, perdi l'identità del tipo derivato a causa dell'object slicing.

Sensor& s = temp;
crea un riferimento (&) di tipo Sensor a un oggetto TemperatureSensor già esistente.
s non crea un nuovo oggetto.
s fa riferimento allo stesso oggetto temp.
Il tipo statico di s è Sensor, ma il tipo effettivo dell'oggetto è TemperatureSensor

Sensor* p = &temp;  // Puntatore
Sensor& r = temp;   // Riferimento


