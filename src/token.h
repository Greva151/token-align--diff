#ifndef __TOKEN_H
#define __TOKEN_H

#include "token_type.h"

const char *const KEYWORDS[] = {
    "alignas",       "alignof",     "and",
    "and_eq",        "asm",         "auto",
    "bitand",        "bitor",       "bool",
    "break",         "case",        "catch",
    "char",          "char8_t",     "char16_t",
    "char32_t",      "class",       "compl",
    "concept",       "const",       "consteval",
    "constexpr",     "constinit",   "const_cast",
    "continue",      "co_await",    "co_return",
    "co_yield",      "decltype",    "default",
    "delete",        "do",          "double",
    "dynamic_cast",  "else",        "enum",
    "explicit",      "export",      "extern",
    "false",         "float",       "for",
    "friend",        "goto",        "if",
    "inline",        "int",         "long",
    "mutable",       "namespace",   "new",
    "noexcept",      "not",         "not_eq",
    "nullptr",       "operator",    "or",
    "or_eq",         "private",     "protected",
    "public",        "register",    "reinterpret_cast",
    "requires",      "return",      "short",
    "signed",        "sizeof",      "static",
    "static_assert", "static_cast", "struct",
    "switch",        "template",    "this",
    "thread_local",  "throw",       "true",
    "try",           "typedef",     "typeid",
    "typename",      "union",       "unsigned",
    "using",         "virtual",     "void",
    "volatile",      "wchar_t",     "while",
    "xor",           "xor_eq"};

/* byte totali diviso i byte di un elemento, `sizeof()` funziona perché
 * KEYWORDS è un array (non un puntatore) visibile qui */
const int KEYWORD_COUNT = sizeof(KEYWORDS) / sizeof(KEYWORDS[0]);

/* le posizioni non sono casuali, prima gli operatori da `3` caratteri poi
 * decrescendo questo perché se facessimo il contrario non verrebbero mai
 * controllati gli operatori con più di un carattere */
const char *const OPERATORS[] = {
    "<<=", ">>=", "<=>", "->*", "...", "::", "->", ".*", "++", "--",
    "<<",  ">>",  "<=",  ">=",  "==",  "!=", "&&", "||", "+=", "-=",
    "*=",  "%=",  "&=",  "|=",  "^=",  "+",  "-",  "*",  "%",  "&",
    "|",   "^",   "~",   "!",   "=",   "<",  ">",  ".",  ":",  "?"};

/* mi dice il numero di operatori */
const int OPERATOR_COUNT = sizeof(OPERATORS) / sizeof(OPERATORS[0]);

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

#endif /* __TOKEN_H */
