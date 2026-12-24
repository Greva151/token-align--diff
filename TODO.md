# TODO

Le cose già fatte sono in [`DONE.md`](DONE.md).

## Bug aperti

Nessuno al momento.

## Memoria e prestazioni

Prefisso e suffisso comuni vengono già saltati (vedi `DONE.md`): quando le
modifiche sono raccolte in una zona, la tabella copre solo quella. Resta il
caso peggiore, modifiche sparse in tutto il file: lì la parte in mezzo è quasi
tutto il file e la tabella resta O(n·m). Sui file da 5000 righe (circa 25 000
token, `grande_v1` → `grande_v2`) servono ancora circa 2,9 GB; il limite
pratico con 16 GB di RAM è intorno a 40 000 token per file.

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

**Prossima cosa da provare: i gap affini (sotto).** Sono il modo classico per
far contare il contesto: un blocco lungo di `-` costa molto meno di tanti `-`
sparsi. Da verificare con un esperimento: se le due funzioni hanno molta
struttura in comune (tanti match a +4 su `for`, `(`, `;`, `return`...), la
trasformazione potrebbe vincere anche con i gap affini.

### Gap affini (algoritmo di Gotoh)

Limite del GAP fisso: aggiungere 10 token di fila costa come aggiungerne 10
sparsi nel file, ma nel codice un blocco aggiunto tutto insieme è **una**
modifica, non dieci. È anche la causa delle funzioni che si "trasformano"
(sopra).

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
