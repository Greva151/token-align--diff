#include "action.h"

/* Due azioni stanno nello stesso gruppo se:
 *   1. hanno la stessa mossa
 *   2. se c'è token1, le righe di token1 sono uguali
 *   3. se c'è token2, le righe di token2 sono uguali */
bool sameGroup(const Action *const a1, const Action *const a2) {
  if (a1->move != a2->move)
    return false;

  bool oldEqual =
      (a1->token1 == nullptr) || (a1->token1->row == a2->token1->row);
  bool newEqual =
      (a1->token2 == nullptr) || (a1->token2->row == a2->token2->row);

  return oldEqual && newEqual;
}

Alignment *createAlignment() {
  Alignment *alignment = new Alignment;
  alignment->length = 0;
  alignment->actions = nullptr;
  return alignment;
}

void deleteAlignment(Alignment *alignment) {
  delete[] alignment->actions;
  delete alignment;
}

void fillAction(Action *const action, Move move, Token *const token1,
                Token *const token2) {
  action->move = move;
  action->token1 = token1;
  action->token2 = token2;
}
