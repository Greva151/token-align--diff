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
static int backtrack(const AlignmentTable *const table,
                     Token *const *const tokens1, Token *const *const tokens2,
                     Action *const actions) {
  int i = table->rows - 1;
  int j = table->cols - 1;

  int length = 0;

  /* continuo fino a quando non sono in (0, 0) */
  while (table->move[i][j] != Move::None) {
    switch (table->move[i][j]) {
    case Move::Match:
      fillAction(actions, length, Move::Match, tokens1[i - 1], tokens2[j - 1]);
      --i;
      --j;
      break;
    case Move::Substitute:
      fillAction(actions, length, Move::Substitute, tokens1[i - 1],
                 tokens2[j - 1]);
      --i;
      --j;
      break;
    case Move::Delete:
      fillAction(actions, length, Move::Delete, tokens1[i - 1], nullptr);
      --i;
      break;
    case Move::Insert:
      fillAction(actions, length, Move::Insert, nullptr, tokens2[j - 1]);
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

  return length;
}

static void fillTable(AlignmentTable *const table,
                      const Token *const *const tokens1,
                      const Token *const *const tokens2, const char *const str1,
                      const char *const str2) {
  /* in caso di pareggio vince la diagonale, poi sopra, poi sinistra (si
   * cambia solo con > stretto)*/
  for (int i = 1; i < table->rows; ++i) {
    const Token *const t1 = tokens1[i - 1];
    for (int j = 1; j < table->cols; ++j) {
      const Token *const t2 = tokens2[j - 1];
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

/* conto il numero di token uguali dall'inizio del file */
static int countPrefix(const TokenVector *const vector1,
                       const TokenVector *const vector2, const char *const str1,
                       const char *const str2) {
  const int size1 = vector1->count;
  const int size2 = vector2->count;

  int prefix = 0;
  while (prefix < size1 && prefix < size2 &&
         sameText(vector1->tokens[prefix], vector2->tokens[prefix], str1, str2))
    ++prefix;

  return prefix;
}

/* conto il numero di token uguali dalla fine del file non prendendo i token che
 * fanno parte del prefisso */
static int countSuffix(const TokenVector *const vector1,
                       const TokenVector *const vector2, const char *const str1,
                       const char *const str2, const int prefix) {
  const int size1 = vector1->count;
  const int size2 = vector2->count;

  int suffix = 0;
  while (suffix < size1 - prefix && suffix < size2 - prefix &&
         sameText(vector1->tokens[size1 - 1 - suffix],
                  vector2->tokens[size2 - 1 - suffix], str1, str2))
    ++suffix;

  return suffix;
}

Alignment *needlemanWunsch(const TokenVector *const vector1,
                           const TokenVector *const vector2,
                           const char *const str1, const char *const str2) {
  const int size1 = vector1->count;
  const int size2 = vector2->count;

  const int prefix = countPrefix(vector1, vector2, str1, str2);
  const int suffix = countSuffix(vector1, vector2, str1, str2, prefix);

  const int middle1 = size1 - prefix - suffix;
  const int middle2 = size2 - prefix - suffix;

  AlignmentTable *table = createAlignmentTable(middle1, middle2);

  initBorders(table);

  fillTable(table, vector1->tokens + prefix, vector2->tokens + prefix, str1,
            str2);

  Alignment *alignment = createAlignment();

  /* il caso peggiore è quando ogni token del primo file viene cancellato e ogni
   * token del secondo inserito: un'azione per token quindi è `size1 + size2` */
  Action *const actions = new Action[size1 + size2];

  int length = 0;
  for (int i = 0; i < prefix; ++i) {
    fillAction(actions, length, Move::Match, vector1->tokens[i],
               vector2->tokens[i]);
    ++length;
  }

  length += backtrack(table, vector1->tokens + prefix, vector2->tokens + prefix,
                      actions + prefix);

  for (int i = 0; i < suffix; ++i) {
    fillAction(actions, length, Move::Match,
               vector1->tokens[size1 - suffix + i],
               vector2->tokens[size2 - suffix + i]);
    ++length;
  }

  alignment->length = length;
  alignment->actions = actions;

  deleteAlignmentTable(table);
  return alignment;
}
