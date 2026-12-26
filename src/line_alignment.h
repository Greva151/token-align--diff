#ifndef LINE_ALIGNMENT_H
#define LINE_ALIGNMENT_H

#include "line.h"
#include "move.h"

struct LineAction {
  Move move;
  const Line *line1;
  const Line *line2;
};

struct LineAlignment {
  LineAction *actions;
  int length;
};

LineAlignment *alignLines(const LineVector *const lines1,
                          const LineVector *const lines2,
                          const TokenVector *const vector1,
                          const TokenVector *const vector2,
                          const char *const str1, const char *const str2);
void deleteLineAlignment(LineAlignment *const lineAlignment);

#endif /* LINE_ALIGNMENT_H */
