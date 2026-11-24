/*
  @author:
    - Gregorio Maria Vallé - 375889
*/

/* TEO: Hai due parole simili, per esempio:
 *
 * `G A T T O`
 * `G A T O  `
 *
 * Vuoi capire cosa è cambiato fra la prima e la seconda. "Allienare" significa
 * metterle una sopra l'altra in modo che i caratteri uguali stiano nella stessa
 * colonna.
 * Dove non c'è corrispondenza si mette un buco, scritto `-`.
 *
 * `G A T T O`
 * `G A T - O`
 *
 * Ora leggi colonna per colonna:
 * - G/G, A/A, T/T, O/O -> uguali (match)
 * - T/- -> nella seconda parola manca una `T` -> (cancellazione)
 * quindi: "da `GATTO` a `GATO` ho cancellato una T". questo è un allineamento.
 *
 * Le quattro cose che possono succedere in una colonna:
 * 1) A/A -> (MATCH): carattere uguale, nessun cambiamento
 * 2) A/E -> (MISMATCH): carattere sostituito
 * 3) A/- -> (CANCELLAZZIONE): c'era nella prima, nella seconda no
 * 4) -/A -> (INSERIMENTO): non c'era, nella seconda è stata aggiunto
 *
 * PROBLEMA: gli allineamenti possibili sono tantissimi
 * Anche per `GATTO` e `GATO` potrei scrivere cose sbagliate ma "legali":
 * `G A T T O`
 * `G A T O -`
 * Il secondo dice: "la seconda T è diventata O e la O è stata cancellata".
 * Non è falso, ma è una spiegazione peggiore di "ho tolto una T".
 *
 * Per scegliere il migliore si dà un punteggio a ogni colonna, per esempio:
 * - match:    +1
 * - mismatch: -1
 * - buco (-): -1
 *
 * e si cerca l'allineamento con punteggio totale massimo:
 * `G A T T O`
 * `G A T - O` -> +1 +1 +1 -1 +1 = 3 <- migliore
 *
 * `G A T T O`
 * `G A T O -` -> +1 +1 +1 -1 -1 = 1
 *
 * NEEDLEMAN-WUNSCH: Provare tutti gli allineamenti possibili richiederebbe un
 * tempo enorme. needleman-wunsch è il metodo furbo per trovare il migliore
 * senza provarli tutti. Lo fa riepiendo una tabella (matrice `M`). L'idea è
 * questa: nella casella M[i][j] scrivi "il punteggio migliore per allienare le
 * prime `i` lettere della parola `1` con le prime `j` lettere della parola
 * `2`". Ogni casella si calcola guardando solo tre vicine già calcolate:
 * diagonale ↘   sopra ↓
 *          sinistra → [ M[i][j] ]
 * - Diagonale: accopio le due lettere (+1 se uguali, -1 se diverse)
 * - Sopra: cancello una lettera della parola `1` (-1)
 * - Sinistra: inserisco una lettera della parola `2` (-1)
 * Fra le tre prendi la più alta. Quando hai riempito tutta la tabella, l'ultima
 * casella in casso a destra contiene il punteggio migliore. Poi torni indietro
 * seguendo le freccie che hai scelto (matrice `P`) e ottieni l'allineamento.
 *
 * TASK: Al posto di due parole hai due versioni di un file C++. Invece di
 * allineare lettera per lettera, allinei "pezzi di codice"
 */

#include <cassert>
#include <cstring>
#include <iomanip> /* per la stampa della tabella */
#include <iostream>

/* padding per la stampa della tabella */
const int CELL_WIDTH = 6;

////////////////////////////////////////////////////////
/// Definizione della struttura dati Needleman–Wunsch
////////////////////////////////////////////////////////

/* Match      = ↘ diagonale   +1
 * Substitute = ↘ diagonale   -1
 * Delete     = ↓ da sopra    -1
 * Insert     = → da sinistra -1 */

enum class Move : char { None, Match, Substitute, Delete, Insert };

/* tutti i valori si sommano */
const int MATCH_SCORE = 1;
const int MISMATCH_PENALTY = -1;
const int GAP_PENALTY = -1;

struct AlignmentTable {
  int **score;
  Move **move;
  int rows; /* dimensione prima stringa + 1 */
  int cols; /* dimensione seconda stringa + 1 */
};

////////////////////////////////////////////////////////
/// Implementazione Needleman–Wunsch algorithm
////////////////////////////////////////////////////////

void printTableHeader(const AlignmentTable *const table,
                      const char *const str) {
  std::cout << std::endl;
  /* la ε occupa 2 byte ma 1 sola colonna a schermo*/
  std::cout << std::setw(CELL_WIDTH * 2 + 1) << "ε";

  for (int j = 0; j < table->cols - 1; ++j)
    std::cout << std::setw(CELL_WIDTH) << str[j];
  std::cout << std::endl;
}

void printRowLabel(const int row, const char *str) {
  if (row == 0)
    std::cout << std::setw(CELL_WIDTH + 1) << "ε";
  else
    std::cout << std::setw(CELL_WIDTH) << str[row - 1];
}

void printScoreTable(const AlignmentTable *const table, const char *const str1,
                     const char *const str2) {
  std::cout << std::showpos; /* mostra i segni dei numeri */

  printTableHeader(table, str2);

  for (int i = 0; i < table->rows; ++i) {
    printRowLabel(i, str1);
    for (int j = 0; j < table->cols; ++j)
      std::cout << std::setw(CELL_WIDTH) << table->score[i][j];
    std::cout << std::endl;
  }

  /* smette di mostrare il segno di tutti i numeri*/
  std::cout << std::noshowpos;
}

/* serve per la stampa della tabella */
char moveToChar(const Move move) {
  switch (move) {
  case Move::Match:
    return 'M';
  case Move::Substitute:
    return 'S';
  case Move::Delete:
    return 'D';
  case Move::Insert:
    return 'I';
  case Move::None:
    return '-';
  }
  /* caso in cui non dovremmo mai trovarci */
  assert(false);
  return '?';
}

void printMoveTable(const AlignmentTable *const table, const char *str1,
                    const char *str2) {
  printTableHeader(table, str2);
  for (int i = 0; i < table->rows; ++i) {
    printRowLabel(i, str1);
    for (int j = 0; j < table->cols; ++j)
      std::cout << std::setw(CELL_WIDTH) << moveToChar(table->move[i][j]);
    std::cout << std::endl;
  }
}

AlignmentTable *createAlignmentTable(const int rows, const int cols) {
  AlignmentTable *table = new AlignmentTable;

  table->rows = rows + 1;
  table->cols = cols + 1;

  table->score = new int *[table->rows];
  for (int i = 0; i < table->rows; ++i)
    table->score[i] = new int[table->cols](); /* inizializzo tutto a 0 */

  table->move = new Move *[table->rows];
  for (int i = 0; i < table->rows; ++i)
    /* potrei anche non inizializzare tutto a 0 in questo caso */
    table->move[i] = new Move[table->cols]();

  return table;
}

void deleteAlignmentTable(AlignmentTable *const table) {
  for (int i = 0; i < table->rows; ++i)
    delete[] table->score[i];
  delete[] table->score;

  for (int i = 0; i < table->rows; ++i)
    delete[] table->move[i];
  delete[] table->move;

  delete table;
}

/* inizializzo i bordi della tabella per l'allineamento globale */
void initBorders(AlignmentTable *const table) {
  for (int i = 0; i < table->rows; ++i)
    table->score[i][0] = i * GAP_PENALTY;
  for (int j = 0; j < table->cols; ++j)
    table->score[0][j] = j * GAP_PENALTY;

  for (int i = 1; i < table->rows; ++i)
    table->move[i][0] = Move::Delete;
  for (int j = 1; j < table->cols; ++j)
    table->move[0][j] = Move::Insert;

  table->move[0][0] = Move::None;
}

void reverseString(char *const str, const int size) {
  int i = 0;
  int j = size - 1;

  while (i < j) {
    char tmp = str[j];
    str[j] = str[i];
    str[i] = tmp;
    ++i;
    --j;
  }
}

/* chi chiama `backtrack` deve sapere che `up` e `down` devono essere grandi
 * almeno `strlen(str1) + strlen(str2) + 1` altrimenti scrive fuori dalla
 * memoria*/
int backtrack(const AlignmentTable *const table, const char *const str1,
              const char *const str2, char *const up, char *const down) {
  int i = table->rows - 1;
  int j = table->cols - 1;
  int length = 0;

  /* continuo fino a quando non sono in (0, 0) */
  while (table->move[i][j] != Move::None) {
    switch (table->move[i][j]) {
    case Move::Match:
    case Move::Substitute:
      up[length] = str1[i - 1];
      down[length] = str2[j - 1];
      --i;
      --j;
      break;
    case Move::Delete:
      up[length] = str1[i - 1];
      down[length] = '-';
      --i;
      break;
    case Move::Insert:
      up[length] = '-';
      down[length] = str2[j - 1];
      --j;
      break;
    /* Impossibile: il ciclo si ferma quando la mossa è None, aggiungo l'assert
     * proprio per evitare che se per un bug ci dovessi arrivare, il programma
     * si ferma subito */
    case Move::None:
      assert(false);
      break;
    }
    ++length;
  }

  reverseString(up, length);
  reverseString(down, length);

  up[length] = '\0';
  down[length] = '\0';

  return length;
}

void fillTable(AlignmentTable *const table, const char *const str1,
               const char *const str2) {
  /* in caso di pareggio vince la diagonale, poi sopra, poi sinistra (si cambia
   * solo con > stretto)*/
  for (int i = 1; i < table->rows; ++i)
    for (int j = 1; j < table->cols; ++j) {
      bool isMatch = (str1[i - 1] == str2[j - 1]);

      int diagonal = table->score[i - 1][j - 1] +
                     (isMatch ? MATCH_SCORE : MISMATCH_PENALTY);
      int up = table->score[i - 1][j] + GAP_PENALTY;
      int left = table->score[i][j - 1] + GAP_PENALTY;

      int best = diagonal;
      Move bestMove = isMatch ? Move::Match : Move::Substitute;

      if (up > best) {
        best = up;
        bestMove = Move::Delete;
      }

      if (left > best) {
        best = left;
        bestMove = Move::Insert;
      }

      table->score[i][j] = best;
      table->move[i][j] = bestMove;
    }
}

void needlemanWunsch(const char *const str1, const char *const str2,
                     const int size1, const int size2) {
  AlignmentTable *table = createAlignmentTable(size1, size2);

  initBorders(table);

  fillTable(table, str1, str2);

  printScoreTable(table, str1, str2);
  printMoveTable(table, str1, str2);

  char *const topRow = new char[size1 + size2 + 1];
  char *const bottomRow = new char[size1 + size2 + 1];

  int size = backtrack(table, str1, str2, topRow, bottomRow);

  for (int i = 0; i < size; ++i)
    std::cout << topRow[i] << " ";
  std::cout << std::endl;

  for (int i = 0; i < size; ++i)
    std::cout << bottomRow[i] << " ";
  std::cout << std::endl;

  delete[] topRow;
  delete[] bottomRow;
  deleteAlignmentTable(table);
}

////////////////////////////////////////////////////////
/// MAIN
////////////////////////////////////////////////////////

int main() {
  const char *str1 = "GATO";
  const char *str2 = "GATTO";

  needlemanWunsch(str1, str2, strlen(str1), strlen(str2));

  return 0;
}
