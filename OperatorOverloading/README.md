L'operator overloading (sovraccarico degli operatori) è una funzionalità del C++ che permette di ridefinire il comportamento degli operatori esistenti (+, -, ==, <<, ecc.) quando vengono applicati a oggetti di classi definite dal programmatore.

Con i tipi primitivi, il suo comportamento è già definito, Ma cosa succede se vogliamo sommare due oggetti di una classe definita da noi?
Il compilatore non sa automaticamente come sommare due oggetti Vector2D.

Possiamo però specificare il comportamento dell'operatore + attraverso una funzione chiamata operator+.

Categoria	           Operatori	           Utilizzo
Aritmetici	          +, -, *, /, %	       Operazioni matematiche
Confronto	        ==, !=, <, >, <=, >=	Confronto tra oggetti
Assegnazione     	=, +=, -=, *=	       Assegnazione e aggiornamento
Incremento	        ++, --	               Incremento e decremento
Accesso            	[]	                   Accesso agli elementi
Chiamata	        ()	                   Utilizzo di un oggetto come funzione
Stream	            <<, >>	                Scrittura e lettura
Accesso indiretto	*, ->	                Dereferenziazione e accesso ai membri


---

Differenza tra **function overloading** e **operator overloading**: Entrambi sono esempi di polimorfismo statico, perché il compilatore seleziona l'implementazione appropriata durante la compilazione.