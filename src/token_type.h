#ifndef TOKEN_TYPE_H
#define TOKEN_TYPE_H

enum class TokenType : char {
  Keyword,
  Identifier,
  Operator,
  Number,
  Punctuation,
  String,
  Char
};

#endif /* TOKEN_TYPE_H */
