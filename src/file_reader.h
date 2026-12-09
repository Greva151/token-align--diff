#ifndef FILE_READER_H
#define FILE_READER_H

struct SourceFile {
  char *name;
  char *data;
  int length;
};

void deleteSourceFile(SourceFile *&buffer);
SourceFile *openAndReadFile(const char *const name);

#endif /* FILE_READER_H */
