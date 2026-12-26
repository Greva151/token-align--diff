# Allineamento a due livelli: prima le righe, poi i token

Appunti sull'allineamento a due livelli: perché la tabella sui token è troppo
grande quando le modifiche sono sparse, come si allineano prima le righe, come
si trovano i gruppi di righe cambiate e come si usa Gotoh solo dentro quelli.

> Fa parte della cartella [`research/`](README.md). Si appoggia a
> [`needleman-wunsch.md`](needleman-wunsch.md) (la tabella e il backtracking) e
> a [`gotoh.md`](gotoh.md) (l'allineamento sui token con i gap affini).

## Indice

1. [Il problema: 9,3 GB per due file da 5000 righe](#1-il-problema-93-gb-per-due-file-da-5000-righe)
2. [Perché non basta confrontare riga per riga](#2-perché-non-basta-confrontare-riga-per-riga)
3. [L'idea: due livelli](#3-lidea-due-livelli)
4. [Cos'è una riga per il programma](#4-cosè-una-riga-per-il-programma)
5. [Confrontare le righe velocemente: la funzione hash](#5-confrontare-le-righe-velocemente-la-funzione-hash)
6. [Primo livello: allineare le righe](#6-primo-livello-allineare-le-righe)
7. [Esercizio svolto](#7-esercizio-svolto)
8. [I gruppi di righe cambiate (hunk)](#8-i-gruppi-di-righe-cambiate-hunk)
9. [Secondo livello: Gotoh dentro ogni hunk](#9-secondo-livello-gotoh-dentro-ogni-hunk)
10. [Quanto si guadagna](#10-quanto-si-guadagna)
11. [Cosa si perde: non è più l'allineamento ottimo](#11-cosa-si-perde-non-è-più-lallineamento-ottimo)
12. [Da ricordare per l'implementazione](#12-da-ricordare-per-limplementazione)
13. [Domande per controllare di aver capito](#13-domande-per-controllare-di-aver-capito)
14. [Un po' di storia e bibliografia](#14-un-po-di-storia-e-bibliografia)
15. [Com'è andata nell'implementazione](#15-comè-andata-nellimplementazione)

---

## 1. Il problema: 9,3 GB per due file da 5000 righe

Con i gap affini ogni cella della tabella occupa 16 byte (tre punteggi, tre
`from` e `isMatch`, vedi `gotoh.md`). Su `grande_v1` → `grande_v2` ci sono
circa 25 000 token per file:

```
25 000 × 25 000 celle × 16 byte ≈ 9,3 GB
```

Il taglio di prefisso e suffisso comuni qui non aiuta: le modifiche sono
sparse in tutto il file, quindi la "parte in mezzo" è quasi tutto il file. Con
16 GB di RAM il limite pratico è intorno ai 30 000 token per file.

Eppure le modifiche sono poche: `diff` trova solo **104 gruppi di righe
cambiate**, e il più grande è di 2 righe contro 23. Quasi tutta la tabella
serve a confrontare righe identiche.

## 2. Perché non basta confrontare riga per riga

L'idea più semplice sarebbe confrontare la riga 1 con la riga 1, la 2 con la 2
e così via. Funziona solo finché nessuno aggiunge o toglie righe:

```
     vecchio            nuovo
1    int a = 1;         int a = 1;
2    int b = 2;         int b = 3;
3    f(a);              f(a);
4    g(b);              h();          ← riga aggiunta
5    return 0;          g(b);
6                       return 0;
```

Dalla riga 4 in poi sembrerebbe tutto diverso (`g(b)` contro `h()`,
`return 0` contro `g(b)`...): basta una riga aggiunta per spostare tutto di
uno. Le righe vanno **allineate**, esattamente come oggi si allineano i token.

## 3. L'idea: due livelli

1. **Primo livello: le righe.** Si allineano le righe dei due file, trattando
   ogni riga come un elemento unico: due righe sono uguali o diverse, senza vie
   di mezzo. La tabella è righe × righe, circa 25 volte più piccola di quella
   sui token (5 token per riga in media, quindi 5 × 5 celle in meno per ogni
   cella).
2. **I gruppi di righe cambiate.** Le righe uguali diventano punti fissi. Fra
   due punti fissi restano dei gruppi di righe cambiate, gli *hunk* (come
   nell'output di `git diff`).
3. **Secondo livello: i token.** Gotoh sui token **solo dentro ogni hunk**,
   che è piccolo.

Sull'esempio del §2:

```
=  1 → 1    int a = 1;
-  2        int b = 2;          ┐ hunk 1
+     2     int b = 3;          ┘
=  3 → 3    f(a);
+     4     h();                ] hunk 2
=  4 → 5    g(b);
=  5 → 6    return 0;
```

Gotoh sull'hunk 1 trova `~ 2 ---> 3` (il resto della riga è uguale), sull'hunk
2 trova `+ h();`. Il risultato è quello che il programma stampa oggi, ma
calcolato con due tabelle minuscole invece che con una tabella grande quanto
tutto il file.

È lo stesso principio del taglio di prefisso e suffisso: si risparmia sulle
parti uguali. Il taglio funziona solo agli estremi del file, i due livelli
anche in mezzo.

## 4. Cos'è una riga per il programma

Il programma non ha le righe del file: ha i token, e ogni token sa in che riga
si trova (il campo `row`). Una **riga** è quindi una sequenza di token
consecutivi con lo stesso `row`:

```
token:   int  a  =  1  ;  int  b  =  2  ;  f  (  a  )  ;
row:      1   1  1  1  1   2   2  2  2  2  3  3  3  3  3
         └── riga 1 ───┘  └── riga 2 ───┘  └─ riga 3 ──┘
```

Basta scorrere i token una volta e cominciare una riga nuova ogni volta che
`row` cambia. Per ogni riga si salvano **l'indice del primo token** e **quanti
token ha**: come i token non copiano il testo del file, le righe non copiano i
token.

Questa definizione ha delle conseguenze comode:

- **righe vuote e righe con solo commenti spariscono**, perché non hanno
  token: aggiungere una riga vuota o un commento non crea un hunk, coerente con
  il resto del programma;
- **gli spazi non contano**: `int a=1;` e `int  a = 1 ;` hanno gli stessi
  token, quindi sono la stessa riga;
- **un'istruzione su due righe** sono due righe: se la si riunisce su una riga
  sola, le righe sono diverse e finiscono in un hunk, dove i token vengono
  allineati comunque.

## 5. Confrontare le righe velocemente: la funzione hash

Per riempire la tabella delle righe bisogna chiedersi milioni di volte "queste
due righe sono uguali?". Su `grande` sono circa 5000 × 5000 = 25 milioni di
domande. Confrontare token per token ogni volta sarebbe lento.

La soluzione classica è calcolare **un numero per ogni riga**, il suo *hash*,
una volta sola all'inizio. Poi per ogni coppia:

- **hash diversi**: le righe sono sicuramente diverse. Basta un confronto fra
  due interi, ed è il caso di quasi tutte le coppie;
- **hash uguali**: le righe sono quasi sicuramente uguali, ma due righe diverse
  possono avere lo stesso hash (una *collisione*). Per esserne certi si
  confrontano token per token, con `sameText`. Succede di rado, quindi costa
  poco.

Serve solo una **funzione hash**, non una tabella hash: non bisogna cercare le
righe da nessuna parte, solo confrontarle a due a due.

**Come si calcola.** L'hash va calcolato sul **testo** dei token, non sulla
loro posizione, così due righe uguali in punti diversi del file danno lo
stesso numero. Una funzione semplice e buona è **FNV-1a**: si parte da un
numero fisso e, per ogni byte del testo, si fa uno XOR con il byte e poi una
moltiplicazione per un numero primo fisso:

```
h = 2166136261                 (valore di partenza, a 32 bit)
per ogni byte c del testo:
    h = h XOR c
    h = h × 16777619           (il "primo di FNV" a 32 bit)
```

Con `unsigned int` la moltiplicazione che va oltre i 32 bit "gira" da sola
(per gli interi senza segno non è un errore, è la regola), ed è proprio quello
che serve.

**La trappola dei confini fra i token.** Se si mettono in fila i byte di tutti
i token senza separarli, righe diverse possono avere gli stessi byte: i token
`a` `bc` e i token `ab` `c` danno entrambi `abc`. Il rimedio è aggiungere un
**separatore** dopo ogni token (un byte che non compare mai nel testo dei
token, come lo spazio o `\0`), oppure mescolare nell'hash anche la lunghezza di
ogni token.

## 6. Primo livello: allineare le righe

Sulle righe non serve il punteggio raffinato dei token. Due righe sono uguali o
diverse, e non ha senso "sostituire" una riga con un'altra completamente
diversa: quel lavoro lo fa il secondo livello, sui token, dentro gli hunk.

Quindi a livello di righe:

- due righe **uguali** si possono accoppiare, e ogni coppia vale **1**;
- due righe **diverse non si accoppiano mai**;
- togliere o aggiungere una riga costa **0**.

Massimizzare questo punteggio vuol dire trovare il massimo numero di righe
uguali che si possono accoppiare senza incroci: è la **sottosequenza comune
più lunga** (*LCS, longest common subsequence*), il problema che risolve
`diff`. È un caso particolare di Needleman-Wunsch, con una formula più
semplice:

```
L[i][j] = L[i-1][j-1] + 1               se la riga i vecchia è uguale alla riga j nuova
L[i][j] = max(L[i-1][j], L[i][j-1])     altrimenti
```

con la riga 0 e la colonna 0 a zero. `L[i][j]` è il numero massimo di righe
uguali accoppiabili fra le prime `i` righe vecchie e le prime `j` nuove.

Prima di riempire la tabella si può togliere anche qui il **prefisso e il
suffisso comuni**, questa volta di righe: è lo stesso codice di oggi, con le
righe al posto dei token.

## 7. Esercizio svolto

Le righe del §2, con una lettera per riga: `A` = `int a = 1;`, `B` =
`int b = 2;`, `B'` = `int b = 3;`, `C` = `f(a);`, `H` = `h();`, `D` = `g(b);`,
`E` = `return 0;`.

Vecchio `A B C D E`, nuovo `A B' C H D E`:

| | ε | A | B' | C | H | D | E |
|---|---|---|---|---|---|---|---|
| ε | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| A | 0 | 1 | 1 | 1 | 1 | 1 | 1 |
| B | 0 | 1 | 1 | 1 | 1 | 1 | 1 |
| C | 0 | 1 | 1 | 2 | 2 | 2 | 2 |
| D | 0 | 1 | 1 | 2 | 2 | 3 | 3 |
| E | 0 | 1 | 1 | 2 | 2 | 3 | **4** |

Alcuni calcoli:

- `L[A][A] = L[ε][ε] + 1 = 1`: le righe sono uguali;
- `L[B][B'] = max(L[A][B'], L[B][A]) = max(1, 1) = 1`: `B` e `B'` sono diverse,
  quindi non si accoppiano;
- `L[D][D] = L[C][H] + 1 = 2 + 1 = 3`: la `D` vecchia (riga 4) va con la `D`
  nuova (riga 5), saltando la `H` aggiunta.

Il risultato è 4: si accoppiano `A`, `C`, `D` ed `E`. Il backtracking (dalla
cella in basso a destra: se le righe sono uguali in diagonale, altrimenti
verso la cella vicina con il valore più alto) dà l'allineamento del §3.

## 8. I gruppi di righe cambiate (hunk)

Dopo il backtracking delle righe si ha una sequenza di azioni sulle righe:
`=`, `-` e `+`. Un **hunk** è una sequenza massimale di azioni consecutive che
non sono `=`:

```
=  =  -  +  =  +  =  =
      └──┘     └┘
     hunk 1   hunk 2
```

Ogni hunk ha un **intervallo di righe vecchie** (anche vuoto, se ci sono solo
`+`) e un **intervallo di righe nuove** (anche vuoto, se ci sono solo `-`).

Siccome le righe di un hunk sono consecutive nel file, anche i loro token sono
consecutivi nell'array dei token: un hunk corrisponde a un **intervallo di
token vecchi** e a un **intervallo di token nuovi**, cioè a un indice di
partenza e a una lunghezza per ogni file. È esattamente la forma che serve a
Gotoh, che già oggi lavora su un pezzo dell'array dei token (la parte in mezzo
fra prefisso e suffisso, con i puntatori spostati).

## 9. Secondo livello: Gotoh dentro ogni hunk

Si costruisce l'allineamento finale scorrendo le azioni sulle righe:

- per una riga **uguale** (`=`) si aggiunge un `Match` per ogni suo token;
- per un **hunk** si fa Gotoh sui suoi due intervalli di token e si aggiungono
  le azioni che restituisce.

Il risultato è un `Alignment` come quello di oggi, quindi la stampa
(`print.cpp`) non cambia.

Dentro un hunk c'è tutto il punteggio dei token: rinomine, cambi di valore,
graffe, divieti, gap affini. Il primo livello decide solo **dove** guardare,
il secondo decide **cosa** è cambiato.

## 10. Quanto si guadagna

| | Tabella | Celle | Memoria |
|---|---|---|---|
| oggi | token × token | 25 000 × 25 000 ≈ 625 milioni | ≈ 9,3 GB (16 byte per cella) |
| primo livello | righe × righe | 5000 × 5000 ≈ 25 milioni | ≈ 130 MB (un `int` e una mossa per cella) |
| secondo livello | token × token per ogni hunk | su `grande` circa 10 000 in tutto | meno di 1 MB |

(La stima del secondo livello viene da `diff` su `grande`: 104 hunk, il più
grande di 2 righe contro 23, circa 5 token per riga.)

Da circa 9,3 GB a circa 130 MB: **più di 70 volte meno memoria**. Anche il
tempo scende molto, perché la tabella delle righe ha circa 25 volte meno celle
e ogni cella fa un solo confronto fra due interi.

**Il caso peggiore resta.** Se cambiano tutte le righe (per esempio un file
riformattato con un'altra indentazione che cambia anche i token, o due file
completamente diversi), c'è un solo hunk grande quanto tutto il file e il
secondo livello costa come oggi. I due livelli rendono veloce il caso comune,
non il caso peggiore: per quello servirebbe Hirschberg.

## 11. Cosa si perde: non è più l'allineamento ottimo

Oggi Gotoh trova l'allineamento **ottimo** dei token secondo il punteggio. Con
i due livelli non è più garantito: le righe uguali diventano punti fissi, e
Gotoh non può più accoppiare un token di un hunk con un token di un altro hunk.

Di solito è un vantaggio, perché il diff segue le righe come lo leggerebbe una
persona (è il motivo per cui `git diff` ragiona a righe). Ma ci sono due
situazioni da tenere d'occhio:

- **righe frequenti come ancore sbagliate.** Righe come `}`, `{`,
  `return 0;` o `break;` compaiono tantissime volte. La LCS può accoppiare una
  `}` di una funzione con quella di un'altra funzione, se così ottiene una riga
  uguale in più, e tagliare un cambiamento in due hunk strani. È il problema
  che il *patience diff* di `git` affronta usando come ancore solo le righe che
  compaiono **una volta sola** in entrambi i file;
- **le funzioni che si "trasformano"** probabilmente restano: `minGrade` e
  `countPassed` in `registro` sono vicine, quindi finiscono nello stesso hunk,
  dove Gotoh fa quello che fa oggi.

L'output quindi cambierà un po' rispetto a oggi: ogni differenza va guardata e
spiegata prima di aggiornare i test.

## 12. Da ricordare per l'implementazione

- **Le righe non copiano niente**: indice del primo token e numero di token,
  più l'hash.
- **Il separatore nell'hash** (§5), altrimenti `a bc` e `ab c` collidono.
- **Hash uguali non bastano**: con hash uguali si confronta il numero di token
  e poi i token uno per uno.
- **Due righe con un numero diverso di token sono diverse**: è un controllo
  gratuito prima di confrontare i token.
- **Prefisso e suffisso di righe** prima della tabella delle righe.
- **Il caso degli hunk con un lato vuoto**: solo `-` o solo `+`. Gotoh con zero
  token da una parte deve funzionare (oggi funziona già, è il caso di un file
  vuoto: lo controllano i test `vuoto_primo` e `vuoto_secondo`).
- **Un passo alla volta, con un oracolo**: prima si costruiscono le righe e si
  controlla che rimettendo insieme i loro token si ottengano tutti i token del
  file; poi l'allineamento delle righe; poi gli hunk; solo alla fine si
  sostituisce Gotoh sull'intero file. Ogni differenza nell'output rispetto a
  prima va guardata a mano.
- **Misurare prima e dopo** con `/usr/bin/time -v` su `grande`.

## 13. Domande per controllare di aver capito

1. Perché non si possono confrontare semplicemente le righe con lo stesso
   numero?
2. Perché a livello di righe due righe diverse non si accoppiano mai, mentre a
   livello di token due token diversi sì?
3. Se due righe hanno lo stesso hash, sono sicuramente uguali? E se hanno hash
   diversi?
4. Perché aggiungere una riga di commento non crea un hunk?
5. In quale caso i due livelli non fanno risparmiare niente?

<details>
<summary>Risposte</summary>

1. Perché basta una riga aggiunta o tolta per spostare tutte le successive: la
   riga 5 vecchia può corrispondere alla riga 6 nuova. Le righe vanno
   allineate (§2).
2. Perché a livello di righe non serve: due righe diverse finiscono in un hunk,
   e lì il secondo livello allinea i loro token con tutto il punteggio
   (rinomine, valori, ecc.). Accoppiarle già al primo livello vorrebbe dire
   decidere senza guardare dentro le righe.
3. Con lo stesso hash sono quasi sicuramente uguali, ma potrebbe essere una
   collisione: per esserne certi si confrontano i token. Con hash diversi sono
   sicuramente diverse, perché righe uguali danno sempre lo stesso hash.
4. Perché i commenti non producono token, e una riga è fatta dai suoi token:
   una riga con solo un commento non esiste per il programma (§4).
5. Quando cambiano quasi tutte le righe: resta un unico hunk grande quanto il
   file, e il secondo livello costa come Gotoh su tutto il file (§10).

</details>

## 14. Un po' di storia e bibliografia

- **1975-1976, Hunt e McIlroy**: il `diff` di Unix. Calcola la LCS sulle righe,
  e già allora sostituiva ogni riga con un hash per confrontarle velocemente.
- **1977, Hunt e Szymanski**: un algoritmo per la LCS veloce quando le coppie
  di righe uguali sono poche, usato da `diff`.
- **1978, Heckel**: propone di usare come ancore le righe che compaiono **una
  volta sola** in tutti e due i file, l'idea che ritorna nel *patience diff*.
- **1986, Myers**: l'algoritmo O(ND), oggi il predefinito di `git diff` (voce 6
  del piano nel `TODO.md`).
- **anni 2000, Bram Cohen**: il *patience diff* (in Bazaar, poi in `git diff
  --patience`), con le ancore sulle righe uniche.
- **`git diff --word-diff`**: allinea prima le righe, poi mostra le parole
  cambiate dentro le righe diverse: la stessa idea dei due livelli, con le
  parole al posto dei token.

Bibliografia:

- J. W. Hunt, M. D. McIlroy, *An Algorithm for Differential File Comparison*,
  Bell Laboratories, Computing Science Technical Report 41, 1976.
- J. W. Hunt, T. G. Szymanski, *A fast algorithm for computing longest common
  subsequences*, Communications of the ACM 20, 1977.
- P. Heckel, *A technique for isolating differences between files*,
  Communications of the ACM 21, 1978.
- E. W. Myers, *An O(ND) difference algorithm and its variations*,
  Algorithmica 1, 1986.

## 15. Com'è andata nell'implementazione

Questa sezione è stata scritta dopo aver implementato i due livelli, per
confrontare la teoria con quello che è successo davvero.

**I pezzi.** `src/line` (le righe e `sameLine`), `src/line_alignment` (la
LCS, `alignLines`), `src/hunk` (`findHunk` e `alignByHunks`) e
`alignTokens` in `src/needleman_wunsch`, cioè Gotoh su un pezzo di token.
Ogni pezzo è stato provato da solo con un programma di prova e i sanitizer,
prima di collegarlo al resto.

**Le misure** su `grande_v1` → `grande_v2`:

| | Stima (§10) | Misura |
|---|---|---|
| tempo | | da 6,3 s a 0,08 s |
| memoria | circa 130 MB | 159 MB |

La stima era un po' bassa: le celle della tabella delle righe occupano 8 byte
(un `int` e una `Move`, più il padding), non 6, e le righe sono 4591 e 4534.
Con prefisso e suffisso di righe la tabella perde le righe uguali agli
estremi (da 169 a 159 MB).

**Una previsione sbagliata.** Il §11 diceva che le funzioni che si
"trasformano" probabilmente restavano. In `registro` invece `countPassed`
ora è riconosciuta come invariata e `hasFailed` esce come blocco di `+`: le
loro righe non erano nello stesso hunk come si pensava, perché fra le due
c'erano righe uguali che hanno fatto da punti fissi. Il problema però resta
dentro gli hunk: `minGrade` (tolta) e `maxGrade` (con `best` → `highest`)
cambiano quasi tutte le righe, finiscono nello stesso hunk, e Gotoh trasforma
l'una nell'altra.

**Un pareggio che conta.** Senza prefisso e suffisso di righe, con
`int a; int a;` contro `int a;` la LCS accoppiava l'**ultima** `int a;`:
le due scelte valgono uguale, ma prima (con il prefisso sui token) veniva
accoppiata la prima. Il prefisso di righe ha riportato il comportamento di
prima, ed è il motivo per cui alla fine è stato aggiunto subito invece che
"più avanti" (§6).

**L'ordine dentro un hunk.** Il backtrack della LCS parte dalla fine, quindi
la mossa scelta in un pareggio è l'**ultima** azione dell'hunk: per avere
prima i `-` e poi i `+` nei pareggi deve vincere l'inserimento, non la
cancellazione. Era facile sbagliarlo (e infatti all'inizio la regola era
stata scritta al contrario): l'ha mostrato uno script sull'esempio del §7.

