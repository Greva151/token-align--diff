#ifndef SCORE_H
#define SCORE_H

#include "token.h"

/* gap affini: un buco lungo k costa `GAP_OPEN + (k - 1) * GAP_EXTEND`. Aprire
 * costa tanto e allungare poco, così un blocco aggiunto o tolto tutto insieme
 * costa meno di tanti token sparsi. Con `GAP_OPEN = -6` l'aggiunta di
 * `sum(1, 2)` in test1 finisce in pareggio e resta spezzata: serve -7 o meno
 * (research/gotoh.md, §9).
 *
 * Separare due token (un `-` e un `+`) costa da `2 * GAP_EXTEND`, se allungano
 * due buchi già aperti, a `2 * GAP_OPEN`, se ne aprono due nuovi. Quindi:
 * - i match sono gli unici punteggi > 0
 * - i mismatch tollerati stanno fra 0 e `2 * GAP_OPEN`
 * - i divieti stanno sotto `2 * GAP_OPEN`, così perdono sempre */
inline constexpr int GAP_OPEN = -8;
inline constexpr int GAP_EXTEND = -1;

int substitutionScore(const Token *const t1, const Token *const t2,
                      const char *const str1, const char *const str2);

#endif /* SCORE_H */
