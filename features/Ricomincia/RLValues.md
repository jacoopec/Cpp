lvalue e rvalue sono due categorie di espressioni che permettono al compilatore di:
distinguere gli oggetti che possiedono un'identità da quelli che rappresentano valori temporanei o trasferibili.

Questi concetti sono fondamentali per comprendere riferimenti (& e &&), move semantics, std::move() e copy/move constructors.

-Un **lvalue** T& è un'espressione che identifica un oggetto o una funzione con una propria identità.
Si utilizza per  accedere adoggetti esistenti

int x = 10;
int y = x;

- x è un lvalue.
- y è un lvalue.
- 10 è un rvalue.

Un lvalue:
- normalmente ha un indirizzo di memoria accessibile:
- può comparire a sinistra di un'assegnazione se è modificabile

-Un **rvalue** T&&  è, in modo semplificato, un'espressione che produce un valore temporaneo oppure un oggetto le cui risorse possono essere riutilizzate.
Si utilizza per valori temporanei e move semantics.


int x = 10;
int y = x + 5;

x       // lvalue
10      // rvalue
x + 5   // rvalue

int& ref = x;
ref è un riferimento alla variabile x.
Non viene creata una copia dell'intero: stiamo modificando direttamente l'oggetto originale.

int&& ref = 10;
Qui int&& è un rvalue reference, che può associarsi a un valore temporaneo.
Un dettaglio importante: il temporaneo 10 viene materializzato in un oggetto e la sua durata viene estesa fino alla durata del riferimento ref.

Non  si puuò fare:
int&& ref = x; // Errore

ma:
int&& ref = std::move(x);
Perché x è un lvalue.


