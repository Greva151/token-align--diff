#ifndef __TOKEN_VECTOR_H
#define __TOKEN_VECTOR_H

#include "token.h"
#include "state.h"

/* dimensione iniziale del TokenVector */
static const int INITIAL_CAPACITY = 16;

struct TokenVector {
  Token **tokens;
  int count;
  int capacity;
};

TokenVector *createTokenVector(const int capacity = INITIAL_CAPACITY);
void deleteTokenVector(TokenVector *const vector);
void addToken(TokenVector *const vector, Token *const t);
void closeToken(TokenVector *const vector, Token *&token, State &state,
                const int pos);
Token *openToken(const int start, const int row, const TokenType type);
TokenVector *tokenizer(const char *const str);

#endif /* __TOKEN__VECTOR_H */
