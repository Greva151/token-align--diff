# Ricerca: allineamento di sequenze e Needleman-Wunsch

Appunti per il task 6: confronto fra versioni di un codice sorgente con Needleman-Wunsch.

> Fa parte della cartella [`research/`](README.md). La teoria sul tokenizer è in [`automi-e-tokenizer.md`](automi-e-tokenizer.md).

## Indice

1. [Cosa fa la base del prof (`lezione21.cpp`)](#1-cosa-fa-la-base-del-prof-lezione21cpp)
2. [Cosa vuol dire "allineare"](#2-cosa-vuol-dire-allineare)
3. [Needleman-Wunsch: l'idea](#3-needleman-wunsch-lidea)
4. [Esercizio svolto: GATTO vs GATO](#4-esercizio-svolto-gatto-vs-gato)
5. [Il backtracking](#5-il-backtracking)
6. [Errori tipici (quelli che ho fatto io)](#6-errori-tipici-quelli-che-ho-fatto-io)
7. [La matematica dietro](#7-la-matematica-dietro)
8. [Un po' di storia](#8-un-po-di-storia)
9. [Varianti dell'algoritmo](#9-varianti-dellalgoritmo)
10. [Si può andare sotto O(n·m)?](#10-si-può-andare-sotto-onm)
11. [Confronto fra codici sorgente nel mondo reale](#11-confronto-fra-codici-sorgente-nel-mondo-reale)
12. [Il task tradotto in scelte di progetto](#12-il-task-tradotto-in-scelte-di-progetto)
13. [Bibliografia](#13-bibliografia)

---

## 1. Cosa fa la base del prof (`lezione21.cpp`)

Il file si porta dietro molto codice delle lezioni precedenti. Quasi tutto **non serve** per il task:

| Parte | Serve? |
|---|---|
| Lista concatenata, stack, grafo, `scc` (Tarjan), stampa `.dot` | ❌ resti di lezioni precedenti |
| `fib()` con contatore di chiamate | ❌ esempio sulla ricorsione / memoization |
| `is_match()` | ❌ non viene mai chiamata |
| **`fscore()` + `allinea()`** | ✅ **è la base del task** |

### `allinea()` passo per passo

Allinea due stringhe fisse (`"efghabcdxx"` e `"abcdefghxx"`) con la programmazione dinamica.

1. **Matrice `M[s1+1][s2+1]`**: `M[i][j]` è il miglior punteggio per allineare i primi `i` caratteri di `str1` con i primi `j` di `str2`.
2. **Inizializzazione**: `M[i][0] = i * indel`, `M[0][j] = j * indel`. Allineare un prefisso con la stringa vuota costa tante cancellazioni quante sono le lettere. È la versione **globale** (Needleman-Wunsch). Quella commentata, con tutti zeri, è per la *sottostringa*.
3. **Ricorrenza**: ogni cella prende il massimo fra tre mosse (diagonale, sopra, sinistra).
4. **Matrice `P` (predecessori)**: per ogni cella ricorda da dove arriva: `0` = sopra, `1` = sinistra, `2` = diagonale.
5. **Backtracking**: parte da `(s1, s2)`, risale seguendo `P` fino a `(0,0)` e stampa i caratteri (diagonale) oppure `_` (gap).

Eseguendolo stampa prima la matrice `M`, poi la matrice `P`, poi `xxdcbahgfe`.

### Problemi della base da NON copiare

- **Output al contrario**: il backtracking parte dalla fine, quindi stampa `xxdcbahgfe`. Bisogna salvare i passi e poi invertirli.
- **Match e mismatch non si distinguono nell'output**: con la diagonale stampa sempre `str1[i-1]`, anche se i due caratteri sono diversi.
- **Il confronto con `max` è incoerente**: nel caso "sopra" fa `max = M[i-1][j]` senza il costo indel, e nel caso "sinistra" confronta `M[i][j-1]` senza il costo. Il risultato è quasi giusto, ma i pareggi si risolvono in modo poco chiaro ed è fragile. Meglio calcolare le tre candidate **con** i loro costi e poi prendere il massimo.
- **`costo_mismatch = -1` è dichiarato ma mai usato**: `fscore` restituisce 0 per un mismatch.
- **Lettura fuori dai limiti**: `printf("   ", str2[j - 1])` con `j = 0` legge `str2[-1]`.
- **Stampa `n chiamate 0`**: in `printf("...", fib(20), ct_fib)` l'ordine di valutazione degli argomenti non è garantito, quindi `ct_fib` viene letto prima della chiamata.
- **`new` senza `delete`** (memory leak) e `char* = "letterale"` (deprecato in C++).

---

## 2. Cosa vuol dire "allineare"

Hai due parole simili e vuoi capire **cosa è cambiato** fra la prima e la seconda:

```
GATTO
GATO
```

Allineare significa metterle una sopra l'altra in modo che i caratteri uguali stiano **nella stessa colonna**. Dove non c'è corrispondenza si mette un buco (`-`):

```
G A T T O
G A T - O
```

Colonna per colonna: `G/G`, `A/A`, `T/T`, `O/O` sono uguali; `T/-` vuol dire che nella seconda parola manca una T. Quindi: *"da GATTO a GATO ho cancellato una T"*.

### Le quattro cose che possono succedere in una colonna

| Colonna | Significato |
|---|---|
| `A / A` | **match**: carattere uguale, nessun cambiamento |
| `A / E` | **mismatch**: carattere sostituito |
| `A / -` | **cancellazione**: c'era nella prima, nella seconda no |
| `- / A` | **inserimento**: non c'era, nella seconda è stato aggiunto |

### Perché serve un punteggio

Gli allineamenti "legali" sono tantissimi, ma non sono tutti ugualmente buoni:

```
G A T T O        +1 +1 +1 -1 +1  = 3   ← migliore: "ho tolto una T"
G A T - O

G A T T O        +1 +1 +1 -1 -1  = 1   ← peggiore: "la T è diventata O e ho tolto la O"
G A T O -
```

Si dà un punteggio a ogni colonna (per esempio match **+1**, mismatch **−1**, buco **−1**) e si cerca l'allineamento con **punteggio totale massimo**.

---

## 3. Needleman-Wunsch: l'idea

Provare tutti gli allineamenti richiederebbe un tempo esponenziale. **Needleman-Wunsch trova il migliore senza provarli tutti**, riempiendo una tabella.

La casella `M[i][j]` risponde alla domanda: *"qual è il punteggio migliore per allineare le prime `i` lettere della parola 1 con le prime `j` lettere della parola 2?"*

Ogni casella si calcola guardando **solo tre vicine già calcolate**:

```
   [diagonale]   [sopra]
                    ↓
   [sinistra] →  [M[i][j]]
```

| Mossa | Significato | Valore |
|---|---|---|
| ↘ **diagonale** | accoppio le due lettere (consumo una lettera da **entrambe** le parole) | `M[i-1][j-1] + score(a_i, b_j)` |
| ↓ **sopra** | cancello la lettera della parola 1 | `M[i-1][j] + gap` |
| → **sinistra** | inserisco la lettera della parola 2 | `M[i][j-1] + gap` |

Formula completa:

```
M[0][0] = 0
M[i][0] = i · gap
M[0][j] = j · gap

M[i][j] = max( M[i-1][j-1] + score(a_i, b_j),
               M[i-1][j]   + gap,
               M[i][j-1]   + gap )
```

Si scrive il **massimo** e si ricorda **la freccia** da cui viene (matrice `P`). Alla fine:
- la casella in basso a destra contiene il **punteggio** del miglior allineamento;
- seguendo le frecce all'indietro si ricostruisce l'**allineamento**.

**Costo**: O(n·m) in tempo e O(n·m) in memoria.

---

## 4. Esercizio svolto: GATTO vs GATO

Punteggi: match **+1**, mismatch **−1**, gap **−1**.

### Passo 0: tabella vuota

GATTO sulle righe, GATO sulle colonne, più una riga e una colonna `ε` (parola vuota).

### Passo 1: prima riga e prima colonna

Allineare con la parola vuota si può fare solo con buchi, quindi: 0, −1, −2, −3, …

```
         ε     G     A     T     O
    ε    0    -1    -2    -3    -4
    G   -1
    A   -2
    T   -3
    T   -4
    O   -5
```

### Passo 2: esempi di calcolo

**Casella (G, G)**

| Mossa | Parto da | Aggiungo | Totale |
|---|---|---|---|
| ↘ diagonale | 0 | G = G → +1 | **1** ✅ |
| ↓ sopra | −1 | −1 | −2 |
| → sinistra | −1 | −1 | −2 |

**Casella (G, A)**: qui conviene pagare un buco partendo da una casella alta.

| Mossa | Parto da | Aggiungo | Totale |
|---|---|---|---|
| ↘ diagonale | −1 | G ≠ A → −1 | −2 |
| ↓ sopra | −2 | −1 | −3 |
| → sinistra | 1 | −1 | **0** ✅ |

Significato: il miglior allineamento di `G` con `GA` è `G -` / `G A` → +1 −1 = 0.

**Casella (A, A)**

| Mossa | Parto da | Aggiungo | Totale |
|---|---|---|---|
| ↘ diagonale | **1** (in alto a sinistra!) | A = A → +1 | **2** ✅ |
| ↓ sopra | 0 | −1 | −1 |
| → sinistra | 0 | −1 | −1 |

**Casella (seconda T, T)**: il **pareggio**.

| Mossa | Parto da | Aggiungo | Totale |
|---|---|---|---|
| ↘ diagonale | **1** (in alto a sinistra, non il 3 sopra!) | T = T → +1 | **2** ✅ |
| ↓ sopra | 3 | −1 | **2** ✅ |
| → sinistra | 0 | −1 | −1 |

Due mosse danno lo stesso valore, quindi ci sono **due allineamenti ottimi**: la T di GATO si può accoppiare con la prima **o** con la seconda T di GATTO.

**Casella (seconda T, O)**: anche con un mismatch, partire dal 3 conviene.

| Mossa | Parto da | Aggiungo | Totale |
|---|---|---|---|
| ↘ diagonale | 3 | T ≠ O → −1 | **2** ✅ |
| ↓ sopra | 2 | −1 | 1 |
| → sinistra | 2 | −1 | 1 |

### Tabella completa

```
         ε     G     A     T     O
    ε    0    -1    -2    -3    -4
    G   -1     1↘    0→   -1→   -2→
    A   -2     0↓    2↘    1→    0→
    T   -3    -1↓    1↓    3↘    2→
    T   -4    -2↓    0↓    2↘↓   2↘
    O   -5    -3↓   -1↓    1↓    3↘
```

- Si vede la diagonale **1 → 2 → 3**: `GAT` allineato perfettamente con `GAT`.
- La riga G dopo la prima casella va tutta verso destra: la parola `G` è "finita" e ogni lettera in più di GATO diventa un inserimento.
- La casella finale vale **3**, lo stesso punteggio calcolato a mano. L'algoritmo l'ha trovato senza provare tutti gli allineamenti.

---

## 5. Il backtracking

Per ottenere l'**allineamento** (non solo il punteggio) si parte dalla casella in basso a destra e si **seguono le frecce all'indietro** fino a `(ε, ε)`:

| Freccia | Cosa scrivo | Dove vado |
|---|---|---|
| ↘ | le due lettere nella stessa colonna (match o sostituzione) | `(i-1, j-1)` |
| ↓ | lettera della parola 1 sopra un buco → **cancellazione** | `(i-1, j)` |
| → | buco sopra la lettera della parola 2 → **inserimento** | `(i, j-1)` |

⚠️ Tornando indietro le colonne si trovano **dall'ultima alla prima**: bisogna invertire il risultato. È il motivo per cui il programma del prof stampa al contrario.

Primo passo: in (O, O) la freccia è ↘, quindi `O/O` e si va in (seconda T, T).

<details>
<summary>🔒 Soluzione completa (prova prima da solo!)</summary>

**Scegliendo ↘ nel pareggio:**

```
(O,O) ↘ → (T2,T) ↘ → (T1,A) ↓ → (A,A) ↘ → (G,G) ↘ → (ε,ε)
colonne trovate: O/O, T/T, T/-, A/A, G/G
```

Invertito:

```
G A T T O
G A - T O
```

**Scegliendo ↓ nel pareggio:**

```
(O,O) ↘ → (T2,T) ↓ → (T1,T) ↘ → (A,A) ↘ → (G,G) ↘ → (ε,ε)
colonne trovate: O/O, T/-, T/T, A/A, G/G
```

Invertito:

```
G A T T O
G A T - O
```

Entrambi valgono 3. Nel codice bisogna decidere **una regola per i pareggi** (per esempio "la diagonale ha la precedenza") e applicarla sempre.

</details>

---

## 6. Errori tipici (quelli che ho fatto io)

1. **Prendere il minimo invece del massimo.** Si cerca il punteggio **più alto**.
2. **Calcolare una sola mossa.** Bisogna calcolarle **sempre tutte e tre** prima di scegliere: spesso conviene pagare un buco pur di partire da una casella alta.
3. **Confondere la casella "sopra" con quella "in alto a sinistra".** Il +1 del match si somma **solo alla diagonale**, cioè alla casella una riga sopra **e** una colonna a sinistra. Da sopra si può solo aggiungere un buco.
4. **Dimenticare di invertire** il risultato del backtracking.

---

## 7. La matematica dietro

### 7.1 Il principio di ottimalità (Bellman)

**Un allineamento ottimo è fatto di pezzi a loro volta ottimi.**

Se il miglior allineamento di `GATTO`/`GATO` finisce con `O/O`, allora quello che c'è prima dev'essere il miglior allineamento di `GATT`/`GAT`. Se non lo fosse, potrei sostituirlo con uno migliore e ottenere un totale più alto: contraddizione.

L'ultima colonna di un allineamento può essere solo di tre tipi (lettera/lettera, lettera/buco, buco/lettera), e per ciascuno il resto è un sottoproblema già risolto. Ecco perché ogni casella guarda solo le tre vicine.

Le due proprietà che rendono possibile la programmazione dinamica:
- **sottostruttura ottima**: la soluzione ottima contiene soluzioni ottime dei sottoproblemi;
- **sottoproblemi sovrapposti**: gli stessi sottoproblemi compaiono moltissime volte, quindi conviene risolverli una volta sola e salvarli.

### 7.2 Quanti allineamenti esistono? (numeri di Delannoy)

Il numero di allineamenti possibili fra una stringa di lunghezza m e una di lunghezza n è il **numero di Delannoy** D(m, n), che conta i cammini da un angolo all'altro di una griglia usando passi →, ↓, ↘:

```
D(m, 0) = D(0, n) = 1
D(m, n) = D(m-1, n) + D(m, n-1) + D(m-1, n-1)
```

(È la stessa ricorrenza di Needleman-Wunsch, ma con una **somma** al posto del **massimo**!)

Crescono in modo esponenziale, circa (3 + 2√2)ⁿ ≈ 5,83ⁿ: per due stringhe di 100 caratteri sono **circa 10⁷⁵**, mentre la tabella ha 100 × 100 = **10.000** caselle.

È la stessa lezione di `fib()` nel codice del prof: la versione ricorsiva ricalcola sempre le stesse cose (≈ 1,6ⁿ chiamate), mentre con la memoization (le righe commentate con `V[n]`) ogni valore si calcola una volta.

### 7.3 Il punto di vista dei grafi

La tabella è un **grafo orientato aciclico (DAG)**:
- ogni casella è un **nodo**;
- le mosse ↘ ↓ → sono **archi** con un peso (il punteggio);
- allineare = trovare il **cammino di peso massimo** da `(ε,ε)` all'angolo in basso a destra.

In un grafo con cicli il cammino massimo è un problema difficile (NP-hard). Qui però si va sempre in giù o a destra, quindi niente cicli: basta visitare i nodi in **ordine topologico**, cioè riga per riga, ed è esattamente quello che fa la doppia `for`.

### 7.4 Da dove vengono i punteggi (probabilità)

In biologia i punteggi **non sono inventati**: sono **logaritmi di rapporti di probabilità** (*log-odds*):

```
score(a, b) ≈ log( P(a e b allineati perché imparentati) / P(a e b allineati per caso) )
```

Siccome `log(x · y) = log(x) + log(y)`, **sommare punteggi equivale a moltiplicare probabilità**. Quindi l'allineamento con il punteggio massimo è quello **più probabile** (massima verosimiglianza).

Le matrici di punteggio famose:
- **PAM** (Margaret Dayhoff, 1978), costruita osservando mutazioni in proteine molto simili;
- **BLOSUM** (Henikoff & Henikoff, 1992), costruita da blocchi di sequenze conservate. BLOSUM62 è ancora oggi quella di default in BLAST.

**Per il task**: rinominare una variabile è un cambiamento "probabile", quindi deve costare poco; trasformare una variabile in un numero è "improbabile", quindi deve costare tanto.

### 7.5 Massimizzare o minimizzare?

Esistono due modi equivalenti di vedere lo stesso problema:

| | Similarità (Needleman-Wunsch) | Distanza (Levenshtein) |
|---|---|---|
| Obiettivo | **massimo** punteggio | **minimo** costo |
| Match | +1 | 0 |
| Mismatch | −1 | 1 |
| Gap | −1 | 1 |

Cambiando segno e spostando i valori si passa dall'uno all'altro.

Anche la **LCS** (Longest Common Subsequence, l'altro obiettivo della lezione 21) è un caso particolare: match = 1, mismatch = 0 (o "vietato"), gap = 0. Con questi valori il punteggio finale è la lunghezza della sottosequenza comune più lunga.

---

## 8. Un po' di storia

- **Anni '50, Richard Bellman** inventa la **programmazione dinamica** alla RAND Corporation. Ha raccontato di aver scelto il nome "dynamic programming" anche perché suonava impressionante e non dava appigli a critiche: il Segretario della Difesa di allora (Charles Wilson) aveva un'avversione per la parola "ricerca matematica".
- **1965, Vladimir Levenshtein** definisce la **distanza di edit** (minimo numero di inserimenti, cancellazioni e sostituzioni) per lo studio dei codici di correzione degli errori.
- **1968, Taras Vintsyuk** usa la stessa idea per il **riconoscimento vocale** (allineare due pronunce della stessa parola fatte a velocità diverse; oggi si chiama *Dynamic Time Warping*).
- **1970, Saul Needleman e Christian Wunsch** pubblicano il loro metodo per **confrontare sequenze di proteine**: due proteine simili probabilmente derivano da un antenato comune, e l'allineamento mostra le mutazioni che le separano. La formulazione originale era meno efficiente; la versione "pulita" a O(n·m) si è affermata con i lavori successivi (Sellers 1974 e altri).
- **1974, Wagner e Fischer** la riscoprono per la **correzione ortografica** (*string-to-string correction problem*).
- **1975, Hirschberg** riduce la memoria a O(n + m).
- **1976, Hunt e McIlroy** scrivono il `diff` di Unix, basato sulla LCS.
- **1981, Smith e Waterman** inventano la versione **locale**.
- **1982, Gotoh** introduce i **gap affini** in tempo O(n·m).
- **1986, Eugene Myers** pubblica l'algoritmo O(ND), ancora oggi il default di `git diff`.
- **1990, BLAST** (Altschul, Gish, Miller, Myers, Lipman): ricerca euristica velocissima su database enormi di DNA. È uno degli articoli scientifici più citati di sempre.
- **2015, Backurs e Indyk** dimostrano che (salvo sorprese) non si può fare molto meglio di O(n²).

È uno degli algoritmi **riscoperti più volte in modo indipendente** in campi diversi: biologia, linguistica, riconoscimento vocale, informatica.

---

## 9. Varianti dell'algoritmo

### 9.1 Globale, locale, semi-globale

| Variante | Cosa allinea | Inizializzazione | Dove finisce il backtracking |
|---|---|---|---|
| **Globale** (Needleman-Wunsch) | le due stringhe **per intero** | `i · gap`, `j · gap` | da `(n,m)` a `(0,0)` |
| **Locale** (Smith-Waterman) | il **pezzo più simile** fra le due | tutti `0`, e ogni cella è `max(0, …)` | dalla cella **massima** fino al primo `0` |
| **Semi-globale** | una stringa corta **dentro** una lunga | `0` sul lato della stringa lunga | dal massimo dell'ultima riga/colonna |

La versione "sottostringa" commentata nel codice del prof (tutti zeri) è l'idea della locale.

### 9.2 Gap affini (Gotoh, 1982) ⭐ interessante per il task

Con il gap "lineare" una cancellazione di 10 token costa come 10 cancellazioni sparse. Ma nella realtà **cancellare un intero blocco di codice è un'unica modifica**, non dieci!

Il **gap affine** distingue:
- costo di **apertura** del gap (alto), per esempio −5;
- costo di **estensione** (basso), per esempio −1 per ogni elemento in più.

```
costo(gap di lunghezza k) = apertura + (k − 1) · estensione
```

Così l'algoritmo preferisce **pochi buchi lunghi** a **tanti buchi corti**, e l'output del diff diventa molto più leggibile. Costa O(n·m) usando **tre matrici** invece di una (finisco con un match, finisco con un buco sopra, finisco con un buco a sinistra).

Teoria completa, esercizio svolto e scelta dei parametri in [`gotoh.md`](gotoh.md).

### 9.3 Allineamento di alberi (tree edit distance) ⭐ interessante per il task

Il task parla di "matching strutturale dei body annidati". Un codice sorgente in realtà è un **albero** (blocchi dentro blocchi), non una sequenza piatta. Esiste una generalizzazione di Needleman-Wunsch sugli alberi: la **tree edit distance** (Zhang e Shasha, 1989). È più costosa (circa O(n²·m²) nel caso peggiore), ma è l'idea dietro ai diff "intelligenti" di codice.

Una via di mezzo, più semplice e adatta al task, è l'**allineamento gerarchico**: prima si allineano i blocchi `{…}` fra loro, poi si applica Needleman-Wunsch dentro ogni coppia di blocchi accoppiati, ricorsivamente.

---

## 10. Si può andare sotto O(n·m)?

Risposta breve: **di poco sì, di molto quasi certamente no**. Ma ci sono tanti miglioramenti in casi particolari.

### 10.1 Il miglioramento "di poco": Four Russians (1980)

Masek e Paterson usano il **metodo dei Quattro Russi**: dividono la tabella in blocchetti piccoli, precalcolano tutti i blocchetti possibili (sono pochi se l'alfabeto è finito) e poi li "incollano". Si arriva a **O(n² / log n)**. Guadagno solo logaritmico, in pratica quasi mai usato.

### 10.2 Il muro: SETH (2015)

**Backurs e Indyk** hanno dimostrato che la distanza di edit **non si può calcolare in O(n^(2−ε))**, per nessun ε > 0, a meno che sia falsa la **SETH** (*Strong Exponential Time Hypothesis*). La SETH dice, in parole povere, che SAT non si può risolvere molto più in fretta che provando tutte le combinazioni. Lo stesso anno è arrivato un risultato analogo per la LCS (Abboud, Backurs, Vassilevska Williams).

Non è una dimostrazione assoluta, ma se qualcuno trovasse un algoritmo davvero sub-quadratico **farebbe crollare la SETH**, che sarebbe una notizia enorme. Oggi quindi si ritiene che il quadratico sia sostanzialmente ottimo.

### 10.3 Dove invece si è migliorato tanto

| Tecnica | Risultato | Idea |
|---|---|---|
| **Hirschberg** (1975) | memoria **O(n + m)**, tempo invariato | per il punteggio bastano due righe; per l'allineamento si trova dove il cammino ottimo taglia la riga centrale e si ricorre sulle due metà (divide et impera) |
| **Myers O(ND)** (1986) | **O((n+m)·D)**, D = numero di differenze | se le stringhe sono simili il cammino resta vicino alla diagonale: inutile calcolare le caselle lontane. **È il default di `git diff`** |
| **Banda diagonale** (Ukkonen, 1985) | **O(n·k)** | si calcolano solo le caselle entro distanza k dalla diagonale |
| **Bit-parallelismo** (Myers, 1999) | **O(n·m / w)**, w = 64 | una colonna della tabella codificata in una parola macchina, aggiornata con operazioni bit a bit |
| **Approssimazione** (Chakraborty et al., 2018) | **sub-quadratico** | se basta una risposta entro un fattore costante dall'ottimo, il muro della SETH non vale |
| **SIMD / GPU** | grandi fattori costanti | le caselle sulla stessa anti-diagonale sono indipendenti e si calcolano in parallelo |
| **BLAST** (1990) | velocissimo | euristica: cerca prima piccoli "semi" identici e allinea solo attorno a quelli. Rinuncia alla garanzia di ottimo |

### 10.4 E per il task?

Non serve niente di tutto questo. Un file da ~100 righe sono circa 1000–2000 token, quindi la tabella ha qualche milione di caselle: pochi MB e pochi millisecondi. La versione base O(n·m) va benissimo. Il **taglio alla diagonale** stile Myers/Ukkonen si può citare nella relazione come miglioramento possibile.

---

## 11. Confronto fra codici sorgente nel mondo reale

- **`diff` classico / `git diff`**: lavorano **per righe**, non per caratteri. Ogni riga è un "simbolo" e si allineano le sequenze di righe (Myers). Due righe sono uguali solo se identiche al carattere.
- **Patience diff** (Bram Cohen, autore di BitTorrent) e **histogram diff**: prima accoppiano le righe **uniche** in entrambi i file (spesso intestazioni di funzioni), poi allineano quello che c'è in mezzo. Producono diff più leggibili sul codice. In git: `git diff --patience` o `--histogram`.
- **`git diff --word-diff`**: mostra le differenze per parole dentro le righe.
- **Diff strutturali (AST diff)**: strumenti come **GumTree** (Falleri et al., 2014) o **difftastic** parsano il codice in un albero sintattico e confrontano gli alberi. Capiscono che una funzione è stata spostata o che una variabile è stata rinominata. È esattamente la direzione verso cui spinge il task.
- **Rilevamento di plagio** (MOSS, JPlag): tokenizzano il codice e sostituiscono gli identificatori con un segnaposto generico, così rinominare le variabili non nasconde la copia. È lo stesso principio del "tollerare la rinomina delle variabili" del task.

---

## 12. Il task tradotto in scelte di progetto

> Adattare Needleman-Wunsch per confrontare versioni diverse di un codice sorgente, dando priorità alla struttura dei blocchi e poi ai caratteri. Tollerare modifiche come la rinomina di variabili, ma non confondere un identificatore con un numero. Opzionale: spazi/tab senza penalità. Output: lista di azioni o stringa di cambiamento.

**a) Lavorare sui token, non sui caratteri.** Un piccolo *tokenizer* trasforma il sorgente in una sequenza di token con un **tipo**: identificatore, keyword (`if`, `for`, `int`…), numero, operatore, `{`, `}`, `;`, stringa letterale… Needleman-Wunsch allinea poi sequenze di token invece di `char[]`.

**b) La funzione di scoring è il cuore del task.** Esempio di gerarchia:

| Coppia | Punteggio |
|---|---|
| `{ } ( ) ;` uguali | **alto** (priorità alla struttura) |
| keyword uguali | alto |
| identificatori uguali | positivo |
| identificatore vs identificatore **diverso** | leggermente positivo o neutro (tollera la rinomina) |
| numero vs numero diverso | neutro / leggermente negativo |
| **identificatore vs numero** | **fortemente negativo** (richiesto esplicitamente) |
| `{` vs qualcosa che non è `{` | molto negativo |

Conviene scegliere i valori su carta e saperli **giustificare**: è probabilmente la parte che verrà valutata di più. Idea in più: rendere un identificatore rinominato "coerente" (se `x` diventa `y` una volta, è probabile che lo diventi sempre).

**c) Spazi e tab (opzionale).** Il modo più semplice: il tokenizer li scarta, così non entrano nell'allineamento.

**d) "Prima i blocchi, poi i caratteri".** Due strade:
- **semplice**: un solo Needleman-Wunsch sui token, con pesi alti per `{ } ;`. La struttura emerge da sola;
- **gerarchica**: prima si allineano i blocchi `{…}`, poi si applica Needleman-Wunsch sul contenuto dei blocchi accoppiati, ricorsivamente (vedi §9.3).

Conviene partire dalla prima e passare alla seconda solo se avanza tempo. Anche i **gap affini** (§9.2) migliorano molto il risultato su blocchi aggiunti o tolti.

**e) Output.** Durante il backtracking (da invertire!) si produce una lista di azioni:

```
= tok         invariato
~ old → new   modificato
- tok         cancellato
+ tok         aggiunto
```

oppure la "stringa di cambiamento" richiesta dalla consegna (`-` per le cancellazioni, i caratteri per aggiunte e modifiche).

**f) Test.** Un file C++ da almeno 100 righe e una versione modificata: variabili rinominate, un blocco aggiunto, un blocco tolto, un numero cambiato, indentazione diversa… Meglio passare i due file come argomenti da riga di comando.

**Responsabilità ben separate** (struttura pulita):
- `struct Token` con un `enum class` per il tipo;
- `tokenize(testo)` → sequenza di token;
- `score(token, token)` → intero;
- `needleman_wunsch(a, b)` → lista di azioni (matrici allocate a mano con `new`/`delete`: la STL non è permessa nel corso);
- `print_azioni(...)`;
- `main`: legge i due file, chiama le funzioni, stampa.

---

## 13. Bibliografia

- R. Bellman, *Dynamic Programming*, Princeton University Press, 1957.
- V. I. Levenshtein, *Binary codes capable of correcting deletions, insertions, and reversals*, Soviet Physics Doklady, 1966 (originale russo 1965).
- S. B. Needleman, C. D. Wunsch, *A general method applicable to the search for similarities in the amino acid sequence of two proteins*, Journal of Molecular Biology 48, 1970.
- R. A. Wagner, M. J. Fischer, *The String-to-String Correction Problem*, Journal of the ACM, 1974.
- D. S. Hirschberg, *A linear space algorithm for computing maximal common subsequences*, Communications of the ACM, 1975.
- W. J. Masek, M. S. Paterson, *A faster algorithm computing string edit distances*, Journal of Computer and System Sciences, 1980.
- T. F. Smith, M. S. Waterman, *Identification of common molecular subsequences*, Journal of Molecular Biology, 1981.
- O. Gotoh, *An improved algorithm for matching biological sequences*, Journal of Molecular Biology, 1982.
- E. W. Myers, *An O(ND) difference algorithm and its variations*, Algorithmica, 1986.
- K. Zhang, D. Shasha, *Simple fast algorithms for the editing distance between trees and related problems*, SIAM Journal on Computing, 1989.
- S. F. Altschul et al., *Basic local alignment search tool*, Journal of Molecular Biology, 1990.
- G. Myers, *A fast bit-vector algorithm for approximate string matching based on dynamic programming*, Journal of the ACM, 1999.
- J.-R. Falleri et al., *Fine-grained and accurate source code differencing* (GumTree), ASE 2014.
- A. Backurs, P. Indyk, *Edit Distance Cannot Be Computed in Strongly Subquadratic Time (unless SETH is false)*, STOC 2015.
- Cormen, Leiserson, Rivest, Stein, *Introduzione agli algoritmi*, capitolo sulla programmazione dinamica (c'è la LCS svolta passo per passo).
