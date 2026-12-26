#ifndef NEEDLEMAN_WUNSCH_H
#define NEEDLEMAN_WUNSCH_H

#include "action.h"
#include "token_vector.h"

int alignTokens(Token *const *const vector1, const int size1,
                Token *const *const vector2, const int size2,
                const char *const str1, const char *const str2,
                Action *const actions);
Alignment *needlemanWunsch(const TokenVector *const vector1,
                           const TokenVector *const vector2,
                           const char *const str1, const char *const str2);

#endif /* NEEDLEMAN_WUNSCH_H */
