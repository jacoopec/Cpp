Permette di utilizzare oggetti di classi differenti attraverso un'interfaccia comune, ottenendo comportamenti diversi in base al tipo effettivo dell'oggetto.
**virtual** indica che un metodo può essere ridefinito dalle classi derivate e che la chiamata può essere risolta dinamicamente.

**override** indica esplicitamente che un metodo sta ridefinendo un metodo virtuale della classe base.

In molti casi vogliamo definire una classe base che rappresenti soltanto un'interfaccia comune.

Possiamo farlo attraverso i metodi virtuali puri:

>>virtual type function_name() = 0

