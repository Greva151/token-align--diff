#include "token_vector.h"
#include <cassert>

TokenVector *createTokenVector(const int capacity) {
  /* nel caso in cui venga chiamata la funzione con `capacity = 0` */
  assert(capacity > 0);

  TokenVector *const vector = new TokenVector;
  vector->capacity = capacity;
  vector->tokens = new Token *[vector->capacity];
  vector->count = 0;
  return vector;
}

void deleteTokenVector(TokenVector *const vector) {
  for (int i = 0; i < vector->count; ++i)
    delete vector->tokens[i];
  delete[] vector->tokens;
  delete vector;
}

void addToken(TokenVector *const vector, Token *const t) {
  if (vector->count == vector->capacity) {
    Token **newTokens = new Token *[vector->capacity * 2];

    for (int i = 0; i < vector->capacity; ++i)
      newTokens[i] = vector->tokens[i];

    vector->capacity *= 2;
    delete[] vector->tokens;
    vector->tokens = newTokens;
  }

  vector->tokens[vector->count] = t;
  ++vector->count;
}
