#include "char_utils.h"

int stringLength(const char *const str) {
  int length = 0;
  while (str[length] != '\0') {
    ++length;
  }
  return length;
}

/* controlla se il carattere fa parte dell'alfabeto */
bool isAlpha(const char character) {
  return ((character >= 'a' && character <= 'z') ||
          (character >= 'A' && character <= 'Z'));
}

bool isUnderscore(const char character) { return character == '_'; }

bool isDigit(const char character) {
  return character >= '0' && character <= '9';
}

bool isDot(const char character) { return character == '.'; }

bool isExponentLetter(const char character) {
  return character == 'e' || character == 'E' || character == 'p' ||
         character == 'P';
}

bool isSign(const char character) {
  return character == '+' || character == '-';
}

bool isIdentifierChar(const char character) {
  return isAlpha(character) || isDigit(character) || isUnderscore(character);
}

bool isQuotationMark(const char character) { return character == '\''; }

bool isNumberChar(const char character) {
  return isDigit(character) || isAlpha(character) || isDot(character) ||
         isQuotationMark(character) || isUnderscore(character);
}

bool isSlash(const char character) { return character == '/'; }

bool isAsterisk(const char character) { return character == '*'; }

bool isPunctuation(const char character) {
  return character == ';' || character == '[' || character == ']' ||
         character == '(' || character == ')' || character == '{' ||
         character == '}' || character == ',' || character == '#';
}

bool isWhiteSpace(const char character) {
  return character == ' ' || character == '\t' || character == '\r';
}

bool isNewLine(const char character) { return character == '\n'; }

bool isEOF(const char character) { return character == '\0'; }

bool isDoubleQuotationMark(const char character) { return character == '"'; }

bool isBackslash(const char character) { return character == '\\'; }

bool isEqualsSign(const char character) { return character == '='; }

bool isBrace(const char character) {
  return character == '{' || character == '}';
}

/* controlla se in `text`, a partire dalla posizione `start`, ci sono i primi
 * `length` caratteri di `pattern`.
 * Non legge mai oltre la fine di `text`: si ferma al primo carattere diverso,
 * e il `\0` finale di `text` è diverso da qualsiasi carattere di `pattern`. */
bool matchesAt(const char *const text, const char *const pattern,
               const int start, const int length) {
  int j;
  for (j = 0; j < length; ++j)
    if (text[start + j] != pattern[j])
      break;
  return j == length;
}
