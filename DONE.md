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
- **`needlemanWunsch` non stampa**: restituisce un `Alignment` e la stampa la
  fa `main`. L'algoritmo non dipende più da `print.h` e non riceve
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
- **`research/automi-e-tokenizer.md`**: nuova sezione sul lexer come
  trasduttore a stati finiti
