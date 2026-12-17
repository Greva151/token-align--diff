#ifndef TOKEN_VECTOR_H
#define TOKEN_VECTOR_H

#include "token.h"

/* dimensione iniziale del TokenVector non posso metterlo
 * dentro `token_vector.cpp` come tutti gli altri elementi
 * statici perché ne ho bisogno per la definizione della funzione
 * `createTokenVector`
 * il `constexpr` indica che il valore della costante deve essere
 * calcolato a tempo di compilazione
 * metto il `inline` perché così si crea una singola versione della costante
 * anche se l'header viene incluso più volte, e tutti puntano a questa */
inline constexpr int INITIAL_CAPACITY = 16;

struct TokenVector {
  Token **tokens;
  int count;
  int capacity;
};

TokenVector *createTokenVector(const int capacity = INITIAL_CAPACITY);
void deleteTokenVector(TokenVector *const vector);
void addToken(TokenVector *const vector, Token *const t);

#endif /* TOKEN_VECTOR_H */
