#ifndef PRINT_H
#define PRINT_H

#include "action.h"

void printActions(const Action *const actions, const int actionsLength,
                  const char *const str1, const char *const str2,
                  const bool showMatches);

#endif /* PRINT_H */
