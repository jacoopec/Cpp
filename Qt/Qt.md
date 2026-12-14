Il meccanismo **Signal & Slot** è uno dei principali strumenti messi a disposizione da Qt per gestire la comunicazione tra oggetti attraverso un modello di programmazione a eventi (event-driven programming).

Creare signal e slot personalizzati
Per dichiarare signal personalizzati, una classe deve derivare da QObject (direttamente o indirettamente) e utilizzare la macro Q_OBJECT.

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

