Se si copia  un oggetto di una classe che alloca memoria dinamicamenta, 
Buffer a;
Buffer b = a;
Il compilatore può generare automaticamente un copy constructor che copia semplicemente il puntatore data.
Di conseguenza, entrambi gli oggetti puntano alla stessa area di memoria.

Quando a e b vengono distrutti, entrambi tentano di eseguire delete[] sullo stesso indirizzo, provocando undefined behavior, tipicamente un double free.


La Rule of Five (regola dei cinque) è un principio di progettazione del C++ moderno che riguarda la gestione delle risorse e il ciclo di vita degli oggetti.

Stabilisce che, se una classe deve definire manualmente una delle cinque funzioni speciali di gestione delle risorse, probabilmente deve considerare anche le altre quattro

Funzione	                Scopo
Destructor	                Libera le risorse dell'oggetto
Copy constructor	        Costruisce un oggetto copiandone un altro
Copy assignment operator	Copia un oggetto in uno già esistente
Move constructor	        Costruisce un oggetto trasferendo le risorse
Move assignment operator	Trasferisce le risorse a un oggetto già esistente


class Resource {
public:
    ~Resource();                               // 1

    Resource(const Resource& other);          // 2
    Resource& operator=(const Resource& other);// 3

    Resource(Resource&& other) noexcept;      // 4
    Resource& operator=(Resource&& other)
        noexcept;                             // 5
};


Regola	        Significato
Rule of *Three*	 Se definisci **distruttore**, **copy constructor** o **copy assignment**, probabilmente devi considerare tutti e tre
Rule of *Five*	+  **move constructor** e **move assignment**
Rule of *Zero*	Preferisci classi che non richiedono la gestione manuale delle cinque funzioni



È particolarmente importante quando una classe possiede direttamente una risorsa che richiede gestione manuale, per esempio un buffer allocato con new, un file descriptor o una risorsa di sistema.

Non significa necessariamente che tutte e cinque le funzioni debbano essere implementate: alcune possono essere dichiarate = delete per impedire operazioni non appropriate.

Ad esempio, una classe che rappresenta una risorsa esclusiva potrebbe vietare la copia e consentire soltanto il movimento.

In sintesi: la Rule of Five serve a garantire che copia, assegnazione, movimento e distruzione di un oggetto siano coerenti con la proprietà delle risorse.

Nel C++ moderno, la scelta preferibile è spesso seguire la Rule of Zero, delegando la gestione della memoria a std::vector, std::string e smart pointers, e implementando manualmente le cinque funzioni soltanto quando necessario.