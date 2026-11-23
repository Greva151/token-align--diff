#include <stdio.h>
#include <stdlib.h>

// Versione ridotta di lezione21.cpp: contiene solo la parte di allineamento
// (fscore + allinea). Il codice e' identico all'originale, bug compresi.
//
// compilazione: g++ lezione21_ridotto.cpp

int **M;

int fscore(char temp1, char temp2) {

  /// match
  if (temp1 == temp2) {

    // if (temp1 == '(' ||
    //     temp1 == ')' ||
    //     temp1 == '[' ||
    //     temp1 == ']' ||
    //     temp1 == '{' ||
    //     temp1 == '}' ||
    //     temp1 == ';')
    //     return 10;

    return 1;
  }

  /// mismatch

  //  &&
  //     (temp1 < 'a' || temp1 > 'z') &&
  //     (temp2 < 'a' || temp2 > 'z'))

  // if ((temp1 >= 'a' && temp1 <= 'z') &&
  //     (temp2 >= 'a' && temp2 <= 'z'))
  //     return 2;

  return 0;
}

void allinea() {
  const int s1 = 10;
  const int s2 = 10;

  char *str1;
  char *str2;

  str1 = new char[s1];
  str2 = new char[s2];

  char *temp2 = "abcdefghxx";
  char *temp1 = "efghabcdxx";
  int i;

  int costo_match = 1;
  int costo_mismatch = -1;
  int costo_indel = -1;

  for (i = 0; i < s1; i++) {
    str1[i] = temp1[i];
  }
  for (i = 0; i < s2; i++) {
    str2[i] = temp2[i];
  }

  M = new int *[s1 + 1];
  for (i = 0; i < s1 + 1; i++)
    M[i] = new int[s2 + 1];

  // setup per sottosequenza
  for (int i = 0; i < s1 + 1; i++)
    M[i][0] = i * costo_indel;
  for (int j = 0; j < s2 + 1; j++)
    M[0][j] = j * costo_indel;

  // setup per sottostringa
  // for (int i = 0; i < s1 + 1; i++)
  //     M[i][0] = 0;
  // for (int j = 0; j < s2 + 1; j++)
  //     M[0][j] = 0;

  // matrice previous
  char **P = new char *[s1 + 1];
  for (i = 0; i < s1 + 1; i++)
    P[i] = new char[s2 + 1];

  /// 0: vengo da i-1 (sopra)
  /// 1: vengo da j-1 (sinistra)
  /// 2: vengo da i-1, j-1 (diag)

  P[0][0] = -1;
  for (int i = 1; i < s1 + 1; i++)
    P[i][0] = 0;
  for (int j = 0; j < s2 + 1; j++)
    P[0][j] = 1;

  for (int i = 1; i < s1 + 1; i++)
    for (int j = 1; j < s2 + 1; j++) {

      // /// sottosequenza
      int score = fscore(str1[i - 1], str2[j - 1]);

      int max = -10000;

      // diagonale?
      max = score + M[i - 1][j - 1];
      M[i][j] = score + M[i - 1][j - 1];
      P[i][j] = 2;

      costo_indel = -1;

      // riga sopra?
      if (max < M[i - 1][j] + costo_indel) {
        P[i][j] = 0;
        M[i][j] = M[i - 1][j] + costo_indel;
        max = M[i - 1][j];
      }

      // colonna sinistra?
      if (max < M[i][j - 1]) {
        max = M[i][j - 1];
        P[i][j] = 1;
        M[i][j] = M[i][j - 1] + costo_indel;
      }

      // /// calcolo costo sottostringa (con maiuscole/minuscole)
      // int match = 0;
      // if (str1[i - 1] == str2[j - 1])
      //     match = 1;
      // else {
      //     char temp1 = str1[i - 1];
      //     if (temp1 >= 'a' && temp1 <= 'z')
      //         temp1 -= abs('A' - 'a');
      //     char temp2 = str2[j - 1];
      //     if (temp2 >= 'a' && temp2 <= 'z')
      //         temp2 -= abs('A' - 'a');
      //     if (temp1 == temp2)
      //         match = 1;
      // }
      // if (match) { // match
      //              /// M(i, j) ← 1 + M(i − 1, j − 1)
      //     M[i][j] = 1 + M[i - 1][j - 1];
      // } else { // mismatch
      //     M[i][j] = 0;
      // }
    }

  for (int i = 0; i < s1 + 1; i++) {

    if (i == 0) {
      printf("      ");
      for (int j = 0; j < s2 + 1; j++)
        printf("%3d ", j);
      printf("\n      ");
      for (int j = 0; j < s2 + 1; j++) {
        printf("   ", str2[j - 1]);
        if (j > 0)
          printf("%c", str2[j - 1]);
      }
      printf("\n");
    }

    printf("%2d %c: ", i, i > 0 ? str1[i - 1] : ' ');

    for (int j = 0; j < s2 + 1; j++) {
      printf("%3d ", M[i][j]);
    }
    printf("\n");
  }

  for (int i = 0; i < s1 + 1; i++) {

    // if (i == 0) {
    //     printf("   ");
    //     for (int j = 0; j < s2 + 1; j++)
    //         printf("%d ", j);
    //     printf("\n");
    // }

    printf("%2d %c: ", i, i > 0 ? str1[i - 1] : ' ');

    for (int j = 0; j < s2 + 1; j++) {
      printf("%d ", P[i][j]);
    }
    printf("\n");
  }

  i = s1;
  int j = s2;

  // ricostruzione sottosequenza
  while (i > 0 || j > 0) {
    // printf("posizione: %d %d\n", i, j);
    if (P[i][j] == 2) {
      printf("%c", str1[i - 1]);
      i--;
      j--;
    } else {
      // if M(i,j) = M(i−1,j) then i ← i−1 else j ← j−1
      printf("_");
      if (P[i][j] == 0)
        i--;
      else
        j--;
    }
  }
  printf("\n");
}

int main() {
  allinea();

  return 0;
}
