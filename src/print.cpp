#include "print.h"

/* serve a 'setw' per la stampa delle azioni e dei token */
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

static void endColoredLine() {
  std::cout << COLOR_RESET;
  std::cout << std::endl;
}

void printActions(const Action *const actions, const int actionsLength,
                  const char *const str1, const char *const str2,
                  const bool showMatches) {
  int i = 0;
  int j = 0;
  while (i < actionsLength) {
    j = i;

    while (j < actionsLength && sameGroup(&actions[i], &actions[j])) {
      ++j;
    }

    switch (actions[i].move) {
    case Move::Match:
      if (!showMatches)
        break;
      printActionPrefix('=', actions[i].token1, actions[i].token2);
      printGroup(actions[i].token1, actions[j - 1].token1, str1);
      std::cout << std::endl;
      break;
    case Move::Substitute:
      std::cout << COLOR_YELLOW;
      printActionPrefix('~', actions[i].token1, actions[i].token2);
      printGroup(actions[i].token1, actions[j - 1].token1, str1);
      std::cout << " ---> ";
      printGroup(actions[i].token2, actions[j - 1].token2, str2);
      endColoredLine();
      break;
    case Move::Delete:
      std::cout << COLOR_RED;
      printActionPrefix('-', actions[i].token1, actions[i].token2);
      printGroup(actions[i].token1, actions[j - 1].token1, str1);
      endColoredLine();
      break;
    case Move::Insert:
      std::cout << COLOR_GREEN;
      printActionPrefix('+', actions[i].token1, actions[i].token2);
      printGroup(actions[i].token2, actions[j - 1].token2, str2);
      endColoredLine();
      break;
    case Move::None:
      assert(false);
      break;
    }
    i = j;
  }
}
