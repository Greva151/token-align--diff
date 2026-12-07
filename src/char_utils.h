#ifndef CHAR_UTILS_H
#define CHAR_UTILS_H

int stringLength(const char *const str);
bool isAlpha(const char character);
bool isUnderscore(const char character);
bool isDigit(const char character);
bool isDot(const char character);
bool isExponentLetter(const char character);
bool isSign(const char character);
bool isIdentifierChar(const char character);
bool isQuotationMark(const char character);
bool isNumberChar(const char character);
bool isSlash(const char character);
bool isAsterisk(const char character);
bool isPunctuation(const char character);
bool isWhiteSpace(const char character);
bool isNewLine(const char character);
bool isEOF(const char character);
bool isDoubleQuotationMark(const char character);
bool isBackslash(const char character);
bool isEqualsSign(const char character);
bool isBrace(const char character);
bool matchesAt(const char *const text, const char *const pattern,
               const int start, const int length);

#endif /* CHAR_UTILS_H */
