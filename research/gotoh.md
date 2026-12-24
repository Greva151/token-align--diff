# Gap affini: l'algoritmo di Gotoh

Appunti sui gap affini: perché il GAP fisso spezza le aggiunte e le
cancellazioni, come si risolve con tre tabelle invece di una, e cosa invece
non risolve.

> Fa parte della cartella [`research/`](README.md). Si appoggia a
> [`needleman-wunsch.md`](needleman-wunsch.md) (la tabella e il backtracking)
> e a [`funzione-di-score.md`](funzione-di-score.md) (il GAP e la soglia
> `2 × GAP`). L'idea dei tre stati viene dagli automi di
> [`automi-e-tokenizer.md`](automi-e-tokenizer.md).

## Indice

1. [Il problema: aggiunte spezzate](#1-il-problema-aggiunte-spezzate)
2. [L'idea: aprire costa tanto, allungare costa poco](#2-lidea-aprire-costa-tanto-allungare-costa-poco)
3. [Perché una tabella sola non basta](#3-perché-una-tabella-sola-non-basta)
4. [Tre stati: l'allineamento è un automa](#4-tre-stati-lallineamento-è-un-automa)
5. [Le tre tabelle e le formule](#5-le-tre-tabelle-e-le-formule)
6. [I bordi e il "meno infinito"](#6-i-bordi-e-il-meno-infinito)
7. [Esercizio svolto: A B C D contro A D](#7-esercizio-svolto-a-b-c-d-contro-a-d)
8. [Il backtracking con tre tabelle](#8-il-backtracking-con-tre-tabelle)
9. [L'esempio vero: `sum(1, 2)` e la scelta di `GAP_OPEN`](#9-lesempio-vero-sum1-2-e-la-scelta-di-gap_open)
10. [Cosa non risolve: le funzioni che si "trasformano"](#10-cosa-non-risolve-le-funzioni-che-si-trasformano)
11. [Quanto costa](#11-quanto-costa)
12. [Da ricordare per l'implementazione](#12-da-ricordare-per-limplementazione)
13. [Domande per controllare di aver capito](#13-domande-per-controllare-di-aver-capito)
14. [Un po' di storia e bibliografia](#14-un-po-di-storia-e-bibliografia)

---

## 1. Il problema: aggiunte spezzate

In `test/test1.cpp` → `test2.cpp` alla riga 11 è cambiato questo:

```cpp
// vecchio                // nuovo
x = x - 1;                x = x * 2;
                          sum(1, 2);
```

Una persona lo descrive così: "`-` è diventato `*`, `1` è diventato `2`, ed è
stata aggiunta la riga `sum(1, 2);`". Il programma invece stampa:

```
~ 11    11     - ---> *
+       11     2;
+       12     sum(
+       12     , 2)
```

L'algoritmo ha visto che anche dentro `sum(1, 2)` c'è un `1` e lo ha
accoppiato con il vecchio `1` (un match vale +4). Per farlo ha spezzato
l'aggiunta della riga nuova in due pezzi, prima e dopo l'`1`. Il diff è giusto,
ma si legge male.

Succede perché con il **GAP fisso** ogni token aggiunto costa `GAP = -2`,
che sia dentro un blocco o isolato. Spezzare un blocco in due non costa niente
in più, quindi qualsiasi match "rubato" da dentro il blocco conviene.

## 2. L'idea: aprire costa tanto, allungare costa poco

Con i **gap affini** il costo di un buco (una fila di `+` di seguito, oppure di
`-`) ha due parti:

- **aprire** il buco costa tanto: `GAP_OPEN`, per esempio -6;
- **allungarlo** di un token costa poco: `GAP_EXTEND`, per esempio -1.

```
costo di un buco lungo k = GAP_OPEN + (k − 1) × GAP_EXTEND
```

Si chiama "affine" perché è una funzione affine di `k` (una retta che non passa
per l'origine), mentre il GAP fisso `k × GAP` è lineare.

| | 10 token in **un** blocco | 10 token **sparsi** (10 buchi da 1) |
|---|---|---|
| GAP fisso (-2) | -20 | -20 |
| affine (-6, -1) | -6 - 9 = **-15** | 10 × -6 = **-60** |

Con il GAP fisso le due cose costano uguale. Con i gap affini il blocco costa
molto meno, quindi l'algoritmo preferisce **pochi buchi lunghi** a tanti buchi
corti. È proprio la forma di una modifica nel codice: una riga o un blocco
aggiunti tutti insieme.

Il GAP fisso è il caso particolare `GAP_OPEN = GAP_EXTEND`: con tutte e due a
-2 si torna esattamente all'algoritmo di prima.

## 3. Perché una tabella sola non basta

Nella tabella di Needleman-Wunsch la cella `(i, j)` contiene **il punteggio
migliore** per allineare i primi `i` token vecchi con i primi `j` nuovi. Per
riempirla si guardano tre celle vicine e si aggiunge `GAP` se si viene da sopra
o da sinistra.

Con i gap affini **quanto costa un buco dipende da cosa c'era prima**:

- se il passo prima era anche lui un `Delete`, sto **allungando** un buco:
  `GAP_EXTEND`;
- se il passo prima era un match o un `Insert`, sto **aprendo** un buco nuovo:
  `GAP_OPEN`.

Ma la cella sopra contiene **un numero solo**, il migliore. Non dice se il suo
cammino migliore finiva con un buco. E non basterebbe guardare la sua mossa: il
cammino migliore *per lei* può non essere il migliore *per me*. Un cammino che
finisce con un buco, anche se per lei è un po' peggiore, può diventare il
migliore per me proprio perché io lo allungo a -1 invece di aprirne uno nuovo
a -6.

Quindi ogni cella deve ricordare **il migliore per ogni situazione**, non un
migliore solo. Il principio di Bellman (§7.1 di `needleman-wunsch.md`) torna a
valere solo se lo stato del problema include anche "come è finito l'ultimo
passo".

## 4. Tre stati: l'allineamento è un automa

È lo stesso trucco del tokenizer, dove lo stato `BlockCommentStar` esiste solo
per ricordare "ho appena letto un `*`". Qui un allineamento, letto colonna per
colonna, si trova sempre in uno di tre stati:

| Stato | Significato | Ultima colonna | Direzione nella tabella |
|---|---|---|---|
| **M** | match o sostituzione | `= a a` oppure `~ a ---> b` | diagonale |
| **D** | dentro un buco di cancellazioni | `- a` | sopra |
| **I** | dentro un buco di inserimenti | `+ b` | sinistra |

Passare da uno stato all'altro ha un costo:

| da \ a | **M** | **D** | **I** |
|---|---|---|---|
| **M** | score della sostituzione | `GAP_OPEN` | `GAP_OPEN` |
| **D** | score della sostituzione | `GAP_EXTEND` | `GAP_OPEN` |
| **I** | score della sostituzione | `GAP_OPEN` | `GAP_EXTEND` |

Si legge così: per entrare in D (cancellare un token) si paga `GAP_EXTEND` solo
se si era **già** in D, altrimenti si apre un buco nuovo e si paga `GAP_OPEN`.
Passare da D a I è un buco diverso (da cancellazioni a inserimenti), quindi si
apre di nuovo.

Un allineamento è un cammino in questo automa, e il suo punteggio è la somma
dei costi delle transizioni. L'algoritmo cerca il cammino con la somma più
alta.

## 5. Le tre tabelle e le formule

Una tabella per stato. Ognuna risponde a una domanda:

- `M[i][j]`: il miglior punteggio per allineare i primi `i` token vecchi con i
  primi `j` nuovi, **sapendo che l'ultima colonna è una sostituzione** (o un
  match);
- `D[i][j]`: lo stesso, **sapendo che l'ultima colonna è un `Delete`**;
- `I[i][j]`: lo stesso, **sapendo che l'ultima colonna è un `Insert`**.

Le formule sono esattamente le righe della tabella delle transizioni:

```
M[i][j] = score(i, j) + max( M[i-1][j-1],  D[i-1][j-1],  I[i-1][j-1] )

D[i][j] = max( M[i-1][j] + GAP_OPEN,  D[i-1][j] + GAP_EXTEND,  I[i-1][j] + GAP_OPEN )

I[i][j] = max( M[i][j-1] + GAP_OPEN,  I[i][j-1] + GAP_EXTEND,  D[i][j-1] + GAP_OPEN )
```

Le direzioni sono le stesse di Needleman-Wunsch: M guarda in **diagonale**, D
guarda **sopra** (`i - 1`, consumo un token vecchio), I guarda a **sinistra**
(`j - 1`, consumo un token nuovo). La differenza è che ogni direzione ha la sua
tabella, e ogni tabella guarda **tutte e tre** le tabelle della cella vicina.

Il punteggio dell'allineamento migliore è il massimo fra `M[n][m]`, `D[n][m]`
e `I[n][m]`: un allineamento può finire in qualsiasi stato.

## 6. I bordi e il "meno infinito"

Riga 0 e colonna 0, come in `initBorders`:

- `M[0][0] = 0`: il punto di partenza, nessun token allineato;
- **colonna 0**: ci sono solo token vecchi, tutti cancellati, quindi si è per
  forza dentro un unico buco di cancellazioni:
  `D[i][0] = GAP_OPEN + (i − 1) × GAP_EXTEND`;
- **riga 0**: lo stesso con gli inserimenti:
  `I[0][j] = GAP_OPEN + (j − 1) × GAP_EXTEND`;
- **tutte le altre celle di bordo sono impossibili**. Per esempio `M[i][0]`
  vorrebbe dire "l'ultima colonna è una sostituzione" senza nessun token nuovo,
  e `I[i][0]` "l'ultima colonna è un inserimento" senza token nuovi da
  inserire. In queste celle va un valore che non vinca mai un `max`: un
  **meno infinito**.

**La trappola del meno infinito.** In C++ non esiste un vero meno infinito per
gli `int`. Viene da usare `INT_MIN`, ma è un errore: le formule gli sommano
`GAP_OPEN` o uno score, e `INT_MIN - 6` va in **overflow**. Per gli interi con
segno l'overflow è comportamento indefinito, e in pratica il valore "gira" e
diventa un numero positivo enorme, che vince tutti i `max`. Si usa invece un
numero molto negativo ma lontano dal limite, per esempio `INT_MIN / 2`: anche
sommandogli tutti i costi di un file intero resta negativo. Con `make debug`,
UBSan segnalerebbe l'overflow.

## 7. Esercizio svolto: A B C D contro A D

Per tenere i conti piccoli uso delle lettere al posto dei token, con:
- match +4, lettere diverse -3;
- `GAP_OPEN = -6`, `GAP_EXTEND = -1`.

Vecchio `A B C D`, nuovo `A D`: bisogna togliere `B` e `C`. Le righe sono i
token vecchi, le colonne quelli nuovi, `ε` è la riga o colonna 0.

**Tabella M** (l'ultima colonna è una sostituzione):

| | ε | A | D |
|---|---|---|---|
| ε | 0 | −∞ | −∞ |
| A | −∞ | 4 | -9 |
| B | −∞ | -9 | 1 |
| C | −∞ | -10 | -5 |
| D | −∞ | -11 | **1** |

**Tabella D** (l'ultima colonna è un `Delete`):

| | ε | A | D |
|---|---|---|---|
| ε | −∞ | −∞ | −∞ |
| A | -6 | -12 | -13 |
| B | -7 | -2 | -8 |
| C | -8 | -3 | -5 |
| D | -9 | -4 | -6 |

**Tabella I** (l'ultima colonna è un `Insert`):

| | ε | A | D |
|---|---|---|---|
| ε | −∞ | -6 | -7 |
| A | −∞ | -12 | -2 |
| B | −∞ | -13 | -8 |
| C | −∞ | -14 | -9 |
| D | −∞ | -15 | -10 |

**Alcuni calcoli**:

- `M[A][A] = score(A, A) + max(M[ε][ε], D[ε][ε], I[ε][ε]) = 4 + max(0, −∞, −∞) = 4`
- `D[B][A] = max(M[A][A] − 6, D[A][A] − 1, I[A][A] − 6) = max(−2, −13, −18) = −2`:
  apro un buco dopo il match di `A`
- `D[C][A] = max(M[B][A] − 6, D[B][A] − 1, I[B][A] − 6) = max(−15, −3, −19) = −3`:
  qui si vede il guadagno, **allungare** il buco (−2 − 1) è molto meglio che
  aprirne uno nuovo
- `M[D][D] = score(D, D) + max(M[C][A], D[C][A], I[C][A]) = 4 + max(−10, −3, −14) = 1`:
  il match finale arriva dal buco in D

**Il risultato** è `max(M[D][D], D[D][D], I[D][D]) = max(1, −6, −10) = 1`,
con l'allineamento:

```
= A
- B
- C
= D
```

cioè 4 + (−6 − 1) + 4 = 1: due match e un solo buco lungo 2.

## 8. Il backtracking con tre tabelle

In Needleman-Wunsch il backtracking legge la mossa salvata in ogni cella e va
nella cella indicata. Con tre tabelle bisogna sapere anche **in quale tabella
ci si trova**, ma la direzione non va salvata, perché la decide la tabella:

- in **M** il passo è sempre in diagonale (match o sostituzione);
- in **D** il passo è sempre verso l'alto (`Delete`);
- in **I** il passo è sempre verso sinistra (`Insert`).

Quello che ogni cella deve ricordare è **da quale tabella è arrivata**, cioè
quale dei tre termini ha vinto il `max`. Per esempio `D[C][A]` è arrivata da
`D[B][A]` (allungamento), e `D[B][A]` da `M[A][A]` (apertura).

Il backtracking quindi:

1. parte dalla tabella con il massimo in `(n, m)`;
2. scrive l'azione della tabella in cui si trova;
3. si sposta nella cella vicina (diagonale, sopra o sinistra) **e** nella
   tabella da cui la cella era arrivata;
4. si ferma in `(0, 0)`.

Nell'esercizio: M`[D][D]` → arriva da D, quindi D`[C][A]` → arriva da D,
quindi D`[B][A]` → arriva da M, quindi M`[A][A]` → arriva da M, quindi
M`[ε][ε]`, fine. Le azioni lette al contrario sono `= A`, `- B`, `- C`, `= D`.

Match e sostituzione non vanno distinti nelle tabelle: in M si può controllare
durante il backtracking se i due token hanno lo stesso testo (`sameText`).

## 9. L'esempio vero: `sum(1, 2)` e la scelta di `GAP_OPEN`

Torniamo al §1. I due allineamenti candidati, con gli score di
`src/score.cpp`, sono:

- **spezzato** (quello di adesso): `x = x` uguali, `- → *`, poi `+ 2 ; sum (`,
  il vecchio `1` accoppiato con l'`1` di `sum(1, 2)`, poi `+ , 2 )`, e il `;`
  finale uguale. Due buchi, lunghi 4 e 3;
- **umano**: `x = x` uguali, `- → *`, `1 → 2`, il `;` uguale, poi
  `+ sum ( 1 , 2 ) ;` tutto insieme. Un buco solo, lungo 7.

| | Spezzato | Umano | Vince |
|---|---|---|---|
| GAP fisso (-2) | **3** | -2 | spezzato |
| affine (-6, -1) | 0 | 0 | **pareggio** → spezzato |
| affine (-7, -1) | -2 | **-1** | umano |
| affine (-8, -1) | -4 | **-2** | umano |

(Conti verificati con un piccolo programma che implementa i due algoritmi con
la regola "nei pareggi vince la sostituzione".)

La differenza fra i due è sempre la stessa:
- lo spezzato guadagna 5 punti sulla colonna dell'`1` (match +4 invece di
  `1 → 2` a −1);
- ma ha un buco in più: dove l'umano **allunga** (`GAP_EXTEND`), lo spezzato
  **apre** (`GAP_OPEN`), e paga `GAP_OPEN − GAP_EXTEND` in più.

L'umano vince quando `GAP_OPEN − GAP_EXTEND < −5`, cioè con
`GAP_EXTEND = −1` serve `GAP_OPEN ≤ −7`. Con −6 c'è un pareggio esatto, e la
regola dei pareggi sceglie lo spezzato.

**Come scegliere `GAP_OPEN`.** In generale un buco in più conviene solo se
regala più di `GAP_EXTEND − GAP_OPEN` punti. Troppo vicino a `GAP_EXTEND` e si
torna al comportamento del GAP fisso; troppo grande e l'algoritmo preferisce
sostituzioni assurde pur di non aprire buchi. Il valore giusto si sceglie con
un esperimento sui file di test, come per le rinomine (§10).

## 10. Cosa non risolve: le funzioni che si "trasformano"

In `test/registro_v1.cpp` → `registro_v2.cpp` la funzione `minGrade` è stata
tolta e `countPassed` aggiunta, ma il programma stampa:

```
~ 100   106    minGrade ---> countPassed
~ 101   107    worst ---> passed
~ 109   116    int countPassed ---> bool hasFailed
```

**Prima idea, scartata: rinomine più care.** Con `RENAME_SCORE` da 0 a −4
l'output resta identico; con −5 si rompono anche le rinomine vere
(`count → total` in `test1` diventa `-` più `+`). Anche abbassare i match di
punteggiatura, operatori e keyword lascia l'output identico.

**Perché.** Con il GAP fisso, separare due token dello stesso tipo (un `-` e
un `+`) costa `2 × GAP = −4`, mentre accoppiarli costa al massimo −3: la
sostituzione vince sempre, coppia per coppia. Il punteggio di **una** coppia
non può distinguere una rinomina vera (un token cambiato in mezzo a tanti
uguali) da una funzione diversa (tanti token cambiati di fila): la differenza
sta nel **contesto**, e il GAP fisso costa uguale ovunque.

**I gap affini guardano proprio il contesto**, quindi sono il candidato
naturale. Ma non è detto che bastino: `minGrade` e `countPassed` hanno molta
struttura in comune (`for`, `(`, `;`, `return`, `student->`...), e ogni match
vale +4. Un conto approssimato: per un blocco lungo `k` cancellato e
inserito, i due buchi costano circa `2 × (GAP_OPEN + (k − 1) × GAP_EXTEND)`,
cioè circa −2 per coppia di token con `GAP_EXTEND = −1`. La trasformazione
vince ancora se in media una coppia vale più di circa −2, e con tanti match a
+4 è possibile. **Da verificare con un esperimento** dopo l'implementazione.

## 11. Quanto costa

| | Needleman-Wunsch | Gotoh |
|---|---|---|
| Tempo | O(n·m) | O(n·m), circa 3 volte i calcoli per cella |
| Memoria | 1 tabella di score + 1 di mosse | 3 tabelle di score + 3 di "da dove vengo" |

Il tempo resta quadratico. La memoria è circa il triplo: grazie al taglio di
prefisso e suffisso comuni nel caso normale non è un problema, ma nel caso
peggiore (`grande_v1` → `grande_v2`, circa 2,9 GB oggi) si arriverebbe intorno
ai 9 GB.

Si può risparmiare: per il backtracking basta un byte per cella per tabella
(quale stato ha vinto), e le tabelle degli score servono solo per la riga
precedente, come in Hirschberg (vedi `needleman-wunsch.md`).

## 12. Da ricordare per l'implementazione

- **Meno infinito**: `INT_MIN / 2`, mai `INT_MIN` (§6).
- **Pareggi**: decidere un ordine fisso e usarlo ovunque. Per restare coerenti
  con oggi: nella diagonale vince M, poi D, poi I; dentro D vince l'apertura da
  M, poi l'allungamento, poi l'apertura da I; lo stesso per I. Le preferenze
  cambiano l'output, quindi vanno scritte in un commento.
- **Verifica con `GAP_OPEN = GAP_EXTEND = GAP`**: con −2 e −2 l'algoritmo deve
  dare lo **stesso punteggio** di Needleman-Wunsch su tutti i test. È il modo
  più facile per scoprire errori nelle formule. L'output può cambiare solo
  dove ci sono pareggi.
- **Prefisso e suffisso** restano validi: si tagliano prima, e Gotoh lavora
  solo sulla parte in mezzo.
- **La soglia dei divieti** in `score.cpp` oggi è `2 × GAP_PENALTY`. Con i gap
  affini una coppia separata costa almeno `2 × GAP_EXTEND` (quando allunga due
  buchi già aperti) e al massimo `2 × GAP_OPEN`: la soglia non è più un numero
  solo, e i valori dei divieti vanno ricontrollati.

## 13. Domande per controllare di aver capito

1. Perché `M[i][j]` guarda **tutte e tre** le tabelle in diagonale, mentre
   `D[i][j]` paga `GAP_EXTEND` solo se viene da D?
2. Cosa vorrebbe dire `I[i][0]`, e perché vale meno infinito?
3. Cosa succede se `GAP_OPEN = GAP_EXTEND = −2`?
4. Perché nell'esempio di `sum(1, 2)` con `GAP_OPEN = −6` vince ancora
   l'allineamento spezzato?

<details>
<summary>Risposte</summary>

1. Una sostituzione non dipende da come è finito il passo prima: dopo un
   match, una cancellazione o un inserimento, accoppiare due token costa
   sempre lo stesso score. Un `Delete` invece costa poco solo se continua un
   buco di cancellazioni già aperto, cioè se il passo prima era in D.
2. "Ho allineato `i` token vecchi con zero token nuovi, e l'ultima colonna è
   un inserimento". Ma senza token nuovi non c'è niente da inserire: è una
   situazione impossibile, quindi non deve mai vincere un `max`.
3. Aprire e allungare costano uguale, quindi ogni token di un buco costa −2
   come oggi: è esattamente Needleman-Wunsch con il GAP fisso. Le tre tabelle
   danno lo stesso punteggio della tabella unica.
4. Lo spezzato guadagna 5 punti sull'`1` (+4 invece di −1) e paga un'apertura
   in più al posto di un allungamento: `−6 − (−1) = −5`. Guadagno e costo si
   annullano, c'è un pareggio, e la regola dei pareggi preferisce la
   sostituzione.

</details>

## 14. Un po' di storia e bibliografia

- **1970, Needleman e Wunsch**: il GAP è un costo fisso per ogni elemento.
- **1976, Waterman, Smith e Beyer**: ammettono un costo qualsiasi per un buco
  lungo `k`, ma l'algoritmo diventa O(n²·m), perché per ogni cella bisogna
  provare tutte le lunghezze possibili del buco.
- **1982, Gotoh**: nel caso particolare del costo affine si torna a O(n·m),
  con le tre tabelle.
- **1986, Altschul ed Erickson**: mostrano che il backtracking descritto da
  Gotoh, in alcuni casi, non ricostruisce l'allineamento ottimo, e lo
  correggono. È il motivo per cui ogni cella deve ricordare **da quale
  tabella** arriva (§8).
- **1998, Durbin, Eddy, Krogh e Mitchison**: presentano l'allineamento con gap
  affini come un **automa a stati finiti** con tre stati, il punto di vista
  del §4, da cui poi nascono i *pair HMM* (modelli di Markov nascosti per
  coppie di sequenze).

Bibliografia:

- O. Gotoh, *An improved algorithm for matching biological sequences*,
  Journal of Molecular Biology 162, 1982.
- M. S. Waterman, T. F. Smith, W. A. Beyer, *Some biological sequence
  metrics*, Advances in Mathematics 20, 1976.
- S. F. Altschul, B. W. Erickson, *Optimal sequence alignment using affine gap
  costs*, Bulletin of Mathematical Biology 48, 1986.
- R. Durbin, S. Eddy, A. Krogh, G. Mitchison, *Biological Sequence Analysis*,
  Cambridge University Press, 1998, capitolo 2.
