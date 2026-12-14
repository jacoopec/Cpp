**access modifiers**: public, private, protected
---
C++ permette di specificare come una classe eredita da un'altra.
class Car : public Vehicle {};
class Truck : protected Vehicle {};
class Bus : private Vehicle {};
---
Queste tre modalità influenzano l'accessibilità dei membri ereditati.
Accesso nella base	Ereditarietà  public	protected	private
public	                          public	protected	private
protected	                      protected	protected	private
private                        	Inaccessibile direttamente	Inaccessibile direttamente	Inaccessibile direttamente

---
**Public inheritance**: rappresenta una relazione is-a. Una Car è un Vehicle.

**Protected inheritance**: rende le funzionalità della base accessibili principalmente alla classe derivata e alle sue ulteriori derivate.

**Private inheritance**: utilizza la classe base come dettaglio implementativo, senza esporne pubblicamente l'interfaccia.
---

---
## Costruttori e distruttori 
Quando creiamo un oggetto di una classe derivata, viene inizializzata prima la parte relativa alla classe base.
---
La distinzione importante è che l'ereditarietà crea una relazione tra le classi, mentre il polimorfismo permette di utilizzare oggetti di classi derivate attraverso un'interfaccia comune
---
La distinzione importante è che l'ereditarietà crea una relazione tra le classi, mentre il polimorfismo permette di utilizzare oggetti di classi derivate attraverso un'interfaccia comune.
---
# L'ereditarietà multipla
C++ supporta anche la multiple inheritance, cioè la possibilità che una classe erediti da più classi base.
L'ereditarietà multipla può essere utile, soprattutto quando una classe implementa diverse interfacce.
Tuttavia, introduce possibili ambiguità. Un esempio è il **diamond problem**, che può essere risolto in determinati casi attraverso l'ereditarietà virtuale.
---
#  Ereditarietà vs composizione
Ereditarietà: relazione IS-A
class Car : public Vehicle {};
Composizione: relazione HAS-A
Dichiaro oggetto classe dentro classe

---
#  Costruttori e distruttori
I costruttori delle classi base vengono eseguiti prima di quelli delle classi derivate.

---
# Cose non capite
std::vector<std::unique_ptr<Sensor>> sensors;
-cosa succ se non metto il distruttore virtual?
Se il distruttore della classe base non è virtuale, il comportamento del programma è indefinito (undefined behavior).
Perché viene chiamato prima ~Base()?
Perché l'oggetto effettivamente creato è un Base.
Il distruttore virtuale permette di avviare la distruzione in base al tipo dinamico dell'oggetto. Prima viene distrutta la parte derivata, poi quella base.

-virtual e override permettono di sfruttare il polimorfismo dinamico.
La composizione è spesso preferibile quando non esiste una reale relazione tra tipi.

---
# Rule of Zero del C++ moderno
quando i membri di una classe gestiscono correttamente le proprie risorse, spesso non è necessario implementare manualmente costruttori di copia, operatori di assegnazione o distruttori. Nelle classi base polimorfiche, dichiarare il distruttore virtuale resta una comune eccezione.
---
# Default
= default richiede l'implementazione predefinita del compilatore.
{} definisce un distruttore con corpo vuoto scritto dal programmatore.
---
# Smart pointers
Gli smart pointers sono classi della C++ Standard Library, definite nell'header <memory>, che permettono di gestire automaticamente la memoria dinamica e il ciclo di vita degli oggetti.

Il loro principale vantaggio è evitare di dover chiamare manualmente delete, riducendo il rischio di memory leak e altri errori nella gestione della memoria.

## Unique
// Un unique_ptr non può essere copiato, perché la proprietà dell'oggetto è esclusiva.
// Può però essere trasferita con move, che trasferisce la proprietà dell'oggetto da un unique_ptr a un altro.

## Shared
È utile quando diversi componenti devono mantenere in vita la stessa risorsa.
L'oggetto viene distrutto quando l'ultimo shared_ptr che lo possiede viene rilasciato.

# Weak
Permette di riferirsi a un oggetto gestito da shared_ptr, senza diventarne proprietario.

perchè "auto"?


# principio RAII (Resource Acquisition Is Initialization)
secondo cui il ciclo di vita di una risorsa viene associato a quello di un oggetto C++.

Tipo	        Proprietà	       Utilizzo
std::unique_ptr	Esclusiva	       Un solo proprietario dell'oggetto
std::shared_ptr	Condivisa	       Più proprietari dello stesso oggetto
std::weak_ptr	Non proprietaria   Osserva un oggetto gestito da shared_ptr

L'oggetto non necessita di allocazione dinamica -> ogg normal
Un solo componente deve possedere l'oggetto
auto sensor = std::make_unique<Sensor>();
sensor->read();

Più componenti devono condividerne la proprietà  -> 
auto s1 = std::make_shared<Sensor>();
auto s2 = s1;

Devo osservare un oggetto gestito da shared_ptr senza possederlo
auto owner = std::make_shared<Sensor>();
std::weak_ptr<Sensor> observer = owner;
---
# Copy constructor
# Copy assiignment
# Move constructor
# Move assignment
# funzioni astratte
---

# explicit
viene utilizzata principalmente nei costruttori per impedire conversioni implicite indesiderate da un tipo a un altro.
class Person {
public:
    Person(int age) {
        // ...
    }
};

int main() {
    Person p = 25;  // Valido!
}

il costruttore consente una conversione implicita
Con explicit, il programmatore deve richiedere esplicitamente la costruzione dell'oggetto.
---
# classi astratte
le classi astratte (abstract classes) sono classi che definiscono un'interfaccia comune per altre classi, ma che non possono essere istanziate direttamente.
una classe diventa astratta quando contiene, o eredita senza implementazione, almeno una funzione virtuale pura (pure virtual function).
1. Definire contratti comuni. Tutte le classi derivate devono rispettare un'interfaccia, ad esempio fornendo read().

2. Ridurre l'accoppiamento. Il codice che usa un sensore non deve dipendere dalla sua implementazione concreta.

3. Favorire l'estendibilità. Possiamo aggiungere HumiditySensor senza modificare il codice che utilizza l'interfaccia Sensor.

4. Facilitare i test. Possiamo creare un MockSensor che restituisce valori simulati, evitando di dipendere dall'hardware durante i test.

5. Riutilizzare codice comune. Una classe astratta può contenere anche funzionalità già implementate, condivise dalle classi derivate.
---
# Altre domande
se metto Virtual nella classe padre, poi devo scrivere il costruttore nella classe figlio?
No


