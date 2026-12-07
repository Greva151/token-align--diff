#ifndef __PRINT_H
#define __PRINT_H

#include "token.h"
#include "needleman_wunsch.h"

/* padding per la stampa del numero di riga del token */
static const int ROW_WIDTH = 6;

/* costanti per la stampa colorata */
static const char *const COLOR_RED = "\033[31m";
static const char *const COLOR_GREEN = "\033[32m";
static const char *const COLOR_YELLOW = "\033[33m";
static const char *const COLOR_RESET = "\033[0m";

void printGroup(const Token *const t1, const Token *const t2,
                const char *const str);
void printActionPrefix(const char symbol, const Token *const token1,
                       const Token *const token2);
void printActions(const Action *const actions, const int actionsLength,
                  const char *const str1, const char *const str2,
                  const bool showMatches);

#endif /* __PRINT_H */
