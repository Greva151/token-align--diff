# TODO

Le cose già fatte sono in [`DONE.md`](DONE.md).

## Quando il progetto è finito

**Il progetto è concluso quando tutte le voci del "Piano fino alla fine" sono
fatte.** Non si va oltre.

Le regole:
- **non si aggiungono voci al piano**. Un'idea nuova va in "Dopo la fine" (in
  fondo al file), che non fa parte del progetto
- **si possono togliere voci**, se durante il lavoro si scopre che non valgono
  la pena o non servono più: la voce si sposta in "Scartate" con il motivo
  (una misura, un esperimento, un ragionamento)
- ogni voce ha un criterio **"fatta quando"**, così si sa senza dubbi se è
  chiusa
- i bug non contano come voci nuove: si correggono sempre

## Bug aperti

Nessuno al momento.

## Piano fino alla fine

In ordine. Ogni voce si fa un passo alla volta, come prefisso/suffisso e
Gotoh: prima la teoria (se serve, in `research/`), poi il codice a piccoli
passi, con `make test` e `make test-debug` a ogni passo.

### Fase 1: memoria e qualità dello score

- [x] **1. Allineamento a due livelli.** Prima si allineano le **righe**
  (LCS, con hash per confrontarle e prefisso/suffisso di righe), poi Gotoh
  sui token solo dentro ogni gruppo di righe cambiate (*hunk*). Teoria in
  [`research/due-livelli.md`](research/due-livelli.md), dettagli in
  `DONE.md`.
  *Fatta:* `grande_v1` → `grande_v2` da 6,3 s e 9,3 GB a 0,08 s e 159 MB;
  `registro` da 93 a 89 righe, con le differenze controllate a mano. Contro
  le previsioni, risolve in parte le funzioni che si "trasformano"
  (`countPassed` resta uguale e `hasFailed` esce come blocco di `+`), ma
  dentro un hunk Gotoh fa quello che faceva prima: vedi sotto.

- [ ] **2. Keyword di tipo e famiglie di operatori.** `int → double` è un
  mismatch tollerato, `int → while` un divieto; lo stesso per `+ → -` contro
  `+ → ->`. Si tocca solo `score.cpp`. Dettagli sotto, in "Idee per la
  funzione di score".
  *Fatta quando:* le liste sono in `score.cpp`, c'è un test con un cambio di
  tipo e uno con keyword diverse, e le soglie rispettano le regole di
  `score.h`.

- [ ] **3. Esperimento: soglia di somiglianza.** Dopo l'allineamento, un
  gruppo di righe cambiate con meno di una certa percentuale di token uguali
  si stampa come blocco di `-` più blocco di `+`, invece che come serie di
  `~`. Proposta per le funzioni che si "trasformano".
  *Fatta quando:* è misurata su `registro` con più soglie. Se funziona resta
  (con un'opzione o una costante), se no si scrive il risultato negativo,
  come per le rinomine.

### Fase 2: strumenti

- [ ] **4. Script di benchmark.** Uno script (come `test/run_tests.sh`) che
  misura tempo e memoria su tutti i file grandi e stampa una tabella.
  *Fatta quando:* `make bench` stampa tempo e memoria di ogni caso.

- [ ] **5. Test di proprietà.** Un generatore di file casuali (`rand()` di
  `<cstdlib>`, oppure un generatore congruenziale lineare scritto a mano) e
  controlli che devono valere sempre:
  - rileggendo le azioni si ricostruiscono esattamente i due file di token
  - su input piccolissimi (5-6 token) il punteggio è uguale a quello trovato
    provando tutti gli allineamenti (oltre è impossibile: gli allineamenti
    crescono come i numeri di Delannoy, `research/needleman-wunsch.md` §7.2)
  *Fatta quando:* migliaia di casi casuali passano, con `make test-debug`.

### Fase 3: algoritmi

- [ ] **6. Myers O(ND), come confronto.** L'algoritmo di `git diff`: il tempo
  dipende dal numero di differenze *D*, non da *n · m*.
  *Limite:* calcola un'altra cosa, il minimo numero di `+` e `-` senza il
  nostro punteggio (graffe, rinomine, divieti, gap affini). Non sostituisce
  Gotoh: serve a misurare quanto conta il nostro punteggio.
  *Fatta quando:* c'è un'opzione per usarlo e un confronto scritto
  (velocità e output su `test1`, `registro`, `grande`) in `research/`.

- [ ] **7. Allineamento a banda.** Se i file sono simili, il cammino migliore
  resta vicino alla diagonale: si calcola solo una striscia della tabella.
  *Limite:* il risultato è ottimo solo se il cammino resta nella banda; va
  controllato, e se esce si allarga la banda e si rifà.
  *Fatta quando:* dà lo stesso punteggio di Gotoh completo su tutti i test e
  sui test di proprietà, con le misure di tempo e memoria.

- [ ] **8. Hirschberg con i gap affini (Myers e Miller, 1988).** Memoria
  lineare con lo stesso allineamento ottimo. La voce più difficile da
  scrivere bene.
  *Si può scartare* se dopo i due livelli e la banda nessun caso realistico
  ha più bisogno di memoria (scrivendo le misure).
  *Fatta quando:* dà lo stesso punteggio di Gotoh completo su tutti i test e
  sui test di proprietà.

### Fase 4: output

- [ ] **9. Tabella hash.** Una tabella hash scritta a mano (niente STL): dato
  un elemento (una riga, un blocco di token, una coppia `vecchio → nuovo`)
  dice in O(1) se c'è già e gli associa un valore. Serve alle due voci dopo:
  rinomine coerenti (contare le coppie) e codice spostato (cercare un blocco
  cancellato fra quelli inseriti). Riusa la funzione hash della voce 1.
  *Fatta quando:* ha i suoi test unitari (inserimento, ricerca, collisioni,
  ridimensionamento) con un target `make unit`, e la usa la voce 10.

- [ ] **10. Rinomine coerenti.** Dopo l'allineamento si contano le coppie
  `vecchio → nuovo` fra identificatori: se `count → total` compare 3 volte,
  si stampa una volta "rinominato `count` in `total` (3 volte)". Usa la
  tabella hash della voce 9.
  *Fatta quando:* su `test1` le tre righe `count ---> total` diventano una.

- [ ] **11. Codice spostato.** Dopo l'allineamento si cercano blocchi
  cancellati e blocchi inseriti uguali, e si stampano come "spostato dalla
  riga X alla riga Y" (come `git diff --color-moved`).
  Usa la tabella hash della voce 9.
  *Limite:* serve una lunghezza minima, perché un `return 0;` uguale in due
  punti è una coincidenza, non uno spostamento.
  *Fatta quando:* c'è un test con una funzione spostata e la soglia è
  scritta e motivata.

- [ ] **12. Formato dell'output.** Righe di contesto intorno alle modifiche,
  vista affiancata vecchio/nuovo (opzione), codici di uscita come `diff`
  (0 se i file sono uguali, 1 se diversi, 2 in caso di errore).
  *Fatta quando:* le opzioni sono documentate nel messaggio d'uso e nel
  README, con un test ciascuna.

### Fase 5: rifinitura e progetto finale

- [ ] **13. Tokenizer più completo.** Raw string `R"delim(...)delim"` (uno
  stato in più e il delimitatore da ricordare in `Lexer`), righe del
  preprocessore (`#include`, `#define` su più righe), letterali con prefisso
  (`u8"..."`, `L'a'`).
  *Fatta quando:* ogni caso ha un test in `test/`.

- [ ] **14. Allineamento gerarchico dei blocchi `{ }`.** Il codice è un albero
  di blocchi: si allineano prima i blocchi fra loro, poi Gotoh dentro ogni
  coppia di blocchi, ricorsivamente. È il "matching strutturale" della
  consegna originale portato fino in fondo.
  *Limite:* l'allineamento di alberi completo (Zhang e Shasha, circa
  O(n²·m²)) è impraticabile sui file grandi; si fa la versione gerarchica
  (`research/needleman-wunsch.md`, §9.3).
  *Fatta quando:* c'è un'opzione per usarlo, un confronto con Gotoh su
  `registro` (risolve `minGrade`?) e la teoria in `research/`.

**Quando l'ultima casella è spuntata, il progetto è finito.**

## Scartate

Nessuna per ora.

---

# Dettagli

Le sezioni seguenti approfondiscono alcune voci del piano.

## Memoria e prestazioni

Con l'allineamento a due livelli (voce 1) il caso comune è risolto: su
`grande_v1` → `grande_v2` (5000 righe, modifiche sparse) servono 0,08 s e
159 MB, quasi tutti per la tabella delle righe (8 byte per cella). Si
potrebbe dimezzare senza salvare il `from` e ricalcolandolo nel backtrack.

Resta il **caso peggiore**: se cambiano quasi tutte le righe (due file molto
diversi, o un file riformattato in modo che cambino anche i token) c'è un
solo hunk grande quanto il file, e Gotoh al suo interno costa come prima:
16 byte per cella, circa 9,3 GB per 25 000 token per file. È il caso di cui
si occupano le voci 7 (banda) e 8 (Hirschberg).

### Hirschberg

Stesso allineamento ottimo con memoria O(n + m), circa il doppio del tempo.
Teoria in `research/needleman-wunsch.md`. Con i gap affini serve la versione di
Myers e Miller (1988), che adatta Hirschberg alle tre tabelle.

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

**Allineamento a due livelli (voce 1): risolve in parte.** Contro le
previsioni, `countPassed` ora è riconosciuta come invariata (cambia solo
`i++` → `++i`) e `hasFailed` esce come blocco intero di `+`. Ma l'errore si
è spostato: in `registro_v2` anche `maxGrade` è cambiata (`best` →
`highest`), quindi le sue righe e quelle di `minGrade` (tolta) finiscono
nello **stesso hunk**, e lì Gotoh trasforma il corpo di `minGrade` nel corpo
nuovo di `maxGrade`:

```
- 100          int minGrade(const Student *student) {
- 101          int worst = 30;
~ 103   100    < worst ---> > highest
~ 104   101    worst ---> highest
```

Dentro un hunk il problema è lo stesso di prima: troppa struttura in comune.

**Idee per il futuro**, tutte basate sul contesto oltre la singola coppia:
- **soglia di somiglianza** (voce 3): stampare come blocchi di `-` e `+` i
  gruppi di righe con pochi token uguali
- **ancore sulle righe uniche** (l'idea del *patience diff* di `git`): si
  accoppiano prima le righe che compaiono una sola volta in tutti e due i file,
  e solo fra un'ancora e l'altra si allineano i token
- **allineamento gerarchico dei blocchi `{ }`** (voce 14,
  `research/needleman-wunsch.md` §9.3): prima si accoppiano i corpi delle
  funzioni, poi i token dentro

## Limiti noti (da documentare, non da correggere)

- **codice spostato**: una funzione spostata esce come cancellazione più
  inserimento, limite di ogni allineamento globale (in parte affrontato dalla
  voce 11, che lo riconosce *dopo* l'allineamento)
- **commenti dentro un gruppo**: `printGroup` stampa il testo dal primo
  all'ultimo token, quindi un commento in mezzo alla stessa riga
  (`a /* nota */ b`) viene stampato
- **pareggi**: quando due allineamenti hanno lo stesso punteggio, la regola
  "vince la diagonale" ne sceglie uno; a volte un umano spezzerebbe il diff in
  un punto diverso. Succede anche con le righe: fra tante `}` uguali la LCS ne
  sceglie una qualsiasi
- **non è più l'allineamento ottimo sui token**: con i due livelli le righe
  uguali sono punti fissi, e Gotoh non può accoppiare token di hunk diversi.
  Di solito è un vantaggio (il diff segue le righe), ma righe frequenti come
  `}` possono fare da ancore sbagliate (`research/due-livelli.md`, §11)

## Dopo la fine

Idee che **non** fanno parte del progetto: qui si scrivono le idee nuove che
vengono in mente durante il lavoro, senza aggiungerle al piano.

Nessuna per ora.
