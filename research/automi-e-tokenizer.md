# Ricerca: automi a stati finiti e tokenizer

Appunti per il task 6: come trasformare un file sorgente in una sequenza di token, e la teoria che c'è dietro.

> Fa parte della cartella [`research/`](README.md). La parte su Needleman-Wunsch è in [`needleman-wunsch.md`](needleman-wunsch.md).

## Indice

**Parte 1: il tokenizer**
1. [Cos'è un token](#1-cosè-un-token)
2. [Perché lavorare sui token e non sui caratteri](#2-perché-lavorare-sui-token-e-non-sui-caratteri)
3. [Le categorie di token del C++](#3-le-categorie-di-token-del-c)
4. [Come si salva un token senza copiare il testo](#4-come-si-salva-un-token-senza-copiare-il-testo)
5. [Perché non basta tagliare sugli spazi](#5-perché-non-basta-tagliare-sugli-spazi)
6. [Come si taglia: decide il primo carattere](#6-come-si-taglia-decide-il-primo-carattere)
7. [Due modi di scriverlo](#7-due-modi-di-scriverlo)
8. [Le trappole più comuni](#8-le-trappole-più-comuni)
9. [Esercizi su carta](#9-esercizi-su-carta)

**Parte 2: la teoria degli automi**

10. [L'idea intuitiva](#10-lidea-intuitiva)
11. [Un automa che riconosce gli identificatori](#11-un-automa-che-riconosce-gli-identificatori)
12. [La definizione formale](#12-la-definizione-formale)
13. [Un esempio più ricco: i numeri](#13-un-esempio-più-ricco-i-numeri)
14. [Come si implementa un automa](#14-come-si-implementa-un-automa)
15. [NFA: automi non deterministici](#15-nfa-automi-non-deterministici)
16. [Il legame con le espressioni regolari](#16-il-legame-con-le-espressioni-regolari)
17. [Un lexer è un automa](#17-un-lexer-è-un-automa)
18. [Più di un automa: il lexer è un trasduttore](#18-più-di-un-automa-il-lexer-è-un-trasduttore)
19. [Il limite: gli automi non sanno contare](#19-il-limite-gli-automi-non-sanno-contare)
20. [La gerarchia di Chomsky](#20-la-gerarchia-di-chomsky)
21. [Un po' di storia](#21-un-po-di-storia)
22. [Collegamento con il codice del task](#22-collegamento-con-il-codice-del-task)
23. [Bibliografia](#23-bibliografia)

---

# Parte 1: il tokenizer

## 1. Cos'è un token

Un **token** è la "parola" di un linguaggio. In italiano sono le parole e la punteggiatura; in C++ sono i nomi di variabili, le keyword, i numeri, gli operatori, le parentesi…

Analogia con due frasi:

```
il gatto dorme
il cane dorme
```

Lettera per lettera l'algoritmo direbbe "g→c, a→a, t→n, t→e, o→-": cinque operazioni che non vogliono dire niente. Per parole invece:

```
il    gatto   dorme
il    cane    dorme
=     ~       =          →  "gatto è diventato cane"
```

In teoria dei compilatori il tokenizer si chiama **analizzatore lessicale** (o *lexer*, o *scanner*), ed è la prima fase di ogni compilatore.

## 2. Perché lavorare sui token e non sui caratteri

```cpp
int count = 0;          // versione vecchia
int total = 10;         // versione nuova
```

**Lettera per lettera** viene fuori un pasticcio: "c→t, o→o, u→t, n→a, t→l, 0→1, +0".

**Token per token**:

| Posizione | Vecchia | Nuova | Tipo |
|---|---|---|---|
| 0 | `int` | `int` | keyword |
| 1 | `count` | `total` | identificatore |
| 2 | `=` | `=` | operatore |
| 3 | `0` | `10` | numero |
| 4 | `;` | `;` | punteggiatura |

```
int   count   =   0    ;
int   total   =   10   ;
 =      ~     =   ~    =     →  "count rinominato in total, 0 diventato 10"
```

### Cosa cambia in Needleman-Wunsch

Quasi niente: la tabella, i bordi, il doppio ciclo e il backtracking restano **identici**. Cambia solo **cosa** si confronta.

| Con i caratteri | Con i token |
|---|---|
| `const char *str1` | array di token del primo file |
| `strlen(str1)` | numero di token |
| `str1[i - 1]` | token in posizione `i - 1` |
| `str1[i-1] == str2[j-1]` | stesso tipo **e** stesso testo? |
| `isMatch ? MATCH_SCORE : MISMATCH_PENALTY` | funzione `score(token1, token2)` |

### A cosa serve il tipo

Alla **funzione di scoring**. Con le lettere c'erano solo "uguali" e "diverse"; con i token si può dire **quanto** sono diversi:

| Coppia | Esempio | Cosa si vuole |
|---|---|---|
| identici | `int` / `int` | match pieno |
| identificatore / identificatore diverso | `count` / `total` | piccola penalità (è una rinomina) |
| numero / numero diverso | `0` / `10` | piccola penalità |
| identificatore / numero | `count` / `10` | **grande** penalità (la consegna dice di non confonderli) |
| `{` / qualcosa che non è `{` | `{` / `x` | **grande** penalità (la struttura ha la priorità) |

### Il percorso completo

```
file .cpp ──leggi──▶ buffer di caratteri ──tokenizer──▶ array di token
                                                             │
             (lo stesso per il secondo file)                 ▼
                                               Needleman-Wunsch sui token
                                                             │
                                                             ▼
                                                  lista di modifiche
```

## 3. Le categorie di token del C++

Lo standard C++ divide i token in:
- **identificatori**: `i`, `str1`, `costo_match`;
- **keyword**: `int`, `for`, `if`, `return`… Si leggono come gli identificatori e **poi** si controlla se sono in una lista;
- **letterali**: numeri (`10`, `3.14`, `0x1F`, `3.14f`), caratteri (`'a'`), stringhe (`"abc"`). Attenzione: in `-1` il `-` è un operatore a parte;
- **operatori e punteggiatura**: `{ } ( ) [ ] ; , + - * / = == <= ++ -> ::`…

Cose che **non sono token** e vanno scartate o gestite a parte:
- spazi, tab, a capo;
- commenti `// …` e `/* … */`;
- direttive del preprocessore `#include …` (la soluzione più semplice è un token unico per tutta la riga).

## 4. Come si salva un token senza copiare il testo

Si legge tutto il file in **un unico buffer** `char[]`, e ogni token salva solo **dove inizia** e **quanto è lungo**.

```
posizione:  0 1 2 3 4 5 6 7 8 9 10 11 12 13
buffer:     i n t   c o u n t   =      0  ;
```

| Token | Tipo | Inizio | Lunghezza |
|---|---|---|---|
| `int` | keyword | 0 | 3 |
| `count` | identificatore | 4 | 5 |
| `=` | operatore | 10 | 1 |
| `0` | numero | 12 | 1 |
| `;` | punteggiatura | 13 | 1 |

Vantaggi: nessuna allocazione per token, nessun leak possibile, il buffer si libera una volta sola.

- **Stampare** un token: `std::cout.write(buffer + start, length)` stampa esattamente `length` caratteri, senza bisogno del `\0`.
- **Confrontare** due token: prima le lunghezze, poi i caratteri. Il token **non ha il `\0`** in fondo.

### L'array dinamico (senza STL)

Il numero di token non si conosce finché non si è letto tutto il file. La soluzione è un **array che raddoppia**: quando è pieno si alloca un array grande il doppio, si copiano gli elementi, si cancella il vecchio.

- Accesso a `tokens[i]` in **O(1)**, fondamentale per Needleman-Wunsch.
- Ogni inserimento costa **O(1) ammortizzato**: le copie sono rare e "si pagano" con gli inserimenti economici. Vedi Cormen, capitolo sull'analisi ammortizzata, sezione *Dynamic tables*.
- Bisogna **raddoppiare**: ingrandire di +1 ogni volta porterebbe il costo totale a O(n²).
- Capacità iniziale **almeno 1**: raddoppiando 0 si resta a 0.

## 5. Perché non basta tagliare sugli spazi

L'idea più naturale ("un token sono i caratteri fino al prossimo spazio") non funziona, perché nel codice i token **non sono separati da spazi**:

| Riga | "Parole" separate da spazi | Token veri |
|---|---|---|
| `x=a+b;` | `x=a+b;` (una sola) | `x` `=` `a` `+` `b` `;` |
| `foo(x);` | `foo(x);` | `foo` `(` `x` `)` `;` |
| `for(int i=0;i<n;++i){` | `for(int` · `i=0;i<n;++i){` | 15 token |
| `printf("ciao mondo");` | `printf("ciao` · `mondo");` | `printf` `(` `"ciao mondo"` `)` `;` |

La funzione che classifica dovrebbe ritagliare di nuovo ogni "parola", e la stringa `"ciao mondo"` verrebbe spezzata a metà.

## 6. Come si taglia: decide il primo carattere

Si scorre il buffer **una volta sola** con due variabili:
- **`pos`**: dove si è arrivati;
- **`row`**: la riga corrente (parte da 1, aumenta a ogni `\n`).

A ogni giro si guarda il carattere in `pos`:

| Se il carattere è… | Cosa si fa |
|---|---|
| spazio, tab, `\n` | si salta (se è `\n`, `row++`) |
| `/` seguito da `/` o `*` | si salta il commento fino alla fine, **senza creare token** |
| lettera o `_` | si legge finché ci sono lettere, cifre o `_` → keyword o identificatore |
| cifra | si legge finché ci sono cifre, `.` o lettere (per `0x1F`, `3.14f`) → numero |
| `"` o `'` | si legge fino alla virgoletta di chiusura, **spazi compresi** → stringa/carattere |
| `#` | si legge fino a fine riga → direttiva |
| qualsiasi altra cosa | operatore o punteggiatura |

Per ogni token:
1. `start = pos` prima di leggerlo;
2. si avanza `pos` fino alla fine del token;
3. `length = pos - start`;
4. si crea il `Token` (inizio, lunghezza, tipo, riga) e lo si aggiunge all'array.

**L'ordine dei controlli conta**: il commento `//` va controllato **prima** dell'operatore `/`.

Gli spazi non sono il criterio per tagliare: sono solo "cose da saltare **tra** un token e l'altro".

### Due fasi: tagliare e classificare

Si può dividere il lavoro in due funzioni:
1. **tagliare**: il primo carattere dice fin dove continua il token;
2. **classificare**: dati inizio e lunghezza, si decide il tipo (prima lettera → keyword se è nella lista, altrimenti identificatore; prima cifra → numero; `"` → stringa; `{ } ( ) ;` → punteggiatura; il resto → operatore).

## 7. Due modi di scriverlo

Entrambi sono **automi a stati finiti** (vedi la parte 2).

| | Stato esplicito | Una funzione per tipo di token ⭐ |
|---|---|---|
| Idea | una variabile `enum class State` e un grande `switch (state)` | il ciclo principale guarda il primo carattere e chiama la funzione giusta |
| Stato | scritto in una variabile | **implicito**: è la funzione in cui ci si trova |
| Pro | è l'automa "da libro", facile da disegnare | funzioni corte, ognuna testabile da sola |
| Contro | lo `switch` diventa lungo | lo stato non si vede in una variabile |

**Non una struct di flag**: con più flag booleane (`inString`, `inComment`…) possono essere vere più flag insieme, in combinazioni senza senso. In ogni momento si è in **una sola** situazione, quindi basta **una** variabile di stato.

**Scelta fatta per il task**: una funzione per tipo di token.

## 8. Le trappole più comuni

1. **I cicli interni devono fermarsi anche al `\0`.** Una stringa senza virgoletta di chiusura o un `/*` senza `*/` farebbero leggere oltre la fine del buffer.
2. **I `\n` dentro i commenti `/* */`** vanno contati, altrimenti da lì in poi tutti i numeri di riga sono sbagliati.
3. **Keyword e identificatori** si leggono allo stesso modo. Il confronto con la lista delle keyword deve controllare **lunghezza e caratteri**.
4. **Escape nelle stringhe**: in `"ciao \"mondo\""` le virgolette precedute da `\` non chiudono la stringa. Quando si incontra `\` si salta anche il carattere successivo.
5. **Maximal munch** (il boccone più lungo): `<=` è un token solo, `counter1` è un token solo, `a---b` è `a` `--` `-` `b`.
6. **`<cctype>`** (`isalpha`, `isdigit`…) vuole un `unsigned char` convertito a `int`: con caratteri non ASCII (come la `è` nei commenti) un `char` negativo dà comportamento indefinito. Scrivere le proprie funzioni "è una lettera?" evita il problema.

### Ordine consigliato per scriverlo

1. spazi + identificatori/keyword + numeri + operatori di un carattere;
2. una funzione di **stampa dei token** (riga, tipo, testo);
3. commenti `//` e `/* */`;
4. stringhe e caratteri, con l'escape;
5. direttive `#`;
6. operatori di più caratteri (`<=`, `==`, `++`, `->`, `::`…).

## 9. Esercizi su carta

Per ognuno: lista dei token (testo e tipo) e, dove indicato, inizio, lunghezza e riga. Per ogni "taglio" chiedersi **perché** ci si è fermati lì.

**Livello 1: le basi**
1. `x = 5;`
2. `x=a+b;` → anche inizio e lunghezza (la `x` è in posizione 0)
3. `int count1 = 42;` → `count1` è un token solo o due?

**Livello 2: niente spazi, parentesi, keyword**

4. `foo(x, y);`
5. `for(int i=0;i<n;i++){` → quali sono keyword e quali identificatori?
6. `return x1+y2*3;`

**Livello 3: operatori di più caratteri**

7. `if (a <= b && c != d)`
8. `i++; j += 2; p->next = 0;`
9. `a---b` → `a` `--` `-` `b` oppure `a` `-` `--` `b`?

**Livello 4: commenti e stringhe**

10. `x = 1; // commento con "virgolette" e y = 2` → che fine fa la `y`?
11. `printf("ciao mondo\n");` → quanto è lungo il token della stringa?
12. `s = "una \"citazione\"";` → dove finisce la stringa?
13. Su due righe, con la riga di ogni token:
    ```
    a = 1; /* commento
    su due righe */ b = 2;
    ```

**Livello 5: casi cattivi**

14. `#include <iostream>` → un token o tanti? Motivare la scelta.
15. `int a2b = 0x1F + 3.14f;` → cosa sono `0x1F` e `3.14f`?
16. `x = y/z; /*/ ancora commento */ w = 3;` → dove finisce il commento?
17. `c = '\'';` → quanti token? Quanto è lungo il carattere?

<details>
<summary>🔒 Soluzioni (prova prima da solo!)</summary>

| # | Token | Note |
|---|---|---|
| 1 | `x` `=` `5` `;` | 4 token |
| 2 | `x`(0,1) `=`(1,1) `a`(2,1) `+`(3,1) `b`(4,1) `;`(5,1) | (inizio, lunghezza) |
| 3 | `int` `count1` `=` `42` `;` | `count1` è uno solo: dopo la prima lettera le cifre continuano l'identificatore |
| 4 | `foo` `(` `x` `,` `y` `)` `;` | 7 token |
| 5 | `for` `(` `int` `i` `=` `0` `;` `i` `<` `n` `;` `i` `++` `)` `{` | 15 token; keyword: `for`, `int` |
| 6 | `return` `x1` `+` `y2` `*` `3` `;` | 7 token |
| 7 | `if` `(` `a` `<=` `b` `&&` `c` `!=` `d` `)` | 10 token |
| 8 | `i` `++` `;` `j` `+=` `2` `;` `p` `->` `next` `=` `0` `;` | 13 token |
| 9 | `a` `--` `-` `b` | maximal munch: da sinistra si prende sempre l'operatore più lungo possibile |
| 10 | `x` `=` `1` `;` | 4 token: la `y` e le virgolette sono nel commento |
| 11 | `printf` `(` `"ciao mondo\n"` `)` `;` | la stringa è lunga **14** caratteri nel sorgente: `\n` sono due caratteri, `\` e `n` |
| 12 | `s` `=` `"una \"citazione\""` `;` | la stringa finisce all'ultima `"` non preceduta da `\`; è lunga 19 |
| 13 | riga 1: `a` `=` `1` `;` · riga 2: `b` `=` `2` `;` | il `\n` dentro il commento va contato |
| 14 | scelta libera | la più semplice: un token "direttiva" per tutta la riga |
| 15 | `int` `a2b` `=` `0x1F` `+` `3.14f` `;` | `0x1F` è un intero esadecimale, `3.14f` un `float`: il numero deve accettare anche lettere e `.` dopo la prima cifra |
| 16 | `x` `=` `y` `/` `z` `;` `w` `=` `3` `;` | 10 token: il `*/` **non** può riusare la `*` di `/*`, quindi il commento finisce al `*/` finale |
| 17 | `c` `=` `'\''` `;` | 4 token; il carattere è lungo 4 (`'`, `\`, `'`, `'`) |

</details>

---

# Parte 2: la teoria degli automi

## 10. L'idea intuitiva

Un **automa a stati finiti** è una "macchina" semplicissima che:
- si trova sempre in **uno** di un numero **finito** di stati;
- legge l'input **un simbolo alla volta**, da sinistra a destra, senza mai tornare indietro;
- a ogni simbolo **cambia stato** seguendo regole fisse;
- alla fine **accetta** o **rifiuta** l'input, a seconda dello stato in cui si trova.

Non ha memoria, a parte lo stato in cui si trova.

**Esempio: il tornello della metro.**

```
                     moneta
          ┌────────────────────────────┐
          │                            ▼
    ┌──────────┐                ┌────────────┐
───▶│ BLOCCATO │                │ SBLOCCATO  │
    └──────────┘                └────────────┘
       │    ▲                      │     ▲
spinta └────┘                      │     └────┘ moneta
          ▲                        │
          └────────────────────────┘
                     spinta
```

| Stato | Evento | Nuovo stato |
|---|---|---|
| Bloccato | moneta | Sbloccato |
| Sbloccato | spinta | Bloccato (si passa) |
| Bloccato | spinta | Bloccato |
| Sbloccato | moneta | Sbloccato (la moneta è persa) |

Anche un semaforo, un distributore automatico o un ascensore sono automi a stati finiti.

## 11. Un automa che riconosce gli identificatori

Regola del C++: un identificatore **inizia con una lettera o `_`** e poi continua con **lettere, cifre o `_`**.

```
                 lettera / _
    ┌────────┐ ───────────────▶ ╔════════╗ ──┐ lettera / cifra / _
───▶│ INIZIO │                  ║  NOME  ║   │
    └────────┘                  ╚════════╝ ◀─┘
        │                           │
        │ cifra o altro             │ altro
        ▼                           ▼
    ┌────────┐                 fine token
    │ ERRORE │
    └────────┘
```

`NOME` ha il doppio bordo: è uno **stato accettante**.

| Input | Percorso | Risultato |
|---|---|---|
| `count1` | INIZIO →c NOME →o NOME → … →1 NOME | ✅ accettato |
| `_tmp` | INIZIO →_ NOME →t NOME → … | ✅ accettato |
| `1abc` | INIZIO →1 ERRORE | ❌ rifiutato |

## 12. La definizione formale

Un **DFA** (*Deterministic Finite Automaton*) è una quintupla **(Q, Σ, δ, q₀, F)**:

| Simbolo | Nome | Nell'esempio degli identificatori |
|---|---|---|
| **Q** | insieme finito di **stati** | {INIZIO, NOME, ERRORE} |
| **Σ** | **alfabeto** | i caratteri |
| **δ** | **funzione di transizione** Q × Σ → Q | "da INIZIO con una lettera vai in NOME"… |
| **q₀** | **stato iniziale** | INIZIO |
| **F** | insieme degli **stati accettanti** | {NOME} |

La funzione δ si scrive come **tabella di transizione**:

| Stato \ carattere | lettera o `_` | cifra | altro |
|---|---|---|---|
| INIZIO | NOME | ERRORE | ERRORE |
| NOME | NOME | NOME | *fine token* |
| ERRORE | ERRORE | ERRORE | ERRORE |

**Deterministico** = per ogni coppia (stato, simbolo) c'è **esattamente una** mossa possibile.

## 13. Un esempio più ricco: i numeri

Riconoscere `42` e `3.14`, ma non `3.`:

```
            cifra             .              cifra
  ┌────────┐ ─────▶ ╔════════╗ ──▶ ┌───────┐ ─────▶ ╔══════════╗
─▶│ INIZIO │        ║ INTERO ║     │ PUNTO │        ║ DECIMALE ║
  └────────┘        ╚════════╝     └───────┘        ╚══════════╝
                      │    ▲                          │      ▲
                cifra └────┘                    cifra └──────┘
```

- `42` → INIZIO → INTERO → INTERO ✅
- `3.14` → INTERO → PUNTO → DECIMALE → DECIMALE ✅
- `3.` → finisce in PUNTO, che **non** è accettante ❌

Lo stato PUNTO "ricorda" che si è visto il punto ma manca ancora una cifra: **lo stato è la memoria dell'automa**.

### Altri due automi utili per il tokenizer

**Stringa con escape** (si parte dopo aver letto la `"` iniziale):

| Stato | Carattere | Nuovo stato |
|---|---|---|
| DENTRO | `"` | **FINE** (accettante) |
| DENTRO | `\` | ESCAPE |
| DENTRO | `\0` | ERRORE (stringa non chiusa) |
| DENTRO | altro | DENTRO |
| ESCAPE | qualsiasi (tranne `\0`) | DENTRO |

**Commento a blocchi** (si parte dopo aver letto `/*`):

| Stato | Carattere | Nuovo stato |
|---|---|---|
| DENTRO | `*` | STELLA |
| DENTRO | `\0` | ERRORE (commento non chiuso) |
| DENTRO | altro | DENTRO (se è `\n`, `row++`) |
| STELLA | `/` | **FINE** |
| STELLA | `*` | STELLA |
| STELLA | altro | DENTRO |

Lo stato STELLA ("ho appena visto una `*`") è la chiave dell'esercizio 16: in `/*/` la `/` arriva quando si è in DENTRO, non in STELLA, quindi non chiude il commento.

## 14. Come si implementa un automa

1. **Tabella di transizione**: una matrice `transizione[stato][classe_carattere]` e un ciclo che fa `stato = transizione[stato][c]`. È velocissimo, ed è quello che generano `lex` e `flex`.
2. **`switch` sullo stato**: una variabile `enum` e un grande `switch`.
3. **Stato implicito nel codice**: ogni stato è un punto del programma o una funzione.

Sono tutti lo **stesso automa**, scritto in modi diversi.

## 15. NFA: automi non deterministici

Nella variante **NFA** (*Nondeterministic Finite Automaton*) per lo stesso (stato, simbolo) ci possono essere **più mosse**, o mosse "gratis" senza leggere niente (transizioni ε). L'automa "prova tutte le strade in parallelo" e accetta se almeno una arriva in uno stato accettante.

**Rabin e Scott (1959)** hanno dimostrato che **gli NFA non sono più potenti dei DFA**: ogni NFA si trasforma in un DFA equivalente (*costruzione dei sottoinsiemi*), ma il DFA può avere fino a **2ⁿ** stati. Per questo lavoro hanno ricevuto il premio Turing nel 1976.

## 16. Il legame con le espressioni regolari

| Regex | Significato |
|---|---|
| `[a-zA-Z_][a-zA-Z0-9_]*` | identificatore |
| `[0-9]+(\.[0-9]+)?` | numero intero o decimale |
| `//.*` | commento su una riga |

**Teorema di Kleene (1956)**: regex e automi a stati finiti descrivono **esattamente gli stessi linguaggi**, i **linguaggi regolari**.

Quando si usa `grep` o una regex in un editor, dietro le quinte viene costruito un automa (*costruzione di Thompson*, 1968: regex → NFA).

## 17. Un lexer è un automa

Un tokenizer è un automa che riconosce **l'unione** di tutti i tipi di token, con due regole in più:
- **maximal munch**: si continua finché si può, e si taglia nel punto più lontano in cui si era in uno stato accettante;
- **priorità**: se una parola è sia keyword sia identificatore (`for`), vince la keyword.

Lavora in **O(n)**: una sola passata sul file e un numero costante di operazioni per carattere.

## 18. Più di un automa: il lexer è un trasduttore

### Accettare contro tradurre

Un DFA, per come è definito al §12, dà **una sola risposta** alla fine della lettura: la stringa appartiene al linguaggio (stato finale accettante) oppure no. Un tokenizer invece non deve dire "sì" o "no" al file: deve **produrre qualcosa mentre legge**, cioè la sequenza dei token.

Un automa che produce un output si chiama **trasduttore a stati finiti** (*finite-state transducer*). Alla definizione del DFA si aggiungono due ingredienti:

| | DFA | Trasduttore |
|---|---|---|
| stati, alfabeto, stato iniziale | Q, Σ, q₀ | Q, Σ, q₀ |
| transizioni | δ : Q × Σ → Q | δ : Q × Σ → Q |
| **alfabeto di uscita** | — | **Γ** |
| **funzione di uscita** | — | **λ** |
| risultato | accetta / rifiuta | una stringa su Γ |

### Moore e Mealy: dove nasce l'output

Esistono due modi classici di definire λ:

- **Macchina di Moore** (Edward Moore, 1956): λ : Q → Γ. L'output dipende **solo dallo stato** in cui si entra. Ogni stato ha "la sua" uscita.
- **Macchina di Mealy** (George Mealy, 1955): λ : Q × Σ → Γ. L'output dipende **dallo stato e dal carattere letto**, cioè è attaccato alle **frecce**, non ai cerchi. Nei disegni si scrive `a / x` sulla freccia: "leggo `a`, emetto `x`".

I due modelli hanno la stessa potenza: ogni macchina di Moore si può trasformare in una di Mealy equivalente e viceversa. Passando da Mealy a Moore, però, può servire qualche stato in più.

Nella forma più generale, se una transizione può emettere **zero o più** simboli (λ : Q × Σ → Γ*), si parla di **trasduttore sequenziale**.

### Il tokenizer è una macchina di Mealy

Guardiamo quando il tokenizer produce un token: **mai** solo perché si trova in uno stato, ma sempre quando, **in un certo stato, legge un certo carattere**. Ad esempio:

```
Identifier ──[lettera, cifra, _] / ε──▶ Identifier          (continua, non emette niente)
Identifier ──[qualsiasi altro]   / ⟨ID⟩──▶ Start             (chiude ed emette il token)
```

Lo stesso stato `Identifier` emette o non emette a seconda del carattere: l'output sta sulle frecce, quindi è una **macchina di Mealy**, anzi un trasduttore sequenziale, perché quasi tutte le transizioni emettono la stringa vuota ε.

Tre dettagli per essere precisi:

1. **Il "rileggere" il carattere.** Quando un token si chiude, il codice torna in `Start` **senza avanzare** `pos`, così il carattere viene riletto. È solo una comodità di scrittura: formalmente equivale a un'unica transizione che emette il token *e* fa subito quello che `Start` farebbe con quel carattere. Ogni carattere viene comunque letto un numero costante di volte, quindi il costo resta O(n).
2. **Il testo del token.** L'alfabeto di uscita Γ deve essere finito, mentre i nomi delle variabili sono infiniti. Si può pensare che il trasduttore **ricopi in uscita i caratteri letti** e inserisca dei separatori con il tipo: `x=1` diventa `⟨ID⟩x⟨OP⟩=⟨NUM⟩1`. Salvare inizio e lunghezza (§4) è solo un modo efficiente di rappresentare la stessa uscita, senza copiare.
3. **Il contatore di righe.** `row` può crescere senza limite, e un automa finito non sa contare (§19). Però **nessuna transizione dipende da `row`**: è solo un'annotazione aggiunta all'output, non fa parte degli stati. L'automa che decide dove tagliare resta finito. Lo stesso vale per `pos`.

### La configurazione

Per descrivere un automa "a metà lettura" non basta lo stato: serve anche sapere **dove** si è arrivati nell'input e **che cosa** si è già prodotto. Questa fotografia completa si chiama **configurazione** (o *descrizione istantanea*, in Hopcroft-Motwani-Ullman):

```
(stato corrente, posizione nell'input, output prodotto finora)
```

Un passo di calcolo è una relazione fra configurazioni, scritta `C ⊢ C'`: "dalla configurazione C, leggendo un carattere, si passa a C'". L'intera esecuzione è una catena `C₀ ⊢ C₁ ⊢ C₂ ⊢ … ⊢ C_fine`.

Nel codice, la configurazione è esattamente la `struct Lexer`:

| Configurazione | Campo di `Lexer` |
|---|---|
| stato corrente | `state` |
| posizione nell'input | `pos` (più `str`, il nastro di input) |
| output prodotto finora | `tokens` |
| token in costruzione | `current` (la parte di output non ancora emessa) |
| annotazione (non fa parte dell'automa) | `row` |

E una funzione `stepStato(Lexer *lexer)` è un singolo passo `C ⊢ C'`: prende la configurazione, legge un carattere e la aggiorna.

### Un'altra annotazione: dove è iniziato un commento

Un commento a blocchi non chiuso va segnalato con la riga in cui si **apre**, ma quando l'automa arriva a `\0` l'unica riga che conosce è `row`, che nel frattempo è arrivata a fine file. Stringhe e char non hanno il problema, perché il token aperto (`current`) si ricorda la sua riga; un commento invece non è un token, e in `stateSlash` il token provvisorio viene cancellato appena si riconosce `/*`.

Serve quindi un'altra **annotazione** nella configurazione: un campo scritto nella transizione `Slash → BlockComment` e letto solo nei messaggi d'errore. Come `row`, nessuna transizione dipende da lui, quindi l'automa resta finito.

Due modi di farlo:

| | Campo | Dove si imposta | Chi lo usa |
|---|---|---|---|
| **scelto** | `commentStartRow` | solo all'apertura di `/*` | gli errori dei commenti; stringhe e char continuano a usare `current->row` |
| alternativa | `startRow` | all'ingresso in **qualunque** costrutto (in `openToken` e all'apertura di `/*`) | **tutti** gli errori "non chiuso", con una regola sola |

L'alternativa è più uniforme (una sola domanda, "dove è iniziato quello che sto leggendo?", con una sola risposta), ma per i token ripete un'informazione che `current->row` ha già: due campi con lo stesso valore rischiano di smettere di coincidere se un giorno se ne aggiorna uno solo. Visto che il problema riguarda solo i commenti, si è scelto il campo specifico.

## 19. Il limite: gli automi non sanno contare

Un automa a stati finiti ha memoria **finita**: non può riconoscere le **parentesi bilanciate** `((()))` con profondità qualsiasi, perché dovrebbe "contarle". Si dimostra con il **pumping lemma** per i linguaggi regolari.

- riconoscere i **singoli token** (`{`, `count`, `42`) → un automa basta ✅
- capire come sono **annidati i blocchi** `{ { } { { } } }` → un automa **non** basta ❌

Per l'annidamento serve uno **stack**: un automa più uno stack è un **automa a pila** (*pushdown automaton*), che riconosce i **linguaggi liberi dal contesto**, cioè quelli descritti dalle grammatiche dei linguaggi di programmazione.

```
codice ──▶ LEXER (automa a stati finiti) ──▶ token ──▶ PARSER (automa a pila) ──▶ albero
```

**Per il task**: il tokenizer è il lexer. Per il "matching strutturale dei body annidati" della consegna, per sapere quale `{` si chiude con quale `}` serve uno **stack** (come quello del codice del prof in `lezione21.cpp`).

## 20. La gerarchia di Chomsky

Noam Chomsky (1956) ha classificato i linguaggi per "potenza":

| Tipo | Linguaggi | Macchina che li riconosce | Esempio |
|---|---|---|---|
| 3 | **regolari** | automa a stati finiti | identificatori, numeri |
| 2 | **liberi dal contesto** | automa a pila | parentesi bilanciate, sintassi del C++ |
| 1 | dipendenti dal contesto | automa linearmente limitato | aⁿbⁿcⁿ |
| 0 | ricorsivamente enumerabili | **macchina di Turing** | tutto ciò che è calcolabile |

Ogni livello contiene quello sotto. Il tokenizer vive al livello più semplice.

## 21. Un po' di storia

- **1943**, McCulloch e Pitts: modellano i neuroni con qualcosa di molto simile agli automi finiti.
- **1955**, Mealy: macchine a stati finiti con output sulle transizioni, per progettare circuiti sequenziali.
- **1956**, Moore: macchine con output sugli stati, nei *Gedanken-experiments on Sequential Machines*.
- **1956**, Kleene: equivalenza fra regex e automi.
- **1956**, Chomsky: la gerarchia dei linguaggi.
- **1959**, Rabin e Scott: definizione formale di DFA e NFA ed equivalenza fra i due (premio Turing 1976).
- **1968**, Thompson: algoritmo da regex a NFA, usato negli editor Unix e poi in `grep`.
- **1975**, `lex` (Lesk e Schmidt): genera automaticamente un lexer in C da una lista di regex. Il successore `flex` si usa ancora oggi.

## 22. Collegamento con il codice del task

Con l'approccio "una funzione per tipo di token":
- **ogni funzione è uno stato** (o un gruppo di stati): quella che legge gli identificatori è lo stato `NOME` del §11;
- **il ciclo principale è lo stato `INIZIO`**: guarda il primo carattere e "transita" nella funzione giusta;
- **il ciclo interno di ogni funzione** sono le frecce che tornano sullo stesso stato;
- **uscire dalla funzione** è la transizione "altro → fine token".

Con il refactoring "una funzione per stato" (vedi `TODO.md`) la corrispondenza diventa uno a uno con la definizione formale:
- `enum class State` è l'insieme degli stati Q, `State::Start` è q₀ e `State::End` lo stato finale;
- la `struct Lexer` è la **configurazione** (§18);
- ogni funzione `stepStato` è la parte di δ (e di λ) che riguarda **uno** stato: le frecce che escono da quel cerchio;
- lo `switch` del ciclo principale è la "mappa" che, dato lo stato corrente, sceglie quale funzione applicare.

Per l'orale: disegnare gli automi dei token (identificatore, numero, stringa con escape, commento a blocchi) e mostrare come ognuno corrisponde a una funzione del codice.

## 23. Bibliografia

- A. V. Aho, M. S. Lam, R. Sethi, J. D. Ullman, *Compilers: Principles, Techniques, and Tools* ("Dragon Book"), capitolo 3 (analisi lessicale).
- J. E. Hopcroft, R. Motwani, J. D. Ullman, *Introduction to Automata Theory, Languages, and Computation*.
- M. Sipser, *Introduction to the Theory of Computation*, capitolo 1 (linguaggi regolari).
- G. H. Mealy, *A Method for Synthesizing Sequential Circuits*, Bell System Technical Journal, 1955.
- E. F. Moore, *Gedanken-experiments on Sequential Machines*, in *Automata Studies*, Princeton University Press, 1956.
- S. C. Kleene, *Representation of events in nerve nets and finite automata*, 1956.
- N. Chomsky, *Three models for the description of language*, IRE Transactions on Information Theory, 1956.
- M. O. Rabin, D. Scott, *Finite automata and their decision problems*, IBM Journal of Research and Development, 1959.
- K. Thompson, *Regular expression search algorithm*, Communications of the ACM, 1968.
- Cormen, Leiserson, Rivest, Stein, *Introduzione agli algoritmi*, capitolo sull'analisi ammortizzata (tabelle dinamiche).
