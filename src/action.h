#ifndef ACTION_H
#define ACTION_H

#include "move.h"
#include "token.h"

/* è una colonna dell'allineamento e il valore di `nullptr`
 * indica il buco */
struct Action {
  Move move;
  Token *token1;
  Token *token2;
};

struct Alignment {
  Action *actions;
  int length;
};

bool sameGroup(const Action *const a1, const Action *const a2);
Alignment *createAlignment();
void deleteAlignment(Alignment *alignment);
void fillAction(Action *const action, Move move, Token *const token1,
                Token *const token2);

#endif /* ACTION_H */
