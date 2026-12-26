#include "print.h"

#include "action.h"
#include "token.h"
#include <cassert>
#include <iomanip>
#include <iostream>

/* padding per la stampa del numero di riga del token */
static const int ROW_WIDTH = 6;

/* costanti per la stampa colorata */
static const char *const COLOR_RED = "\033[31m";
static const char *const COLOR_GREEN = "\033[32m";
static const char *const COLOR_YELLOW = "\033[33m";
static const char *const COLOR_RESET = "\033[0m";

/* stampa il testo originale dal primo all'ultimo token, spazi compresi */
static void printGroup(const Token *const t1, const Token *const t2,
                       const char *const str) {
  int start = t1->start;
  int end = t2->start + t2->length;
  for (int i = start; i < end; ++i)
    std::cout << str[i];
}

static void printActionPrefix(const char symbol, const Token *const token1,
                              const Token *const token2) {
  std::cout << symbol << " " << std::left;

  if (token1 != nullptr)
    std::cout << std::setw(ROW_WIDTH) << token1->row;
  else
    std::cout << std::setw(ROW_WIDTH) << "";

  if (token2 != nullptr)
    std::cout << std::setw(ROW_WIDTH) << token2->row;
  else
    std::cout << std::setw(ROW_WIDTH) << "";

  std::cout << " " << std::right;
}

static void endColoredLine(const char *const reset) {
  std::cout << reset;
  std::cout << '\n';
}

void printActions(const Alignment *const alignment, const char *const str1,
                  const char *const str2, const bool showMatches,
                  const bool showColors) {
  const char *const yellow = showColors ? COLOR_YELLOW : "";
  const char *const red = showColors ? COLOR_RED : "";
  const char *const green = showColors ? COLOR_GREEN : "";
  const char *const reset = showColors ? COLOR_RESET : "";

  int i = 0;
  int j = 0;
  while (i < alignment->length) {
    j = i;

    while (j < alignment->length &&
           sameGroup(&alignment->actions[i], &alignment->actions[j])) {
      ++j;
    }

    const Action *const first = &alignment->actions[i];
    const Action *const last = &alignment->actions[j - 1];

    switch (first->move) {
    case Move::Match:
      if (!showMatches)
        break;
      printActionPrefix('=', first->token1, first->token2);
      printGroup(first->token1, last->token1, str1);
      std::cout << '\n';
      break;
    case Move::Substitute:
      std::cout << yellow;
      printActionPrefix('~', first->token1, first->token2);
      printGroup(first->token1, last->token1, str1);
      std::cout << " ---> ";
      printGroup(first->token2, last->token2, str2);
      endColoredLine(reset);
      break;
    case Move::Delete:
      std::cout << red;
      printActionPrefix('-', first->token1, first->token2);
      printGroup(first->token1, last->token1, str1);
      endColoredLine(reset);
      break;
    case Move::Insert:
      std::cout << green;
      printActionPrefix('+', first->token1, first->token2);
      printGroup(first->token2, last->token2, str2);
      endColoredLine(reset);
      break;
    case Move::None:
      assert(false);
      break;
    }
    i = j;
  }
}
