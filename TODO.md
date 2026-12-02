# TODO

## Idee di refactoring

### Dividere il tokenizer in una funzione per stato

`case State::Start` sta diventando molto lungo, e con stringhe, char, direttive
e operatori di più caratteri crescerà ancora.

**Passo 1: piccole funzioni ausiliarie** (facile, si può fare subito)
- `isWhitespace(character)` al posto di `' ' || '\t' || '\r'`
- `singleCharType(character)`: restituisce il `TokenType` dei token di un
  carattere (oggi c'è un `if/else` dentro l'ultimo ramo di `Start`)

**Passo 2: una funzione per stato**
- raggruppare lo stato dell'automa in una struct (non è OOP: struct C con
  funzioni libere, come `AlignmentTable`):
  ```cpp
  struct Lexer {
    const char *str;
    int pos;
    int row;
    State state;
    Token *current;
    TokenVector *tokens;
  };
  ```
- ogni stato diventa una funzione con un solo parametro, ad esempio
  `void stepStart(Lexer *const lexer)`, `stepIdentifier`, `stepNumber`, ...
- anche `openToken` e `closeToken` prendono solo il `Lexer`
- lo `switch` nel `tokenizer` diventa la "mappa dell'automa": ogni `case`
  chiama solo la funzione del suo stato
- i commenti dei singoli stati (ad esempio quello di `Number`) vanno sopra la
  funzione corrispondente

**Accortezze**
- fare una funzione per **ogni** stato, anche quelli corti, così chi legge sa
  sempre dove cercare
- uscita dal ciclo: al posto di `isReading` si può aggiungere uno stato `End`
  (lo stato finale F della definizione dell'automa (Q, Σ, δ, q₀, F))
- prima e dopo il refactoring rilanciare gli stessi test: l'output deve essere
  identico (`x=ab;`, `f(x, y);`, `a/b`, `x-1`, `1e-5;`, `0xe+1`,
  `if(a){b[i]=1e-5;}`, `a\nb`, ...)

## Idee per la funzione di score

### Distinguere le keyword che sono tipi dalle altre

Versione attuale (semplice): tutte le coppie di keyword diverse hanno lo stesso
score.

Versione più fine:
- una seconda lista con le keyword che sono **tipi**: `int`, `double`, `float`,
  `char`, `bool`, `long`, `short`, `signed`, `unsigned`, `void`, `auto`,
  `wchar_t`, `char8_t`, `char16_t`, `char32_t`
- tipo contro tipo (`int` → `double`): **piccolo mismatch** (score tra
  `2 × GAP` e 0), perché cambiare il tipo di una variabile è una modifica
  normale e l'output diventa "`int` → `double`"
- tutte le altre coppie di keyword diverse (`int` → `while`,
  `return` → `class`): **divieto** (score < `2 × GAP`), perché non sono "la
  stessa cosa modificata" e l'output diventa "cancellato `int`, inserito
  `while`"
- la stessa idea vale per gli operatori: `+` contro `-` o `<` contro `<=`
  (stessa famiglia: aritmetici, confronto, assegnamento) è un piccolo
  mismatch, mentre `+` contro `->` è un divieto

Promemoria sulla soglia: con la regola "in caso di parità vince la diagonale",
per vietare una coppia serve uno score **strettamente minore** di `2 × GAP`.

### Gap affini (algoritmo di Gotoh)

Limite del GAP fisso: aggiungere 10 token di fila costa come aggiungerne 10
sparsi nel file, ma nel codice un blocco aggiunto tutto insieme è **una**
modifica, non dieci.

Idea dei gap affini:
- **aprire** un buco costa tanto (`GAP_OPEN`, ad esempio -6)
- **allungarlo** costa poco (`GAP_EXTEND`, ad esempio -1)
- un buco lungo `k` costa `GAP_OPEN + (k - 1) × GAP_EXTEND`
- così l'algoritmo preferisce pochi buchi lunghi a tanti buchi corti, che per
  il codice (righe o blocchi aggiunti/tolti) è molto più naturale

Costo:
- servono **tre** tabelle invece di una: una per "l'ultimo passo era un match
  o una sostituzione", una per "sono dentro un buco in alto" e una per "sono
  dentro un buco a sinistra"
- complessità sempre O(n·m) in tempo, ma memoria circa tripla
- teoria e riferimenti in `ricerca/needleman-wunsch.md` (Gotoh, 1982)
