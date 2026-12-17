# Strategy Design Pattern
è un design pattern comportamentale (Behavioral Design Pattern) che permette di definire una famiglia di algoritmi, incapsularli in classi separate e renderli intercambiabili, anche durante l'esecuzione del programma.

L'obiettivo è separare il comportamento di un oggetto dalla sua implementazione, evitando che la classe principale debba conoscere i dettagli dei diversi algoritmi.

In C++ viene generalmente implementato attraverso classi astratte, ereditarietà, polimorfismo e composizione.

![alt text](image.png)

Sono presenti tre componenti principali:
- Strategy: classe astratta che definisce l'interfaccia comune degli algoritmi.
- Concrete Strategy: classi concrete che implementano differenti versioni dell'algoritmo.
- Context: classe che contiene e utilizza una strategia, senza conoscerne l'implementazione concreta.


Il concetto fondamentale dello Strategy Pattern è delegare un comportamento a un oggetto esterno intercambiabile, piuttosto che implementarlo direttamente nella classe che lo utilizza.

È uno degli esempi più rappresentativi del principio della programmazione a oggetti Favor composition over inheritance, ovvero preferire la composizione all'ereditarietà per costruire comportamenti flessibili.

---
# Abstract Factory
L'Abstract Factory Design Pattern è un design pattern creazionale (Creational Design Pattern) che permette di creare famiglie di oggetti correlati tra loro senza specificare le loro classi concrete.

L'obiettivo è separare la logica di creazione degli oggetti dalla logica che li utilizza, garantendo che gli oggetti appartenenti alla stessa famiglia siano compatibili tra loro.

In C++ viene implementato attraverso classi astratte, ereditarietà e polimorfismo.

![alt text](image-1.png)

I componenti principali sono:
- *Abstract Product*: interfaccia comune per una tipologia di prodotto.
- *Concrete Product*: implementazione concreta di un prodotto.
- *Abstract Factory*: interfaccia che definisce i metodi di creazione dei prodotti.
- *Concrete Factory*: implementazione della factory che crea una specifica famiglia di prodotti.
- *Client*: utilizza la factory e i prodotti attraverso le loro interfacce astratte.

Il concetto fondamentale dell'Abstract Factory è incapsulare la creazione di intere famiglie di oggetti all'interno di un oggetto factory intercambiabile.

---

# L'Adapter Design Pattern
è un design pattern strutturale (Structural Design Pattern) che permette a classi con interfacce incompatibili di collaborare tra loro, senza modificarne l'implementazione originale.

L'Adapter agisce come un intermediario, traducendo le richieste del client in chiamate compatibili con l'interfaccia di una classe già esistente.

È particolarmente utile quando si devono integrare librerie esterne, SDK di produttori differenti o componenti software legacy.

![alt text](image-2.png)

I componenti principali sono:
- *Client*: utilizza l'interfaccia standard prevista dal software.
- *Target*: interfaccia che il client si aspetta di utilizzare.
- *Adaptee*: classe esistente che presenta un'interfaccia incompatibile.
- *Adapter*: classe che implementa Target e traduce le chiamate verso Adaptee.

---


