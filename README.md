# 06 · Diff strutturale di codice C++ con Needleman-Wunsch

Un programma che confronta due versioni di un file C++ e descrive cosa è cambiato. A differenza di `diff`, che lavora per righe, il confronto avviene **token per token** con l'algoritmo di allineamento globale di **Needleman-Wunsch** (nato in bioinformatica per le sequenze di DNA e proteine). Una funzione di score pensata per il codice:

- dà priorità alla **struttura dei blocchi** `{ }`, così i corpi annidati vengono allineati correttamente;
- tollera le modifiche "naturali", come la rinomina di una variabile o il cambio di un valore o di un tipo;
- non confonde mai categorie diverse: un identificatore non viene mai scambiato per un numero;
- ignora spazi, tab, a capo e commenti.

## Esempio

```cpp
// vecchio                          // nuovo
int sum(int a, int b) {             int sum(int a, int b) {
  int count = 0;                      int total = 0;
  count = a + b;                      total = a + b;
  return count;                       return total;
}                                   }

int main() {                        int main() {
  int x = 5;                          double x = 10;
  if (x > 3) {                        if (x > 3) {
    x = x - 1;                          x = x * 2;
  }                                     sum(1, 2);
  return 0;                           }
}                                     return 0;
                                    }
```

```
$ ./task test/test1.cpp test/test2.cpp
~ 3     3      count ---> total
~ 4     4      count ---> total
~ 5     5      count ---> total
~ 9     9      int ---> double
~ 9     9      5 ---> 10
~ 11    11     - ---> *
+       11     2;
+       12     sum(
+       12     , 2)
```

Ogni riga è un'azione: `~` modifica, `+` inserimento, `-` cancellazione (`=` per le parti invariate, con l'opzione `-f`). Seguono le righe nel file vecchio e nel nuovo, poi il testo coinvolto. I token consecutivi sulla stessa riga con la stessa azione vengono raggruppati.

## Come funziona

### 1. Tokenizer: un automa a stati finiti deterministico

Il sorgente viene letto un carattere alla volta, senza mai tornare indietro, da un DFA con 12 stati: `Start`, `Identifier`, `Number`, `NumberExponent`, `Slash`, `LineComment`, `BlockComment`, `BlockCommentStar`, `String`, `StringEscape`, `Char`, `CharEscape`.

- Applica la regola del **maximal munch**: `<=` è un solo operatore, `count1` un solo identificatore.
- I numeri seguono la regola *pp-number* dello standard C++: `1e-5`, `0x1F`, `1'000` e `.5` sono un unico token.
- Le keyword vengono riconosciute come identificatori e classificate quando il token si chiude.
- Commenti e spazi non producono token, ma le righe vengono contate anche dentro i commenti.
- I token non copiano il testo: salvano solo posizione di inizio, lunghezza, tipo e riga.

Categorie di token: `Keyword`, `Identifier`, `Number`, `String`, `Char`, `Operator`, `Punctuation`.

### 2. Funzione di score

| Coppia di token | Score | Significato |
|---|---|---|
| graffa uguale (`{`/`{`, `}`/`}`) | **+8** | ancora strutturale: i blocchi si allineano per primi |
| token identici | +4 | match |
| identificatori diversi | 0 | rinomina |
| numeri / stringhe / char diversi | −1 | valore cambiato |
| keyword diverse | −2 | ad esempio `int` → `double` |
| operatori / punteggiatura diversi | −3 | ad esempio `-` → `*` |
| tipi diversi, oppure graffa contro altro | −8 | **vietato** |
| buco (gap) | −2 | inserimento o cancellazione |

La scelta delle soglie: una sostituzione con score *s* conviene rispetto a una cancellazione più un inserimento solo se *s* > 2 × GAP = −4. Tutti i "mismatch tollerati" stanno sopra la soglia, i divieti stanno sotto: un identificatore non verrà mai allineato con un numero, ma verrà cancellato e reinserito.

### 3. Needleman-Wunsch e backtracking

La tabella `score[i][j]` contiene il punteggio migliore per allineare i primi `i` token del file vecchio con i primi `j` del nuovo. Ogni cella si calcola dalle tre vicine (diagonale, sopra, sinistra); in caso di parità vince la diagonale. Il backtracking dalla cella in basso a destra ricostruisce la lista delle azioni.

| | Tempo | Memoria |
|---|---|---|
| Tokenizer | O(n) | O(n) |
| Allineamento | O(n · m) | O(n · m) |

con *n* e *m* = numero di token dei due file.

## Esecuzione

```bash
g++ -std=c++17 -Wall -Wextra -O2 task.cpp -o task
./task vecchio.cpp nuovo.cpp       # solo le modifiche
./task -f vecchio.cpp nuovo.cpp    # anche le parti invariate
```

Casi di test in [`test/`](test):

| File | Dimensione | Cosa verifica |
|---|---|---|
| `test1.cpp` / `test2.cpp` | ~15 righe | rinomine, cambi di tipo, valori e operatori, riga aggiunta in un blocco |
| `registro_v1.cpp` / `registro_v2.cpp` | ~250 righe | refactoring realistico: funzioni spostate, logica riscritta |
| `grande_v1.cpp` / `grande_v2.cpp` | ~5000 righe | prestazioni |

## Limiti e sviluppi futuri

- **Memoria quadratica**: sui file da 5000 righe la tabella occupa circa 3 GB. Si può ridurre eliminando prima il prefisso e il suffisso in comune, oppure con l'algoritmo di Hirschberg (memoria lineare).
- **Gap lineari**: un blocco di 10 token aggiunti costa come 10 token sparsi. Con i gap affini (Gotoh, 1982) un'aggiunta contigua diventerebbe una sola modifica.
- **Spostamenti**: una funzione spostata in un altro punto del file appare come cancellazione più inserimento, un limite di ogni allineamento globale.
- **Score più fine**: distinguere tra keyword di tipo (`int` → `double`) e keyword di controllo (`while` → `return`), e tra operatori della stessa famiglia.

## Teoria

La cartella [`ricerca/`](ricerca) contiene gli appunti scritti durante lo sviluppo:

- [`needleman-wunsch.md`](ricerca/needleman-wunsch.md): allineamento di sequenze, l'algoritmo, la sua storia e le varianti, i limiti sotto O(n·m)
- [`automi-e-tokenizer.md`](ricerca/automi-e-tokenizer.md): tokenizer e teoria degli automi a stati finiti (DFA, NFA, espressioni regolari)
- [`funzione-di-score.md`](ricerca/funzione-di-score.md): come si sceglie la funzione di score e la soglia 2 × GAP
