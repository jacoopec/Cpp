
|Concetto   |	Problema che risolve |	Elementi principali |
|---|---|---|
|Meta-Object System |	Aggiungere metadati e funzionalità dinamiche al C++ |	Q_OBJECT, moc, QMetaObject
|Property System |	Esporre e ispezionare lo stato degli oggetti |	Q_PROPERTY, property()
|Object Model |	Definire il comportamento degli oggetti Qt |	QObject, eventi, identità
|Object Trees & Ownership |	Gestire gerarchie e durata degli oggetti |	parent(), children(), setParent()
|Signals & Slots |	Comunicare tra oggetti in modo disaccoppiato  |	connect(), emit, signals, slots

# Signal e Slot

se il signal viene emesso nel thread a cui appartiene il receiver, la funzione viene chiamata immediatamente e in modo sincrono.
Se invece la connessione è accodata:
la chiamata viene inserita nella coda degli eventi del thread del receiver.

Quindi l'Event Loop non è necessariamente coinvolto nell'esecuzione di ogni slot


Il meccanismo Signals & Slots consente a oggetti Qt di comunicare senza dipendere direttamente l'uno dall'altro.
Il meccanismo Signal & Slot è uno dei principali strumenti messi a disposizione da Qt per gestire la *comunicazione tra oggetti* attraverso un modello di programmazione a eventi
In Qt, Signals & Slots sono un meccanismo che permette agli oggetti di comunicare tra loro attraverso eventi, senza che debbano conoscere direttamente l'implementazione l'uno dell'altro.
Sono alla base della programmazione event-driven di Qt.
Inoltre, le connessioni possono essere dirette oppure accodate nell'event loop, caratteristica particolarmente utile nella comunicazione tra thread.

In sintesi: Signals & Slots implementano una forma del pattern Observer. Un oggetto comunica che è accaduto qualcosa senza dover sapere quali altri oggetti reagiranno all'evento. Questo permette di sviluppare interfacce grafiche modulari, flessibili e più facili da mantenere.


Permette a un oggetto di notificare un cambiamento o il verificarsi di un evento senza dover conoscere direttamente gli oggetti che reagiranno a tale evento. È un meccanismo riconducibile all'Observer Design Pattern.
- Signal: una notifica emessa da un oggetto quando si verifica un determinato evento.
- Slot: una funzione che viene eseguita in risposta all'emissione di un signal.
- Connect: il metodo che stabilisce il collegamento tra un signal e uno slot.

Con una *connessione diretta*, lo slot viene eseguito immediatamente quando il signal viene emesso. Con una *connessione queued*, invece, la chiamata viene consegnata attraverso il ciclo degli eventi del thread destinatario.

## Creare signal e slot personalizzati
Per dichiarare signal personalizzati, una classe deve *derivare da QObject* (direttamente o indirettamente) e utilizzare la *macro Q_OBJECT*
La macro diventa necessaria quando vuoi definire, ad esempio, segnali personalizzati o proprietà tramite Q_PROPERTY nella tua classe.

In sintesi: il Meta-Object System è l'infrastruttura che permette a Qt di aggiungere al C++ capacità di introspezione, gestione dinamica delle proprietà e comunicazione mediante Signals & Slots. QObject fornisce la base, Q_OBJECT dichiara la partecipazione della classe al sistema e moc genera il codice necessario.


##  Come funziona internamente?
Il meccanismo è implementato attraverso il Meta-Object System di Qt, che estende le funzionalità del C++.

Durante la compilazione, il MOC (Meta-Object Compiler) analizza le classi contenenti la macro Q_OBJECT e genera codice C++ aggiuntivo.

A runtime, Qt mantiene le informazioni relative alle connessioni tra gli oggetti. Quando viene emesso un signal, Qt individua le connessioni associate e invoca gli slot corrispondenti.

Inoltre, Qt rimuove automaticamente le connessioni quando il sender o il receiver viene distrutto.


## Comunicazione sincrona e asincrona
Una caratteristica particolarmente importante è la possibilità di utilizzare signal e slot per comunicare tra thread differenti.

Tipo di connessione	Comportamento
*Qt::DirectConnection*	Lo slot viene eseguito immediatamente nel thread che emette il signal, Il thread emittente prosegue soltanto dopo l'esecuzione dello slot.
*Qt::QueuedConnection*	La chiamata viene accodata nell'event loop del thread del receiver.Il thread A continua la propria esecuzione senza attendere lo slot. Il thread B esegue lo slot quando il suo event loop elabora l'evento.
*Qt::AutoConnection*	       Seleziona automaticamente una delle due modalità. È quella predefinita.
*Qt::BlockingQueuedConnection*	Come la queued connection, ma blocca il thread emittente fino al termine dello slot.


Il meccanismo **Signal & Slot** è uno dei principali strumenti messi a disposizione da Qt per gestire la comunicazione tra oggetti attraverso un modello di programmazione a eventi (event-driven programming).

Creare signal e slot personalizzati
Per dichiarare signal personalizzati, una classe deve derivare da QObject (direttamente o indirettamente) e utilizzare la macro Q_OBJECT.


![alt text](image-3.png)

# Meta-Object System
Il Meta-Object System è un meccanismo di Qt che estende le funzionalità del C++ introducendo la possibilità di ottenere informazioni sulle classi e sugli oggetti durante l'esecuzione del programma (runtime introspection).

È il sistema che permette a Qt di implementare funzionalità come:
- Signals & Slots: comunicazione tra oggetti attraverso eventi.
- Properties: proprietà degli oggetti accessibili dinamicamente.
- Runtime introspection: possibilità di conoscere il tipo e le caratteristiche di un oggetto durante l'esecuzione.
- Dynamic invocation: possibilità di invocare metodi attraverso il sistema di metadati.

Il Meta-Object System si basa su tre elementi:
|Componente |	Funzione |
|QObject  |	Classe base che fornisce le funzionalità del sistema|
|Q_OBJECT |	Macro che abilita la generazione dei metadati per una classe|
|moc |	Meta-Object Compiler, genera il codice C++ necessario|

Il Meta-Object System è un meccanismo che aggiunge al C++ informazioni e funzionalità sugli oggetti disponibili a runtime.

Nel C++ tradizionale, le classi hanno un sistema di tipi prevalentemente statico. Qt introduce strumenti che permettono di interrogare le caratteristiche di un oggetto durante l'esecuzione, accedere alle sue proprietà e comunicare con altri oggetti.

Il sistema si basa su tre elementi:
- *QObject*: classe base che supporta queste funzionalità.
- *Q_OBJECT*: macro che abilita il meta-object system in una classe.
- *moc (Meta-Object Compiler)*: strumento che genera codice C++ aggiuntivo necessario al funzionamento del sistema


#  meta-object compiler
Il C++ standard non riconosce autonomamente i meccanismi di signal e slot di Qt.
Per questo Qt utilizza un programma chiamato moc, che analizza le dichiarazioni delle classi e genera codice C++ aggiuntivo.

# runtime introspection
Una delle funzionalità più interessanti è la possibilità di interrogare un oggetto durante l'esecuzione.

![alt text](image-5.png)


#  QWidget

QWidget è una delle classi fondamentali di Qt Widgets. Rappresenta un componente grafico dell'interfaccia utente, come una finestra, un pannello o un contenitore per altri elementi.

Molti dei componenti che hai già utilizzato, come QPushButton, QLabel e QLineEdit, derivano proprio da QWidget.

![alt text](image-4.png)

Da QObject, QWidget eredita il sistema di eventi, le proprietà, i signal/slot e la gestione degli oggetti parent–child.

Inoltre, introduce funzionalità grafiche:
- Visualizzazione sullo schermo.
- Dimensioni e posizione.
- Gestione di mouse e tastiera.
- Rendering e disegno personalizzato.
- Gestione di layout e widget figli.
- Aspetto grafico tramite Qt Style Sheets.


## Q_OBJECT
La macro Q_OBJECT abilita il supporto al Meta-Object System per la classe. In questo esempio non sarebbe strettamente necessaria, perché utilizziamo un signal Qt già esistente e una lambda, ma diventa utile per definire signal, slot e proprietà personalizzate. Se la mantieni, devi configurare moc, ad esempio con CMAKE_AUTOMOC ON.


#  The Property System
Il Property System permette di dichiarare caratteristiche degli oggetti che Qt può leggere, modificare e ispezionare attraverso un'interfaccia comune.

Nel C++ tradizionale puoi avere:
    int age;


In Qt puoi dichiarare age come proprietà utilizzando Q_PROPERTY.

Q_PROPERTY(int age  READ age  WRITE setAge  NOTIFY ageChanged)

Questo permette di usare il Property System:
person.setProperty("age", 30);
La differenza importante è che setProperty() e property() operano usando il nome della proprietà, senza dover conoscere direttamente i metodi getter e setter.

Questo è particolarmente utile per Qt Designer, introspezione, animazioni e binding delle proprietà nelle interfacce QML.

# Object Model
L'Object Model descrive come Qt organizza e gestisce gli oggetti, estendendo il modello a oggetti standard di C++.

La classe centrale è QObject.

Da essa derivano molte altre classi:

# Identità invece di valore
Un concetto fondamentale: gli oggetti QObject hanno una identità, non sono semplici valori da copiare.
QObject b = a; // ERRORE


Questo non è consentito: Qt disabilita la copia e l'assegnazione di QObject.

Perché? Un oggetto può possedere figli, connessioni signal/slot, proprietà e un nome. Copiarlo lascerebbe ambigua la gestione di queste relazioni.

Perciò, gli oggetti QObject si utilizzano normalmente tramite puntatori o riferimenti:

# Object Trees & Ownership
Questo è uno degli aspetti più importanti per la gestione della memoria in Qt.
Quando un oggetto parent viene distrutto, Qt distrugge automaticamente anche i suoi figli.


#  Come Qt estende il C++ per gestire eventi e operazioni asincrone
Qt è un framework C++ che introduce un'architettura per sviluppare applicazioni event-driven, cioè applicazioni il cui comportamento dipende dagli eventi che si verificano durante l'esecuzione.

Nel C++ tradizionale, il flusso del programma è controllato principalmente dalle chiamate alle funzioni, dai cicli e dalle strutture di controllo. Qt aggiunge un'infrastruttura che permette di:
- Gestire automaticamente gli eventi provenienti dall'utente (mouse, tastiera, finestre).
- Eseguire operazioni asincrone senza bloccare l'interfaccia.
- Comunicare tra oggetti attraverso Signals & Slots.
- Programmare timer e operazioni differite.
- Gestire thread e attività concorrenti.
- Integrare eventi di rete, file descriptor e altre sorgenti di eventi.
La distinzione fondamentale è che Qt non sostituisce il funzionamento del C++, ma introduce un livello di astrazione per gestire eventi, comunicazioni e concorrenza.


Il programma segue un flusso sequenziale e rimane bloccato sulla lettura di std::cin finché non riceve un input.

Un'applicazione grafica, invece, deve essere continuamente pronta a ricevere eventi: l'utente può cliccare pulsanti, ridimensionare finestre, digitare testo o chiudere il programma.

Qt gestisce tutto questo attraverso un Event Loop.
# Event Loop: il cuore di Qt
L'Event Loop è un ciclo che riceve e distribuisce eventi agli oggetti dell'applicazione.

![alt text](image-6.png)

# QThread:
 eseguire attività in un thread separato
Qt fornisce QThread, che permette di gestire thread e integrarli con il sistema degli eventi.

Un approccio comune è creare un oggetto worker derivato da QObject e spostarlo in un thread secondario.

Il worker può essere spostato in un QThread mediante moveToThread(). Una connessione accodata permette quindi di eseguire process() nel thread destinatario.

>Qt permette a ciascun thread di avere il proprio Event Loop, utile anche per timer, socket e comunicazioni asincrone.

## Direct Connection e Queued Connection
Qt supporta diversi tipi di connessione tra signals e slots.

I due più importanti sono:
*Direct Connection*: La funzione destinataria viene chiamata immediatamente, nel thread che emette il segnale.

*Queued Connection*: La funzione destinataria non viene eseguita immediatamente: Qt inserisce la chiamata nella coda degli eventi del thread a cui appartiene il receiver.

**separare la logica applicativa dalla GUI**
ogni connect() definisce una relazione tra un signal e un destinatario. Nel nostro esempio, la prima connessione provoca una modifica dello stato, mentre la seconda permette all'interfaccia di reagire a quella modifica.
connect() non collega genericamente due classi, ma stabilisce una relazione tra uno specifico segnale e una specifica funzione, associati a oggetti.

Inoltre, gli oggetti non devono necessariamente conoscere l'uno l'implementazione dell'altro. Questo meccanismo prende il nome di loose coupling (accoppiamento debole).

*Ereditarietà da QObject*:   Permette alla classe Counter di utilizzare il sistema di oggetti Qt.
*Macro Q_OBJECT*: Abilita i metadati specifici della classe, generati attraverso il Meta-Object Compiler (moc).
*Costruttore con parent*:Permette di assegnare un eventuale oggetto genitore, che può gestire automaticamente la distruzione del contatore.
*Signal personalizzato*:Permette di notificare agli altri oggetti che il valore del contatore è cambiato.
*QObject e il modello Parent–Child*: Quando distruggi parent, Qt distrugge automaticamente anche child1 e child2.

##  QObject e Thread Affinity

Ogni QObject è associato a un thread, generalmente quello in cui viene creato.
Questa associazione è chiamata thread affinity.
>obj.moveToThread(workerThread);
puoi spostare un oggetto senza parent in un altro thread, rispettando le regole di Qt.
Questo è importante per le queued connections: uno slot invocato tramite una connessione accodata viene eseguito nel thread a cui appartiene l'oggetto destinatario, quando il relativo Event Loop elabora la chiamata.

Attenzione: spostare un QObject non significa avviare automaticamente una funzione in parallelo. Inoltre, un oggetto che ha un parent non può essere spostato individualmente con moveToThread().

>QObject non può essere copiato
QObject possiede un'identità, un possibile parent, figli e connessioni. Copiare indiscriminatamente queste relazioni renderebbe ambigua la gestione degli oggetti.

Si utilizzano quindi normalmente puntatori e riferimenti.

QObject è l'infrastruttura attraverso cui Qt organizza gli oggetti e ne gestisce le interazioni. QWidget, QTimer e molte altre classi specializzate si basano su questa infrastruttura comune.


---


#  cosa può fare Qt?
Non solo per la grafica:
È possibile usare soltanto QCoreApplication e QtCore per servizi, programmi console o processi che sfruttano timer, eventi e rete senza finestre.
Qt estende il C++ per costruire applicazioni grafiche basate su eventi.

![alt text](image.png)


## Comunicazione
può comunicare usando  MQTT, CAN ...
interagire con DB 
QML

## Le classi di Qt
 - QCoreApplication
 - QWidget: 
 - QApplication inizializza app grafica e ciclo eventi
 - QtCore 
 - MainWindow: area centrale, supporto menù, toolbar
 - QLayout permettono di avereun comportamento responsive, gli oggetti non sono fissi
- QtNetwork

# Struttura programma C++ con Qt
- main.cpp contiene l'oggetto applicazione e finestra principale.
- mainwindow.cpp implementa:
    - il layout
    - connessioni signal/slot
    - comportamento

#  event loop
Un'applicazione grafica è event-driven, l'event loop gestisce le interazioni.

# meccanismo parent-child 
Tuutti gli oggetti derivano da QObject

Qt Style Sheets usati per personalizzare i widgets, 

# Thread
Non esguire operazioni CPU intensive nel thread GUI perchè questo è legato all'event loop, che deve rimanere libero per gestire input e il ridisegno.

# QML
descrive finestre, elementi, proprietà, binding, transizioni e animazioni.


# The Property System
Il Property System permette di dichiarare caratteristiche degli oggetti che Qt può leggere, modificare e ispezionare attraverso un'interfaccia comune.

In Qt puoi dichiarare age come proprietà utilizzando Q_PROPERTY.


#include <QObject>

class Person : public QObject {
    Q_OBJECT

    Q_PROPERTY(int age
               READ age
               WRITE setAge
               NOTIFY ageChanged)

public:
    explicit Person(QObject *parent = nullptr)
        : QObject(parent) {}

    int age() const { return m_age; }

    void setAge(int value) {
        if (m_age == value)
            return;

        m_age = value;
        emit ageChanged(value);
    }

signals:
    void ageChanged(int newAge);

private:
    int m_age = 0;
};

Elemento	Funzione

Q_PROPERTY	Dichiara una proprietà Qt

READ	Metodo che legge il valore

WRITE	Metodo che modifica il valore

NOTIFY	Segnale emesso quando cambia

RESET	Metodo per ripristinare il valore

MEMBER	Associa direttamente una variabile membro

CONSTANT	Indica che la proprietà non cambia durante la vita dell'oggetto

#  Object Model
L'Object Model descrive come Qt organizza e gestisce gli oggetti, estendendo il modello a oggetti standard di C++

![alt text](image-1.png)

Il modello Qt fornisce funzionalità come eventi, timer, signal/slot, proprietà, gerarchie di oggetti, traduzioni e puntatori protetti (QPointer)

**Identità invece di valore**
Un concetto fondamentale: gli oggetti QObject hanno una identità, non sono semplici valori da copiare.

Perché? Un oggetto può possedere figli, connessioni signal/slot, proprietà e un nome. Copiarlo lascerebbe ambigua la gestione di queste relazioni.

Object Trees & Ownership
Questo è uno degli aspetti più importanti per la gestione della memoria in Qt.

Ogni QObject può avere:
- Un parent (genitore).
- Zero o più children (figli).

Quando un oggetto parent viene distrutto, Qt distrugge automaticamente anche i suoi figli.

Figli distrutti primi dei genitori
A cosa serve?
- Evita molte operazioni manuali di delete.
- Organizza i componenti grafici in gerarchie.
- Associa la durata degli oggetti alla durata del parent.
- Aiuta a costruire finestre e componenti complessi senza perdere il controllo delle risorse.

# Signals & Slots
Il meccanismo Signals & Slots consente a oggetti Qt di comunicare senza dipendere direttamente l'uno dall'altro.
Un signal indica che è successo qualcosa.
Uno slot è una funzione che viene chiamata quando il signal collegato viene emesso.


Quando l'utente clicca il pulsante:
1. QPushButton emette il signal clicked().
2. Qt individua la funzione collegata.
3. Esegue la lambda.
4. La lambda modifica il testo della QLabel.

Non è necessario scrivere un ciclo che controlli ripetutamente se il pulsante è stato premuto.


Concetto	Problema che risolve	Elementi principali
 - Meta-Object System	Aggiungere metadati e funzionalità dinamiche al C++	Q_OBJECT, moc, QMetaObject
 - Property System	Esporre e ispezionare lo stato degli oggetti	Q_PROPERTY, property()
 - Object Model	Definire il comportamento degli oggetti Qt	QObject, eventi, identità
 - Object Trees & Ownership	Gestire gerarchie e durata degli oggetti	parent(), children(), setParent()
 - Signals & Slots	Comunicare tra oggetti in modo disaccoppiato	connect(), emit, signals, slots

La distinzione fondamentale è che questi cinque sistemi non sono indipendenti.
 
QObject costituisce la base del modello a oggetti; Q_OBJECT e moc abilitano la parte riflessiva; Q_PROPERTY espone lo stato; signals e slots permettono la comunicazione; infine la gerarchia parent–child gestisce la proprietà e la durata degli oggetti.

Per sviluppare applicazioni Qt ben strutturate, il modello più utile è separare stato e logica applicativa dagli elementi grafici, collegandoli tramite signals e slots. È proprio questa combinazione a rendere Qt particolarmente adatto alle applicazioni desktop complesse.


#  Architettura: separazione tra GUI, logica e dati; model/view.


Lettore di dati via QSerialPort con grafico aggiornato senza bloccare la GUI.
Client HTTP con QNetworkAccessManager, gestione di errori e stato di caricamento.

# Widgets
QWidget in Qt: cos'è e come si utilizza
QWidget è una delle classi fondamentali di Qt Widgets. Rappresenta un componente grafico dell'interfaccia utente, come una finestra, un pannello o un contenitore per altri elementi.

Molti dei componenti che hai già utilizzato, come QPushButton, QLabel e QLineEdit, derivano proprio da QWidget.
![alt text](image.png)


Da QObject, QWidget eredita il sistema di eventi, le proprietà, i signal/slot e la gestione degli oggetti parent–child.

Inoltre, introduce funzionalità grafiche:
- Visualizzazione sullo schermo.
- Dimensioni e posizione.
- Gestione di mouse e tastiera.
- Rendering e disegno personalizzato.
- Gestione di layout e widget figli.
- Aspetto grafico tramite Qt Style Sheets.

QWidget può essere una finestra o un componente
La distinzione dipende principalmente dalla presenza di un parent.
 
La macro Q_OBJECT abilita il supporto al Meta-Object System per la classe. In questo esempio non sarebbe strettamente necessaria, perché utilizziamo un signal Qt già esistente e una lambda, ma diventa utile per definire signal, slot e proprietà personalizzate. Se la mantieni, devi configurare moc, ad esempio con CMAKE_AUTOMOC ON.

# Signal & Slots
In Qt, Signals & Slots sono un meccanismo che permette agli oggetti di comunicare tra loro attraverso eventi, senza che debbano conoscere direttamente l'implementazione l'uno dell'altro.

Sono alla base della programmazione event-driven di Qt.

Cosa sono Signal e Slot?
- Signal: è un segnale emesso da un oggetto quando si verifica un evento, ad esempio il clic di un pulsante.
- Slot: è una funzione che viene eseguita in risposta a un segnale.
- connect(): collega un signal a uno slot.

![alt text](image-1.png)

 - **signals**: dichiara i segnali che l'oggetto può emettere.
 - **public** slots: dichiara le funzioni che possono essere collegate ai segnali.
 - **emit** indica che viene emesso un segnale.
 - **Q_OBJECT** abilita il Meta-Object System necessario per i signal personalizzati.


# Meta-Object System 
è un meccanismo di Qt che estende le funzionalità del C++ introducendo la possibilità di ottenere informazioni sulle classi e sugli oggetti durante l'esecuzione del programma (runtime introspection).

È il sistema che permette a Qt di implementare funzionalità come:
- Signals & Slots: comunicazione tra oggetti attraverso eventi.
- Properties: proprietà degli oggetti accessibili dinamicamente.
- Runtime introspection: possibilità di conoscere il tipo e le caratteristiche di un oggetto durante l'esecuzione.
- Dynamic invocation: possibilità di invocare metodi attraverso il sistema di metadati.

# Il Meta-Object System si basa su tre elementi:
Componente	Funzione
QObject	Classe base che fornisce le funzionalità del sistema
Q_OBJECT	Macro che abilita la generazione dei metadati per una classe
moc	Meta-Object Compiler, genera il codice C++ necessario

# Meta-Object Compiler
Il C++ standard non riconosce autonomamente i meccanismi di signal e slot di Qt.

Per questo Qt utilizza un programma chiamato moc, che analizza le dichiarazioni delle classi e genera codice C++ aggiuntivo.

#  Q_OBJECT.

La macro diventa necessaria quando vuoi definire, ad esempio, segnali personalizzati o proprietà tramite Q_PROPERTY nella tua classe.

In sintesi: il Meta-Object System è l'infrastruttura che permette a Qt di aggiungere al C++ capacità di introspezione, gestione dinamica delle proprietà e comunicazione mediante Signals & Slots. QObject fornisce la base, Q_OBJECT dichiara la partecipazione della classe al sistema e moc genera il codice necessario.

# event driven
Come Qt estende il C++ per gestire eventi e operazioni asincrone
Qt è un framework C++ che introduce un'architettura per sviluppare applicazioni event-driven, cioè applicazioni il cui comportamento dipende dagli eventi che si verificano durante l'esecuzione.

Nel C++ tradizionale, il flusso del programma è controllato principalmente dalle chiamate alle funzioni, dai cicli e dalle strutture di controllo. Qt aggiunge un'infrastruttura che permette di:

 - Gestire automaticamente gli eventi provenienti dall'utente (mouse, tastiera, finestre).
 - Eseguire operazioni asincrone senza bloccare l'interfaccia.
 - Comunicare tra oggetti attraverso Signals & Slots.
 - Programmare timer e operazioni differite.
 - Gestire thread e attività concorrenti.
 - Integrare eventi di rete, file descriptor e altre sorgenti di eventi.

>>La distinzione fondamentale è che Qt non sostituisce il funzionamento del C++, ma introduce un livello di astrazione per gestire eventi, comunicazioni e concorrenza.

Un'applicazione grafica, invece, deve essere continuamente pronta a ricevere eventi: l'utente può cliccare pulsanti, ridimensionare finestre, digitare testo o chiudere il programma.

Event Loop: il cuore di Qt
L'Event Loop è un ciclo che riceve e distribuisce eventi agli oggetti dell'applicazione.

app.exec();


Questa chiamata avvia l'Event Loop principale. Il programma rimane all'interno del ciclo fino alla terminazione dell'applicazione.

![alt text](image-2.png)

Signals & Slots: il livello di comunicazione
Un widget può trasformare un evento di basso livello in un segnale di livello superiore.

Ad esempio, QPushButton gestisce gli eventi del mouse e può emettere clicked().

#  Come Qt gestisce le operazioni asincrone
Un'operazione asincrona permette di avviare un'attività e ricevere il risultato successivamente, senza attendere necessariamente che termini prima di continuare.


- **Event Loop**: riceve e distribuisce gli eventi dell'applicazione.
- **Signals & Slots**: permettono agli oggetti di reagire e comunicare attraverso connessioni.
- **Asincronia e thread**: permettono di mantenere reattiva l'applicazione durante attese o elaborazioni, ma sono meccanismi distinti.

