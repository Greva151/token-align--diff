#include "token.h"
#include "char_utils.h"
/* devo passare la dimensione del token perché essa viene impostata dalla
 * funzione `closeToken` che viene chiamata dopo questa funzione */
bool isKeyword(const char *const str, const int start, const int tokenLength) {
  for (int i = 0; i < KEYWORD_COUNT; ++i) {
    /* se la dimensione non è uguale non controllo neanche */
    if (stringLength(KEYWORDS[i]) != tokenLength)
      continue;

    if (matchesAt(str, KEYWORDS[i], start, tokenLength))
      return true;
  }

  return false;
}

/* restituisce la lunghezza dell'operatore, oppure 0 */
int operatorLengthAt(const char *const str, const int start) {
  for (int i = 0; i < OPERATOR_COUNT; ++i) {
    int operatorLength = stringLength(OPERATORS[i]);

    if (matchesAt(str, OPERATORS[i], start, operatorLength))
      return operatorLength;
  }
  return 0;
}

bool sameText(const Token *const t1, const Token *const t2,
              const char *const str1, const char *const str2) {
  return t1->length == t2->length &&
         matchesAt(str1, str2 + t2->start, t1->start, t1->length);
}
