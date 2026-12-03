// versione nuova
int sum(int a, int b) {
  int total = 0;      // rinomina: count -> total
  total = a + b;
  return total;
}

int main() {
  double x = 10;      // tipo cambiato (int -> double) e valore (5 -> 10)
  if (x > 3) {
    x = x * 2;        // operatore (- -> *) e valore (1 -> 2)
    sum(1, 2);        // riga aggiunta dentro il blocco
  }
  return 0;
}
