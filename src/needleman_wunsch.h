#ifndef NEEDLEMAN_WUNSCH_H
#define NEEDLEMAN_WUNSCH_H

#include "token.h"
#include "token_vector.h"
#include "move.h"
#include "action.h"

/* soglia = 2 x GAP_PENALTY: i punteggi sopra la soglia sono mismatch tollerati,
 * quelli sotto sono divieti */
static const int BRACE_MATCH_SCORE = +8;
static const int MATCH_SCORE = +4;
static const int RENAME_SCORE = 0;
static const int VALUE_CHANGE_SCORE = -1;
static const int KEYWORD_CHANGE_SCORE = -2;
static const int SYMBOL_CHANGE_SCORE = -3;
static const int GAP_PENALTY = -2;
static const int FORBIDDEN_SCORE = -8;

struct AlignmentTable {
  int **score;
  Move **move;
  int rows; /* numero di token del primo file + 1 */
  int cols; /* numero di token del secondo file + 1 */
};


AlignmentTable *createAlignmentTable(const int rows, const int cols);
void deleteAlignmentTable(AlignmentTable *const table);
int score(const Token *const t1, const Token *const t2, const char *const str1,
          const char *const str2);
void initBorders(AlignmentTable *const table);
void reverseActions(Action *const actions, const int length);
void fillAction(Action *const actions, const int length, const Move move,
                Token *const token1, Token *const token2);
Action *backtrack(const AlignmentTable *const table,
                  const TokenVector *const vector1,
                  const TokenVector *const vector2, int &length);
void fillTable(AlignmentTable *const table, const TokenVector *const vector1,
               const TokenVector *const vector2, const char *const str1,
               const char *const str2);
void needlemanWunsch(const TokenVector *const vector1,
                     const TokenVector *const vector2, const char *const str1,
                     const char *const str2, const bool showMatches);

#endif /* NEEDLEMAN_WUNSCH_H */
