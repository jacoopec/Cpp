std::async è una funzione introdotta in C++11, appartenente alla libreria <future>, che permette di eseguire un'attività potenzialmente asincrona e di recuperarne il risultato in un secondo momento.
std::async permette di eseguire una funzione in maniera asincrona e di recuperarne il risultato attraverso uno std::future, senza dover gestire esplicitamente la creazione di un thread o utilizzare una std::promise.

A differenza di std::thread, offre un livello di astrazione superiore: non è necessario gestire direttamente il thread e viene fornito un oggetto std::future attraverso il quale ottenere il risultato dell'elaborazione.

Politica	                   Comportamento
std::launch::async	    Esegue la funzione in un nuovo thread.
std::launch::deferred	Rimanda l'esecuzione fino alla chiamata di get() o wait(), eseguendola nel thread chiamante.


std::future
L'oggetto restituito da std::async rappresenta un risultato che potrebbe non essere ancora disponibile.

I suoi principali metodi sono:
- get() — attende il risultato, se necessario, e lo restituisce.
- wait() — attende il completamento dell'attività senza recuperare il risultato.
- wait_for() — attende per un intervallo di tempo specificato.
- wait_until() — attende fino a un determinato istante.
- valid() — verifica se il future è associato a uno stato condiviso.
Eventuali eccezioni generate dalla funzione asincrona vengono memorizzate e rilanciate quando viene chiamato get().

**std::async** è particolarmente indicato quando si vuole eseguire una computazione asincrona e recuperarne il risultato.


**std::thread** è più indicato per gestire worker persistenti, come un thread di acquisizione immagini o un producer che alimenta continuamente una coda.



