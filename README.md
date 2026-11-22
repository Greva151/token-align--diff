Adattare l'algoritmo di Needleman-Wunsch per ottenere un confronto tra versioni
diverse di un codice sorgente. Preparare un test con un file C++ da almeno 100 righe.
L'obiettivo è quello di dare priorità alla struttura dei blocchi del codice e poi ai
caratteri, per ipotizzare un matching strutturale dei vari body annidati. E' possibile
processare i token e considerarli come singoli caratteri con una adeguata funzione di
scoring. L'obiettivo è essere tolleranti a testi modificati (es. rinomina di variabili)
ma non confondere un identificatore con un numero. Opzionale: gli spazi/tab invece
possono essere aggiunti o tolti senza penalità. L'output deve indicare i cambiamenti
effettuati, come lista di azioni o stringa di cambiamento (- per cancellazione e
caratteri aggiunti o modificati)
