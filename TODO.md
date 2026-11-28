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
