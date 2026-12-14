 std::shared_ptr viene utilizzato quando è necessaria una proprietà condivisa tra più componenti del software.
 Attenzione nella programmazione concorrente: il contatore dei riferimenti di shared_ptr è gestito in maniera thread-safe, ma questo non rende automaticamente thread-safe l'oggetto puntato. Per accedere contemporaneamente ai suoi dati potrebbe essere necessario utilizzare un mutex.

In generale, è preferibile utilizzare unique_ptr quando possibile e ricorrere a shared_ptr quando la proprietà condivisa è effettivamente necessaria.