/* diff a due livelli: prima le righe (line_alignment), poi Gotoh sui token
 * dentro ogni hunk (alignTokens). Teoria in `research/due-livelli.md` */

#include "hunk.h"

#include "action.h"
#include "line.h"
#include "line_alignment.h"
#include "needleman_wunsch.h"

struct Hunk {
  Token *const *tokens1; /* primo token dell'hunk nel file vecchio */
  Token *const *tokens2; /* primo token dell'hunk nel file nuovo */
  int size1;             /* quanti token nel file vecchio */
  int size2;             /* quanti token nel file nuovo */
};

/* legge un hunk, cioè le azioni `-` e `+` consecutive che cominciano in `pos`,
 * e riempie `hunk` con i token che contiene nei due file. Restituisce la
 * posizione subito dopo l'hunk: la prima riga uguale, oppure la fine.
 *
 * Le righe di un hunk sono consecutive, quindi anche i loro token: l'hunk
 * comincia dalla prima riga `-` (nel vecchio) e dalla prima riga `+` (nel
 * nuovo), e i token si contano sommando le lunghezze delle righe.
 *
 * Un lato può non avere righe (un hunk di soli `+` o di soli `-`): ha 0 token,
 * ma gli serve comunque un inizio valido, cioè dove l'hunk "starebbe" in quel
 * file. E' subito dopo la riga uguale che precede l'hunk, oppure 0 se l'hunk è
 * all'inizio */
static int findHunk(const LineAlignment *const lineAlignment, const int pos,
                    const TokenVector *const vector1,
                    const TokenVector *const vector2, Hunk *const hunk) {
  int start1 = -1, start2 = -1;
  int size1 = 0, size2 = 0;

  if (pos == 0)
    start1 = start2 = 0;

  int i = pos;
  while (i < lineAlignment->length &&
         lineAlignment->actions[i].move != Move::Match) {
    if (lineAlignment->actions[i].move == Move::Delete) {
      if (start1 == -1)
        start1 = lineAlignment->actions[i].line1->index;
      size1 += lineAlignment->actions[i].line1->length;
    } else {
      if (start2 == -1)
        start2 = lineAlignment->actions[i].line2->index;
      size2 += lineAlignment->actions[i].line2->length;
    }
    ++i;
  }

  if (start1 == -1)
    start1 = lineAlignment->actions[pos - 1].line1->index +
             lineAlignment->actions[pos - 1].line1->length;
  if (start2 == -1)
    start2 = lineAlignment->actions[pos - 1].line2->index +
             lineAlignment->actions[pos - 1].line2->length;

  hunk->tokens1 = vector1->tokens + start1;
  hunk->tokens2 = vector2->tokens + start2;
  hunk->size1 = size1;
  hunk->size2 = size2;

  return i;
}

Alignment *alignByHunks(const TokenVector *const vector1,
                        const TokenVector *const vector2,
                        const char *const str1, const char *const str2) {
  const int count1 = vector1->count;
  const int count2 = vector2->count;

  LineVector *const lineVector1 = createLineVector(vector1, str1);
  LineVector *const lineVector2 = createLineVector(vector2, str2);

  LineAlignment *const lineAlignment =
      alignLines(lineVector1, lineVector2, vector1, vector2, str1, str2);

  Alignment *const alignment = createAlignment();
  alignment->actions = new Action[count1 + count2];

  int pos = 0;
  int length = 0;

  while (pos < lineAlignment->length) {
    const LineAction *const action = &lineAlignment->actions[pos];

    if (action->move == Move::Match) {
      int i = action->line1->index;
      int j = action->line2->index;
      const int end = action->line1->index + action->line1->length;

      while (i < end) {
        fillAction(&alignment->actions[length], Move::Match, vector1->tokens[i],
                   vector2->tokens[j]);
        ++length;
        ++i;
        ++j;
      }

      ++pos;
    } else {
      Hunk hunk;
      pos = findHunk(lineAlignment, pos, vector1, vector2, &hunk);
      length += alignTokens(hunk.tokens1, hunk.size1, hunk.tokens2, hunk.size2,
                            str1, str2, alignment->actions + length);
    }
  }

  alignment->length = length;

  deleteLineAlignment(lineAlignment);
  deleteLineVector(lineVector1);
  deleteLineVector(lineVector2);

  return alignment;
}
