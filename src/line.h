#ifndef LINE_H
#define LINE_H

#include "char_utils.h"
#include "token_vector.h"

/* il numero di riga non serve perché è salvato dentro il primo token */
struct Line {
  int index;  /* indice del primo token */
  int length; /* quanti token */
  unsigned int hash;
};

struct LineVector {
  Line *lines;
  int count;
};

LineVector *createLineVector(const TokenVector *const tokensVector,
                             const char *const str);
void deleteLineVector(LineVector *const lineVector);
bool sameLine(const Line *const line1, const Line *const line2,
              const TokenVector *const vector1,
              const TokenVector *const vector2, const char *const str1,
              const char *const str2);

#endif /* LINE_H */
