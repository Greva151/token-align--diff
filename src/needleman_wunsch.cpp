#include "needleman_wunsch.h"

#include "action.h"
#include "move.h"
#include "score.h"
#include "token.h"
#include <cassert>
#include <climits>

/* "meno infinito" per le celle impossibili: non deve mai vincere un `max`. È
 * `INT_MIN / 2` e non `INT_MIN` perché gli si sommano altri valori negativi, e
 * con `INT_MIN` si andrebbe in overflow */
static const int MINUS_INFINITY = INT_MIN / 2;

/* in quale delle tre tabelle di Gotoh mi trovo, cioè come finisce l'ultima
 * colonna dell'allineamento (vedi research/gotoh.md) */
enum class AlignState : char {
  M, /* match o sostituzione: arrivo in diagonale */
  D, /* Delete, token del file vecchio tolto: arrivo da sopra */
  I  /* Insert, token del file nuovo aggiunto: arrivo da sinistra */
};

/* una cella delle tre tabelle di Gotoh */
struct Cell {
  int scoreM, scoreD, scoreI;     /* i tre punteggi migliori */
  AlignState fromM, fromD, fromI; /* da quale tabella arriva ciascun punteggio
                                     (serve al backtrack) */
  bool isMatch; /* se la sostituzione di questa cella è un match */
};

/* le tre tabelle di Gotoh (M, D, I) sulla parte in mezzo dei due file, cioè
 * senza il prefisso e il suffisso comuni */
struct AlignmentTable {
  Cell **cells;
  int rows; /* token in mezzo del primo file + 1 */
  int cols; /* token in mezzo del secondo file + 1 */
};

static AlignmentTable *createAlignmentTable(const int rows, const int cols) {
  AlignmentTable *table = new AlignmentTable;

  table->rows = rows + 1;
  table->cols = cols + 1;

  table->cells = new Cell *[table->rows];
  for (int i = 0; i < table->rows; ++i)
    table->cells[i] = new Cell[table->cols]();

  return table;
}

static void deleteAlignmentTable(AlignmentTable *const table) {
  for (int i = 0; i < table->rows; ++i)
    delete[] table->cells[i];
  delete[] table->cells;

  delete table;
}

/* bordi per l'allineamento globale con gap affini: la colonna 0 è un unico buco
 * di concellazioni (tabella D), la riga 0 un unico buco di inserimenti (tabella
 * I), tutto il resto del bordo è impossibile */
static void initBorders(AlignmentTable *const table) {
  table->cells[0][0].scoreM = 0;
  table->cells[0][0].scoreD = MINUS_INFINITY;
  table->cells[0][0].scoreI = MINUS_INFINITY;

  for (int i = 1; i < table->rows; ++i) {
    table->cells[i][0].scoreM = MINUS_INFINITY;
    table->cells[i][0].scoreD = GAP_OPEN + (i - 1) * GAP_EXTEND;
    table->cells[i][0].scoreI = MINUS_INFINITY;

    table->cells[i][0].fromD = (i == 1) ? AlignState::M : AlignState::D;
  }

  for (int j = 1; j < table->cols; ++j) {
    table->cells[0][j].scoreM = MINUS_INFINITY;
    table->cells[0][j].scoreD = MINUS_INFINITY;
    table->cells[0][j].scoreI = GAP_OPEN + (j - 1) * GAP_EXTEND;

    table->cells[0][j].fromI = (j == 1) ? AlignState::M : AlignState::I;
  }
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

/* sceglie il migliore fra tre punteggi e ricorda da quale stato arriva; nei
 * pareggi vince il primo passato */
static void bestOfThree(const int score1, const AlignState from1,
                        const int score2, const AlignState from2,
                        const int score3, const AlignState from3, int &best,
                        AlignState &from) {
  best = score1;
  from = from1;

  if (score2 > best) {
    best = score2;
    from = from2;
  }

  if (score3 > best) {
    best = score3;
    from = from3;
  }
}

/* ricostruisce l'allineamento partendo dalla tabella migliore dell'ultima cella
 * e seguendo i `from` fino a (0, 0). Scrive le azioni in `actions`, in ordine,
 * e restituisce quante sono */
static int backtrack(const AlignmentTable *const table,
                     Token *const *const tokens1, Token *const *const tokens2,
                     Action *const actions) {
  int i = table->rows - 1;
  int j = table->cols - 1;

  int length = 0;

  int best;
  AlignState state;

  bestOfThree(table->cells[i][j].scoreM, AlignState::M,
              table->cells[i][j].scoreD, AlignState::D,
              table->cells[i][j].scoreI, AlignState::I, best, state);

  while (i > 0 || j > 0) {
    const Cell &cell = table->cells[i][j];
    switch (state) {
    case AlignState::M: {
      Move move = Move::Substitute;
      if (cell.isMatch)
        move = Move::Match;

      fillAction(actions, length, move, tokens1[i - 1], tokens2[j - 1]);
      --i;
      --j;

      state = cell.fromM;
      break;
    }
    case AlignState::D:
      fillAction(actions, length, Move::Delete, tokens1[i - 1], nullptr);
      --i;

      state = cell.fromD;
      break;
    case AlignState::I:
      fillAction(actions, length, Move::Insert, nullptr, tokens2[j - 1]);
      --j;

      state = cell.fromI;
      break;
    }
    ++length;
  }

  /* controllo di essere arrivato alla partenza */
  assert(state == AlignState::M);

  reverseActions(actions, length);

  return length;
}

/* riempie le tre tabelle con le formule di Gotoh (research/gotoh.md). Pareggi:
 * vince il primo candidato passato a `bestOfThree`, quindi M prima di tutto,
 * poi l'allungamento del buco, poi l'apertura dall'altro buco */
static void fillTable(AlignmentTable *const table,
                      const Token *const *const tokens1,
                      const Token *const *const tokens2, const char *const str1,
                      const char *const str2) {
  for (int i = 1; i < table->rows; ++i) {
    for (int j = 1; j < table->cols; ++j) {
      const Cell &diag = table->cells[i - 1][j - 1];
      const Cell &up = table->cells[i - 1][j];
      const Cell &left = table->cells[i][j - 1];

      Cell &cell = table->cells[i][j];
      const Token *const token1 = tokens1[i - 1];
      const Token *const token2 = tokens2[j - 1];

      const int score = substitutionScore(token1, token2, str1, str2);

      bestOfThree(diag.scoreM, AlignState::M, diag.scoreD, AlignState::D,
                  diag.scoreI, AlignState::I, cell.scoreM, cell.fromM);
      cell.scoreM += score;

      bestOfThree(up.scoreM + GAP_OPEN, AlignState::M, up.scoreD + GAP_EXTEND,
                  AlignState::D, up.scoreI + GAP_OPEN, AlignState::I,
                  cell.scoreD, cell.fromD);

      bestOfThree(left.scoreM + GAP_OPEN, AlignState::M,
                  left.scoreI + GAP_EXTEND, AlignState::I,
                  left.scoreD + GAP_OPEN, AlignState::D, cell.scoreI,
                  cell.fromI);

      /* i match sono gli unici punteggi > 0 (vedi score.cpp) */
      cell.isMatch = score > 0;
    }
  }
}

/* conto il numero di token uguali dall'inizio del file */
static int countPrefix(const Token *const *const vector1, const int size1,
                       const Token *const *const vector2, const int size2,
                       const char *const str1, const char *const str2) {

  int prefix = 0;
  while (prefix < size1 && prefix < size2 &&
         sameText(vector1[prefix], vector2[prefix], str1, str2))
    ++prefix;

  return prefix;
}

/* conto il numero di token uguali dalla fine del file non prendendo i token che
 * fanno parte del prefisso */
static int countSuffix(const Token *const *const vector1, const int size1,
                       const Token *const *const vector2, const int size2,
                       const char *const str1, const char *const str2,
                       const int prefix) {

  int suffix = 0;
  while (suffix < size1 - prefix && suffix < size2 - prefix &&
         sameText(vector1[size1 - 1 - suffix], vector2[size2 - 1 - suffix],
                  str1, str2))
    ++suffix;

  return suffix;
}

/* Gotoh su un pezzo di token (con prefisso e suffisso comuni): scrive le azioni
 * in `actions` a partire dall'inizio e restituisce quante sono. Può essere
 * chiamata su un intero file o su un hunk */
int alignTokens(Token *const *const vector1, const int size1,
                Token *const *const vector2, const int size2,
                const char *const str1, const char *const str2,
                Action *const actions) {

  const int prefix = countPrefix(vector1, size1, vector2, size2, str1, str2);
  const int suffix =
      countSuffix(vector1, size1, vector2, size2, str1, str2, prefix);

  const int middle1 = size1 - prefix - suffix;
  const int middle2 = size2 - prefix - suffix;

  AlignmentTable *table = createAlignmentTable(middle1, middle2);

  initBorders(table);

  fillTable(table, vector1 + prefix, vector2 + prefix, str1, str2);

  int length = 0;
  for (int i = 0; i < prefix; ++i) {
    fillAction(actions, length, Move::Match, vector1[i], vector2[i]);
    ++length;
  }

  length +=
      backtrack(table, vector1 + prefix, vector2 + prefix, actions + length);

  for (int i = 0; i < suffix; ++i) {
    fillAction(actions, length, Move::Match, vector1[size1 - suffix + i],
               vector2[size2 - suffix + i]);
    ++length;
  }

  deleteAlignmentTable(table);
  return length;
}

Alignment *needlemanWunsch(const TokenVector *const vector1,
                           const TokenVector *const vector2,
                           const char *const str1, const char *const str2) {
  const int size1 = vector1->count;
  const int size2 = vector2->count;

  Alignment *const alignment = createAlignment();

  /* il caso peggiore è quando ogni token del primo file viene cancellato e ogni
   * token del secondo inserito: un'azione per token quindi è `size1 + size2` */
  alignment->actions = new Action[size1 + size2];
  alignment->length = alignTokens(vector1->tokens, size1, vector2->tokens,
                                  size2, str1, str2, alignment->actions);

  return alignment;
}
