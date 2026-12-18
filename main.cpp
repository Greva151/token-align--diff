#include "src/action.h"
#include "src/char_utils.h"
#include "src/file_reader.h"
#include "src/needleman_wunsch.h"
#include "src/print.h"
#include "src/token_vector.h"
#include "src/tokenizer.h"
#include <iostream>
/* usato per `isatty` */
#include <unistd.h>

int main(int argc, char **argv) {
  /* sceglie se stampare anche le azioni di MATCH */
  bool showMatches = false;

  int pos = 1;
  if (argc > 1 && stringLength(argv[pos]) == 2 && argv[pos][0] == '-' &&
      argv[pos][1] == 'f') {
    showMatches = true;
    ++pos;
  }

  if (argc - pos != 2) {
    std::cerr << "Errore: parametri mal formati '" << argv[0]
              << " [-f] vecchio.cpp nuovo.cpp'" << '\n'
              << "usare l'opzione `-f` per avere la stampa completa!" << '\n';
    return 1;
  }

  SourceFile *buffer1 = openAndReadFile(argv[pos]);
  ++pos;
  SourceFile *buffer2 = openAndReadFile(argv[pos]);

  if (buffer1 == nullptr || buffer2 == nullptr) {
    deleteSourceFile(buffer1);
    deleteSourceFile(buffer2);
    return 1;
  }

  TokenVector *vector1 = tokenizer(buffer1->data);
  TokenVector *vector2 = tokenizer(buffer2->data);

  Alignment *alignment =
      needlemanWunsch(vector1, vector2, buffer1->data, buffer2->data);

  const bool showColors = isatty(STDOUT_FILENO);

  printActions(alignment, buffer1->data, buffer2->data, showMatches,
               showColors);

  deleteAlignment(alignment);
  deleteTokenVector(vector1);
  deleteTokenVector(vector2);
  deleteSourceFile(buffer1);
  deleteSourceFile(buffer2);

  return 0;
}
