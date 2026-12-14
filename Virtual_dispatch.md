Il virtual dispatch in C++ è il meccanismo attraverso il quale viene determinato a runtime quale implementazione di un metodo virtuale eseguire, in base al tipo effettivo dell'oggetto e non al tipo del puntatore o del riferimento utilizzato.

È il meccanismo alla base del polimorfismo dinamico.

I compilatori implementano generalmente il virtual dispatch attraverso due strutture:
- vtable (Virtual Table): tabella contenente gli indirizzi delle implementazioni delle funzioni virtuali.
- vptr (Virtual Pointer): puntatore interno all'oggetto che permette di accedere alla relativa vtable.