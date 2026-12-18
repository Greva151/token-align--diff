#include "needleman_wunsch.h"

#include "action.h"
#include "move.h"
#include "score.h"
#include "token.h"
#include "token_vector.h"
#include <cassert>

struct AlignmentTable {
  int **score;
  Move **move;
  int rows; /* numero di token del primo file + 1 */
  int cols; /* numero di token del secondo file + 1 */
};

static AlignmentTable *createAlignmentTable(const int rows, const int cols) {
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

static void deleteAlignmentTable(AlignmentTable *const table) {
  for (int i = 0; i < table->rows; ++i)
    delete[] table->score[i];
  delete[] table->score;

  for (int i = 0; i < table->rows; ++i)
    delete[] table->move[i];
  delete[] table->move;

  delete table;
}

/* inizializzo i bordi della tabella per l'allineamento globale */
static void initBorders(AlignmentTable *const table) {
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

static void reverseActions(Action *const actions, const int length) {
  int i = 0;
  int j = length - 1;

  while (i < j) {
    Action tmp = actions[j];
    actions[j] = actions[i];
    actions[i] = tmp;
    ++i;
    --j;
  }
}

static void fillAction(Action *const actions, const int length, const Move move,
                       Token *const token1, Token *const token2) {
  actions[length].move = move;
  actions[length].token1 = token1;
  actions[length].token2 = token2;
}

/* restituisce le azioni in ordine, chi chiama deve fare la `delete[]` */
static Action *backtrack(const AlignmentTable *const table,
                         const TokenVector *const vector1,
                         const TokenVector *const vector2, int &length) {
  int i = table->rows - 1;
  int j = table->cols - 1;
  length = 0;

  /* il caso peggiore è quando ogni token del primo file viene cancellato e ogni
   * token del secondo inserito: un'azione per token quindi è `(rows - 1) +
   * (cols - 1)` ovvero `count1 + count2` */
  Action *const actions = new Action[i + j];

  /* continuo fino a quando non sono in (0, 0) */
  while (table->move[i][j] != Move::None) {
    switch (table->move[i][j]) {
    case Move::Match:
      fillAction(actions, length, Move::Match, vector1->tokens[i - 1],
                 vector2->tokens[j - 1]);
      --i;
      --j;
      break;
    case Move::Substitute:
      fillAction(actions, length, Move::Substitute, vector1->tokens[i - 1],
                 vector2->tokens[j - 1]);
      --i;
      --j;
      break;
    case Move::Delete:
      fillAction(actions, length, Move::Delete, vector1->tokens[i - 1],
                 nullptr);
      --i;
      break;
    case Move::Insert:
      fillAction(actions, length, Move::Insert, nullptr,
                 vector2->tokens[j - 1]);
      --j;
      break;
    /* Impossibile: il ciclo si ferma quando la mossa è None, aggiungo
     * l'assert proprio per evitare che se per un bug ci dovessi
     * arrivare, il programma si ferma subito */
    case Move::None:
      assert(false);
      break;
    }
    ++length;
  }

  reverseActions(actions, length);

  return actions;
}

static void fillTable(AlignmentTable *const table,
                      const TokenVector *const vector1,
                      const TokenVector *const vector2, const char *const str1,
                      const char *const str2) {
  /* in caso di pareggio vince la diagonale, poi sopra, poi sinistra (si
   * cambia solo con > stretto)*/
  for (int i = 1; i < table->rows; ++i) {
    const Token *const t1 = vector1->tokens[i - 1];
    for (int j = 1; j < table->cols; ++j) {
      const Token *const t2 = vector2->tokens[j - 1];
      bool isMatch = sameText(t1, t2, str1, str2);

      int diagonal =
          table->score[i - 1][j - 1] + substitutionScore(t1, t2, str1, str2);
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
}

Alignment *needlemanWunsch(const TokenVector *const vector1,
                           const TokenVector *const vector2,
                           const char *const str1, const char *const str2) {
  const int size1 = vector1->count;
  const int size2 = vector2->count;

  AlignmentTable *table = createAlignmentTable(size1, size2);

  initBorders(table);

  fillTable(table, vector1, vector2, str1, str2);

  Alignment *alignment = createAlignment();
  alignment->actions = backtrack(table, vector1, vector2, alignment->length);

  deleteAlignmentTable(table);
  return alignment;
}
