Il virtual dispatch è il meccanismo attraverso cui C++ determina quale implementazione di un metodo virtuale eseguire durante il runtime, in base al tipo effettivo dell'oggetto.

È il meccanismo alla base del polimorfismo dinamico.

vtable (virtual table): tabella contenente i riferimenti alle implementazioni delle funzioni virtuali.

vptr (virtual pointer): puntatore interno all'oggetto che permette di individuare la vtable appropriata.