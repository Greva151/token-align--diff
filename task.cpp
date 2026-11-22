/*
  @author:
    - Gregorio Maria Vallé - 375889
*/

/* TEO: Hai due parole simili, per esempio:
 *
 * `G A T T O`
 * `G A T O  `
 *
 * Vuoi capire cosa è cambiato fra la prima e la seconda. "Allienare" significa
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
 * 3) A/- -> (CANCELLAZZIONE): c'era nella prima, nella seconda no
 * 4) -/A -> (INSERIMENTO): non c'era, nella seconda è stata aggiunto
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
 * senza provarli tutti. Lo fa riepiendo una tabella (matrice `M`). L'idea è
 * questa: nella casella M[i][j] scrivi "il punteggio migliore per allienare le
 * prime `i` lettere della parola `1` con le prime `j` lettere della parola
 * `2`". Ogni casella si calcola guardando solo tre vicine già calcolate:
 * diagonale ↘   sopra ↓
 *          sinistra → [ M[i][j] ]
 * - Diagonale: accopio le due lettere (+1 se uguali, -1 se diverse)
 * - Sopra: cancello una lettera della parola `1` (-1)
 * - Sinistra: inserisco una lettera della parola `2` (-1)
 * Fra le tre prendi la più alta. Quando hai riempito tutta la tabella, l'ultima
 * casella in casso a destra contiene il punteggio migliore. Poi torni indietro
 * seguendo le freccie che hai scelto (matrice `P`) e ottieni l'allineamento.
 *
 * TASK: Al posto di due parole hai due versioni di un file C++. Invece di
 * allineare lettera per lettera, allinei "pezzi di codice"
 */

#include <iostream>
#include <stdlib.h>

using namespace std;

int main(void) {
  cout << "ciao mondo!" << endl;
  return 0;
}
