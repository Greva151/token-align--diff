#ifndef __STATE_H
#define __STATE_H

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
  CharEscape        /* dentro un char, ho appena letto un `\` */
};

#endif /* __STATE_H */
