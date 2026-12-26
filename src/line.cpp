#include "line.h"
#include "token.h"
#include "token_vector.h"

#include <cassert>

/* sono i valori standard di FNV-1a a 32 bit */
static const unsigned int OFFSET_BASIS = 0x811c9dc5;
static const unsigned int FNV_PRIME = 0x01000193;

static unsigned int lineHash(const Line *const line,
                             const TokenVector *const vector,
                             const char *const str) {
  unsigned int hash = OFFSET_BASIS;

  for (int i = 0; i < line->length; ++i) {
    const Token *const token = vector->tokens[line->index + i];

    for (int j = 0; j < token->length; ++j) {
      hash ^= (unsigned char)str[token->start + j];
      hash *= FNV_PRIME;
    }

    /* fa da separatore altrimenti il token `ab c` e `a bc` avrebbe lo stesso
     * hash */
    hash *= FNV_PRIME;
  }

  return hash;
}

static int fillLine(Line *const line, const TokenVector *const tokensVector,
                    const int index, const char *const str) {
  line->index = index;
  /* conto il primo token */
  line->length = 1;

  for (int i = index + 1; i < tokensVector->count; ++i)
    if (tokensVector->tokens[i]->row == tokensVector->tokens[index]->row)
      ++line->length;
    else
      break;

  line->hash = lineHash(line, tokensVector, str);

  return index + line->length;
}

static int countLine(const TokenVector *const tokensVector) {
  int counter = 1;

  if (tokensVector->count == 0)
    return 0;

  int previous = tokensVector->tokens[0]->row;
  for (int i = 1; i < tokensVector->count; ++i)
    if (tokensVector->tokens[i]->row != previous) {
      previous = tokensVector->tokens[i]->row;
      ++counter;
    }

  return counter;
}

LineVector *createLineVector(const TokenVector *const tokensVector,
                             const char *const str) {
  LineVector *const lineVector = new LineVector;
  lineVector->count = countLine(tokensVector);
  lineVector->lines = new Line[lineVector->count]();

  int q = 0;
  int i = 0;
  while (i < tokensVector->count) {
    i = fillLine(&lineVector->lines[q], tokensVector, i, str);
    ++q;
  }

  /* il numero di righe deve essere uguale */
  assert(q == lineVector->count);

  return lineVector;
}

void deleteLineVector(LineVector *const lineVector) {
  delete[] lineVector->lines;
  delete lineVector;
}

bool sameLine(const Line *const line1, const Line *const line2,
              const TokenVector *const vector1,
              const TokenVector *const vector2, const char *const str1,
              const char *const str2) {
  if (line1->hash != line2->hash)
    return false;

  if (line1->length != line2->length)
    return false;

  for (int i = 0; i < line1->length; ++i)
    if (!sameText(vector1->tokens[line1->index + i],
                  vector2->tokens[line2->index + i], str1, str2))
      return false;

  return true;
}
