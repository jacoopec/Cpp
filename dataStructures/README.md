I container della libreria standard di C++ sono classi template che permettono di memorizzare, organizzare e manipolare collezioni di oggetti. Fanno parte della STL (Standard Template Library), insieme agli algoritmi, agli iteratori e ai function object.

A differenza degli array tradizionali, molti container gestiscono automaticamente l'allocazione e la deallocazione della memoria, seguendo il principio RAII.

![alt text](image.png)

# Sequence containers
Memorizzano gli elementi secondo un ordine sequenziale, determinato dalla loro posizione nel container.
## std::vector
È un array dinamico, i cui elementi sono memorizzati in locazioni di memoria contigue. È generalmente il container da utilizzare come prima scelta.
- Accesso tramite indice: O(1).
- Inserimento in fondo: O(1) ammortizzato.
- Inserimento o rimozione in mezzo: O(n).
- Ottima località di memoria e utilizzo della cache.
- Ridimensionamento dinamico.

## std::array
È un array di dimensione fissa, stabilita a compile time. Aggiunge agli array tradizionali un'interfaccia compatibile con la STL.
Non permette di aggiungere o rimuovere elementi. Non richiede un'allocazione dinamica propria per memorizzarli.

##  std::list
È una lista doppiamente concatenata. Gli elementi non sono necessariamente contigui in memoria e ogni nodo contiene collegamenti al precedente e al successivo.
L'inserimento e la rimozione sono O(1) quando si dispone già dell'iteratore alla posizione interessata. Non supporta l'accesso tramite indice e ha una località di memoria generalmente peggiore rispetto a vector

## std::forward_list
È una lista semplicemente concatenata. Ogni nodo contiene solamente un collegamento all'elemento successivo.

## std::deque
La double-ended queue permette inserimenti e rimozioni efficienti sia all'inizio sia alla fine del container.

# Associative containers

Organizzano gli elementi attraverso delle chiavi ordinate. Sono generalmente implementati mediante alberi binari di ricerca bilanciati, come i Red-Black Tree.

Le principali operazioni di ricerca, inserimento e rimozione hanno generalmente complessità O(log n).
## std::set
Memorizza elementi univoci e ordinati.

## std::map
Memorizza coppie chiave-valore, con chiavi univoche e ordinate.


# Unordered associative containers
Sono container associativi basati su hash table anziché su alberi ordinati.

Una funzione hash permette di determinare il bucket in cui cercare o inserire un elemento a partire dalla sua chiave.

![alt text](image-1.png)

La ricerca, l'inserimento e la rimozione per chiave hanno complessità media O(1), ma nel caso peggiore possono arrivare a O(n).
## std::unordered_map
Associa chiavi univoche a valori, senza mantenere un ordine.


# Gli iteratori
Gli iteratori permettono di attraversare gli elementi di un container attraverso un'interfaccia comune, indipendentemente dalla sua implementazione interna.
