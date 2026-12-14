std::atomic è una classe template introdotta in C++11, appartenente alla libreria <atomic>, che permette di eseguire operazioni atomiche su variabili condivise tra più thread, evitando le data race senza dover utilizzare esplicitamente un mutex.

Un'operazione atomica è un'operazione indivisibile dal punto di vista degli altri thread: nessun thread può osservarne uno stato intermedio.

Metodo	Descrizione
load()	Legge atomicamente il valore.
store(value)	Scrive atomicamente un valore.
exchange(value)	Sostituisce il valore e restituisce quello precedente.
fetch_add(value)	Incrementa il valore e restituisce quello precedente.
fetch_sub(value)	Decrementa il valore e restituisce quello precedente.
compare_exchange_strong()	Modifica il valore se coincide con quello atteso.
is_lock_free()	Verifica se le operazioni sono implementate senza lock.


Caratteristica	std::atomic	std::mutex
Protezione	Singole operazioni atomiche	Intere sezioni critiche
Prestazioni	Spesso più elevate	Potenzialmente inferiori
Attesa bloccante	Dipende dall'implementazione	Possibile
Utilizzo tipico	Contatori, flag, stati	Strutture dati e operazioni complesse
Rischio di deadlock	Generalmente assente nelle singole operazioni	Presente


>si utilizza std::atomic per sincronizzare singole operazioni su dati condivisi e std::mutex per proteggere intere sezioni critiche, soprattutto quando coinvolgono più operazioni o più variabili.