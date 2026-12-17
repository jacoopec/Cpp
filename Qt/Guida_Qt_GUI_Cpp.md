# Sviluppare applicazioni grafiche in C++ con Qt 6

> Guida introduttiva per **Windows**, **Qt 6.12**, **MinGW** e **Qt Widgets**.

## 1. Che cos'è Qt e quale tecnologia scegliere?

**Qt** è un framework C++ multipiattaforma: fornisce classi per finestre, pulsanti, input, file, rete, thread e molto altro. **Qt Creator** è l'IDE, non il framework. Per una prima applicazione desktop puoi scegliere:

| Tecnologia | Approccio | Quando usarla |
|---|---|---|
| **Qt Widgets** | Interfaccia composta da oggetti C++ (`QWidget`, `QPushButton`, ecc.) | Applicazioni desktop tradizionali e apprendimento del C++ |
| **Qt Quick / QML** | Interfaccia dichiarativa in QML, con eventuale logica C++ | Interfacce dinamiche, animate o touch |

Questa guida usa **Qt Widgets** per capire con chiarezza la struttura di un programma C++.

|Modulo |	Utilizzo |
|-|-|
|QtCore |	Stringhe, file, timer, thread, eventi|
|QtGui |	Immagini, font e rendering|
|QtWidgets |	Finestre, pulsanti, menu, layout|
|QtNetwork |	HTTP, TCP e UDP|
|QtSql |	Database SQL|
|QtMultimedia |	Audio, video e videocamere|
|QtSerialPort |	Comunicazione seriale|
|QtSerialBus |	CAN bus e Modbus|
|QtQuick  / QML|	Interfacce dinamiche e animate|
|QtTest |	Test automatici|




## 2. Architettura di una GUI Qt

Una normale applicazione grafica contiene:

1. **`main()`**: inizializza l'applicazione e crea la finestra principale.
2. **`QApplication`**: gestisce l'applicazione e gli eventi della GUI.
3. **`QWidget` o `QMainWindow`**: rappresenta una finestra; gli altri widget sono i suoi componenti.
4. **Widget**: pulsanti, etichette, campi di testo e altre parti dell'interfaccia.
5. **Layout**: dispongono automaticamente i widget senza dover assegnare coordinate manuali.
6. **Signal e slot**: collegano gli eventi (es. un click) alle operazioni da eseguire.
7. **Event loop**: attende ed elabora eventi come click, tastiera, resize e chiusura della finestra.

Flusso essenziale:

```text
main()
  |
  +--> QApplication app(argc, argv)
  |
  +--> costruzione MainWindow / QWidget
  |       +--> creazione dei widget
  |       +--> impostazione layout
  |       +--> collegamento segnali -> funzioni
  |
  +--> window.show()
  |
  +--> return app.exec()  <-- ciclo degli eventi Qt
               |
               +--> click -> signal -> slot -> aggiornamento GUI
```

**Differenza rispetto alla console:** in una normale applicazione da terminale la logica procede spesso in sequenza; una GUI è principalmente *event-driven*: reagisce alle azioni dell'utente.

## 3. Il programma grafico più piccolo

File `main.cpp`:

```cpp
#include <QApplication>
#include <QPushButton>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QPushButton button("Ciao da Qt!");
    button.resize(240, 80);
    button.show();

    return app.exec();
}
```

**Che cosa accade?**

- `QApplication app(...)` inizializza il sistema grafico Qt.
- `QPushButton` crea un pulsante, che può anche essere una finestra autonoma.
- `show()` rende visibile il widget.
- `app.exec()` avvia l'**event loop** e mantiene l'applicazione attiva finché non termina.

Nota: per un'applicazione **Qt Widgets** si usa `QApplication`, non il solo `QCoreApplication` del precedente test console.

## 4. Un esempio completo: finestra, testo e pulsante

Un piccolo progetto organizzato in più file:

```text
HelloQt/
├── main.cpp
├── mainwindow.h
├── mainwindow.cpp
└── CMakeLists.txt
``` 

### `mainwindow.h`: dichiarazione della finestra

```cpp
#pragma once

#include <QWidget>

class QLabel;

class MainWindow : public QWidget {
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QLabel *label;
    int clicks = 0;
};
```

`MainWindow` **eredita da** `QWidget`. Contiene lo stato della finestra (`clicks`) e un puntatore a un'etichetta grafica (`label`).

### `mainwindow.cpp`: costruzione e comportamento

```cpp
#include "mainwindow.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent) : QWidget(parent) {
    setWindowTitle("Prima GUI Qt");
    resize(320, 180);

    label = new QLabel("Hai cliccato 0 volte", this);
    auto *button = new QPushButton("Clicca qui", this);
    auto *layout = new QVBoxLayout(this);

    layout->addWidget(label);
    layout->addWidget(button);

    connect(button, &QPushButton::clicked, this, [this]() {
        ++clicks;
        label->setText(QString("Hai cliccato %1 volte").arg(clicks));
    });
}
```

Qui avvengono tre operazioni fondamentali:

1. **Creazione dei componenti**: `QLabel` e `QPushButton`.
2. **Organizzazione della finestra**: `QVBoxLayout` li dispone verticalmente e ne gestisce dimensioni e spazi.
3. **Gestione dell'evento**: con `connect()` il segnale `clicked` del pulsante richiama una *lambda* C++ che incrementa il contatore e aggiorna l'etichetta.

In questo esempio **non serve `Q_OBJECT`**, perché non abbiamo dichiarato segnali o slot personalizzati: colleghiamo un segnale esistente a una lambda. Se invece una classe definisce propri segnali/slot Qt o proprietà meta-oggetto, normalmente usa `Q_OBJECT` e richiede l'elaborazione tramite **moc** (gestita automaticamente da CMake/Qt Creator).

### `main.cpp`: punto di ingresso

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

`main()` rimane volutamente semplice: la gestione della GUI è incapsulata nella classe `MainWindow`.

## 5. Compilare con CMake (metodo consigliato)

File `CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.16)
project(HelloQt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

qt_add_executable(HelloQt
    main.cpp
    mainwindow.cpp
    mainwindow.h
)

target_link_libraries(HelloQt PRIVATE Qt6::Widgets)
```

Da **Qt Creator**, apri il `CMakeLists.txt`, scegli il kit Qt 6.12 + MinGW compatibile e premi **Run**.

Da terminale, con un compilatore MinGW compatibile disponibile nel `PATH`:

```cmd
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH=C:/Qt/6.12.0/mingw_64
cmake --build build
```

L'eseguibile verrà creato nella cartella `build` (o in una sua sottocartella, secondo il generatore). `Qt6::Widgets` configura automaticamente include e librerie necessarie, comprese le dipendenze Qt Gui e Core.

> Se il generatore CMake o `mingw32-make` non sono disponibili nel terminale, puoi usare il terminale configurato da Qt Creator oppure aggiungere al `PATH` gli strumenti forniti con la tua installazione. Non mescolare toolchain MinGW differenti.

## 6. E se voglio continuare con un Makefile manuale?

È possibile, ma per Qt Widgets servono più librerie rispetto a Qt Core. Per l'esempio precedente, un Makefile di base può essere:

```makefile
QT = C:/Qt/6.12.0/mingw_64

all:
	g++ -std=c++17 main.cpp mainwindow.cpp -o HelloQt.exe -I$(QT)/include -I$(QT)/include/QtCore -I$(QT)/include/QtGui -I$(QT)/include/QtWidgets -L$(QT)/lib -lQt6Widgets -lQt6Gui -lQt6Core
```

**Attenzione:** la riga `g++` deve iniziare con un vero carattere **TAB**. Questo Makefile è adatto all'esempio, perché non contiene `Q_OBJECT`, file `.ui` o risorse `.qrc`. In progetti più completi sono necessari anche gli strumenti di generazione di Qt (`moc`, `uic`, `rcc`): per questo è preferibile **CMake** o `qmake`.

Per eseguire dal terminale, assicurati che `C:\Qt\6.12.0\mingw_64\bin` sia raggiungibile tramite `PATH`. Per avviare il programma con doppio clic servono le DLL e i **plugin** corretti, incluso normalmente il plugin di piattaforma Windows (`platforms/qwindows.dll`). Puoi usare il tool ufficiale `windeployqt` per prepararne il deployment:

```cmd
C:\Qt\6.12.0\mingw_64\bin\windeployqt.exe HelloQt.exe
```

Un semplice collegamento a `Qt6Widgets.dll` non basta necessariamente: Qt Widgets usa anche altre DLL e plugin. Conviene evitare DLL prese da installazioni Qt diverse.

## 7. Classi Qt fondamentali
 
| Classe | Scopo |
|---|---|
| `QApplication` | Ciclo di vita e gestione degli eventi dell'app grafica |
| `QWidget` | Componente grafico di base e finestra semplice |
| `QMainWindow` | Finestra principale con supporto per menu, toolbar, status bar e area centrale |
| `QPushButton` | Pulsante cliccabile |
| `QLabel` | Testo o immagini non modificabili |
| `QLineEdit` | Campo di testo su una riga |
| `QTextEdit` | Editor di testo multilinea | 
| `QVBoxLayout`, `QHBoxLayout`, `QGridLayout` | Posizionamento automatico dei widget |
| `QString` | Gestione di stringhe in Qt |
| `QTimer` | Esecuzione di operazioni temporizzate nel ciclo degli eventi |
| `QFile`, `QFileDialog` | File e finestre per la scelta dei file |

## 8. Concetti C++ importanti in Qt

### Ereditarietà e incapsulamento

È comune creare `MainWindow : public QWidget` oppure `MainWindow : public QMainWindow`. La classe personalizzata raccoglie i componenti dell'interfaccia e ne definisce il comportamento.

### Parent–child e durata degli oggetti

Molti oggetti Qt derivano da `QObject` e possono avere un **parent**. Quando il parent viene distrutto, Qt distrugge anche i figli ancora posseduti. Nell'esempio, `label` e `button` sono creati con `this` come parent; non serve chiamare manualmente `delete` per ciascuno. 

Questa gestione di ownership **si affianca ai principi RAII** del C++: gli oggetti sullo stack (`QApplication app`, `MainWindow window`) vengono distrutti automaticamente alla fine dello scope, mentre gli oggetti `QObject` figli vengono puliti dal parent. Non bisogna assegnare ownership incompatibili o cancellare due volte lo stesso oggetto.

### Signal e slot

Un *signal* comunica che è accaduto un evento; uno *slot* (o una normale funzione/lambda compatibile) risponde all'evento:

```cpp
connect(button, &QPushButton::clicked, this, [this]() {
    label->setText("Pulsante premuto!");
});
```

Il collegamento separa l'origine dell'evento dalla logica applicativa. Il **context object** `this` aiuta Qt a invalidare il collegamento quando la finestra viene distrutta.

### Non bloccare l'event loop

Eseguire un calcolo lungo direttamente nel gestore di un click rende la finestra temporaneamente non reattiva. Per lavori pesanti, valuta `QThread`, worker o altre strategie asincrone, aggiornando la GUI dal thread principale.

## 9. Qt Designer: interfaccia disegnata oppure scritta a mano?

Esistono due approcci:

- **Interfaccia scritta in C++**: crei widget e layout nel codice, come nell'esempio. È ideale per comprendere il funzionamento interno.
- **Interfaccia con Qt Designer**: trascini componenti visivi, ottenendo un file `.ui` XML. Il tool **`uic`** genera il codice di supporto; Qt Creator e CMake possono automatizzare il passaggio.

Per iniziare, è utile costruire qualche schermata direttamente in C++; in seguito puoi introdurre Designer per finestre più complesse.

## 10. Percorso di apprendimento suggerito

1. **Prima finestra** con `QApplication` e `QWidget`.
2. **Pulsanti, etichette, input** e layout.
3. **Signal/slot** e separazione tra interfaccia e logica.
4. **`QMainWindow`** con menu, barre e finestre di dialogo.
5. **Qt Designer**, file `.ui` e CMake.
6. **Gestione delle risorse** (`.qrc`), lettura di file, thread e packaging.

**Primo esercizio:** modifica l'esempio aggiungendo un pulsante *Reset* che imposta `clicks = 0` e aggiorna `label`.

## Riferimenti ufficiali (Qt 6.12)

- [Qt Widgets Tutorial](https://doc.qt.io/qt-6/widgets-tutorial.html)
- [Getting Started Programming with Qt Widgets](https://doc.qt.io/qt-6/widgets-getting-started.html)
- [QApplication](https://doc.qt.io/qt-6/qapplication.html)
- [Getting Started with CMake](https://doc.qt.io/qt-6/cmake-get-started.html)
- [Qt Widgets overview](https://doc.qt.io/qt-6/qtwidgets-index.html)
