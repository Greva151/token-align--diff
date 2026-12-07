/*
  @author:
    - Gregorio Maria Vallé
*/

/* TEO: Hai due parole simili, per esempio:
 *
 * `G A T T O`
 * `G A T O  `
 *
 * Vuoi capire cosa è cambiato fra la prima e la seconda. "Allineare" significa
 * metterle una sopra l'altra in modo che i caratteri uguali stiano nella stessa
 * colonna.
 * Dove non c'è corrispondenza si mette un buco, scritto `-`.
 *
 * `G A T T O`
 * `G A T - O`
 *
 * Ora leggi colonna per colonna:
 * - G/G, A/A, T/T, O/O -> uguali (match)
 * - T/- -> nella seconda parola manca una `T` -> (cancellazione)
 * quindi: "da `GATTO` a `GATO` ho cancellato una T". questo è un allineamento.
 *
 * Le quattro cose che possono succedere in una colonna:
 * 1) A/A -> (MATCH): carattere uguale, nessun cambiamento
 * 2) A/E -> (MISMATCH): carattere sostituito
 * 3) A/- -> (CANCELLAZIONE): c'era nella prima, nella seconda no
 * 4) -/A -> (INSERIMENTO): non c'era, nella seconda è stata aggiunta
 *
 * PROBLEMA: gli allineamenti possibili sono tantissimi
 * Anche per `GATTO` e `GATO` potrei scrivere cose sbagliate ma "legali":
 * `G A T T O`
 * `G A T O -`
 * Il secondo dice: "la seconda T è diventata O e la O è stata cancellata".
 * Non è falso, ma è una spiegazione peggiore di "ho tolto una T".
 *
 * Per scegliere il migliore si dà un punteggio a ogni colonna, per esempio:
 * - match:    +1
 * - mismatch: -1
 * - buco (-): -1
 *
 * e si cerca l'allineamento con punteggio totale massimo:
 * `G A T T O`
 * `G A T - O` -> +1 +1 +1 -1 +1 = 3 <- migliore
 *
 * `G A T T O`
 * `G A T O -` -> +1 +1 +1 -1 -1 = 1
 *
 * NEEDLEMAN-WUNSCH: Provare tutti gli allineamenti possibili richiederebbe un
 * tempo enorme. needleman-wunsch è il metodo furbo per trovare il migliore
 * senza provarli tutti. Lo fa riempiendo una tabella (matrice `M`). L'idea è
 * questa: nella casella M[i][j] scrivi "il punteggio migliore per allineare le
 * prime `i` lettere della parola `1` con le prime `j` lettere della parola
 * `2`". Ogni casella si calcola guardando solo tre vicine già calcolate:
 * diagonale ↘   sopra ↓
 *          sinistra → [ M[i][j] ]
 * - Diagonale: accoppio le due lettere (+1 se uguali, -1 se diverse)
 * - Sopra: cancello una lettera della parola `1` (-1)
 * - Sinistra: inserisco una lettera della parola `2` (-1)
 * Fra le tre prendi la più alta. Quando hai riempito tutta la tabella, l'ultima
 * casella in basso a destra contiene il punteggio migliore. Poi torni indietro
 * seguendo le frecce che hai scelto (matrice `P`) e ottieni l'allineamento.
 *
 * TASK: Al posto di due parole hai due versioni di un file C++. Invece di
 * allineare lettera per lettera, allinei "pezzi di codice"
 */

#include <fstream>
#include <iostream>
#include "src/char_utils.h"
#include "src/token_vector.h"
#include "src/needleman_wunsch.h"
#include "src/tokenizer.h"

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
