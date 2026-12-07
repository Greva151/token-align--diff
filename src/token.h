#ifndef TOKEN_H
#define TOKEN_H

#include "token_type.h"

/* non faccio una copia dei caratteri letti ma mi salvo dove inizia il mio token
 * e quanto è lungo */
struct Token {
  int start;
  int length;
  TokenType type;
  int row;
};

bool isKeyword(const char *const str, const int start, const int tokenLength);
int operatorLengthAt(const char *const str, const int start);
bool sameText(const Token *const t1, const Token *const t2,
              const char *const str1, const char *const str2);

#endif /* TOKEN_H */
