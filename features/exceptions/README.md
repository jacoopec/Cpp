Le eccezioni in C++ vengono utilizzate per gestire situazioni anomale che si verificano durante l'esecuzione di un programma, impedendo a una funzione di completare correttamente il proprio compito.

Il loro scopo è separare la normale logica applicativa dalla logica di gestione degli errori, permettendo inoltre di propagare un errore attraverso diversi livelli di chiamate a funzione.

Situazione	Eccezione utilizzabile
Argomento non valido	std::invalid_argument
Impossibilità di aprire un file	std::runtime_error
Accesso fuori dai limiti di un container	std::out_of_range
Fallimento nell'allocazione di memoria	std::bad_alloc
Errore logico	std::logic_error
Errore di comunicazione con un dispositivo	std::system_error
Impossibilità di inizializzare un oggetto	std::runtime_error


Sono particolarmente utili nei costruttori, poiché questi non possono restituire un codice di errore.
Propagazione dell'eccezione attraverso lo stack delle chiamate.

Durante la propagazione avviene lo *stack unwinding*, ovvero vengono distrutti automaticamente gli oggetti locali già completamente costruiti negli scope attraversati.

Questo meccanismo è strettamente legato al principio RAII, che garantisce il rilascio delle risorse anche in presenza di eccezioni.

![alt text](image.png)

Le eccezioni non dovrebbero essere utilizzate per controllare il normale flusso di esecuzione del programma.

# noexcept
Se un'eccezione esce da una funzione dichiarata *noexcept*, viene invocata std::terminate().

È particolarmente importante nei distruttori, nei move constructor e nei move assignment operator.

In sintesi: si utilizzano le eccezioni quando una funzione non può rispettare il proprio contratto e non è in grado di risolvere autonomamente il problema, delegandone la gestione a un livello superiore del programma.