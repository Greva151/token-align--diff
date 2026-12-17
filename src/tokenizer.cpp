#include "tokenizer.h"

#include "char_utils.h"
#include "state.h"
#include "token.h"
#include "token_type.h"
#include "token_vector.h"
#include <cassert>
#include <iostream>

/* tutto lo stato dell'automa in un'unica struct */
struct Lexer {
  const char *str;
  int pos;
  int row;
  State state;
  Token *current;
  TokenVector *tokens;
  int commentStartRow;
};

/* chiude il token e riporta l'automa in State::Start */
static void closeToken(Lexer *const lexer) {
  lexer->current->length = lexer->pos - lexer->current->start;
  addToken(lexer->tokens, lexer->current);
  lexer->current = nullptr;
  lexer->state = State::Start;
}

/* crea il token e gli assegna il proprio tipo */
static void openToken(Lexer *const lexer, const TokenType type) {
  assert(lexer->current == nullptr &&
         "Errore: il token precedente non è ancora stato chiuso");

  lexer->current = new Token;
  lexer->current->start = lexer->pos;
  lexer->current->row = lexer->row;
  lexer->current->type = type;
}

static void stateStart(Lexer *const lexer, const char character) {
  /* è finito il file */
  if (isEOF(character)) {
    lexer->state = State::End;
  }
  /* spazio tab o windows return */
  else if (isWhiteSpace(character)) {
    ++lexer->pos;
  }
  /* nuova linea */
  else if (isNewLine(character)) {
    ++lexer->pos;
    ++lexer->row;
  }
  /* inizia per una lettera o un trattino basso */
  else if (isAlpha(character) || isUnderscore(character)) {
    openToken(lexer, TokenType::Identifier);
    ++lexer->pos;
    lexer->state = State::Identifier;
  }
  /* è un numero */
  else if (isDigit(character)) {
    openToken(lexer, TokenType::Number);
    ++lexer->pos;
    lexer->state = State::Number;
  }
  /* è uno Slash */
  else if (isSlash(character)) {
    openToken(lexer, TokenType::Operator);
    ++lexer->pos;
    lexer->state = State::Slash;
  }
  /* è una stringa "abc" */
  else if (isDoubleQuotationMark(character)) {
    openToken(lexer, TokenType::String);
    ++lexer->pos;
    lexer->state = State::String;
  } else if (isQuotationMark(character)) {
    openToken(lexer, TokenType::Char);
    ++lexer->pos;
    lexer->state = State::Char;
  }
  /* caso del numero che inizia con `.5` */
  else if (isDot(character) && isDigit(lexer->str[lexer->pos + 1])) {
    openToken(lexer, TokenType::Number);
    ++lexer->pos;
    lexer->state = State::Number;
  }
  /* ultimo caso Operator o Punctuation */
  else {
    /* se il token è un operatore ritorna la sua lunghezza altrimenti 0 */
    int operatorLength = operatorLengthAt(lexer->str, lexer->pos);

    if (operatorLength > 0) {
      openToken(lexer, TokenType::Operator);
      lexer->pos += operatorLength;
    }
    /* questo else prende sia la punteggiatura che i caratteri non previsti */
    else {
      openToken(lexer, TokenType::Punctuation);
      ++lexer->pos;
    }
    closeToken(lexer);
  }
}

static void stateIdentifier(Lexer *const lexer, const char character) {
  if (isIdentifierChar(character))
    ++lexer->pos;
  else {
    if (isKeyword(lexer->str, lexer->current->start,
                  lexer->pos - lexer->current->start))
      lexer->current->type = TokenType::Keyword;
    closeToken(lexer);
  }
}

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
static void stateNumber(Lexer *const lexer, const char character) {
  if (isExponentLetter(character)) {
    lexer->state = State::NumberExponent;
    ++lexer->pos;
  } else if (isNumberChar(character))
    ++lexer->pos;
  else
    closeToken(lexer);
}

static void stateNumberExponent(Lexer *const lexer, const char character) {
  if (isSign(character)) {
    lexer->state = State::Number;
    ++lexer->pos;
  } else if (isExponentLetter(character))
    ++lexer->pos;
  else if (isNumberChar(character)) {
    lexer->state = State::Number;
    ++lexer->pos;
  } else
    closeToken(lexer);
}

/* i commenti non li prendo in considerazione, quindi devo
 * semplicemente avanzare ed essendo che creo il nuovo token
 * nello state == State::Start devo eliminarlo qui. */
static void stateSlash(Lexer *const lexer, const char character) {
  /* sono al secondo Slash quindi è un commento su una riga */
  if (isSlash(character)) {
    delete lexer->current;
    lexer->current = nullptr;
    lexer->state = State::LineComment;
    ++lexer->pos;
  }
  /* sto aprendo un commento su più righe */
  else if (isAsterisk(character)) {
    delete lexer->current;
    lexer->current = nullptr;
    lexer->state = State::BlockComment;
    ++lexer->pos;
    /* gli assegno il valore della riga così so a che riga inizia il commento */
    lexer->commentStartRow = lexer->row;
  } else if (isEqualsSign(character)) {
    ++lexer->pos;
    closeToken(lexer);
  } else
    closeToken(lexer);
}

static void stateLineComment(Lexer *const lexer, const char character) {
  if (isEOF(character) || isNewLine(character))
    lexer->state = State::Start;
  else
    ++lexer->pos;
}

static void stateBlockComment(Lexer *const lexer, const char character) {
  if (isEOF(character)) {
    std::cerr << "Errore: il file ha un Block Comment non chiuso! Guarda riga: "
              << lexer->commentStartRow << std::endl;
    lexer->state = State::End;
  } else if (isAsterisk(character)) {
    lexer->state = State::BlockCommentStar;
    ++lexer->pos;
  } else if (isNewLine(character)) {
    ++lexer->row;
    ++lexer->pos;
  } else
    ++lexer->pos;
}

static void stateBlockCommentStar(Lexer *const lexer, const char character) {
  if (isSlash(character)) {
    ++lexer->pos;
    lexer->state = State::Start;
  } else if (isAsterisk(character)) {
    ++lexer->pos;
  } else if (isEOF(character)) {
    std::cerr << "Errore: il file ha un Block Comment non chiuso! Guarda riga: "
              << lexer->commentStartRow << std::endl;
    lexer->state = State::End;
  } else if (isNewLine(character)) {
    ++lexer->pos;
    ++lexer->row;
    /* torno a `BlockComment` perché il blocco non finisce a questa riga */
    lexer->state = State::BlockComment;
  } else {
    /* qualsiasi altro carattere mi fa tornare nello stato `BlockComment` */
    ++lexer->pos;
    lexer->state = State::BlockComment;
  }
}

static void stateString(Lexer *const lexer, const char character) {
  if (isDoubleQuotationMark(character)) {
    ++lexer->pos;
    closeToken(lexer);
  } else if (isBackslash(character)) {
    ++lexer->pos;
    lexer->state = State::StringEscape;
  } else if (isEOF(character)) {
    std::cerr << "Errore: il file ha aperto una stringa ma non l'ha "
                 "chiusa! Guarda riga: "
              << lexer->current->row << std::endl;
    delete lexer->current;
    lexer->current = nullptr;
    lexer->state = State::End;
  } else if (isNewLine(character)) {
    ++lexer->row;
    ++lexer->pos;
  } else
    ++lexer->pos;
}

static void stateStringEscape(Lexer *const lexer, const char character) {
  if (isEOF(character)) {
    std::cerr << "Errore: il file ha aperto una stringa ma non l'ha "
                 "chiusa! Guarda riga: "
              << lexer->current->row << std::endl;
    delete lexer->current;
    lexer->current = nullptr;
    lexer->state = State::End;
  } else if (isNewLine(character)) {
    ++lexer->row;
    ++lexer->pos;
    lexer->state = State::String;
  } else {
    lexer->state = State::String;
    ++lexer->pos;
  }
}

static void stateChar(Lexer *const lexer, const char character) {
  if (isQuotationMark(character)) {
    ++lexer->pos;
    closeToken(lexer);
  } else if (isBackslash(character)) {
    ++lexer->pos;
    lexer->state = State::CharEscape;
  } else if (isEOF(character)) {
    std::cerr << "Errore: il file ha aperto un carattere ma non l'ha "
                 "chiuso! Guarda riga: "
              << lexer->current->row << std::endl;
    delete lexer->current;
    lexer->current = nullptr;
    lexer->state = State::End;
  } else if (isNewLine(character)) {
    ++lexer->row;
    ++lexer->pos;
  } else
    ++lexer->pos;
}

static void stateCharEscape(Lexer *const lexer, const char character) {
  if (isEOF(character)) {
    std::cerr << "Errore: il file ha aperto un carattere ma non l'ha chiuso! "
                 "Guarda riga: "
              << lexer->current->row << std::endl;
    delete lexer->current;
    lexer->current = nullptr;
    lexer->state = State::End;
  } else if (isNewLine(character)) {
    ++lexer->row;
    ++lexer->pos;
    lexer->state = State::Char;
  } else {
    lexer->state = State::Char;
    ++lexer->pos;
  }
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
 * FUNZIONAMENTO: Quando da `Start` entro in uno stato salvo `start = pos`,
 * cioè dove inizia il token. Quando chiudo il token, la sua lunghezza è
 * `pos - start`.
 *
 * Il carattere che chiude un token appartiene al token successivo, in
 * quel caso torno in `Start` senza avanzare `pos`, così il carattere viene
 * riletto.
 *
 * Gli stati `Slash`, `BlockCommentStar`, `StringEscape`, `NumberExponent` e
 * `CharEscape` servono a ricordare l'ultimo carattere letto quando da solo
 * non basta a decidere.
 *
 * Le keyword non hanno uno stato: si leggono come identificatori e, quando il
 * token è chiuso, si controlla se il testo è nella lista delle keyword.
 *
 * Regola del "boccone più lungo" (maximal munch): un token continua finché
 * può, quindi `count1` è solo identificatore e `<=` un solo operatore.
 *
 * I commenti e gli spazi vengono saltati senza creare token, ma i '\n'
 * vengono contati anche dentro i commenti per tenere giusto `row`.
 *
 * Il `\0` finale chiude l'eventuale token in corso; se arriva mentre sono
 * dentro una stringa o un commento a blocchi, il file è malformato.
 *
 * MEMORIA: I token non copiano il testo: salvano solo inizio e lunghezza
 * dentro `str`. Quindi `str` deve restare allocata finché si usano i token.
 * Chi chiama la funzione deve poi liberare il vettore con
 * `deleteTokenVector`. */
TokenVector *tokenizer(const char *const str) {
  Lexer lexer = {
      str,
      0, /* `pos` mi indica dove sono arrivato a leggere la stringa */
      1, /* `row` mi indica la riga, inizio a contare da 1 perché la maggior
          * parte degli editor di testo non iniziano a contare da 0 */
      State::Start,
      nullptr,
      createTokenVector(),
      0};

  while (lexer.state != State::End) {
    const char character = lexer.str[lexer.pos];

    switch (lexer.state) {
    case State::End:
      assert(false && "Errore: sono entrato nello stato `State::End`");
      break;
    case State::Start:
      stateStart(&lexer, character);
      break;
    case State::Identifier:
      stateIdentifier(&lexer, character);
      break;
    case State::Number:
      stateNumber(&lexer, character);
      break;
    case State::NumberExponent:
      stateNumberExponent(&lexer, character);
      break;
    case State::Slash:
      stateSlash(&lexer, character);
      break;
    case State::LineComment:
      stateLineComment(&lexer, character);
      break;
    case State::BlockComment:
      stateBlockComment(&lexer, character);
      break;
    case State::BlockCommentStar:
      stateBlockCommentStar(&lexer, character);
      break;
    case State::String:
      stateString(&lexer, character);
      break;
    case State::StringEscape:
      stateStringEscape(&lexer, character);
      break;
    case State::Char:
      stateChar(&lexer, character);
      break;
    case State::CharEscape:
      stateCharEscape(&lexer, character);
      break;
    }
  }
  return lexer.tokens;
}
