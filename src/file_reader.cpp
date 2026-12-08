#include "file_reader.h"

#include "char_utils.h"
#include <fstream>
#include <iostream>

static void copyFileName(const char *const name, SourceFile *const buffer) {
  int n = stringLength(name);
  buffer->name = new char[n + 1];

  int i = 0;
  while (name[i] != '\0') {
    buffer->name[i] = name[i];
    ++i;
  }
  buffer->name[i] = '\0';
}

/* prendo il puntatore per riferimento così posso metterlo a `nullptr` */
void deleteSourceFile(SourceFile *&buffer) {
  if (buffer == nullptr)
    return;
  delete[] buffer->data;
  delete[] buffer->name;
  delete buffer;
  buffer = nullptr;
}

SourceFile *openAndReadFile(const char *const name) {
  SourceFile *buffer = new SourceFile;
  buffer->name = nullptr;
  buffer->data = nullptr;
  buffer->length = 0;
  copyFileName(name, buffer);

  /* apre il file in modalità binaria leggendo e scrivendo i byte esatti senza
   * alcuna traduzione automatica dei caratteri di fine riga */
  std::ifstream file(name, std::ios::binary);

  if (!file.is_open()) {
    std::cerr << "Errore: apertura file '" << name << "'" << std::endl;
    deleteSourceFile(buffer);
    return nullptr;
  }

  /* va alla fine del file, mi serve per sapere la dimensione totale */
  file.seekg(0, std::ios::end);
  /* mi restituisce la dimensione totale del file */
  buffer->length = file.tellg();
  /* torno all'inizio del file */
  file.seekg(0, std::ios::beg);
  /* aggiungi il `+1` per fare spazio a `\0` */
  buffer->data = new char[buffer->length + 1];

  if (file.read(buffer->data, buffer->length))
    buffer->data[buffer->length] = '\0';
  else {
    std::cerr << "Errore: lettura del file '" << buffer->name << "'"
              << std::endl;
    deleteSourceFile(buffer);
    return nullptr;
  }

  return buffer;
}
