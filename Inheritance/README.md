L'ereditarietà (inheritance) in C++ è uno dei principi fondamentali della programmazione orientata agli oggetti (OOP). Permette di definire una nuova classe a partire da una classe già esistente, ereditandone attributi e metodi, aggiungendo nuove funzionalità oppure ridefinendo quelle esistenti.

Permette di utilizzare oggetti di classi differenti attraverso un'interfaccia comune, ottenendo comportamenti diversi in base al tipo effettivo dell'oggetto.
**virtual** indica che un metodo può essere ridefinito dalle classi derivate e che la chiamata può essere risolta dinamicamente.

**override** indica esplicitamente che un metodo sta ridefinendo un metodo virtuale della classe base.

In molti casi vogliamo definire una classe base che rappresenti soltanto un'interfaccia comune.

Possiamo farlo attraverso i metodi virtuali puri:

>>virtual type function_name() = 0

## Tipi di ereditarietà
In C++ esistono tre modalità di ereditarietà:

Membro originale	Ereditarietà public	Ereditarietà protected	Ereditarietà private
public	                 public	protected	private
protected	            protected	protected	private
private             	Inaccessibile	Inaccessibile	Inaccessibile

L'ereditarietà pubblica è quella più comunemente utilizzata per rappresentare una relazione IS-A.

##  Costruttori e distruttori
Quando viene istanziato un oggetto della classe derivata, viene eseguito prima il costruttore della classe base e successivamente quello della classe derivata.
La distruzione dell'oggetto avviene invece nell'ordine inverso: prima viene eseguito il distruttore della classe derivata, poi quello della classe base.

## Ereditarietà e polimorfismo
L'ereditarietà, combinata con le funzioni virtual, permette di implementare il polimorfismo dinamico.


# Ereditarietà multipla
A differenza di altri linguaggi, C++ permette a una classe di ereditare da più classi contemporaneamente.

L'ereditarietà multipla può introdurre ambiguità, come il Diamond Problem, gestibile attraverso *l'ereditarietà virtuale* (virtual inheritance).

Nonostante le reference siano di tipo Animal&, il metodo eseguito dipende dal tipo effettivo dell'oggetto a runtime. Questo meccanismo prende il nome di virtual dispatch.

La keyword override permette al compilatore di verificare che il metodo stia effettivamente ridefinendo un metodo virtuale della classe base.

Il distruttore virtuale consente inoltre di distruggere correttamente un oggetto derivato attraverso un puntatore alla classe base.