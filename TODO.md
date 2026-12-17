# TODO

## Bug aperti

- [x] **Riga sbagliata nell'errore "Block Comment non chiuso"**: il messaggio
  usava `lexer->row`, che a fine file vale l'ultima riga, invece della riga in
  cui il commento è stato aperto (in `test/commento_non_chiuso.cpp` diceva 4
  invece di 2). Stringhe e char indicavano già la riga giusta, perché usano
  `current->row`, ma i commenti non hanno un token aperto.
  → campo `commentStartRow` nella `struct Lexer`, impostato in `stateSlash`
  quando si riconosce `/*` e usato nei messaggi d'errore di
  `stateBlockComment` e `stateBlockCommentStar`. Alternativa scartata,
  `startRow` per tutti i costrutti: vedi `research/automi-e-tokenizer.md`,
  §18.

- [x] Aggiungere un file di test con `/` e `*` dentro i commenti a blocchi
  (`/* x / y */`, `/** a ** b **/`, `/**/`, `/***/`, commento su più righe),
  così il bug degli stati scambiati (sistemato in `ecc6c06`) non torna.
  → `test/commenti_con.cpp` / `commenti_senza.cpp` e `make test` (`3920df1`)

## Struttura del progetto

- [ ] **`needlemanWunsch` non deve stampare**: restituisce le azioni (con la
  lunghezza per riferimento) e la stampa la fa `main`. Così l'algoritmo non
  dipende da `print.h` e non riceve `showMatches`
- [x] **`COLOR_RESET` solo dopo le righe colorate**: ora viene stampato anche
  per i match nascosti, e nell'output su file si accumulano sequenze
  `\033[0m`
  → `endColoredLine()` in `print.cpp`, chiamata solo dalle righe colorate e
  con il reset prima dell'a capo; un diff vuoto non stampa più niente
- [x] **`static const`**: ridondante (una `const` a livello di file ha già
  collegamento interno). Toglierlo o usarlo ovunque, ma in modo coerente
  → tenuto ovunque nei `.cpp` (rende esplicito che è privato del file);
  nell'header `INITIAL_CAPACITY` è diventato `inline constexpr`
- [x] **`.clang-format`** nel repository e un passaggio su tutti i file (le
  firme con `static` hanno le righe di continuazione disallineate)
  → `.clang-format` basato su LLVM (2 spazi, 80 colonne) e passaggio con
  `clang-format -i` su tutti i file
- [x] **`make debug`**: target che compila con
  `clang++ -g -fsanitize=address,undefined` in un eseguibile separato
  → `make debug` crea `aligndiff_debug` con `clang++` e i sanitizer;
  `make test-debug` lancia i test di regressione su quella versione
- [ ] **modulo `score`** separato da `needleman_wunsch`, per sperimentare
  punteggi diversi senza toccare l'algoritmo
- [x] **colori solo sul terminale**: stampare i codici ANSI solo se
  `isatty(STDOUT_FILENO)` (da `<unistd.h>`) è vero; con
  `./aligndiff a b > diff.txt` nel file non devono finire codici colore, come
  fanno `git diff` e `ls`
- [x] **`'\n'` invece di `std::endl`** nelle stampe su `std::cout`:
  `std::endl` svuota il buffer a ogni riga (una chiamata al sistema operativo
  per riga), `'\n'` no. `std::endl` solo dove serve che il testo esca subito
  → sostituiti tutti gli `std::endl` (anche su `std::cerr`, che non ha buffer,
  per coerenza); output identico, `make test` passa

## Commenti e documentazione

- [x] `research/README.md`: titolo "Theory notes for project 06" sostituito (cartella rinominata da `ricerca/` a `research/`)
- [x] `main.cpp`: il messaggio "mancano dei parametri" compare anche quando
  sono troppi; meglio "uso: aligndiff [-f] vecchio.cpp nuovo.cpp"
  → ora "parametri mal formati" (da rivedere: "malformati", oppure la forma
  "uso: ...")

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
Teoria in `research/needleman-wunsch.md`.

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
- teoria e riferimenti in `research/needleman-wunsch.md` (Gotoh, 1982)

## Limiti noti (da documentare, non da correggere)

- **codice spostato**: una funzione spostata esce come cancellazione più
  inserimento, limite di ogni allineamento globale
- **commenti dentro un gruppo**: `printGroup` stampa il testo dal primo
  all'ultimo token, quindi un commento in mezzo alla stessa riga
  (`a /* nota */ b`) viene stampato
- **pareggi**: quando due allineamenti hanno lo stesso punteggio, la regola
  "vince la diagonale" ne sceglie uno; a volte un umano spezzerebbe il diff in
  un punto diverso

## Fatto

- **Refactoring del tokenizer**: una funzione per stato, `struct Lexer` passata
  sempre per puntatore, stato `End` al posto di `isReading`, `openToken` e
  `closeToken`, ogni token aperto subito col tipo giusto, tolta
  `isPunctuation` (punteggiatura e caratteri non previsti finiscono nello
  stesso ramo), commenti sistemati
- **Bug dei commenti a blocchi**: `stateBlockComment` e `stateBlockCommentStar`
  avevano i corpi scambiati (sistemato in `ecc6c06`)
- **Lettura dei file** spostata in `src/file_reader.{h,cpp}` con
  `struct SourceFile`; tutti i casi di errore (file mancante, cartella) escono
  con 1 senza crash né leak
- **`main.cpp`**: tolta la teoria in testa al file
- **`print.cpp`**: sistemato il commento di `<iomanip>`
- **Test di regressione**: `test/run_tests.sh` con gli output attesi in
  `test/expected/` e `make test`; il test sui commenti fallisce sulla
  versione con il bug degli stati scambiati
- **Cartella degli appunti** rinominata da `ricerca/` a `research/`, link
  aggiornati in `README.md`, `TODO.md` e negli appunti
