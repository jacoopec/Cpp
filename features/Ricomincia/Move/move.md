esempio: C'è una classe entity A che usa un'altra classe B. A contiene una  B.


le move semantics (semantica di spostamento) permettono di trasferire le risorse possedute da un oggetto a un altro, evitando copie potenzialmente costose.

La funzione std::move(), definita nell'header <utility>, è uno degli strumenti principali per utilizzare le move semantics.

Il problema: copiare un oggetto può essere costoso
std::vector<int> v1 = {1, 2, 3, 4, 5};
std::vector<int> v2 = v1;
v2 deve allocare memoria per i propri elementi e copiare i valori di v1.
Ma cosa succede se non abbiamo più bisogno di v1 e vogliamo semplicemente trasferire i suoi dati a v2?

È qui che intervengono le move semantics.


Cosa fa realmente std::move()?
Questa è la parte più importante.

std::move() non esegue direttamente un trasferimento di memoria: converte un'espressione in un rvalue reference, permettendo di utilizzare un costruttore o un operatore di assegnazione di movimento.


# Value categories (lvalues and rvalues)
is a property of expressions that helps determine whether an expression resolves to a value, function, or object.

**Lvalue**: un'espressione che identifica un oggetto con una propria identità, come una variabile.
**Rvalue**: un'espressione che può rappresentare un valore temporaneo o una risorsa da cui è possibile trasferire lo stato.

int x = 10;       // x è un lvalue
int y = x + 5;    // x + 5 è un rvalue

C++ distingue inoltre due tipi di riferimento:
int& ref = x;       // Lvalue reference
int&& rref = 10;    // Rvalue reference

*L'operatore && è fondamentale per le move semantics.*

```c
std::string a = "Hello";

std::string b = std::move(a);
```
std::move(a) converte a in un'espressione rvalue (più precisamente un xvalue), consentendo di chiamare il costruttore di movimento di std::string.



# Move assignment operator
Le move semantics non riguardano soltanto la costruzione di nuovi oggetti.

Possiamo anche trasferire risorse a un oggetto già esistente attraverso il move assignment operator.

int main() {
    std::string a = "Hello";
    std::string b = "World";

    b = std::move(a);  //invoca normalmente l'operatore di assegnazione di movimento di std::string.

    std::cout << b << '\n';
}

std::string b = std::move(a); // Move constructor

std::string b;
b = std::move(a);             // Move assignment


La funzione std::move() non effettua direttamente lo spostamento: produce un'espressione che permette di selezionare le operazioni di movimento.

La loro utilità diventa particolarmente evidente con std::vector, std::string, std::unique_ptr e con le classi che gestiscono risorse dinamiche.

La distinzione più importante è tra copiare il contenuto di una risorsa e trasferirne la proprietà. È questa idea che rende le move semantics così centrali nel C++ moderno.


# NRVO (Named Return Value Optimization)
è un'ottimizzazione del compilatore C++ che permette di restituire un oggetto da una funzione senza eseguire né una copia né uno spostamento (move).





