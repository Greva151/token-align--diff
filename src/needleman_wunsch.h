#ifndef NEEDLEMAN_WUNSCH_H
#define NEEDLEMAN_WUNSCH_H

#include "token_vector.h"

void needlemanWunsch(const TokenVector *const vector1,
                     const TokenVector *const vector2, const char *const str1,
                     const char *const str2, const bool showMatches);

#endif /* NEEDLEMAN_WUNSCH_H */
