#ifndef __ACTION_H
#define __ACTION_H

#include "token.h"
#include "move.h"

/* è una colonna dell'allineamento e il valore di `nullptr`
 * indica il buco */
struct Action {
  Move move;
  Token *token1;
  Token *token2;
};

bool sameGroup(const Action *const a1, const Action *const a2);

#endif /* __ACTION_H */
