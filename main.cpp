#include "src/char_utils.h"
#include "src/file_reader.h"
#include "src/needleman_wunsch.h"
#include "src/token_vector.h"
#include "src/tokenizer.h"
#include <iostream>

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
    std::cerr << "Errore: mancano dei parametri '" << argv[0]
              << " [-f] vecchio.cpp nuovo.cpp'" << std::endl
              << "usare l'opzione `-f` per avere la stampa completa!"
              << std::endl;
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

  needlemanWunsch(vector1, vector2, buffer1->data, buffer2->data, showMatches);

  deleteTokenVector(vector1);
  deleteTokenVector(vector2);
  deleteSourceFile(buffer1);
  deleteSourceFile(buffer2);

  return 0;
}
