#include <cassert>
#include <iostream>
#include "token_vector.h"
#include "char_utils.h"

TokenVector *createTokenVector(const int capacity) {
  /* nel caso in cui venga chiamata la funzione con `capacity = 0` */
  assert(capacity > 0);

  TokenVector *const vector = new TokenVector;
  vector->capacity = capacity;
  vector->tokens = new Token *[vector->capacity];
  vector->count = 0;
  return vector;
}

void deleteTokenVector(TokenVector *const vector) {
  for (int i = 0; i < vector->count; ++i)
    delete vector->tokens[i];
  delete[] vector->tokens;
  delete vector;
}

void addToken(TokenVector *const vector, Token *const t) {
  if (vector->count == vector->capacity) {
    Token **newTokens = new Token *[vector->capacity * 2];

    for (int i = 0; i < vector->capacity; ++i)
      newTokens[i] = vector->tokens[i];

    vector->capacity *= 2;
    delete[] vector->tokens;
    vector->tokens = newTokens;
  }

  vector->tokens[vector->count] = t;
  ++vector->count;
}

/* chiude il token e riporta l'automa in State::Start */
void closeToken(TokenVector *const vector, Token *&token, State &state,
                const int pos) {
  token->length = pos - token->start;
  addToken(vector, token);
  token = nullptr;
  state = State::Start;
}

/* crea il token e gli assegna il proprio tipo */
Token *openToken(const int start, const int row, const TokenType type) {
  Token *token = new Token;
  token->start = start;
  token->row = row;
  token->type = type;
  return token;
}

/* TOKENIZER: Trasforma il testo del file in una sequenza di token.
 * Bisogna capire, carattere per carattere, che cosa si sta leggendo.
 * Per questo la funzione è un automa a stati finiti deterministico (DFA):
 *    - `state` dice in che situazione mi trovo
 *    - leggo un carattere alla volta, senza mai tornare indietro
 *    - per ogni coppia (stato, carattere) c'è una sola mossa possibile:
 *      restare nello stato, passare a un altro stato, oppure chiudere
 *      il token.
 *
 * FUNZIONAMENTO: Quando da `Start` entro in uno stato salvo `start = pos`, cioè
 * dove inizia il token. Quando chiudo il token,la sua lunghezza è `pos - start`
 *
 * Il carattere che chiude un token appartiene al token successivo, in
 * quel caso torno in `Start` senza avanzare `pos`, così il carattere viene
 * riletto.
 *
 * Gli stati `Slash`, `BlockCommentStar`, `StringEscape`, `NumberExponent` e
 * `CharEscape` servono a ricordare l'ultimo carattere letto quando da solo non
 * basta a decidere.
 *
 * Le keyword non hanno uno stato: si leggono come identificatori e, quando il
 * token è chiuso, si controlla se il testo è nella lista delle keyword.
 *
 * Regola del "boccone più lungo" (maximal munch): un token continua finché
 * può, quindi `count1` è solo identificatore e `<=` un solo operatore.
 *
 * I commenti e gli spazi vengono saltati senza creare token, ma i '\n' vengono
 * contati anche dentro i commenti per tenere giusto `row`.
 *
 * Il `\0` finale chiude l'eventuale token in corso; se arriva mentre sono
 * dentro una stringa o un commento a blocchi, il file è malformato.
 *
 * MEMORIA: I token non copiano il testo: salvano solo inizio e lunghezza dentro
 * `str`. Quindi `str` deve restare allocata finché si usano i token. Chi chiama
 * la funzione deve poi liberare il vettore con `deleteTokenVector` */
TokenVector *tokenizer(const char *const str) {
  TokenVector *vector = createTokenVector();
  /* mi dice dove sono arrivato a leggere la stringa */
  int pos = 0;
  /* mi indica la riga, inizio a contare da 1 perché la maggior parte degli
   * editor di testo non iniziano a contare da 0 */
  int row = 1;
  State state = State::Start;
  Token *newToken = nullptr;
  bool isReading = true;

  while (isReading) {
    const char character = str[pos];

    switch (state) {
    case State::Start:
      /* è finito il file */
      if (isEOF(character)) {
        isReading = false;
      }
      /* spazio tab o windows return */
      else if (isWhiteSpace(character)) {
        ++pos;
      }
      /* nuova linea */
      else if (isNewLine(character)) {
        ++pos;
        ++row;
      }
      /* inizia per una lettera o un trattino basso */
      else if (isAlpha(character) || isUnderscore(character)) {
        newToken = openToken(pos, row, TokenType::Identifier);
        ++pos;
        state = State::Identifier;
      }
      /* è un numero */
      else if (isDigit(character)) {
        newToken = openToken(pos, row, TokenType::Number);
        ++pos;
        state = State::Number;
      }
      /* è uno Slash */
      else if (isSlash(character)) {
        newToken = openToken(pos, row, TokenType::Operator);
        ++pos;
        state = State::Slash;
      }
      /* è una stringa "abc" */
      else if (isDoubleQuotationMark(character)) {
        newToken = openToken(pos, row, TokenType::String);
        ++pos;
        state = State::String;
      } else if (isQuotationMark(character)) {
        newToken = openToken(pos, row, TokenType::Char);
        ++pos;
        state = State::Char;
      }
      /* caso del numero che inizia con `.5` */
      else if (isDot(character) && isDigit(str[pos + 1])) {
        newToken = openToken(pos, row, TokenType::Number);
        ++pos;
        state = State::Number;
      }
      /* ultimo caso Operator o Punctuation */
      else {
        newToken = openToken(pos, row, TokenType::Operator);

        /* se il token è un operatore ritorna la sua lunghezza altrimenti 0 */
        int operatorLength = operatorLengthAt(str, pos);
        if (operatorLength > 0)
          pos += operatorLength;
        else if (isPunctuation(character)) {
          newToken->type = TokenType::Punctuation;
          ++pos;
        }
        /* carattere non previsto lo tratto come punteggiatura */
        else {
          newToken->type = TokenType::Punctuation;
          ++pos;
        }

        closeToken(vector, newToken, state, pos);
      }
      break;
    case State::Identifier:
      if (isIdentifierChar(character))
        ++pos;
      else {
        if (isKeyword(str, newToken->start, pos - newToken->start))
          newToken->type = TokenType::Keyword;
        closeToken(vector, newToken, state, pos);
      }
      break;
    /* NUMERI: seguo la regola pp-number dello standard C++, è più larga dei
     * numeri veri: un numero continua con cifre, lettere, `_`, `.` e `'`.
     * Il segno `+`/`-` fa parte del numero solo subito dopo una lettera di
     * esponente: per questo serve lo stato `NumberExponent`, che ricorda di
     * aver appena letto `e`/`E`/`p`/`P`.
     * `isExponentLetter` va controllato PRIMA di `isNumberChar`: le lettere di
     * esponente sono anche lettere normali, quindi `isNumberChar` le
     * accetterebbe e non entrerei mai in `NumberExponent`.
     * Non controllo che il numero sia valido: il codice in input compila già, a
     * me basta tagliarlo nel punto giusto. */
    case State::Number:
      if (isExponentLetter(character)) {
        state = State::NumberExponent;
        ++pos;
      } else if (isNumberChar(character))
        ++pos;
      else
        closeToken(vector, newToken, state, pos);
      break;
    case State::NumberExponent:
      if (isSign(character)) {
        state = State::Number;
        ++pos;
      } else if (isExponentLetter(character))
        ++pos;
      else if (isNumberChar(character)) {
        state = State::Number;
        ++pos;
      } else
        closeToken(vector, newToken, state, pos);
      break;
    case State::Slash:
      /* i commenti non li prendo in considerazione, quindi devo
       * semplicemente avanzare ed essendo che creo il nuovo token
       * nello state == State::Start devo eliminarlo qui. */

      /* sono al secondo Slash quindi è un commento su una riga */
      if (isSlash(character)) {
        delete newToken;
        newToken = nullptr;
        state = State::LineComment;
        ++pos;
      }
      /* sto aprendo un commento su più righe */
      else if (isAsterisk(character)) {
        delete newToken;
        newToken = nullptr;
        state = State::BlockComment;
        ++pos;
      } else if (isEqualsSign(character)) {
        newToken->type = TokenType::Operator;
        ++pos;
        closeToken(vector, newToken, state, pos);
      } else
        closeToken(vector, newToken, state, pos);
      break;
    case State::LineComment:
      if (isEOF(character) || isNewLine(character))
        state = State::Start;
      else
        ++pos;
      break;
    case State::BlockComment:
      if (isEOF(character)) {
        std::cerr
            << "Errore: il file ha un Block Comment non chiuso! Guarda riga: "
            << row << std::endl;
        isReading = false;
      } else if (isAsterisk(character)) {
        state = State::BlockCommentStar;
        ++pos;
      } else if (isNewLine(character)) {
        ++row;
        ++pos;
      } else
        ++pos;
      break;
    case State::BlockCommentStar:
      if (isSlash(character)) {
        ++pos;
        state = State::Start;
      } else if (isAsterisk(character)) {
        ++pos;
      } else if (isEOF(character)) {
        std::cerr
            << "Errore: il file ha un Block Comment non chiuso! Guarda riga: "
            << row << std::endl;
        isReading = false;
      } else if (isNewLine(character)) {
        ++pos;
        ++row;
        /* torno a `BlockComment` perché il blocco non finisce a questa riga */
        state = State::BlockComment;
      } else {
        /* qualsiasi altro carattere mi fa tornare nello stato `BlockComment` */
        ++pos;
        state = State::BlockComment;
      }
      break;
    case State::String:
      if (isDoubleQuotationMark(character)) {
        ++pos;
        closeToken(vector, newToken, state, pos);
      } else if (isBackslash(character)) {
        ++pos;
        state = State::StringEscape;
      } else if (isEOF(character)) {
        std::cerr << "Errore: il file ha aperto una stringa ma non l'ha "
                     "chiusa! Guarda riga: "
                  << newToken->row << std::endl;
        delete newToken;
        newToken = nullptr;
        isReading = false;
      } else if (isNewLine(character)) {
        ++row;
        ++pos;
      } else
        ++pos;
      break;
    case State::StringEscape:
      if (isEOF(character)) {
        std::cerr << "Errore: il file ha aperto una stringa ma non l'ha "
                     "chiusa! Guarda riga: "
                  << newToken->row << std::endl;
        delete newToken;
        newToken = nullptr;
        isReading = false;
      } else if (isNewLine(character)) {
        ++row;
        ++pos;
        state = State::String;
      } else {
        state = State::String;
        ++pos;
      }
      break;
    case State::Char:
      if (isQuotationMark(character)) {
        ++pos;
        closeToken(vector, newToken, state, pos);
      } else if (isBackslash(character)) {
        ++pos;
        state = State::CharEscape;
      } else if (isEOF(character)) {
        std::cerr << "Errore: il file ha aperto un carattere ma non l'ha "
                     "chiuso! Guarda riga: "
                  << newToken->row << std::endl;
        delete newToken;
        newToken = nullptr;
        isReading = false;
      } else if (isNewLine(character)) {
        ++row;
        ++pos;
      } else
        ++pos;
      break;
    case State::CharEscape:
      if (isEOF(character)) {
        std::cerr << "Errore: il file ha aperto un carette ma non l'ha chiuso! "
                     "Guarda riga: "
                  << newToken->row << std::endl;
        delete newToken;
        newToken = nullptr;
        isReading = false;
      } else if (isNewLine(character)) {
        ++row;
        ++pos;
        state = State::Char;
      } else {
        state = State::Char;
        ++pos;
      }
      break;
    }
  }
  return vector;
}
