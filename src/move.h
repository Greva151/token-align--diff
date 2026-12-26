#ifndef MOVE_H
#define MOVE_H

/* `None` è "nessuna mossa": la usa solo la casella [0][0] della tabella delle
 * righe (`line_alignment.cpp`), dove il backtrack si ferma. Deve restare il
 * primo valore, così vale 0: le caselle azzerate da `new ...()` partono da
 * `None`, e se una resta non riempita per errore il backtrack se ne accorge */
enum class Move : char { None, Match, Substitute, Delete, Insert };

#endif /* MOVE_H */
