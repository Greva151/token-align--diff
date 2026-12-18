#include "score.h"

#include "char_utils.h"
#include "token.h"
#include "token_type.h"
#include <cassert>

/* soglia = 2 x GAP_PENALTY: i punteggi sopra la soglia sono mismatch tollerati,
 * quelli sotto sono divieti */
static const int BRACE_MATCH_SCORE = +8;
static const int MATCH_SCORE = +4;
static const int RENAME_SCORE = 0;
static const int VALUE_CHANGE_SCORE = -1;
static const int KEYWORD_CHANGE_SCORE = -2;
static const int SYMBOL_CHANGE_SCORE = -3;
static const int FORBIDDEN_SCORE = -8;

int substitutionScore(const Token *const t1, const Token *const t2,
                      const char *const str1, const char *const str2) {
  /* se almeno una delle due è `{` o `}` posso controllarlo così perché nessun
   * altro token inizia con la graffa */
  if (isBrace(str1[t1->start]) || isBrace(str2[t2->start]))
    return sameText(t1, t2, str1, str2) ? BRACE_MATCH_SCORE : FORBIDDEN_SCORE;
  /* se hanno tipi diversi */
  if (t1->type != t2->type)
    return FORBIDDEN_SCORE;
  /* controllo il testo */
  if (sameText(t1, t2, str1, str2))
    return MATCH_SCORE;
  /* in base al tipo se si è modificata la stringa */
  switch (t1->type) {
  case TokenType::Identifier:
    return RENAME_SCORE;
  case TokenType::Number:
  case TokenType::String:
  case TokenType::Char:
    return VALUE_CHANGE_SCORE;
  case TokenType::Keyword:
    return KEYWORD_CHANGE_SCORE;
  case TokenType::Operator:
  case TokenType::Punctuation:
    return SYMBOL_CHANGE_SCORE;
  }
  assert(false);
  return FORBIDDEN_SCORE;
}
