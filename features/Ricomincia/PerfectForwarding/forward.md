# std::forward
è una funzione della C++ Standard Library, definita nell'header <utility>, che permette di preservare la categoria di valore (lvalue o rvalue) di un argomento quando viene passato da una funzione template a un'altra funzione.

È lo strumento fondamentale per implementare il **perfect forwarding**.

# Senza std::fforward()
Anche quando wrapper() riceve un rvalue, value è un'espressione lvalue, perché è una variabile con un nome.

Quindi process(value) chiama sempre la versione che accetta int&.


std::forward<T>() utilizza il tipo dedotto T per preservare la categoria dell'argomento originale.
Chiamata	Tipo dedotto T	Risultato
wrapper(x)	int&	process(int&)
wrapper(20)	int	process(int&&)
wrapper(std::move(x))	int	process(int&&)

# std::move e std::forward
Questa è la distinzione più importante:
std::move(x)	                                  std::forward<T>(x)
Converte sempre l'espressione in un xvalue	Preserva la categoria originale in base a T
Non richiede un template                         	Si usa tipicamente con un tipo template dedotto
Indica che le risorse possono essere trasferite	    Permette di inoltrare correttamente un argomento
Utilizzato nelle move semantics            	Utilizzato nel perfect forwarding


Uno degli utilizzi principali è la realizzazione di factory functions, cioè funzioni generiche che costruiscono oggetti.



