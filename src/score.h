#ifndef SCORE_H
#define SCORE_H

#include "token.h"

/* costo di un buco; sta nell'header perché lo usa l'algoritmo, e la soglia dei
 * divieti negli altri punteggi è 2 × GAP_PENALTY */
inline constexpr int GAP_PENALTY = -2;

int substitutionScore(const Token *const t1, const Token *const t2,
                      const char *const str1, const char *const str2);

#endif /* SCORE_H */
