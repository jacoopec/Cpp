Gli smart pointers sono classi della C++ Standard Library che permettono di gestire automaticamente la memoria dinamica, riducendo il rischio di memory leak, dangling pointers e altri problemi legati all'utilizzo dei puntatori tradizionali.

Sono stati introdotti e consolidati nel C++ moderno, soprattutto a partire da C++11, e sono definiti nell'header <memory>.

La differenza fondamentale rispetto ai puntatori tradizionali è che *gli smart pointers gestiscono anche il ciclo di vita degli oggetti a cui puntano.*

Gli smart pointers risolvono i problemi dei puntatori normali attraverso il principio **RAII** (Resource Acquisition Is Initialization): la risorsa viene associata al ciclo di vita di un oggetto C++.
---
## std::unique_ptr — proprietà esclusiva
std::unique_ptr è uno smart pointer che possiede esclusivamente l'oggetto a cui punta.
È però possibile trasferire la proprietà attraverso std::move().

## std::shared_ptr — proprietà condivisa
std::shared_ptr permette a più smart pointers di condividere la proprietà dello stesso oggetto.

Quando utilizzare shared_ptr?
È utile quando più componenti devono mantenere in vita lo stesso oggetto e non esiste un unico proprietario naturale.

Ad esempio, in un'applicazione potresti avere una risorsa condivisa da più oggetti che devono poterla utilizzare indipendentemente.

Non dovresti però utilizzare shared_ptr per qualsiasi puntatore: il conteggio dei riferimenti introduce un costo e una semantica di proprietà più complessa.

## std::weak_ptr — riferimento non proprietario
std::weak_ptr permette di fare riferimento a un oggetto gestito da std::shared_ptr senza aumentare il numero dei proprietari.

