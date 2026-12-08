#include "src/char_utils.h"
#include "src/needleman_wunsch.h"
#include "src/token_vector.h"
#include "src/tokenizer.h"
#include <fstream>
#include <iostream>

////////////////////////////////////////////////////////
/// Funzioni per la lettura da file
////////////////////////////////////////////////////////

/* passo la dimensione per riferimento perché così posso salvarmi la
 * dimensione della stringa senza ritornarla, chi chiama la funzione si deve
 * ricordare di deallocare la stringa che contiene il file letto */
char *openAndReadFile(const char *const name, int &length) {
  /* apre il file in modalità binaria leggendo e scrivendo i byte esatti senza
   * alcuna traduzione automatica dei caratteri di fine riga */
  std::ifstream file(name, std::ios::binary);

  if (!file.is_open()) {
    std::cerr << "Errore: apertura file '" << name << "'" << std::endl;
    return nullptr;
  }

  /* va alla fine del file, mi serve per sapere la dimensione totale */
  file.seekg(0, std::ios::end);
  /* mi restituisce la dimensione totale del file */
  length = file.tellg();
  /* torno all'inizio del file */
  file.seekg(0, std::ios::beg);
  /* aggiungi il `+1` per fare spazio a `\0` */
  char *str = new char[length + 1];

  if (file.read(str, length))
    str[length] = '\0';
  else {
    std::cerr << "Errore: lettura del file '" << name << "'" << std::endl;
    delete[] str;
    return nullptr;
  }

  return str;
}

////////////////////////////////////////////////////////
/// MAIN
////////////////////////////////////////////////////////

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

  int length1;
  char *str1 = openAndReadFile(argv[pos], length1);
  ++pos;
  if (str1 == nullptr)
    return 1;

  int length2;
  char *str2 = openAndReadFile(argv[pos], length2);
  if (str2 == nullptr) {
    delete[] str1;
    return 1;
  }

  TokenVector *vector1 = tokenizer(str1);
  TokenVector *vector2 = tokenizer(str2);

  needlemanWunsch(vector1, vector2, str1, str2, showMatches);

  deleteTokenVector(vector1);
  deleteTokenVector(vector2);
  delete[] str1;
  delete[] str2;

  return 0;
}
