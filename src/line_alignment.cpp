#include "line_alignment.h"

#include "line.h"
#include "move.h"
#include "token_vector.h"
#include <cassert>

struct LineCell {
  int length; /* quante righe uguali si possono accoppiare al massimo fra le
                 prime `i` righe vecchie e le prime `j` righe nuove */
  Move from;  /* da quale casella vicina arriva quel valore */
};

struct LineTable {
  LineCell **cells;
  int rows; /* righe del vecchio + 1 */
  int cols; /* righe del nuovo + 1 */
};

static LineTable *createLineTable(const int rows, const int cols) {
  LineTable *lineTable = new LineTable;

  lineTable->rows = rows + 1;
  lineTable->cols = cols + 1;

  lineTable->cells = new LineCell *[lineTable->rows];
  for (int i = 0; i < lineTable->rows; ++i)
    lineTable->cells[i] = new LineCell[lineTable->cols]();

  return lineTable;
}

static void deleteLineTable(LineTable *const lineTable) {
  for (int i = 0; i < lineTable->rows; ++i)
    delete[] lineTable->cells[i];
  delete[] lineTable->cells;
  delete lineTable;
}

/* la colonna 0 si raggiunge solo da sopra (righe vecchie tolte), la riga 0 solo
 * da sinistra (righe nuove aggiunte). I `length` dei bordi valgono già 0,
 * perché `createLineTable` azzera le caselle con `()` */
static void initBorders(LineTable *const lineTable) {
  lineTable->cells[0][0].from = Move::None;

  for (int i = 1; i < lineTable->rows; ++i)
    lineTable->cells[i][0].from = Move::Delete;

  for (int j = 1; j < lineTable->cols; ++j)
    lineTable->cells[0][j].from = Move::Insert;
}

static void fillTable(LineTable *const lineTable, const Line *const lines1,
                      const Line *const lines2,
                      const TokenVector *const tokenVector1,
                      const TokenVector *const tokenVector2,
                      const char *const str1, const char *const str2) {
  for (int i = 1; i < lineTable->rows; ++i)
    for (int j = 1; j < lineTable->cols; ++j) {
      if (sameLine(&lines1[i - 1], &lines2[j - 1], tokenVector1, tokenVector2,
                   str1, str2)) {
        lineTable->cells[i][j].length =
            lineTable->cells[i - 1][j - 1].length + 1;
        lineTable->cells[i][j].from = Move::Match;
      } else {
        /* con il pareggio vince sinistra (`Insert`): il backtrack va
         * all'indietro, quindi gli inserimenti finiscono dopo le cancellazioni
         * e nell'output escono prima i `-` e poi i `+` */
        if (lineTable->cells[i - 1][j].length >
            lineTable->cells[i][j - 1].length) {
          lineTable->cells[i][j].length = lineTable->cells[i - 1][j].length;
          lineTable->cells[i][j].from = Move::Delete;
        } else {
          lineTable->cells[i][j].length = lineTable->cells[i][j - 1].length;
          lineTable->cells[i][j].from = Move::Insert;
        }
      }
    }
}

static void reverseActions(LineAction *const actions, const int length) {
  int i = 0;
  int j = length - 1;

  while (i < j) {
    LineAction tmp = actions[j];
    actions[j] = actions[i];
    actions[i] = tmp;
    ++i;
    --j;
  }
}

static void fillAction(LineAction *const action, const Line *const line1,
                       const Line *const line2, const Move move) {
  action->line1 = line1;
  action->line2 = line2;
  action->move = move;
}

static int backtrack(const LineTable *const lineTable, const Line *const lines1,
                     const Line *const lines2, LineAction *const actions) {
  const int count1 = lineTable->rows - 1;
  const int count2 = lineTable->cols - 1;

  int i = count1;
  int j = count2;
  int length = 0;

  while (lineTable->cells[i][j].from != Move::None) {
    const Move move = lineTable->cells[i][j].from;

    switch (move) {
    case Move::Match:
      fillAction(&actions[length], &lines1[i - 1], &lines2[j - 1], Move::Match);
      --i;
      --j;
      break;
    case Move::Delete:
      fillAction(&actions[length], &lines1[i - 1], nullptr, Move::Delete);
      --i;
      break;
    case Move::Insert:
      fillAction(&actions[length], nullptr, &lines2[j - 1], Move::Insert);
      --j;
      break;
    case Move::Substitute:
    case Move::None:
      assert(false);
      break;
    }

    ++length;
  }

  assert(i == 0 && j == 0);

  reverseActions(actions, length);

  return length;
}

/* conto il numero di Line uguali dall'inizio del file */
static int countPrefix(const Line *const lines1, const int size1,
                       const Line *const lines2, const int size2,
                       const TokenVector *const vector1,
                       const TokenVector *const vector2, const char *const str1,
                       const char *const str2) {
  int prefix = 0;
  while (
      prefix < size1 && prefix < size2 &&
      sameLine(&lines1[prefix], &lines2[prefix], vector1, vector2, str1, str2))
    ++prefix;

  return prefix;
}

/* conto il numero di Line uguali dalla fine del file */
static int countSuffix(const Line *const lines1, const int size1,
                       const Line *const lines2, const int size2,
                       const TokenVector *const vector1,
                       const TokenVector *const vector2, const char *const str1,
                       const char *const str2, const int prefix) {
  int suffix = 0;
  while (suffix < size1 - prefix && suffix < size2 - prefix &&
         sameLine(&lines1[size1 - 1 - suffix], &lines2[size2 - 1 - suffix],
                  vector1, vector2, str1, str2))
    ++suffix;

  return suffix;
}

LineAlignment *alignLines(const LineVector *const lines1,
                          const LineVector *const lines2,
                          const TokenVector *const vector1,
                          const TokenVector *const vector2,
                          const char *const str1, const char *const str2) {
  const int count1 = lines1->count;
  const int count2 = lines2->count;

  const int prefix = countPrefix(lines1->lines, count1, lines2->lines, count2,
                                 vector1, vector2, str1, str2);
  const int suffix = countSuffix(lines1->lines, count1, lines2->lines, count2,
                                 vector1, vector2, str1, str2, prefix);

  const int middle1 = count1 - prefix - suffix;
  const int middle2 = count2 - prefix - suffix;

  LineTable *const lineTable = createLineTable(middle1, middle2);

  initBorders(lineTable);
  fillTable(lineTable, lines1->lines + prefix, lines2->lines + prefix, vector1,
            vector2, str1, str2);

  LineAlignment *const lineAlignment = new LineAlignment();
  lineAlignment->length = 0;
  /* caso peggiore, con nessuna riga uguale */
  lineAlignment->actions = new LineAction[count1 + count2];

  for (int i = 0; i < prefix; ++i) {
    fillAction(lineAlignment->actions + lineAlignment->length,
               &lines1->lines[i], &lines2->lines[i], Move::Match);
    ++lineAlignment->length;
  }

  lineAlignment->length +=
      backtrack(lineTable, lines1->lines + prefix, lines2->lines + prefix,
                lineAlignment->actions + lineAlignment->length);

  for (int i = 0; i < suffix; ++i) {
    fillAction(lineAlignment->actions + lineAlignment->length,
               &lines1->lines[count1 - suffix + i],
               &lines2->lines[count2 - suffix + i], Move::Match);
    ++lineAlignment->length;
  }

  deleteLineTable(lineTable);

  return lineAlignment;
}

void deleteLineAlignment(LineAlignment *const lineAlignment) {
  delete[] lineAlignment->actions;
  delete lineAlignment;
}
