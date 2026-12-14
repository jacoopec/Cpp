# Differenze tra C e C++

## 1. Panoramica

**C** e **C++** sono linguaggi compilati, utilizzati per sviluppare software ad alte prestazioni e con controllo sulle risorse hardware. C++ nasce come evoluzione del C, ma oggi è un linguaggio distinto: **non tutto il codice C è valido in C++**.

- **C:** privilegia un modello procedurale, con funzioni e strutture dati relativamente semplici.
- **C++:** è multiparadigma: supporta programmazione procedurale, orientata agli oggetti e generica, oltre a tecniche funzionali.

## 2. Confronto rapido

| Aspetto | C | C++ |
|---|---|---|
| Paradigma principale | Procedurale | Multiparadigma |
| Organizzazione del codice | Funzioni e `struct` | Funzioni, classi, `struct`, namespace |
| Programmazione a oggetti | Non nativa | Classi, ereditarietà, polimorfismo |
| Gestione della memoria | `malloc()`, `free()` | `new`/`delete`, ma soprattutto RAII e smart pointer |
| Libreria standard | Funzioni per I/O, stringhe C, memoria, matematica ecc. | Include anche container, algoritmi, stringhe, smart pointer ecc. |
| Programmazione generica | Macro e `void*` (con limiti) | Template e concetti (C++20) |
| Gestione degli errori | Codici di ritorno, `errno` ecc. | Codici di ritorno, eccezioni, tipi come `std::optional` |
| Compatibilità | Non comprende le funzionalità C++ | Ha molte somiglianze con C, ma non è pienamente compatibile |
| Impieghi tipici | Firmware, kernel, driver, librerie di sistema | Applicazioni desktop, videogiochi, sistemi complessi, software ad alte prestazioni |

> **Nota:** nessuno dei due linguaggi è automaticamente più veloce. Le prestazioni dipendono da algoritmi, compilatore, ottimizzazioni e scelte progettuali.

## 3. Esempio: funzioni e classi

In **C**, i dati e le funzioni che li elaborano sono generalmente separati:

```c
#include <stdio.h>

typedef struct {
    int valore;
} Contatore;

void incrementa(Contatore *c) {
    c->valore++;
}

int main(void) {
    Contatore c = {0};
    incrementa(&c);
    printf("%d\n", c.valore);
    return 0;
}
```

In **C++**, una classe può riunire dati e comportamenti:

```cpp
#include <iostream>

class Contatore {
public:
    void incrementa() { ++valore; }
    int leggi() const { return valore; }

private:
    int valore = 0;
};

int main() {
    Contatore c;
    c.incrementa();
    std::cout << c.leggi() << '\n';
}
```

Il secondo approccio rende possibile l'**incapsulamento**: l'accesso allo stato interno viene controllato attraverso metodi pubblici.

## 4. Gestione della memoria

In **C** si utilizza spesso l'allocazione dinamica esplicita:

```c
int *p = malloc(sizeof *p);
if (p != NULL) {
    *p = 42;
    free(p);
}
```

*Per compilare questo frammento in C serve `#include <stdlib.h>`.*

In **C++ moderno**, quando possibile, si preferiscono oggetti che gestiscono automaticamente la propria memoria:

```cpp
#include <memory>

auto p = std::make_unique<int>(42);
// La memoria viene liberata automaticamente.
```

Questo principio è chiamato **RAII** (*Resource Acquisition Is Initialization*): la durata delle risorse è collegata alla durata degli oggetti. Vale anche per file, mutex e altre risorse. In C++ esistono `new` e `delete`, ma in genere è preferibile evitarne l'uso diretto nel codice applicativo.

## 5. Array, stringhe e container

In C è comune lavorare con array e stringhe terminate dal carattere `\0`:

```c
char nome[] = "Qt";
int numeri[] = {1, 2, 3};
```

In C++ si possono utilizzare anche tipi più espressivi della libreria standard:

```cpp
#include <string>
#include <vector>

std::string nome = "Qt";
std::vector<int> numeri = {1, 2, 3};
numeri.push_back(4);
```

`std::string` e `std::vector` automatizzano molte operazioni di gestione della memoria e della dimensione dei dati.

## 6. Funzionalità caratteristiche del C++

- **Overloading:** più funzioni possono avere lo stesso nome con parametri diversi.
- **Riferimenti:** un parametro come `int& x` può riferirsi direttamente a una variabile.
- **Classi e polimorfismo:** consentono di modellare oggetti e interfacce.
- **Template:** permettono di scrivere funzioni e classi generiche, riutilizzabili con tipi diversi.
- **Namespace:** aiutano a evitare conflitti tra nomi.
- **Eccezioni:** offrono un ulteriore meccanismo per gestire errori, se il progetto le utilizza.
- **STL e libreria standard:** forniscono container (`std::vector`, `std::map`), algoritmi (`std::sort`) e strumenti per la concorrenza.

## 7. Quale scegliere?

**Scegli C quando:**
- lavori su microcontrollori con risorse molto limitate;
- sviluppi driver, componenti di basso livello o interfacce C;
- un sistema, SDK o progetto richiede espressamente C.

**Scegli C++ quando:**
- sviluppi applicazioni desktop con **Qt**;
- vuoi organizzare progetti grandi con classi, moduli e astrazioni;
- ti servono container, algoritmi e gestione automatica delle risorse;
- sviluppi software embedded complesso, robotica o applicazioni ad alte prestazioni.

**Nel tuo caso:** se vuoi usare **Qt Creator e Qt Widgets**, imparare C++ è la scelta più diretta: il framework Qt è principalmente orientato al C++.

## 8. Compilazione su Windows

Se hai installato **MinGW**, puoi compilare i file da terminale con:

```bash
# Linguaggio C
gcc programma.c -o programma.exe

# Linguaggio C++
g++ programma.cpp -o programma.exe
```

In **Qt Creator**, normalmente non serve scrivere manualmente questi comandi: il progetto viene configurato e compilato tramite il sistema di build (ad esempio CMake).

## In sintesi

Il **C** offre un modello relativamente essenziale e un controllo esplicito sulle risorse. Il **C++** mantiene gran parte delle capacità di basso livello del C, aggiungendo strumenti per creare software più strutturato, generico e manutenibile. La scelta dipende soprattutto dal contesto e dai vincoli del progetto.
