# Ricerca: la funzione di score per i token

Appunti per il task 6: come scegliere i punteggi di Needleman-Wunsch quando si confrontano token di codice C++ invece di lettere.

> Fa parte della cartella [`research/`](README.md). L'algoritmo è spiegato in [`needleman-wunsch.md`](needleman-wunsch.md), i token in [`automi-e-tokenizer.md`](automi-e-tokenizer.md).

## Indice

1. [Cos'è il GAP](#1-cosè-il-gap)
2. [La soglia: sostituzione contro due buchi](#2-la-soglia-sostituzione-contro-due-buchi)
3. [Scalare i punteggi](#3-scalare-i-punteggi)
4. [Come scegliere il GAP](#4-come-scegliere-il-gap)
5. [La tabella dello score](#5-la-tabella-dello-score)
6. [Esercizi](#6-esercizi)
7. [Limiti e miglioramenti possibili](#7-limiti-e-miglioramenti-possibili)

---

## 1. Cos'è il GAP

Allineare due versioni vuol dire metterle una sopra l'altra, token per token. Quando un token **non ha un compagno** dall'altra parte (è stato aggiunto o tolto), al suo posto si mette un **buco** `-`. Il **GAP** è il **prezzo di un buco**.

Esempio: vecchia `int x ;`, nuova `int x = 5 ;`

```
int  x  -  -  ;
int  x  =  5  ;
```

- `int`, `x`, `;`: hanno un compagno uguale → **match**
- `=`, `5`: esistono solo nella versione nuova → due **gap** (inserimenti)

Un token che c'era solo nella versione vecchia (cancellato) ha un buco sopra di sé e costa anche lui un GAP.

L'algoritmo cerca l'allineamento con il **punteggio totale più alto**, quindi il GAP decide quanto gli "danno fastidio" i buchi:

| GAP | comportamento |
|---|---|
| molto negativo (buchi cari) | preferisce **accoppiare** token anche diversi pur di non lasciare buchi |
| vicino a zero (buchi economici) | preferisce **lasciare buchi** piuttosto che accoppiare token diversi |

---

## 2. La soglia: sostituzione contro due buchi

Due token diversi `a` e `b` si possono trattare in due modi:

```
accoppiarli           lasciarli soli
   a                     a  -
   b                     -  b
score(a, b)           GAP + GAP
```

Quindi una **sostituzione** è sempre in competizione con **cancella + inserisci**, che costa `2 × GAP`. Nella tabella questo succede in **ogni casella**: per andare da `(i-1, j-1)` a `(i, j)` si può fare un passo in diagonale oppure uno "scalino" (un passo a destra e uno in giù).

```
(i-1,j-1) ──GAP──▶ (i-1,j)
    │  ╲              │
   GAP   score(a,b)  GAP
    ▼        ╲        ▼
 (i,j-1) ──GAP──▶  (i,j)
```

Ne segue la regola:

| score della coppia | cosa fa l'algoritmo |
|---|---|
| positivo | match: li allinea volentieri |
| tra `2 × GAP` e `0` | **mismatch tollerato**: li allinea se conviene al resto dell'allineamento |
| **strettamente minore** di `2 × GAP` | **divieto**: non li allinea mai, fa sempre lo scalino |

"Strettamente" perché nel codice, in caso di parità, vince la diagonale: con uno score esattamente uguale a `2 × GAP` la sostituzione verrebbe ancora scelta.

**Conseguenza importante**: sotto la soglia tutti i valori si comportano allo stesso modo. `-5` e `-50` danno lo stesso risultato, quindi per i divieti basta **un unico valore**.

---

## 3. Scalare i punteggi

Se si moltiplicano **tutti** i punteggi (match, mismatch e GAP) per lo stesso numero positivo, ogni allineamento possibile ha un punteggio moltiplicato per quel numero: quello che vinceva prima vince anche dopo. È come passare dagli euro ai centesimi: i prezzi cambiano, il prodotto più economico no.

Perché farlo? Con numeri interi, match `+1` e `GAP = -1` (soglia `-2`) tra il match e la soglia ci sono solo `0`, `-1` e `-2`: troppo pochi gradini per distinguere una rinomina da un cambio di operatore. Con match `+4` e `GAP = -2` (soglia `-4`) i gradini sono otto.

---

## 4. Come scegliere il GAP

Non esiste un valore giusto in assoluto: il GAP ha senso solo **in rapporto** agli altri punteggi. Due metodi, da usare insieme.

### 4.1 Ricavarlo dai requisiti

Ogni decisione della tabella è una disuguaglianza:

- coppia **tollerata** → `score > 2 × GAP`
- coppia **vietata** → `score < 2 × GAP`

Esempio con la tabella di questo file: il mismatch tollerato più basso è `-3`, il divieto è `-8`:

- `-3 > 2 × GAP` → `GAP < -1.5`
- `-8 < 2 × GAP` → `GAP > -4`

Quindi il GAP deve stare **tra -4 e -1.5**: `GAP = -2` va bene. Se non esistesse nessun valore che rispetta tutte le disuguaglianze, le scelte della tabella sarebbero in contraddizione.

### 4.2 Provarlo su esempi di cui si conosce la risposta

All'interno dell'intervallo si sceglie guardando i risultati su coppie di frammenti piccoli in cui si **sa** come dovrebbe venire il diff (una variabile rinominata, una riga aggiunta, un blocco `if` aggiunto, un tipo cambiato).

| GAP | sintomo |
|---|---|
| troppo vicino a 0 | anche le modifiche piccole diventano "cancellato tutto, inserito tutto": una rinomina esce come `- count` `+ total` invece di `count → total` |
| troppo negativo | accoppiamenti forzati pur di non lasciare buchi: una riga aggiunta "sposta" tutto e si vedono sostituzioni a catena |

È lo stesso metodo della bioinformatica: le matrici come BLOSUM e le penalità di gap sono state scelte provandole su allineamenti di cui si conosceva già la risposta corretta.

---

## 5. La tabella dello score

### Parametri

| parametro | valore |
|---|---|
| match | `+4` |
| match di graffe | `+8` |
| GAP | `-2` |
| soglia (`2 × GAP`) | `-4` |
| divieto | `-8` |

### Stesso tipo, stesso testo

| coppia | score | perché |
|---|---|---|
| qualsiasi token uguale | `+4` | match normale |
| `{` con `{`, `}` con `}` | `+8` | il README chiede la priorità della struttura a blocchi: le graffe fanno da "ancore" e l'algoritmo preferisce allinearle anche a costo di qualche mismatch intorno |

### Stesso tipo, testo diverso (mismatch tollerati)

In ordine dal più tollerabile al meno tollerabile:

| coppia | esempio | score | perché |
|---|---|---|---|
| Identifier | `count` → `total` | `0` | rinomina: il README chiede di tollerarla |
| Number | `5` → `10` | `-1` | è cambiato un valore, il ruolo è lo stesso |
| String, Char | `"ciao"` → `"hello"` | `-1` | è cambiato il contenuto di un letterale |
| Keyword | `int` → `double` | `-2` | versione semplice: spesso è un cambio di tipo, ma a volte (`if` → `while`) non ha senso |
| Operator | `+` → `-` | `-3` | tollerato a malapena: cambia il significato dell'espressione |
| Punctuation | `;` → `,` | `-3` | stesso ragionamento degli operatori |

### Divieti (`-8`)

| coppia | perché |
|---|---|
| Identifier contro Number | il README lo vieta esplicitamente |
| `{` o `}` contro qualsiasi altra cosa, compreso `{` contro `}` | la struttura a blocchi non si deve mai "piegare" |
| tutti gli altri tipi diversi | versione semplice: un token che cambia **categoria** non è "lo stesso token modificato" |

### Verifica

- tutti i mismatch tollerati (`0`, `-1`, `-2`, `-3`) sono **sopra** la soglia `-4`
- il divieto `-8` è **sotto** la soglia
- nessun valore è **esattamente** `-4`: niente casi al limite con la regola del pareggio

### Spazi e tabulazioni

Il README chiede (opzionale) che spazi e tab non costino nulla. È già ottenuto **gratis**: il tokenizer li scarta, quindi non entrano mai nella tabella di Needleman-Wunsch.

---

## 6. Esercizi

Per ogni coppia: calcola il punteggio dell'allineamento "ovvio" (token sotto token), poi chiediti se un allineamento con dei buchi farebbe di più.

1. `int x = 5 ;` contro `double y = 5 ;`
2. `int x = 5 ;` contro `int x = y ;`
3. `int count = 0 ;` contro `int total = 0 ;`
4. `if ( a ) { b ; }` contro `if ( a ) { b ; c ; }`

<details>
<summary>🔒 Soluzioni (prova prima da solo!)</summary>

**1.** Allineamento ovvio: `int/double` (-2) + `x/y` (0) + `=` (+4) + `5` (+4) + `;` (+4) = **+10**.
Alternativa: lasciare soli `int` e `double` costa `-4` invece di `-2` → +8. Lasciare soli `x` e `y` costa `-4` invece di `0` → +6. L'allineamento ovvio vince: l'output dice "`int` → `double`" e "`x` → `y`".

**2.** Allineamento ovvio: `int` (+4) + `x` (+4) + `=` (+4) + `5/y` (**-8**, divieto) + `;` (+4) = +8.
Alternativa: cancello `5` e inserisco `y` (`-2 -2 = -4`) → 4 + 4 + 4 - 4 + 4 = **+12**. Vince l'alternativa: l'output dice "cancellato `5`, inserito `y`", e il numero non viene mai confuso con l'identificatore.

**3.** `int` (+4) + `count/total` (0) + `=` (+4) + `0` (+4) + `;` (+4) = **+16**. Lasciare soli `count` e `total` darebbe 12: la rinomina viene riconosciuta come sostituzione.

**4.** I primi 7 token sono uguali, compresa la `{` (+8): 6 × 4 + 8 = 32. Poi `c` e `;` esistono solo nella nuova versione: due gap (-4). Infine `}` con `}` (+8). Totale **+36**. Le graffe restano allineate tra loro e l'aggiunta appare come un inserimento pulito di `c ;` dentro il blocco.

</details>

---

## 7. Limiti e miglioramenti possibili

### Keyword e operatori per famiglie

Nella versione semplice tutte le coppie di keyword diverse valgono `-2`. Una versione più fine distingue le keyword che sono **tipi** (`int`, `double`, `char`, `bool`, …): tipo contro tipo è un mismatch tollerato, tutte le altre coppie sono divieti. Lo stesso per gli operatori: `+` contro `-` (stessa famiglia) tollerato, `+` contro `->` divieto. Dettagli nel `TODO.md`.

### Gap affini (Gotoh, 1982)

Con un GAP fisso, aggiungere 10 token di fila costa come aggiungerne 10 sparsi nel file. Ma nel codice un blocco aggiunto tutto insieme è **una** modifica. Con i **gap affini** aprire un buco costa tanto e allungarlo costa poco: un buco lungo `k` costa `GAP_OPEN + (k - 1) × GAP_EXTEND`. L'algoritmo preferisce così pochi buchi lunghi a tanti buchi corti. Servono tre tabelle invece di una; il tempo resta O(n·m). Con i gap affini la soglia dei divieti non è più un numero solo (`2 × GAP`): vedi [`gotoh.md`](gotoh.md), §12.

### Rinomine coerenti

Needleman-Wunsch valuta ogni coppia di token **per conto suo**. Non sa che se `count` è stato rinominato in `total`, la rinomina vale **ovunque** nel file: ogni occorrenza è un mismatch tollerato indipendente. Riconoscere una rinomina coerente richiederebbe di ricordare le coppie già viste, ed è fuori dal modello dell'algoritmo.

### Memoria

Con due file da circa 4300 token la tabella ha circa 18 milioni di celle, cioè circa 92 MB (4 byte per lo score e 1 per la mossa). L'algoritmo di Hirschberg calcola lo stesso allineamento ottimo con memoria O(n + m) (vedi [`needleman-wunsch.md`](needleman-wunsch.md)).
