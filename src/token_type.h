#ifndef __TOKEN_TYPE_H
#define __TOKEN_TYPE_H

enum class TokenType : char {
  Keyword,
  Identifier,
  Operator,
  Number,
  Punctuation,
  String,
  Char
};

#endif /* __TOKEN_TYPE_H */
