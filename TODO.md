# TODO

## Bug aperti

Nessuno al momento.

- [ ] Aggiungere un file di test con `/` e `*` dentro i commenti a blocchi
  (`/* x / y */`, `/** a ** b **/`, `/**/`, `/***/`, commento su più righe),
  così il bug degli stati scambiati (sistemato in `ecc6c06`) non torna.

## Rifinire il refactoring del tokenizer

Fatto: una funzione per stato, `struct Lexer`, stato `End`, `isWhiteSpace`.
Restano:

- [ ] **commento fuori posto**: "i commenti non li prendo in considerazione..."
  sta sopra `stateNumberExponent` ma parla di `stateSlash`
- [ ] **`assert` dentro un `if`** in `openToken`: l'`if` è inutile, basta
  l'`assert`
- [ ] **puntatore o riferimento**: `openToken`/`closeToken` prendono
  `Lexer *const`, le funzioni di stato `Lexer &`. Usarne uno solo (nel resto
  del progetto si passano puntatori)
- [ ] **`isReading` ridondante**: il ciclo può essere
  `while (lexer.state != State::End)`, con `case State::End: assert(false);`
- [ ] **rami doppi in `stateStart`**: "punteggiatura" e "carattere non
  previsto" fanno la stessa cosa
- [ ] **`stateSlash` con `/=`**: `current->type = TokenType::Operator` non
  serve, il token è già `Operator`
- [ ] commento sopra `Lexer` da riscrivere come descrizione (ora è la frase del
  vecchio TODO)
- [ ] riga vuota all'inizio di `stateStart`
- [ ] refuso "carette" in `stateCharEscape`
- [ ] `singleCharType(character)`: restituisce il `TokenType` dei token di un
  carattere, al posto dell'`if/else` nell'ultimo ramo di `stateStart`

Prima e dopo ogni modifica rilanciare i test: l'output deve restare identico
(`cmp` tra l'output di prima e quello di dopo).

## Struttura del progetto

- [ ] **`needlemanWunsch` non deve stampare**: restituisce le azioni (con la
  lunghezza per riferimento) e la stampa la fa `main`. Così l'algoritmo non
  dipende da `print.h` e non riceve `showMatches`
- [ ] **`COLOR_RESET` solo dopo le righe colorate**: ora viene stampato anche
  per i match nascosti, e nell'output su file si accumulano sequenze
  `\033[0m`
- [ ] **`static const`**: ridondante (una `const` a livello di file ha già
  collegamento interno). Toglierlo o usarlo ovunque, ma in modo coerente
- [ ] **`.clang-format`** nel repository e un passaggio su tutti i file (le
  firme con `static` hanno le righe di continuazione disallineate)
- [ ] **`make debug`**: target che compila con
  `clang++ -g -fsanitize=address,undefined` in un eseguibile separato
- [ ] **modulo `score`** separato da `needleman_wunsch`, per sperimentare
  punteggi diversi senza toccare l'algoritmo

## Commenti e documentazione

- [ ] `main.cpp`: le 60 righe di teoria GATTO/GATO vanno in
  `ricerca/needleman-wunsch.md`; in testa a `main.cpp` basta una riga su cosa
  fa il programma
- [ ] `print.cpp`: il commento di `<iomanip>` dice ancora "e dei token"
- [ ] `ricerca/README.md`: il titolo è ancora "Theory notes for project 06"
- [ ] `main.cpp`: il messaggio "mancano dei parametri" compare anche quando
  sono troppi; meglio "uso: aligndiff [-f] vecchio.cpp nuovo.cpp"

## Memoria e prestazioni

Oggi la tabella è O(n·m): sui file da 5000 righe (circa 25 000 token) servono
circa 3 GB; il limite pratico con 16 GB di RAM è intorno a 40 000 token per
file.

### Togliere prefisso e suffisso comuni (facile)

Prima di Needleman-Wunsch si saltano i token uguali all'inizio e alla fine dei
due file. È un ciclo lineare, e la tabella si riduce alla sola zona
modificata, che di solito è una piccola parte del file. Lo fanno quasi tutti i
tool di diff.

### Hirschberg

Stesso allineamento ottimo con memoria O(n + m), circa il doppio del tempo.
Teoria in `ricerca/needleman-wunsch.md`.

### Allineamento a due livelli

Prima si allineano le **righe** (molte meno dei token), poi si usa
Needleman-Wunsch sui token solo dentro le righe cambiate. È l'idea di
`git diff --word-diff`.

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

### Rinomine troppo economiche

Con `RENAME_SCORE = 0` una funzione tolta non esce come un blocco di `-`:
l'algoritmo la "trasforma" nella funzione vicina, se ha la stessa struttura.
Esempio in `test/registro_v1.cpp` → `registro_v2.cpp`:

```
~ 100   106    minGrade ---> countPassed
~ 101   107    worst ---> passed
~ 109   116    int countPassed ---> bool hasFailed
```

Da provare: una rinomina leggermente negativa, oppure i gap affini (sotto).

### Gap affini (algoritmo di Gotoh)

Limite del GAP fisso: aggiungere 10 token di fila costa come aggiungerne 10
sparsi nel file, ma nel codice un blocco aggiunto tutto insieme è **una**
modifica, non dieci.

Esempio concreto (`test/test1.cpp` → `test2.cpp`): per `x = x - 1;` contro
`x = x * 2; sum(1, 2);` l'algoritmo accoppia l'`1` vecchio con l'`1` dentro
`sum(1, 2)` e spezza l'inserimento in due buchi (punteggio -6), invece di
`1 → 2` più un inserimento unico (-9). Con `GAP_OPEN = -6` e
`GAP_EXTEND = -1` i conti si invertono (-9 contro -8) e vince l'allineamento
"umano".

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

## Limiti noti (da documentare, non da correggere)

- **codice spostato**: una funzione spostata esce come cancellazione più
  inserimento, limite di ogni allineamento globale
- **commenti dentro un gruppo**: `printGroup` stampa il testo dal primo
  all'ultimo token, quindi un commento in mezzo alla stessa riga
  (`a /* nota */ b`) viene stampato
- **pareggi**: quando due allineamenti hanno lo stesso punteggio, la regola
  "vince la diagonale" ne sceglie uno; a volte un umano spezzerebbe il diff in
  un punto diverso
