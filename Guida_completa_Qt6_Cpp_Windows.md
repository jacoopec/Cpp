# Guida completa a Qt 6 con C++ — Windows, MinGW e CMake

> **Contesto:** Qt 6.12, Windows, compilatore MinGW. La guida tratta soprattutto le applicazioni desktop in C++, ma introduce anche Qt Quick/QML, i moduli principali, gli strumenti, la compilazione e il deployment.

## Indice

1. [Cos'è Qt e come si usa](#1-cosè-qt-e-come-si-usa)
2. [Architettura e tipi di applicazione](#2-architettura-e-tipi-di-applicazione)
3. [I moduli Qt](#3-i-moduli-qt)
4. [Struttura di un progetto C++](#4-struttura-di-un-progetto-c)
5. [Un'applicazione Qt Widgets completa](#5-unapplicazione-qt-widgets-completa)
6. [Event loop, eventi, signal e slot](#6-event-loop-eventi-signal-e-slot)
7. [Gestione della memoria e ownership](#7-gestione-della-memoria-e-ownership)
8. [Layout, widget e interfacce](#8-layout-widget-e-interfacce)
9. [Qt Designer, risorse, stile e traduzioni](#9-qt-designer-risorse-stile-e-traduzioni)
10. [Thread e operazioni lunghe](#10-thread-e-operazioni-lunghe)
11. [File, JSON, rete e database](#11-file-json-rete-e-database)
12. [Qt Quick e QML](#12-qt-quick-e-qml)
13. [Compilazione con CMake e Makefile](#13-compilazione-con-cmake-e-makefile)
14. [DLL, plugin e distribuzione su Windows](#14-dll-plugin-e-distribuzione-su-windows)
15. [Debug ed errori comuni](#15-debug-ed-errori-comuni)
16. [Percorso di studio e riferimenti](#16-percorso-di-studio-e-riferimenti)

---

## 1. Cos'è Qt e come si usa

**Qt è un framework di sviluppo multipiattaforma** basato principalmente su C++. Non è soltanto una libreria per creare finestre: comprende classi per stringhe, contenitori, file, elaborazione di eventi, grafica, rete, database, multimedia, comunicazione con dispositivi, test e altro.

I suoi componenti sono:

- **Librerie/moduli**: per esempio `Qt6Core`, `Qt6Gui`, `Qt6Widgets`.
- **Strumenti di sviluppo**: Qt Creator, Qt Widgets Designer, `moc`, `uic`, `rcc`, `windeployqt`.
- **Build system**: preferibilmente **CMake**; è possibile utilizzare anche Makefile, ma i progetti con molte classi Qt diventano più laboriosi da configurare a mano.

Qt non sostituisce C++: il codice applicativo resta C++, arricchito da classi e convenzioni Qt.

### Terminologia

| Termine | Significato |
|---|---|
| **Widget** | Elemento visuale classico, come pulsante, campo di testo o finestra. |
| **Event loop** | Ciclo che riceve e smista eventi (click, timer, ridisegno, rete…). |
| **Signal** | Notifica emessa da un oggetto al verificarsi di un evento o cambiamento. |
| **Slot** | Funzione richiamabile in risposta a un signal (anche una normale funzione compatibile o lambda). |
| **QObject** | Classe base di moltissimi oggetti Qt; abilita gerarchia parent/child, signal/slot e altro. |
| **MOC** | Meta-Object Compiler: genera codice ausiliario per le classi che lo richiedono, ad esempio quelle con `Q_OBJECT`. |
| **QML** | Linguaggio dichiarativo per costruire interfacce con Qt Quick. |

## 2. Architettura e tipi di applicazione

Qt offre due approcci importanti per le GUI:

### Qt Widgets

- Componenti grafici tradizionali implementati principalmente in C++.
- Ideale per strumenti desktop, editor, pannelli di configurazione, utility e interfacce con controlli classici.
- Classi tipiche: `QApplication`, `QWidget`, `QMainWindow`, `QPushButton`, `QLabel`, `QLineEdit`.
- Molto utile per apprendere direttamente il collegamento tra oggetti C++ ed eventi.

### Qt Quick + QML

- Interfacce dichiarative, animazioni, componenti personalizzati e UI dinamiche.
- Tipico per prodotti nuovi con UI ricche, touch screen, embedded e applicazioni multipiattaforma.
- La logica ad alte prestazioni può comunque essere scritta in C++ e resa accessibile a QML.

**Scelta pratica:** per imparare a costruire una finestra C++ partendo da zero, inizia da **Qt Widgets**. Per nuovi progetti dall'interfaccia fortemente personalizzata, valuta **Qt Quick** (approccio consigliato dalla documentazione introduttiva Qt per nuove UI).
 
### Applicazioni senza interfaccia

È possibile usare soltanto `QCoreApplication` e `QtCore` per servizi, programmi console o processi che sfruttano timer, eventi e rete senza finestre.

## 3. I moduli Qt

Qt è organizzato in moduli. **Non devi collegare tutte le librerie**: aggiungi soltanto quelle richieste dal tuo programma. Alcuni componenti sono Essentials, altri add-on; la disponibilità concreta dipende dai componenti installati e dalla piattaforma.

| Modulo | Cosa offre | Classi / casi d'uso | Target CMake |
|---|---|---|---|
| **Qt Core** | Oggetti base, stringhe, date, file, timer, thread, JSON | `QObject`, `QString`, `QFile`, `QTimer`, `QJsonDocument`, `QThread` | `Qt6::Core` |
| **Qt GUI** | Supporto grafico di base, immagini, font, input, disegno | `QImage`, `QPixmap`, `QPainter`, `QFont`, `QGuiApplication` | `Qt6::Gui` |
| **Qt Widgets** | Finestre e controlli desktop | `QApplication`, `QWidget`, `QMainWindow`, `QPushButton`, `QTableView` | `Qt6::Widgets` |
| **Qt Network** | TCP/UDP, HTTP, networking asincrono | `QTcpSocket`, `QUdpSocket`, `QNetworkAccessManager` | `Qt6::Network` |
| **Qt SQL** | Interfaccia a database tramite driver | `QSqlDatabase`, `QSqlQuery`, `QSqlTableModel` | `Qt6::Sql` |
| **Qt Multimedia** | Audio, video, fotocamera | `QMediaPlayer`, `QAudioOutput`, `QCamera` | `Qt6::Multimedia` |
| **Qt Serial Port** | Porte seriali COM | `QSerialPort` | `Qt6::SerialPort` |
| **Qt Serial Bus** | CAN e Modbus | `QCanBus`, `QModbusClient` | `Qt6::SerialBus` |
| **Qt SVG** | Immagini vettoriali SVG | `QSvgRenderer` | `Qt6::Svg` |
| **Qt OpenGL Widgets** | Rendering OpenGL in widget | `QOpenGLWidget` | `Qt6::OpenGLWidgets` |
| **Qt Print Support** | Stampanti e stampa | `QPrinter`, `QPrintDialog` | `Qt6::PrintSupport` |
| **Qt Test** | Unit test | `QTest` | `Qt6::Test` |
| **Qt QML** | Engine QML e integrazione C++ | `QQmlApplicationEngine` | `Qt6::Qml` |
| **Qt Quick** | Rendering e interfacce dichiarative | `QQuickView`, `QQuickWindow` | `Qt6::Quick` |
| **Qt Quick Controls** | Controlli UI per QML | `Button`, `TextField`, `ApplicationWindow` (in QML) | Modulo QML importato, non sempre un target CMake separato |
| **Qt Quick 3D** | Contenuti tridimensionali in Qt Quick | Scene e modelli 3D | `Qt6::Quick3D` |
| **Qt State Machine** | Macchine a stati | `QStateMachine`, `QState` | `Qt6::StateMachine` |

Altri moduli ufficiali includono Qt HTTP Server, gRPC, Protobuf, MQTT, OPC UA, Positioning, Sensors, Remote Objects, TextToSpeech, WebSockets, WebEngine e molti altri. **Verifica sempre la loro disponibilità e documentazione nella tua installazione Qt**.

### Come si aggiunge un modulo

Nel CMake, elenca il componente in `find_package` e il relativo target in `target_link_libraries`:

```cmake
find_package(Qt6 REQUIRED COMPONENTS Widgets Network Sql)
target_link_libraries(MyApp PRIVATE Qt6::Widgets Qt6::Network Qt6::Sql)
```

Gli header diventano disponibili tramite il target CMake. Per esempio `#include <QNetworkAccessManager>` richiede il modulo Network.

## 4. Struttura di un progetto C++

Per un progetto non banale è utile separare l'avvio dalla logica della finestra:

```text
MyQtApp/
├── CMakeLists.txt
├── main.cpp
├── mainwindow.h
├── mainwindow.cpp
├── resources.qrc           # facoltativo
└── assets/                 # facoltativo
    └── icon.png
```

- `main.cpp` crea l'oggetto applicazione e la finestra principale.
- `mainwindow.h` dichiara la classe della finestra e i suoi componenti.
- `mainwindow.cpp` implementa il layout, le connessioni signal/slot e il comportamento.
- `CMakeLists.txt` configura il progetto e il linking.
- `.qrc` elenca immagini o altre risorse integrate nell'eseguibile.

In alternativa, Qt Creator può creare un file `.ui` con la disposizione visuale dei widget, trasformato poi dal tool `uic` in codice C++.

## 5. Un'applicazione Qt Widgets completa

Questo esempio implementa un **contatore** con un pulsante e un'etichetta, organizzato in più file.

### `main.cpp`
  
```cpp
#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    MainWindow window;
    window.show();

    return app.exec();
}
```

### `mainwindow.h`

```cpp
#pragma once

#include <QMainWindow>

class QLabel;
class QPushButton;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QLabel *label_ = nullptr;
    QPushButton *button_ = nullptr;
    int count_ = 0;
};
```

### `mainwindow.cpp`

```cpp
#include "mainwindow.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    auto *central = new QWidget(this);
    auto *layout = new QVBoxLayout(central);

    label_ = new QLabel("Conteggio: 0", central);
    button_ = new QPushButton("Incrementa", central);

    layout->addWidget(label_);
    layout->addWidget(button_);
    setCentralWidget(central);

    setWindowTitle("Il mio primo progetto Qt");
    resize(360, 180);

    connect(button_, &QPushButton::clicked, this, [this]() {
        ++count_;
        label_->setText(QString("Conteggio: %1").arg(count_));
    });
}
```

### `CMakeLists.txt`

```cmake
cmake_minimum_required(VERSION 3.25)
project(MyQtApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

qt_add_executable(MyQtApp
    main.cpp
    mainwindow.h
    mainwindow.cpp
)

target_link_libraries(MyQtApp PRIVATE Qt6::Widgets)
```

**Come funziona:**

1. `QApplication` inizializza l'applicazione grafica e il relativo ciclo eventi.
2. `MainWindow` eredita da `QMainWindow`, una finestra con area centrale e supporto per menu, toolbar e status bar.
3. `QVBoxLayout` dispone etichetta e pulsante uno sotto l'altro.
4. `connect` associa il click del pulsante a una funzione lambda che aggiorna l'etichetta.
5. `app.exec()` mantiene attiva l'applicazione fino alla sua chiusura.

### Compilazione su Windows con la tua installazione

Apri un terminale in cui siano disponibili **CMake recente** e il compilatore MinGW **compatibile con la build Qt installata**. Esempio con il generatore MinGW Makefiles:
 
```cmd
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH=C:/Qt/6.12.0/mingw_64
cmake --build build
```

Per essere sicuro di usare il compilatore corretto, verifica `where g++`, `where mingw32-make` e `where cmake`. Se CMake ha già configurato una cartella `build` con un altro compilatore/generatore, cancellala o usane una nuova prima di riconfigurare.

**Nota:** la directory `6.12.0/mingw_64` è quella che hai usato negli esempi precedenti: controlla che il percorso esista davvero nel tuo PC.

## 6. Event loop, eventi, signal e slot

### Il ciclo degli eventi

Un'applicazione GUI è *event-driven*: dopo l'inizializzazione, l'event loop attende interazioni, timer, notifiche di rete o richieste di ridisegno. Questa chiamata lo avvia:

```cpp
return app.exec();
```

Un gestore di click viene eseguito quando il framework riceve il relativo evento. Se blocchi il thread GUI con un calcolo lungo, la finestra smette temporaneamente di rispondere.

### Collegare segnali e slot

```cpp
connect(button, &QPushButton::clicked, this, [this]() {
    label->setText("Hai cliccato!");
});
```

- `button` è l'oggetto emettitore.
- `&QPushButton::clicked` identifica il segnale.
- `this` è l'oggetto *context* della connessione: Qt la disconnette quando il context viene distrutto.
- La lambda viene eseguita al click.

Puoi anche collegare segnali a metodi di una classe:

```cpp
connect(button, &QPushButton::clicked,
        this, &MainWindow::handleClick);
```

### Eventi espliciti

Puoi sovrascrivere un event handler per controllare un comportamento specifico:

```cpp
void MyWidget::mousePressEvent(QMouseEvent *event) {
    // Usa event per leggere il click.
    QWidget::mousePressEvent(event); // Propaga il comportamento base quando opportuno.
}
```

Altri esempi: `keyPressEvent`, `resizeEvent`, `paintEvent`, `closeEvent`.

### Timer

```cpp
auto *timer = new QTimer(this);
connect(timer, &QTimer::timeout, this, []() {
    qDebug() << "Un secondo trascorso";
});
timer->start(1000);
```

Il timer richiede un event loop attivo nel thread che lo gestisce.

## 7. Gestione della memoria e ownership

Qt utilizza un meccanismo **parent–child** per molti oggetti derivati da `QObject`: quando un parent viene distrutto, distrugge anche i figli che possiede.

```cpp
auto *button = new QPushButton("OK", this);
```

Se `this` è il widget genitore, il pulsante verrà distrutto con il parent. Questo si integra con RAII: un oggetto Qt allocato sullo stack distrugge il proprio albero di figli quando esce dallo scope.

**Attenzione:** non assegnare indiscriminatamente parent a oggetti gestiti sullo stack, perché l'ordine delle distruzioni potrebbe diventare scorretto; evita anche di applicare `delete` manuale a oggetti già gestiti dal parent. Per oggetti C++ che non sono `QObject`, usa le normali pratiche moderne (`std::unique_ptr`, `std::vector`, ecc.).

Per eliminare un `QObject` in modo sicuro mentre sono in corso elaborazioni del ciclo eventi, spesso si utilizza `deleteLater()`; la sua efficacia dipende dal funzionamento dell'event loop.

## 8. Layout, widget e interfacce

### Widget più utili

| Classe | Scopo |
|---|---|
| `QLabel` | Testo e immagini |
| `QPushButton` | Pulsante cliccabile |
| `QLineEdit` | Input su una sola riga |
| `QTextEdit` / `QPlainTextEdit` | Testo multilinea |
| `QCheckBox` | Opzione attiva/disattiva |
| `QRadioButton` | Scelta esclusiva all'interno di un gruppo |
| `QComboBox` | Menu a discesa |
| `QSpinBox` / `QDoubleSpinBox` | Inserimento numerico |
| `QSlider` | Controllo a scorrimento |
| `QProgressBar` | Indicatore di avanzamento |
| `QTableView` | Tabelle con architettura model/view |
| `QTreeView` | Alberi di dati |
| `QTabWidget` | Schede |
| `QFileDialog` | Selezione di file |
| `QMessageBox` | Dialoghi e messaggi |

### I layout

Non posizionare tutti i widget con coordinate pixel fisse: usa layout che si adattano al ridimensionamento della finestra.

- `QVBoxLayout`: disposizione verticale.
- `QHBoxLayout`: disposizione orizzontale.
- `QGridLayout`: griglia con righe e colonne.
- `QFormLayout`: coppie etichetta/campo.

Esempio:

```cpp
auto *layout = new QHBoxLayout;
layout->addWidget(new QLabel("Nome:"));
layout->addWidget(new QLineEdit);
```

### `QWidget` oppure `QMainWindow`?

- **`QWidget`**: base generica per componenti e finestre semplici.
- **`QDialog`**: finestra di dialogo, ad esempio impostazioni.
- **`QMainWindow`**: finestra principale con `centralWidget`, menu, toolbar, status bar e dock widgets.

### Model/View

Per applicazioni con tabelle, elenchi o alberi di dati, separa **modello** (dati) e **vista** (rappresentazione). Classi utili: `QAbstractItemModel`, `QStringListModel`, `QStandardItemModel`, `QTableView`, `QTreeView`. Questo è preferibile a modificare manualmente migliaia di celle in controlli semplici.

## 9. Qt Designer, risorse, stile e traduzioni

### Qt Widgets Designer

Permette di disegnare finestre trascinando i controlli, scegliendo proprietà e layout. Salva un file XML `.ui`; il tool **`uic`** genera il codice C++ necessario. Con CMake e `qt_standard_project_setup()` la generazione viene configurata automaticamente.

### Risorse Qt

Per incorporare icone o immagini nel progetto crea un file `resources.qrc`:

```xml
<RCC>
  <qresource prefix="/images">
    <file>assets/icon.png</file>
  </qresource>
</RCC>
```

E poi utilizza:

```cpp
QIcon icon(":/images/assets/icon.png");
```

Perché funzioni, la risorsa deve essere compilata nel progetto, ad esempio aggiungendo `resources.qrc` alle sorgenti gestite da Qt/CMake e abilitando la generazione delle risorse (`CMAKE_AUTORCC ON` o apposite API Qt CMake).

### Stile

```cpp
button->setStyleSheet("QPushButton { padding: 8px; font-weight: bold; }");
```

I **Qt Style Sheets** sono utili per personalizzare widget; non sono identici ai CSS del browser.

### Localizzazione

`tr("Testo traducibile")` marca le stringhe per la traduzione. I tool Qt Linguist / `lupdate` / `lrelease` supportano l'intero flusso di traduzione.

## 10. Thread e operazioni lunghe

**Regola fondamentale:** non eseguire calcoli pesanti nel thread GUI. L'event loop deve rimanere libero per gestire input e ridisegno.

- Per task brevi asincroni: preferisci, quando disponibili, API già asincrone di Qt (come `QNetworkAccessManager`).
- Per lavori CPU-intensive: `QThread` con un worker `QObject`, oppure `Qt Concurrent` se appropriato.
- Gli aggiornamenti visivi vanno eseguiti nel thread GUI, spesso tramite signal/slot *queued*.
- Le classi GUI come `QWidget` non vanno manipolate direttamente da un thread worker.

Per un progetto strutturato, il pattern **worker + QThread** è spesso più gestibile di una funzione lunga chiamata dal click del pulsante.

## 11. File, JSON, rete e database

### File e JSON (`QtCore`)

```cpp
QFile file("config.json");
if (file.open(QIODevice::ReadOnly)) {
    const QByteArray bytes = file.readAll();
    const QJsonDocument doc = QJsonDocument::fromJson(bytes);
    if (doc.isObject()) {
        qDebug() << doc.object().value("name").toString();
    }
}
```

Header utili: `<QFile>`, `<QJsonDocument>`, `<QJsonObject>`, `<QDebug>`.

### Rete (`QtNetwork`)

Con `QNetworkAccessManager` puoi inviare richieste HTTP in modo asincrono, ricevendo una notifica quando arriva la risposta. Aggiungi `Network` a CMake.

```cpp
// Esempio schematico dentro una classe QObject:
auto *manager = new QNetworkAccessManager(this);
auto *reply = manager->get(QNetworkRequest(QUrl("https://example.org")));
connect(reply, &QNetworkReply::finished, this, [reply]() {
    if (reply->error() == QNetworkReply::NoError)
        qDebug() << reply->readAll();
    reply->deleteLater();
});
```

Include: `<QNetworkAccessManager>`, `<QNetworkRequest>`, `<QNetworkReply>`, `<QUrl>`, `<QDebug>`.

### Database (`QtSql`)

Qt SQL astrae la connessione e le query, ma richiede un **driver database disponibile** (ad esempio SQLite):

```cpp
QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
db.setDatabaseName("data.sqlite");
if (!db.open()) {
    qWarning() << db.lastError().text();
}
```

Includi `<QSqlDatabase>`, `<QSqlError>` e `<QDebug>`. Aggiungi `Sql` a CMake. Per SQL dinamico usa query preparate e binding dei parametri.

## 12. Qt Quick e QML

Una UI Qt Quick è spesso divisa in:

- **QML**: descrive finestre, elementi, proprietà, binding, transizioni e animazioni.
- **C++**: esegue logica applicativa, I/O, elaborazione e integrazione con librerie esistenti.

Esempio illustrativo di un file QML:

```qml
import QtQuick
import QtQuick.Controls

ApplicationWindow {
    visible: true
    width: 400
    height: 250
    title: "Qt Quick"

    Button {
        anchors.centerIn: parent
        text: "Premimi"
        onClicked: text = "Cliccato!"
    }
}
```

Per eseguire QML occorre un'app Qt Quick con engine e configurazione CMake dei moduli QML. Non basta compilare il frammento come fosse `main.cpp`.

**Quando usarlo:** interfacce animate, pannelli touch, UI embedded e nuovi prodotti fortemente personalizzati. **Widgets e Quick non sono la stessa tecnologia UI**, ma possono interagire in alcuni scenari.

## 13. Compilazione con CMake e Makefile

### Perché CMake è preferibile

Una semplice compilazione manuale con `g++`, `-I`, `-L`, `-lQt6Widgets` può funzionare, ma Qt usa generatori di codice che diventano necessari in progetti reali:

- **`moc`**: metadati e supporto alle classi `Q_OBJECT`.
- **`uic`**: trasformazione dei file `.ui`.
- **`rcc`**: risorse `.qrc`.

CMake gestisce questi passaggi quando è configurato correttamente; una compilazione manuale può fallire al link con errori come `undefined reference to vtable` se manca l'output di `moc`.

### Come aggiungere altre librerie C++ (per esempio Boost)

Usa i normali comandi CMake:

```cmake
find_package(Boost REQUIRED)
target_link_libraries(MyQtApp PRIVATE Boost::headers)
```

Per componenti Boost che richiedono binari, bisogna installare o compilare la variante compatibile con il proprio toolchain e aggiungere il componente richiesto. Non confondere **moduli Qt** con **librerie esterne**: CMake può collegare entrambi nello stesso eseguibile.

### Se proprio vuoi un Makefile semplice

Questo può bastare **solo** per un progetto minimale senza classi che richiedono `moc`, `.ui` o risorse:

```makefile
QT = C:/Qt/6.12.0/mingw_64
all:
	g++ main.cpp -o main.exe -I$(QT)/include -I$(QT)/include/QtCore -I$(QT)/include/QtGui -I$(QT)/include/QtWidgets -L$(QT)/lib -lQt6Widgets -lQt6Gui -lQt6Core
```

L'indentazione della riga `g++` deve essere un **TAB**. Usa un compilatore compatibile con i binari Qt installati.

Per l'esempio multi-file della sezione 5, invece, **usa CMake**: c'è `Q_OBJECT` e serve `moc`.

## 14. DLL, plugin e distribuzione su Windows

Su Windows il compilatore usa header e librerie di importazione durante la compilazione/link; all'avvio Windows deve trovare le **DLL** corrispondenti. Un'app Qt Widgets può richiedere:

```text
MyQtApp.exe
Qt6Core.dll
Qt6Gui.dll
Qt6Widgets.dll
platforms/
  qwindows.dll
```

Altre DLL possono dipendere da compiler runtime e moduli effettivamente utilizzati.

### Durante lo sviluppo

Puoi aggiungere `C:\Qt\6.12.0\mingw_64\bin` al `PATH`, così la tua app trova le DLL di Qt. Per i plugin, Qt ha proprie regole di ricerca. La presenza di `qwindows.dll` e il corretto percorso del plugin `platforms` sono essenziali per Qt Widgets su Windows.

### Link simbolici

I symlink ai file DLL possono funzionare **sul tuo PC**, ma non rendono l'applicazione portabile: si appoggiano alla tua installazione Qt e possono richiedere privilegi per essere creati. Se il plugin `qwindows.dll` non viene trovato, controlla la struttura `platforms/` o usa il debug dei plugin.

### Debug dei plugin

In `cmd.exe`:

```cmd
set QT_DEBUG_PLUGINS=1
MyQtApp.exe
```

### Distribuzione corretta

Lo strumento ufficiale consigliato per Windows è:

```cmd
C:\Qt\6.12.0\mingw_64\bin\windeployqt.exe MyQtApp.exe
```

`windeployqt` raccoglie le librerie Qt, i plugin necessari e molte dipendenze di runtime. Va usato su una build correttamente compilata, con versione Qt e toolchain coerenti. Testa poi l'app in una directory/ambiente pulito.

## 15. Debug ed errori comuni

| Sintomo | Possibile causa | Verifica / rimedio |
|---|---|---|
| `QApplication` o `QPushButton` non trovati | Include path o modulo Widgets assente | Aggiungi `Qt6::Widgets` in CMake, verifica installazione |
| `undefined reference to ...` | Libreria non linkata o simbolo mancante | Controlla `target_link_libraries` e l'ordine dei file C++ |
| `undefined reference to vtable` | Spesso `moc` non eseguito per una classe con `Q_OBJECT` | Attiva `qt_standard_project_setup()` / `AUTOMOC`, controlla che l'header sia nel target |
| `qt_version_tag_6_12` mancante | DLL Qt di versione sbagliata caricata | Controlla DLL locali e `PATH` |
| `Could not find the Qt platform plugin "windows"` | `qwindows.dll` non trovato o percorso plugin errato | Controlla `platforms/`, `QT_DEBUG_PLUGINS=1`, `windeployqt` |
| CMake troppo vecchio | Qt richiede versione più recente | Aggiorna CMake e cancella/riconfigura la cache build |
| La GUI si blocca durante un task | Elaborazione lunga nel thread GUI | Sposta il lavoro in un worker/thread o usa API asincrone |
| Funziona nel terminale ma non con doppio clic | Variabili `PATH`, DLL e plugin disponibili solo in quell'ambiente | Usa `windeployqt`, verifica dipendenze |

Altri controlli utili su Windows:

```cmd
where g++
where cmake
cmake --version
```

Evita di mescolare build Qt MinGW e MSVC o DLL appartenenti a diverse installazioni.

## 16. Percorso di studio e riferimenti

Un percorso progressivo consigliato:

1. **QtCore**: `QString`, `QObject`, file, timer e signal/slot.
2. **Widgets**: finestre, input, layout, dialoghi, menu.
3. **CMake**: progetto multi-file e strumenti `moc`, `uic`, `rcc`.
4. **Architettura**: separazione tra GUI, logica e dati; model/view.
5. **Moduli applicativi**: Network, SQL, SerialPort, Multimedia in base al progetto.
6. **Thread e asincronia**: responsività UI.
7. **Deployment**: DLL, plugin e packaging.
8. **Qt Quick/QML**: per interfacce animate o applicazioni touch/embedded.

### Esercizi suggeriti

- Contatore con due pulsanti (+ e −).
- Editor di testo con `QTextEdit`, `QFileDialog`, `QFile` e menu File.
- Dashboard di temperatura che aggiorna una `QLabel` con `QTimer`.
- Lettore di dati via `QSerialPort` con grafico aggiornato senza bloccare la GUI.
- Client HTTP con `QNetworkAccessManager`, gestione di errori e stato di caricamento.

### Documentazione ufficiale

- [Qt 6.12 — portale principale](https://doc.qt.io/qt-6/)
- [Elenco completo dei moduli Qt](https://doc.qt.io/qt-6/qtmodules.html)
- [Introduzione a Qt](https://doc.qt.io/qt-6/qt-intro.html)
- [Qt Widgets — tutorial](https://doc.qt.io/qt-6/widgets-tutorial.html)
- [Qt Widgets — progetto Notepad](https://doc.qt.io/qt-6/widgets-getting-started.html)
- [Qt con CMake](https://doc.qt.io/qt-6/cmake-get-started.html)
- [Qt Core](https://doc.qt.io/qt-6/qtcore-index.html)
- [Deployment su Windows](https://doc.qt.io/qt-6.12/windows-deployment.html)

---

**Idea centrale:** Qt combina un framework a moduli, un modello di programmazione basato sugli eventi, strumenti di build e tecnologie per la GUI. Un progetto ben strutturato mantiene separati: **interfaccia**, **logica applicativa**, **accesso a dati/dispositivi** e **configurazione di compilazione/deployment**.
