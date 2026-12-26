# Fatto

Le voci chiuse del [`TODO.md`](TODO.md), raggruppate per argomento. Per i
dettagli di ogni modifica vedi la storia di git.

## Tokenizer

- **Una funzione per stato**: il grande `switch` di `tokenizer()` è stato
  diviso in `stateStart`, `stateIdentifier`, `stateSlash`, ... e il ciclo
  principale passa solo il carattere allo stato corrente
- **`struct Lexer`** con tutto lo stato dell'automa (`str`, `pos`, `row`,
  `state`, `current`, `tokens`, `commentStartRow`), passata sempre per
  puntatore (`Lexer *const`), come nel resto del progetto
- **Stato `End`** al posto della variabile `isReading`: il ciclo è
  `while (lexer.state != State::End)`
- **`openToken` / `closeToken`**: i token si creano e si chiudono in un solo
  punto; `openToken` controlla con un `assert` che non ci sia un token ancora
  aperto
- **Ogni token aperto subito con il tipo giusto**: nell'ultimo ramo di
  `stateStart` la lunghezza dell'operatore si calcola prima di aprire il token.
  Tolta `isPunctuation`: punteggiatura e caratteri non previsti finiscono
  nello stesso ramo

## Algoritmo

- **Prefisso e suffisso comuni saltati**: prima di Needleman-Wunsch
  `countPrefix` e `countSuffix` contano i token uguali all'inizio e alla fine
  dei due file (il suffisso non può sovrapporsi al prefisso), e la tabella si
  costruisce solo sulla parte in mezzo. `fillTable` e `backtrack` ricevono i
  token come puntatori spostati di `prefix`; `needlemanWunsch` alloca un solo
  array di `size1 + size2` azioni con i `Match` del prefisso, le azioni di
  `backtrack` e i `Match` del suffisso.

  | Caso | Prima | Dopo |
  |---|---|---|
  | `grande_v1` → `grande_v2` (modifiche sparse) | 3,9 s, 3,1 GB | 3,6 s, 2,9 GB |
  | `grande_v1` con una sola riga cambiata | 3,9 s, 3,1 GB | 0,00 s, 6,6 MB |

  Output identico senza `-f`; con `-f` cambiano solo alcuni pareggi
  (`a a` → `a`: ora resta la prima `a` e si cancella la seconda, come fa
  `git diff`)

- **Gap affini (algoritmo di Gotoh)**: aprire un buco costa `GAP_OPEN = -8`,
  allungarlo `GAP_EXTEND = -1`, così un blocco aggiunto o tolto tutto insieme
  costa meno di tanti token sparsi. Al posto della tabella unica ci sono tre
  tabelle (M, D, I: l'ultima colonna è una sostituzione, un `Delete` o un
  `Insert`), in una `struct Cell` per cella con i tre punteggi, i tre `from`
  per il backtrack e `isMatch`. Teoria in `research/gotoh.md`.

  Fatto un passo alla volta, tenendo la tabella vecchia accanto alla nuova
  come "oracolo": con `GAP_OPEN = GAP_EXTEND = -2` il migliore dei tre
  punteggi doveva essere uguale al vecchio `score[i][j]` in **ogni** cella, e
  l'output identico su tutti i test. Solo dopo sono stati messi i valori veri
  e tolto il codice vecchio.

  Risultati:
  - `test1`: l'aggiunta di `sum(1, 2)` non è più spezzata per agganciare
    l'`1` (`~ - 1 ---> * 2`, poi `+ sum(1, 2)` intero)
  - `registro`: da 98 a 93 righe, con `if (...) {`, `swapped = true;` e
    `addGrade(s, 29);` interi invece che in 2 o 3 pezzi
  - **non risolto**: `minGrade ---> countPassed` resta (vedi `TODO.md`)

  Due lezioni:
  - **i divieti non erano più divieti**: con il GAP fisso separare due token
    costava sempre -4, con i gap affini fino a `2 × GAP_OPEN = -16`, e
    `FORBIDDEN_SCORE = -8` vinceva (`passed ---> false`). Ora vale
    `2 * GAP_OPEN - 1`, e le regole sulle soglie sono in `src/score.h`
  - **`GAP_OPEN` va scelto con un esperimento**: con -6 l'esempio di
    `sum(1, 2)` è un pareggio esatto e non migliora niente, serve -7 o meno

  | `grande_v1` → `grande_v2` | Tempo | Memoria |
  |---|---|---|
  | GAP fisso (5 byte per cella) | 3,6 s | 2,9 GB |
  | gap affini (16 byte per cella) | 5,2 s | 9,3 GB |

  `isMatch` si ricava dal punteggio della sostituzione (i match sono gli unici
  punteggi > 0), così il riempimento non chiama più `sameText` per ogni cella,
  e sta nel byte di padding della `struct Cell`, quindi non costa memoria

- **Allineamento a due livelli** (voce 1 del piano, teoria in
  `research/due-livelli.md`): prima le righe, poi Gotoh sui token solo dentro
  i gruppi di righe cambiate (*hunk*). Pezzi nuovi:
  - `src/line`: `Line` (indice del primo token, numero di token, hash
    FNV-1a con un separatore fra i token), `createLineVector` e `sameLine`
    (prima l'hash, poi il numero di token, poi `sameText`)
  - `src/line_alignment`: `alignLines`, LCS sulle righe con prefisso e
    suffisso di righe; nei pareggi vince l'inserimento, così dentro un hunk
    escono prima i `-` e poi i `+`. Torna `Move::None`, per la casella
    [0][0] dove il backtrack si ferma (è il primo valore, quindi le caselle
    azzerate partono da `None`)
  - `src/needleman_wunsch`: `alignTokens`, Gotoh su un pezzo di token che
    scrive in un array ricevuto. Sostituisce `needlemanWunsch`, tolta perché
    nessuno la usava più
  - `src/hunk`: `findHunk` (un lato senza righe ha 0 token e comincia subito
    dopo la riga uguale precedente) e `alignByHunks`, che `main` chiama al
    posto di `needlemanWunsch`

  Verificato pezzo per pezzo con programmi di prova e ASan prima di
  collegarlo: le righe coprono tutti i token, `sameLine` dà lo stesso
  risultato del confronto a mano, l'allineamento delle righe è ottimo
  (uguale a una LCS calcolata a parte), ogni token compare una volta sola.

  | `grande_v1` → `grande_v2` | Tempo | Memoria |
  |---|---|---|
  | Gotoh su tutto il file | 6,3 s | 9,3 GB |
  | a due livelli | 0,08 s | 159 MB |

  Output (`registro` da 93 a 89 righe, controllato a mano):
  - righe intere invece di pezzi (`return nullptr;`, `addStudent(...);`):
    Gotoh non può più accoppiare un `;` con quello di una riga lontana
  - **in parte risolte le funzioni che si "trasformano"**: `countPassed`
    resta uguale e `hasFailed` esce come blocco di `+`. Non era previsto:
    nella teoria si pensava che `minGrade` e `countPassed` finissero nello
    stesso hunk
  - resta un errore spostato: `minGrade` (tolta) si trasforma nel corpo
    nuovo di `maxGrade`, perché finiscono nello stesso hunk (vedi
    `TODO.md`)
  - i test `sovrapposizione` sono tornati uguali solo dopo aver aggiunto
    prefisso e suffisso di righe: senza, la LCS accoppiava l'ultima
    `int a;` invece della prima

## Bug risolti

- **Stati dei commenti a blocchi scambiati** (`ecc6c06`): `stateBlockComment`
  e `stateBlockCommentStar` avevano i corpi invertiti, quindi uno `/` dentro
  un commento (`/* x / y */`) lo chiudeva a metà
- **Riga sbagliata nell'errore "Block Comment non chiuso"**: il messaggio
  usava `lexer->row`, che a fine file vale l'ultima riga, invece della riga in
  cui il commento era stato aperto (in `test/commento_non_chiuso.cpp` diceva 4
  invece di 2). Ora c'è il campo `commentStartRow` nella `struct Lexer`,
  impostato in `stateSlash` quando si riconosce `/*`. Alternativa scartata
  (`startRow` per tutti i costrutti): vedi `research/automi-e-tokenizer.md`,
  §18

## Struttura del progetto

- **Lettura dei file** in `src/file_reader.{h,cpp}` con `struct SourceFile`
  (`name`, `data`, `length`). `openAndReadFile` restituisce `nullptr` in caso
  di errore e `deleteSourceFile` accetta `nullptr`: file mancante o cartella
  escono con 1, senza crash né leak
- **`needlemanWunsch` non stampa** (oggi sostituita da `alignByHunks` e
  `alignTokens`): restituisce un `Alignment` e la stampa la fa `main`. L'algoritmo non dipende più da `print.h` e non riceve
  `showMatches`
- **Modulo `score`** separato da `needleman_wunsch`, per provare punteggi
  diversi senza toccare l'algoritmo
- **`static const`** tenuto ovunque nei `.cpp`, perché rende esplicito che la
  costante è privata del file; nell'header `INITIAL_CAPACITY` è diventato
  `inline constexpr`

## Output

- **Colori solo sul terminale**: i codici ANSI si stampano solo se
  `isatty(STDOUT_FILENO)` è vero, quindi con `./aligndiff a b > diff.txt` nel
  file non finiscono codici colore (come fanno `git diff` e `ls`)
- **`COLOR_RESET` solo dopo le righe colorate**: `endColoredLine()` in
  `print.cpp` mette il reset prima dell'a capo, e un diff vuoto non stampa più
  niente
- **`'\n'` al posto di `std::endl`**: `std::endl` svuota il buffer a ogni riga
  (una chiamata al sistema operativo per riga). Sostituito ovunque, anche su
  `std::cerr` per coerenza; output identico

## Strumenti

- **Test sul prefisso e il suffisso comuni**: `sovrapposizione_f` e
  `sovrapposizione_inversa_f` (il suffisso non deve sovrapporsi al prefisso;
  falliscono se si toglie il limite in `countSuffix`), `identici_f`,
  `vuoto_primo`, `vuoto_secondo` e `vuoti`
- **Test di regressione**: `test/run_tests.sh` confronta l'output con quello
  atteso in `test/expected/`; si lancia con `make test`. Il test sui commenti
  (`test/commenti_con.cpp` / `commenti_senza.cpp`, `3920df1`) fallisce sulla
  versione con il bug degli stati scambiati
- **`make debug`**: crea `aligndiff_debug` con `clang++` e i sanitizer
  (`-fsanitize=address,undefined`); `make test-debug` lancia i test su quella
  versione
- **`.clang-format`** basato su LLVM (2 spazi, 80 colonne) e passaggio con
  `clang-format -i` su tutti i file

## Commenti e documentazione

- **`main.cpp`**: tolta la teoria in testa al file; il messaggio d'errore sui
  parametri ora è "parametri malformati" e vale sia quando sono troppi sia
  quando sono pochi
- **`print.cpp`**: sistemato il commento di `<iomanip>`
- **Cartella degli appunti** rinominata da `ricerca/` a `research/`, con i link
  aggiornati in `README.md`, `TODO.md` e negli appunti; nuovo titolo di
  `research/README.md`
- **`research/due-livelli.md`**: teoria dell'allineamento a due livelli, con
  l'esercizio sulla LCS e, alla fine, com'è andata davvero
- **`research/gotoh.md`**: teoria dei gap affini, esercizio svolto con le tre
  tabelle, scelta di `GAP_OPEN`, cosa non risolvono; rimandi da
  `needleman-wunsch.md` e `funzione-di-score.md`
- **`README.md`**: sezione "Research log" con il percorso del progetto
- **`research/automi-e-tokenizer.md`**: nuova sezione sul lexer come
  trasduttore a stati finiti
