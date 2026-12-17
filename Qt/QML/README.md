Struttura dichiarativa
Invece di istanziare un oggetto C++ e chiamarne i metodi
In QML si dichiara direttamente il componente e le sue proprietà:
Proprietà personalizzate
QML consente di definire nuove proprietà all'interno degli oggetti.
Property binding
Una delle funzionalità più importanti di QML è il collegamento automatico tra proprietà.
Anche QML utilizza il meccanismo dei signal e slot di Qt.
Button {
    onClicked: {
        window.counter++
    }
}


clicked è il signal emesso dal pulsante, mentre onClicked è il relativo signal handler. Il codice al suo interno utilizza la sintassi JavaScript.


Strumento	Funzione
Q_OBJECT	Abilita il Meta-Object System
Q_PROPERTY	Espone proprietà C++ a QML
Q_INVOKABLE	Rende un metodo C++ richiamabile da QML
signals	Notifica eventi e cambiamenti
slots	Permette di richiamare funzioni C++ anche da QML, se esposte
qmlRegisterType()	Registra una classe C++ come tipo QML
