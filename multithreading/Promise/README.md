std::promise è una classe template introdotta in C++11, appartenente alla libreria <future>, che permette a un thread di comunicare un risultato o un'eccezione a un altro thread.


Viene utilizzata insieme a std::future attraverso uno stato condiviso (shared state):
- *std::promise* rappresenta il produttore del risultato.
- *std::future* rappresenta il consumatore del risultato.

![alt text](image.png)

Il funzionamento è il seguente:
1. Il thread principale crea un oggetto std::promise.
2. Attraverso get_future() ottiene il future associato.
3. Trasferisce la promise al thread secondario tramite std::move().
4. Il thread secondario esegue il calcolo e comunica il risultato attraverso set_value().
5. Il thread principale recupera il risultato attraverso f.get(), bloccandosi se questo non è ancora disponibile.
std::promise non è copiabile, ma è spostabile (move-only).

Importante: una promise può comunicare un solo risultato (o un'eccezione) per stato condiviso. Non è quindi adatta alla trasmissione continua di dati tra thread.

In sintesi, std::thread permette di eseguire un'attività, std::promise permette di comunicarne il risultato e std::future permette di riceverlo. std::async automatizza gran parte di questo meccanismo.