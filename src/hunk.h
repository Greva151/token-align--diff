#ifndef HUNK_H
#define HUNK_H

#include "action.h"
#include "token_vector.h"

Alignment *alignByHunks(const TokenVector *const vector1,
                        const TokenVector *const vector2,
                        const char *const str1, const char *const str2);

#endif /* HUNK_H */
