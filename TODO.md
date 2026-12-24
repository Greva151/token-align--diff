# TODO

Le cose già fatte sono in [`DONE.md`](DONE.md).

## Bug aperti

Nessuno al momento.

## Memoria e prestazioni

Prefisso e suffisso comuni vengono già saltati (vedi `DONE.md`): quando le
modifiche sono raccolte in una zona, la tabella copre solo quella. Resta il
caso peggiore, modifiche sparse in tutto il file: lì la parte in mezzo è quasi
tutto il file e la tabella resta O(n·m). Con i gap affini ogni cella occupa 16
byte (tre punteggi, tre `from` e `isMatch`): sui file da 5000 righe (circa
25 000 token, `grande_v1` → `grande_v2`) servono circa 9,3 GB e 5,2 secondi;
il limite pratico con 16 GB di RAM è intorno a 30 000 token per file.

### Hirschberg

Stesso allineamento ottimo con memoria O(n + m), circa il doppio del tempo.
Teoria in `research/needleman-wunsch.md`. Con i gap affini serve la versione di
Myers e Miller (1988), che adatta Hirschberg alle tre tabelle.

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
  `2 × GAP_OPEN` e 0), perché cambiare il tipo di una variabile è una modifica
  normale e l'output diventa "`int` → `double`"
- tutte le altre coppie di keyword diverse (`int` → `while`,
  `return` → `class`): **divieto** (`FORBIDDEN_SCORE`), perché non sono "la
  stessa cosa modificata" e l'output diventa "cancellato `int`, inserito
  `while`"
- la stessa idea vale per gli operatori: `+` contro `-` o `<` contro `<=`
  (stessa famiglia: aritmetici, confronto, assegnamento) è un piccolo
  mismatch, mentre `+` contro `->` è un divieto

Promemoria sulle soglie (vedi il commento in `src/score.h`): con i gap affini
separare due token costa da `2 × GAP_EXTEND` a `2 × GAP_OPEN`, quindi un
divieto deve stare **sotto** `2 × GAP_OPEN` per perdere sempre. Con
`FORBIDDEN_SCORE = -8` (il valore di prima) i divieti vincevano quando
separare voleva dire aprire due buchi nuovi (`passed ---> false` in
`registro`): per questo ora vale `2 * GAP_OPEN - 1`.

### Funzioni cancellate che si "trasformano" nella vicina

**Il problema.** Una funzione tolta non esce come un blocco di `-`:
l'algoritmo la "trasforma" nella funzione vicina. Esempio in
`test/registro_v1.cpp` → `registro_v2.cpp`, dove `minGrade` è stata tolta e
`countPassed` aggiunta:

```
~ 100   106    minGrade ---> countPassed
~ 101   107    worst ---> passed
~ 109   116    int countPassed ---> bool hasFailed
```

**Idea provata e scartata: rinomine più care.** Esperimento con
`RENAME_SCORE` da 0 a -5 (e, a parte, con i match di punteggiatura, operatori
e keyword a +1 o +2 invece di +4):

| `RENAME_SCORE` | `test1` | `registro` |
|---|---|---|
| 0 (attuale) | giusto (`~ count ---> total`) | trasformazione |
| -1, -2, -3, -4 | output **identico** a 0 | output **identico** a 0 |
| -5 | **peggio**: `count`/`total` diventano `-` e `+` | trasformazione lo stesso |

Anche abbassare i match strutturali lascia l'output identico.

**Perché non funziona.** L'algoritmo non vede "funzioni": vede solo una fila
di token, e per ogni coppia di token sceglie tra due strade:

- **accoppiarli** (sostituzione): costa al massimo -3
- **separarli** (un `-` e un `+`): due buchi, `2 × GAP = -4`

Esempio minimo, vecchio `a b` contro nuovo `x y` (tutti identificatori):

| Strada | Conto | Totale |
|---|---|---|
| trasformare: `a → x`, `b → y` | 2 × `RENAME_SCORE` = 2 × 0 | **0** |
| blocco: `- a`, `- b`, `+ x`, `+ y` | 4 × `GAP` = 4 × (-2) | **-8** |

Trasformare vince. Con `RENAME_SCORE = -3` fa -6, e vince ancora su -8.
Separare vince solo quando una sostituzione costa meno di -4, ma allora vale
per **tutte** le rinomine, anche quelle vere come `count → total`. Il punteggio
di una singola coppia non può distinguere "rinomina vera" da "funzione
diversa": la differenza sta nel **contesto** (un token cambiato da solo
contro tanti token cambiati di fila), e con il GAP fisso ogni buco costa uguale
ovunque.

**Provati anche i gap affini: non bastano.** Con `GAP_OPEN = -8` e
`GAP_EXTEND = -1` l'output di `registro` passa da 98 a 93 righe ed è meno
frammentato, ma `minGrade ---> countPassed` resta. Come previsto in
`research/gotoh.md` (§10), le due funzioni hanno troppa struttura in comune
(`for`, `(`, `;`, `return`, `student->`...): ogni match vale +4 e "paga" la
trasformazione anche quando aprire i buchi costa poco per token.

**Idee per il futuro**, tutte basate sul contesto oltre la singola coppia:
- **allineamento a due livelli** (vedi "Memoria e prestazioni"): a livello di
  righe le righe di `minGrade` e di `countPassed` sono tutte diverse, quindi
  escono come blocchi di `-` e `+`
- **ancore sulle righe uniche** (l'idea del *patience diff* di `git`): si
  accoppiano prima le righe che compaiono una sola volta in tutti e due i file,
  e solo fra un'ancora e l'altra si allineano i token
- **allineamento gerarchico dei blocchi `{ }`** (`research/needleman-wunsch.md`,
  §9.3): prima si accoppiano i corpi delle funzioni, poi i token dentro

## Limiti noti (da documentare, non da correggere)

- **codice spostato**: una funzione spostata esce come cancellazione più
  inserimento, limite di ogni allineamento globale
- **commenti dentro un gruppo**: `printGroup` stampa il testo dal primo
  all'ultimo token, quindi un commento in mezzo alla stessa riga
  (`a /* nota */ b`) viene stampato
- **pareggi**: quando due allineamenti hanno lo stesso punteggio, la regola
  "vince la diagonale" ne sceglie uno; a volte un umano spezzerebbe il diff in
  un punto diverso
