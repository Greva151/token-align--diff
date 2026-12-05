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

#include <cassert>
#include <fstream>
#include <iomanip> /* per la stampa della tabella */
#include <iostream>

/* padding per la stampa della tabella */
const int CELL_WIDTH = 6;
/* dimensione iniziale del TokenVector */
const int INITIAL_CAPACITY = 16;
/* padding per la stampa del numero di riga del token */
const int ROW_WIDTH = 6;
/* padding per la stampa del tipo di token */
const int TOKEN_TYPE_WIDTH = 12;

/* costanti per la stampa colorata */
const char *const COLOR_RED = "\033[31m";
const char *const COLOR_GREEN = "\033[32m";
const char *const COLOR_YELLOW = "\033[33m";
const char *const COLOR_RESET = "\033[0m";

/* sceglie se si stampano i token che hanno un MATCHES o meno */
const bool SHOW_MATCHES = true;

////////////////////////////////////////////////////////
/// Funzioni ausiliarie
////////////////////////////////////////////////////////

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

////////////////////////////////////////////////////////
/// Definizione della struttura dati per l'automa
/// a stati finiti
////////////////////////////////////////////////////////

enum class State : char {
  Start,          /* sono tra due token */
  Identifier,     /* sto leggendo un nome o una keyword */
  Number,         /* sto leggendo un numero */
  NumberExponent, /* sto leggendo un numero e ho appena letto `e`-`E`-`p`-`P` */
  Slash,          /* ho appena letto `/`: può essere una divisione, un `//` o un
                   *  `/asterisco` */
  LineComment,    /* sono dentro `// ...` */
  BlockComment,   /* sono dentro `/asterisco ... asterisco/` */
  BlockCommentStar, /* dentro `/asterisco asterisco/`, ho appena letto `*` */
  String,           /* sono dentro `"..."` */
  StringEscape,     /* dentro una stringa, ho appena letto `\`*/
  Char,             /* sono dentro 'a' */
  CharEscape
};

////////////////////////////////////////////////////////
/// Definizione della struttura dati per i Token
////////////////////////////////////////////////////////

enum class TokenType : char {
  Keyword,
  Identifier,
  Operator,
  Number,
  Punctuation,
  String,
  Char
};

/* non faccio una copia dei caratteri letti ma mi salvo dove inizia il mio token
 * e quanto è lungo */
struct Token {
  int start;
  int length;
  TokenType type;
  int row;
};

const char *const KEYWORDS[] = {
    "alignas",       "alignof",     "and",
    "and_eq",        "asm",         "auto",
    "bitand",        "bitor",       "bool",
    "break",         "case",        "catch",
    "char",          "char8_t",     "char16_t",
    "char32_t",      "class",       "compl",
    "concept",       "const",       "consteval",
    "constexpr",     "constinit",   "const_cast",
    "continue",      "co_await",    "co_return",
    "co_yield",      "decltype",    "default",
    "delete",        "do",          "double",
    "dynamic_cast",  "else",        "enum",
    "explicit",      "export",      "extern",
    "false",         "float",       "for",
    "friend",        "goto",        "if",
    "inline",        "int",         "long",
    "mutable",       "namespace",   "new",
    "noexcept",      "not",         "not_eq",
    "nullptr",       "operator",    "or",
    "or_eq",         "private",     "protected",
    "public",        "register",    "reinterpret_cast",
    "requires",      "return",      "short",
    "signed",        "sizeof",      "static",
    "static_assert", "static_cast", "struct",
    "switch",        "template",    "this",
    "thread_local",  "throw",       "true",
    "try",           "typedef",     "typeid",
    "typename",      "union",       "unsigned",
    "using",         "virtual",     "void",
    "volatile",      "wchar_t",     "while",
    "xor",           "xor_eq"};

/* byte totali diviso i byte di un elemento, `sizeof()` funziona perché
 * `keyword` è globale */
const int KEYWORD_COUNT = sizeof(KEYWORDS) / sizeof(KEYWORDS[0]);

/* le posizioni non sono casuali, prima gli operatori da `3` cifre poi
 * decrescendo questo perché se facessimo il contrario non verrebbero mai
 * controllati gli operatori con più di un carattere */
const char *const OPERATORS[] = {
    "<<=", ">>=", "<=>", "->*", "...", "::", "->", ".*", "++", "--",
    "<<",  ">>",  "<=",  ">=",  "==",  "!=", "&&", "||", "+=", "-=",
    "*=",  "%=",  "&=",  "|=",  "^=",  "+",  "-",  "*",  "%",  "&",
    "|",   "^",   "~",   "!",   "=",   "<",  ">",  ".",  ":",  "?"};

/* mi dice il numero di operatori */
const int OPERATOR_COUNT = sizeof(OPERATORS) / sizeof(OPERATORS[0]);

////////////////////////////////////////////////////////
/// Funzioni e strutture dati per l'automa a
/// stati finiti
////////////////////////////////////////////////////////

struct TokenVector {
  Token **tokens;
  int count;
  int capacity;
};

TokenVector *createTokenVector(const int capacity = INITIAL_CAPACITY) {
  /* nel caso in cui a venga chiamata la funzione con `capacity = 0` */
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

/* crea il token e gli assegna il proprio stato */
Token *openToken(const int start, const int row, const TokenType type) {
  Token *token = new Token;
  token->start = start;
  token->row = row;
  token->type = type;
  return token;
}

/* controlla se in `text`, a partire dalla posizione `start`, ci sono i primi
 * `length` caratteri di `pattern`.
 * Non legge mai oltre la fine di `test`: si ferma al primo carattere diverso,
 * e il `\0` finale di `text` è diverso da qualsiasi carattere di `pattern`. */
bool matchesAt(const char *const text, const char *const pattern,
               const int start, const int length) {
  int j;
  for (j = 0; j < length; ++j)
    if (text[start + j] != pattern[j])
      break;
  return j == length;
}

/* devo passare la dimensione del token perché essa viene impostata dalla
 * funzione `closeToken` che viene chiamata dopo questa funzione */
bool isKeyword(const char *const str, const int start, const int tokenLength) {
  for (int i = 0; i < KEYWORD_COUNT; ++i) {
    /* se la dimensione non è uguale non controllo neanche */
    if (stringLength(KEYWORDS[i]) != tokenLength)
      continue;

    if (matchesAt(str, KEYWORDS[i], start, tokenLength))
      return true;
  }

  return false;
}

/* controlla se il carattere che sto controllando è un operatore */
int operatorLengthAt(const char *const str, const int start) {
  for (int i = 0; i < OPERATOR_COUNT; ++i) {
    int operatorLength = stringLength(OPERATORS[i]);

    if (matchesAt(str, OPERATORS[i], start, operatorLength))
      return operatorLength;
  }
  return 0;
}

/* TOKENIZER: Trasfroma il testo del file in una sequenza di token.
 * Bisogna capire, carattere per carattere, che cosa si sta leggendo.
 * Per questo la funzione è un automa a stati finiti deterministico (DFA):
 *    - `state` dice in che situazione mi trovo
 *    - leggo un carattere alla volta, senza mai tornare indietro
 *    - per ogni coppia (stato, carattere) c'è una sola mossa possibile:
 *      restare nello stato, passare a un altro stato, oppure chiudere
 *      il token.
 *
 * FUNZIONAMENTO: Quando da `Start` entro in uno stato salvo `start = pos`, cioè
 * dove inizia il token. Quando chiudo la posizione è `pos - start`.
 *
 * Il carrattere che chiude un token appartiene al token successivo, in
 * quel caso torno in `Start` senza avanzare `pos`, così il carattere viene
 * riletto.
 *
 * Gli stati `Slash`, `BlockCommentStart` e `StringEscape` servono a ricordare
 * l'ultimo carattere letto quando da solo non basta a decidere.
 *
 * Le keyword non hanno uno stato: si leggono come identificatori e, quando il
 * token è chiuso, si controlla se il testo è nella lista delle keyword.
 *
 * Regola del "boccone più lungo" (maximal munch): un token continua finché
 * può, quindi `count1` è solo identificatore e `<=` un solo operatore.
 *
 * I commenti e gli spazi vengono saltati senza creare token, mai i '\n' vengono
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
      /* inizia per una lettere o un trattino basso */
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
      /* ultimo caso Operator or Punctuation */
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

const char *tokenTypeToString(const TokenType type) {
  switch (type) {
  case TokenType::Identifier:
    return "Identifier";
  case TokenType::Keyword:
    return "Keyword";
  case TokenType::Number:
    return "Number";
  case TokenType::Operator:
    return "Operator";
  case TokenType::Punctuation:
    return "Punctuation";
  case TokenType::String:
    return "String";
  case TokenType::Char:
    return "Char";
  }
  /* situazione in cui il programma non si deve trovare */
  assert(false);
  return "?";
}

void printTokens(const TokenVector *const vector, const char *const str) {
  for (int i = 0; i < vector->count; ++i) {
    const Token *const token = vector->tokens[i];
    /* std::setw(12) perché `Punctuation` è lunga 11
     * std::left serve per allineare il testo a sinistra */
    std::cout << std::setw(ROW_WIDTH) << token->row << std::left << " "
              << std::setw(TOKEN_TYPE_WIDTH) << tokenTypeToString(token->type)
              << " | ";

    for (int j = 0; j < token->length; ++j)
      std::cout << str[token->start + j];

    std::cout << " |" << std::endl << std::right;
  }
}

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
/// Definizione della struttura dati Needleman–Wunsch
////////////////////////////////////////////////////////

enum class Move : char { None, Match, Substitute, Delete, Insert };

/* soglia = 2 x GAP_PENALTY: i punteggi sopra la soglia sono mismatch tollerati,
 * quelli sotto sono divieti */
const int BRACE_MATCH_SCORE = +8;
const int MATCH_SCORE = +4;
const int RENAME_SCORE = 0;
const int VALUE_CHANGE_SCORE = -1;
const int KEYWORD_CHANGE_SCORE = -2;
const int SYMBOL_CHANGE_SCORE = -3;
const int GAP_PENALTY = -2;
const int FORBIDDEN_SCORE = -8;

struct AlignmentTable {
  int **score;
  Move **move;
  int rows; /* dimensione prima stringa + 1 */
  int cols; /* dimensione seconda stringa + 1 */
};

struct Action {
  Move move;
  Token *token1;
  Token *token2;
};

/////////////////////////////////////////////////////////////
/// Implementazione Needleman–Wunsch algorithm per stringhe
/////////////////////////////////////////////////////////////

void printTableHeader(const AlignmentTable *const table,
                      const char *const str) {
  std::cout << std::endl;
  /* la ε occupa 2 byte ma 1 sola colonna a schermo */
  std::cout << std::setw(CELL_WIDTH * 2 + 1) << "ε";

  for (int j = 0; j < table->cols - 1; ++j)
    std::cout << std::setw(CELL_WIDTH) << str[j];
  std::cout << std::endl;
}

void printRowLabel(const int row, const char *str) {
  if (row == 0)
    std::cout << std::setw(CELL_WIDTH + 1) << "ε";
  else
    std::cout << std::setw(CELL_WIDTH) << str[row - 1];
}

void printScoreTable(const AlignmentTable *const table, const char *const str1,
                     const char *const str2) {
  std::cout << std::showpos; /* mostra i segni dei numeri */

  printTableHeader(table, str2);

  for (int i = 0; i < table->rows; ++i) {
    printRowLabel(i, str1);
    for (int j = 0; j < table->cols; ++j)
      std::cout << std::setw(CELL_WIDTH) << table->score[i][j];
    std::cout << std::endl;
  }

  /* smette di mostrare il segno di tutti i numeri */
  std::cout << std::noshowpos;
}

/* serve per la stampa della tabella */
char moveToChar(const Move move) {
  switch (move) {
  case Move::Match:
    return 'M';
  case Move::Substitute:
    return 'S';
  case Move::Delete:
    return 'D';
  case Move::Insert:
    return 'I';
  case Move::None:
    return '-';
  }
  /* caso in cui non dovremmo mai trovarci */
  assert(false);
  return '?';
}

/* Due azioni stanno sullo stesso gruppo se:
 *   1. hanno la stessa mossa
 *   2. se c'è token1, le righe di token1 sono uguali
 *   3. se c'è token2, le righe di token2 sono uguali */
bool sameGroup(const Action *const a1, const Action *const a2) {
  if (a1->move != a2->move)
    return false;

  bool oldEqual = (a1->token1 == nullptr) || (a1->token1->row && a2->token1->row);
  bool newEqual = (a2->token2 == nullptr) || (a1->token2->row && a2->token2->row);

  return oldEqual && newEqual;
}

void printGroup(const char *const str, const int start, const int end) {
  for (int i = start; i < end; ++i)
    std::cout << str[i];
}

void printToken(const Token *const token, const char *const str) {
  for (int i = token->start; i < token->start + token->length; ++i)
    std::cout << str[i];
}

void printActionPrefix(const char symbol, const Token *const token1,
                       const Token *const token2) {
  std::cout << symbol << " " << std::left;

  if (token1 != nullptr)
    std::cout << std::setw(ROW_WIDTH) << token1->row;
  else
    std::cout << std::setw(ROW_WIDTH) << "";

  if (token2 != nullptr)
    std::cout << std::setw(ROW_WIDTH) << token2->row;
  else
    std::cout << std::setw(ROW_WIDTH) << "";

  std::cout << " " << std::right;
}

void printActions(const Action *const actions, const int actionsLength,
                  const char *const str1, const char *const str2) {
  int i = 0;
  int j = 0;
  while(i < actionsLength) {
    j = i;

    while(j < actionsLength && sameGroup(&actions[i], &actions[j])) {
      ++j;
    }

    int start;
    int end;

    switch (actions[i].move) {
    case Move::Match:
      if (!SHOW_MATCHES)
        break;
      printActionPrefix('=', actions[i].token1, actions[i].token2);
      start = actions[i].token1->start;
      end = actions[j - 1].token1->start + actions[j - 1].token1->length;
      printGroup(str1, start, end);
      std::cout << std::endl;
      break;
    case Move::Substitute:
      std::cout << COLOR_YELLOW;
      printActionPrefix('~', actions[i].token1, actions[i].token2);
      start = actions[i].token1->start;
      end = actions[j - 1].token1->start + actions[j - 1].token1->length;
      printGroup(str1, start, end);
      std::cout << " ---> ";
      start = actions[i].token2->start;
      end = actions[j - 1].token2->start + actions[j - 1].token2->length;
      printGroup(str2, start, end);
      std::cout << std::endl;
      break;
    case Move::Delete:
      std::cout << COLOR_RED;
      printActionPrefix('-', actions[i].token1, actions[i].token2);
      start = actions[i].token1->start;
      end = actions[j - 1].token1->start + actions[j - 1].token1->length;
      printGroup(str1, start, end);
      std::cout << std::endl;
      break;
    case Move::Insert:
      std::cout << COLOR_GREEN;
      printActionPrefix('+', actions[i].token1, actions[i].token2);
      start = actions[i].token2->start;
      end = actions[j - 1].token2->start + actions[j - 1].token2->length;
      printGroup(str2, start, end);
      std::cout << std::endl;
      break;
    case Move::None:
      assert(false);
      break;
    }
    i = j;
    std::cout << COLOR_RESET;
  }
}

/* da cambiare con la nuova versione dei token */
void printMoveTable(const AlignmentTable *const table, const char *str1,
                    const char *str2) {
  printTableHeader(table, str2);
  for (int i = 0; i < table->rows; ++i) {
    printRowLabel(i, str1);
    for (int j = 0; j < table->cols; ++j)
      std::cout << std::setw(CELL_WIDTH) << moveToChar(table->move[i][j]);
    std::cout << std::endl;
  }
}

AlignmentTable *createAlignmentTable(const int rows, const int cols) {
  AlignmentTable *table = new AlignmentTable;

  table->rows = rows + 1;
  table->cols = cols + 1;

  table->score = new int *[table->rows];
  for (int i = 0; i < table->rows; ++i)
    table->score[i] = new int[table->cols](); /* inizializzo tutto a 0 */

  table->move = new Move *[table->rows];
  for (int i = 0; i < table->rows; ++i)
    /* potrei anche non inizializzare tutto a 0 in questo caso */
    table->move[i] = new Move[table->cols]();

  return table;
}

void deleteAlignmentTable(AlignmentTable *const table) {
  for (int i = 0; i < table->rows; ++i)
    delete[] table->score[i];
  delete[] table->score;

  for (int i = 0; i < table->rows; ++i)
    delete[] table->move[i];
  delete[] table->move;

  delete table;
}

bool sameText(const Token *const t1, const Token *const t2,
              const char *const str1, const char *const str2) {
  return t1->length == t2->length &&
         matchesAt(str1, str2 + t2->start, t1->start, t1->length);
}

int score(const Token *const t1, const Token *const t2, const char *const str1,
          const char *const str2) {
  /* se almeno una delle due è `{` o `}` posso controllarlo così perché nessun
   * altro token inizia con la graffa */
  if (isBrace(str1[t1->start]) || isBrace(str2[t2->start]))
    return sameText(t1, t2, str1, str2) ? BRACE_MATCH_SCORE : FORBIDDEN_SCORE;
  /* se hanno tipi diversi */
  if (t1->type != t2->type)
    return FORBIDDEN_SCORE;
  /* controllo il testo */
  if (sameText(t1, t2, str1, str2))
    return MATCH_SCORE;
  /* in base al tipo se si è modificata la stringa */
  switch (t1->type) {
  case TokenType::Identifier:
    return RENAME_SCORE;
  case TokenType::Number:
  case TokenType::String:
  case TokenType::Char:
    return VALUE_CHANGE_SCORE;
  case TokenType::Keyword:
    return KEYWORD_CHANGE_SCORE;
  case TokenType::Operator:
  case TokenType::Punctuation:
    return SYMBOL_CHANGE_SCORE;
  }
  assert(false);
  return FORBIDDEN_SCORE;
}

/* inizializzo i bordi della tabella per l'allineamento globale */
void initBorders(AlignmentTable *const table) {
  for (int i = 0; i < table->rows; ++i)
    table->score[i][0] = i * GAP_PENALTY;
  for (int j = 0; j < table->cols; ++j)
    table->score[0][j] = j * GAP_PENALTY;

  for (int i = 1; i < table->rows; ++i)
    table->move[i][0] = Move::Delete;
  for (int j = 1; j < table->cols; ++j)
    table->move[0][j] = Move::Insert;

  table->move[0][0] = Move::None;
}

void reverseActions(Action *const actions, const int length) {
  int i = 0;
  int j = length - 1;

  while (i < j) {
    Action tmp = actions[j];
    actions[j] = actions[i];
    actions[i] = tmp;
    ++i;
    --j;
  }
}

void fillAction(Action *const actions, const int length, const Move move,
                Token *const token1, Token *const token2) {
  actions[length].move = move;
  actions[length].token1 = token1;
  actions[length].token2 = token2;
}

Action *backtrack(const AlignmentTable *const table,
                  const TokenVector *const vector1,
                  const TokenVector *const vector2, int &length) {
  int i = table->rows - 1;
  int j = table->cols - 1;
  length = 0;

  /* il caso peggiore è quando ogni token del primo file viene cancellato e ogni
   * token del secondo inserito: un'azione per token quindi `rows + cols` */
  Action *const actions = new Action[i + j];

  /* continuo fino a quando non sono in (0, 0) */
  while (table->move[i][j] != Move::None) {
    switch (table->move[i][j]) {
    case Move::Match:
      fillAction(actions, length, Move::Match, vector1->tokens[i - 1],
                 vector2->tokens[j - 1]);
      --i;
      --j;
      break;
    case Move::Substitute:
      fillAction(actions, length, Move::Substitute, vector1->tokens[i - 1],
                 vector2->tokens[j - 1]);
      --i;
      --j;
      break;
    case Move::Delete:
      fillAction(actions, length, Move::Delete, vector1->tokens[i - 1],
                 nullptr);
      --i;
      break;
    case Move::Insert:
      fillAction(actions, length, Move::Insert, nullptr,
                 vector2->tokens[j - 1]);
      --j;
      break;
    /* Impossibile: il ciclo si ferma quando la mossa è None, aggiungo
     * l'assert proprio per evitare che se per un bug ci dovessi
     * arrivare, il programma si ferma subito */
    case Move::None:
      assert(false);
      break;
    }
    ++length;
  }

  reverseActions(actions, length);

  return actions;
}

void fillTable(AlignmentTable *const table, const TokenVector *const vector1,
               const TokenVector *const vector2, const char *const str1,
               const char *const str2) {
  /* in caso di pareggio vince la diagonale, poi sopra, poi sinistra (si
   * cambia solo con > stretto)*/
  for (int i = 1; i < table->rows; ++i) {
    const Token *const t1 = vector1->tokens[i - 1];
    for (int j = 1; j < table->cols; ++j) {
      const Token *const t2 = vector2->tokens[j - 1];
      bool isMatch = sameText(t1, t2, str1, str2);

      int diagonal = table->score[i - 1][j - 1] + score(t1, t2, str1, str2);
      int up = table->score[i - 1][j] + GAP_PENALTY;
      int left = table->score[i][j - 1] + GAP_PENALTY;

      int best = diagonal;
      Move bestMove = isMatch ? Move::Match : Move::Substitute;

      if (up > best) {
        best = up;
        bestMove = Move::Delete;
      }

      if (left > best) {
        best = left;
        bestMove = Move::Insert;
      }

      table->score[i][j] = best;
      table->move[i][j] = bestMove;
    }
  }
}

void needlemanWunsch(const TokenVector *const vector1,
                     const TokenVector *const vector2, const char *const str1,
                     const char *const str2) {
  const int size1 = vector1->count;
  const int size2 = vector2->count;

  AlignmentTable *table = createAlignmentTable(size1, size2);

  initBorders(table);

  fillTable(table, vector1, vector2, str1, str2);

  // printScoreTable(table, str1, str2);
  // printMoveTable(table, str1, str2);

  int actionsLength = 0;
  const Action *const actions =
      backtrack(table, vector1, vector2, actionsLength);

  printActions(actions, actionsLength, str1, str2);

  delete[] actions;
  deleteAlignmentTable(table);
}

////////////////////////////////////////////////////////
/// MAIN
////////////////////////////////////////////////////////

int main(int argc, char **argv) {
  if (argc != 3) {
    std::cerr << "Errore: mancano dei parametri '" << argv[0]
              << " nome1.txt nome2.txt'" << std::endl;
    return 1;
  }

  int length1;
  char *str1 = openAndReadFile(argv[1], length1);
  if (str1 == nullptr)
    return 1;

  int length2;
  char *str2 = openAndReadFile(argv[2], length2);
  if (str2 == nullptr) {
    delete[] str1;
    return 1;
  }

  TokenVector *vector1 = tokenizer(str1);
  TokenVector *vector2 = tokenizer(str2);
  // printTokens(vector1, str1);
  // printTokens(vector2, str2);

  needlemanWunsch(vector1, vector2, str1, str2);

  deleteTokenVector(vector1);
  deleteTokenVector(vector2);
  delete[] str1;
  delete[] str2;

  return 0;
}
