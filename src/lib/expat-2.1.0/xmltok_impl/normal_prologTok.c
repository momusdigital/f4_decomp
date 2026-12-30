/*
Copyright (c) 1998, 1999, 2000 Thai Open Source Software Center Ltd
                               and Clark Cooper
Copyright (c) 2001, 2002, 2003, 2004, 2005, 2006 Expat maintainers.

Permission is hereby granted, free of charge, to any person obtaining
a copy of this software and associated documentation files (the
"Software"), to deal in the Software without restriction, including
without limitation the rights to use, copy, modify, merge, publish,
distribute, sublicense, and/or sell copies of the Software, and to
permit persons to whom the Software is furnished to do so, subject to
the following conditions:

The above copyright notice and this permission notice shall be included
in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
*/
#include "f4_common.h"
typedef struct position POSITION;
typedef struct attribute ATTRIBUTE;
struct encoding;
typedef struct encoding ENCODING;

typedef int (*SCANNER)(const ENCODING *,
                               const char *,
                               const char *,
                               const char **);

struct encoding {
  SCANNER scanners[4];
  SCANNER literalScanners[2];
  int (*sameName)(const ENCODING *,
                          const char *,
                          const char *);
  int (*nameMatchesAscii)(const ENCODING *,
                                  const char *,
                                  const char *,
                                  const char *);
  int (*nameLength)(const ENCODING *, const char *);
  const char *(*skipS)(const ENCODING *, const char *);
  int (*getAtts)(const ENCODING *enc,
                         const char *ptr,
                         int attsMax,
                         ATTRIBUTE *atts);
  int (*charRefNumber)(const ENCODING *enc, const char *ptr);
  int (*predefinedEntityName)(const ENCODING *,
                                      const char *,
                                      const char *);
  void (*updatePosition)(const ENCODING *,
                                 const char *ptr,
                                 const char *end,
                                 POSITION *);
  int (*isPublicId)(const ENCODING *enc,
                            const char *ptr,
                            const char *end,
                            const char **badPtr);
  void (*utf8Convert)(const ENCODING *enc,
                              const char **fromP,
                              const char *fromLim,
                              char **toP,
                              const char *toLim);
  void (*utf16Convert)(const ENCODING *enc,
                               const char **fromP,
                               const char *fromLim,
                               unsigned short **toP,
                               const unsigned short *toLim);
  int minBytesPerChar;
  char isUtf8;
  char isUtf16;
};

struct normal_encoding {
  ENCODING enc;
  unsigned char type[256];
  int (*isName2)(const ENCODING *, const char *);
  int (*isName3)(const ENCODING *, const char *);
  int (*isName4)(const ENCODING *, const char *);
  int (*isNmstrt2)(const ENCODING *, const char *);
  int (*isNmstrt3)(const ENCODING *, const char *);
  int (*isNmstrt4)(const ENCODING *, const char *);
  int (*isInvalid2)(const ENCODING *, const char *);
  int (*isInvalid3)(const ENCODING *, const char *);
  int (*isInvalid4)(const ENCODING *, const char *);
};
enum {
  BT_NONXML,
  BT_MALFORM,
  BT_LT,
  BT_AMP,
  BT_RSQB,
  BT_LEAD2,
  BT_LEAD3,
  BT_LEAD4,
  BT_TRAIL,
  BT_CR,
  BT_LF,
  BT_GT,
  BT_QUOT,
  BT_APOS,
  BT_EQUALS,
  BT_QUEST,
  BT_EXCL,
  BT_SOL,
  BT_SEMI,
  BT_NUM,
  BT_LSQB,
  BT_S,
  BT_NMSTRT,
  BT_COLON,
  BT_HEX,
  BT_DIGIT,
  BT_NAME,
  BT_MINUS,
  BT_OTHER, /* known not to be a name or name start character */
  BT_NONASCII, /* might be a name or name start character */
  BT_PERCNT,
  BT_LPAR,
  BT_RPAR,
  BT_AST,
  BT_PLUS,
  BT_COMMA,
  BT_VERBAR
};
#define XML_TOK_NONE -4
#define XML_TOK_PARTIAL_CHAR -2
#define XML_TOK_PARTIAL -1
#define XML_TOK_INVALID 0
#define XML_TOK_PROLOG_S 15
#define XML_TOK_DECL_CLOSE 17
#define XML_TOK_NAME 18
#define XML_TOK_NMTOKEN 19
#define XML_TOK_OR 21
#define XML_TOK_OPEN_PAREN 23
#define XML_TOK_CLOSE_PAREN 24
#define XML_TOK_OPEN_BRACKET 25
#define XML_TOK_CLOSE_BRACKET 26
#define XML_TOK_INSTANCE_START 29
#define XML_TOK_NAME_QUESTION 30
#define XML_TOK_NAME_ASTERISK 31
#define XML_TOK_NAME_PLUS 32
#define XML_TOK_COND_SECT_CLOSE 34
#define XML_TOK_CLOSE_PAREN_QUESTION 35
#define XML_TOK_CLOSE_PAREN_ASTERISK 36
#define XML_TOK_CLOSE_PAREN_PLUS 37
#define XML_TOK_COMMA 38
#define XML_TOK_PREFIXED_NAME 41

int normal_scanLit(int open, const ENCODING *enc,
                const char *ptr, const char *end,
                const char **nextTokPtr); /* normal_scanLit */
int normal_scanDecl(const ENCODING *enc, const char *ptr,
                 const char *end, const char **nextTokPtr); /* normal_scanDecl */
int normal_scanPercent(const ENCODING *enc, const char *ptr, const char *end,
                    const char **nextTokPtr); /* normal_scanPercent */
int normal_scanPoundName(const ENCODING *enc, const char *ptr, const char *end,
                      const char **nextTokPtr); /* normal_scanPoundName */
int normal_scanPi(const ENCODING *enc, const char *ptr,
               const char *end, const char **nextTokPtr); /* normal_scanPi */
/* src: Expat 2.1.0 xmltok_impl.c */
int normal_prologTok(const ENCODING *enc, const char *ptr, const char *end,
                     const char **nextTokPtr) {
  int tok;
  if (ptr == end)
    return XML_TOK_NONE;
  if (1 > 1) {
    size_t n = end - ptr;
    if (n & (1 - 1)) {
      n &= ~(1 - 1);
      if (n == 0)
        return XML_TOK_PARTIAL;
      end = ptr + n;
    }
  }
  switch ((((struct normal_encoding *)(enc))->type[(unsigned char)*(ptr)])) {
  case BT_QUOT:
    return normal_scanLit(BT_QUOT, enc, ptr + 1, end, nextTokPtr);
  case BT_APOS:
    return normal_scanLit(BT_APOS, enc, ptr + 1, end, nextTokPtr);
  case BT_LT: {
    ptr += 1;
    if (ptr == end)
      return XML_TOK_PARTIAL;
    switch ((((struct normal_encoding *)(enc))->type[(unsigned char)*(ptr)])) {
    case BT_EXCL:
      return normal_scanDecl(enc, ptr + 1, end, nextTokPtr);
    case BT_QUEST:
      return normal_scanPi(enc, ptr + 1, end, nextTokPtr);
    case BT_NMSTRT:
    case BT_HEX:
    case BT_NONASCII:
    case BT_LEAD2:
    case BT_LEAD3:
    case BT_LEAD4:
      *nextTokPtr = ptr - 1;
      return XML_TOK_INSTANCE_START;
    }
    *nextTokPtr = ptr;
    return XML_TOK_INVALID;
  }
  case BT_CR:
    if (ptr + 1 == end) {
      *nextTokPtr = end;
      /* indicate that this might be part of a CR/LF pair */
      return -XML_TOK_PROLOG_S;
    }
    /* fall through */
  case BT_S:
  case BT_LF:
    for (;;) {
      ptr += 1;
      if (ptr == end)
        break;
      switch ((((struct normal_encoding *)(enc))->type[(unsigned char)*(ptr)])) {
      case BT_S:
      case BT_LF:
        break;
      case BT_CR:
        /* don't split CR/LF pair */
        if (ptr + 1 != end)
          break;
        /* fall through */
      default:
        *nextTokPtr = ptr;
        return XML_TOK_PROLOG_S;
      }
    }
    *nextTokPtr = ptr;
    return XML_TOK_PROLOG_S;
  case BT_PERCNT:
    return normal_scanPercent(enc, ptr + 1, end, nextTokPtr);
  case BT_COMMA:
    *nextTokPtr = ptr + 1;
    return XML_TOK_COMMA;
  case BT_LSQB:
    *nextTokPtr = ptr + 1;
    return XML_TOK_OPEN_BRACKET;
  case BT_RSQB:
    ptr += 1;
    if (ptr == end)
      return -XML_TOK_CLOSE_BRACKET;
    if ((*(ptr) == ']')) {
      if (ptr + 1 == end)
        return XML_TOK_PARTIAL;
      if ((*(ptr + 1) == '>')) {
        *nextTokPtr = ptr + 2 * 1;
        return XML_TOK_COND_SECT_CLOSE;
      }
    }
    *nextTokPtr = ptr;
    return XML_TOK_CLOSE_BRACKET;
  case BT_LPAR:
    *nextTokPtr = ptr + 1;
    return XML_TOK_OPEN_PAREN;
  case BT_RPAR:
    ptr += 1;
    if (ptr == end)
      return -XML_TOK_CLOSE_PAREN;
    switch ((((struct normal_encoding *)(enc))->type[(unsigned char)*(ptr)])) {
    case BT_AST:
      *nextTokPtr = ptr + 1;
      return XML_TOK_CLOSE_PAREN_ASTERISK;
    case BT_QUEST:
      *nextTokPtr = ptr + 1;
      return XML_TOK_CLOSE_PAREN_QUESTION;
    case BT_PLUS:
      *nextTokPtr = ptr + 1;
      return XML_TOK_CLOSE_PAREN_PLUS;
    case BT_CR:
    case BT_LF:
    case BT_S:
    case BT_GT:
    case BT_COMMA:
    case BT_VERBAR:
    case BT_RPAR:
      *nextTokPtr = ptr;
      return XML_TOK_CLOSE_PAREN;
    }
    *nextTokPtr = ptr;
    return XML_TOK_INVALID;
  case BT_VERBAR:
    *nextTokPtr = ptr + 1;
    return XML_TOK_OR;
  case BT_GT:
    *nextTokPtr = ptr + 1;
    return XML_TOK_DECL_CLOSE;
  case BT_NUM:
    return normal_scanPoundName(enc, ptr + 1, end, nextTokPtr);
  case BT_LEAD2:
    if (end - ptr < 2)
      return XML_TOK_PARTIAL_CHAR;
    if ((((const struct normal_encoding *)(enc))->isNmstrt2(enc, ptr))) {
      ptr += 2;
      tok = XML_TOK_NAME;
      break;
    }
    if ((((const struct normal_encoding *)(enc))->isName2(enc, ptr))) {
      ptr += 2;
      tok = XML_TOK_NMTOKEN;
      break;
    }
    *nextTokPtr = ptr;
    return XML_TOK_INVALID;
  case BT_LEAD3:
    if (end - ptr < 3)
      return XML_TOK_PARTIAL_CHAR;
    if ((((const struct normal_encoding *)(enc))->isNmstrt3(enc, ptr))) {
      ptr += 3;
      tok = XML_TOK_NAME;
      break;
    }
    if ((((const struct normal_encoding *)(enc))->isName3(enc, ptr))) {
      ptr += 3;
      tok = XML_TOK_NMTOKEN;
      break;
    }
    *nextTokPtr = ptr;
    return XML_TOK_INVALID;
  case BT_LEAD4:
    if (end - ptr < 4)
      return XML_TOK_PARTIAL_CHAR;
    if ((((const struct normal_encoding *)(enc))->isNmstrt4(enc, ptr))) {
      ptr += 4;
      tok = XML_TOK_NAME;
      break;
    }
    if ((((const struct normal_encoding *)(enc))->isName4(enc, ptr))) {
      ptr += 4;
      tok = XML_TOK_NMTOKEN;
      break;
    }
    *nextTokPtr = ptr;
    return XML_TOK_INVALID;
  case BT_NMSTRT:
  case BT_HEX:
    tok = XML_TOK_NAME;
    ptr += 1;
    break;
  case BT_DIGIT:
  case BT_NAME:
  case BT_MINUS:
  case BT_COLON:
    tok = XML_TOK_NMTOKEN;
    ptr += 1;
    break;
  case BT_NONASCII:
    if ((0)) {
      ptr += 1;
      tok = XML_TOK_NAME;
      break;
    }
    if ((0)) {
      ptr += 1;
      tok = XML_TOK_NMTOKEN;
      break;
    }
    /* fall through */
  default:
    *nextTokPtr = ptr;
    return XML_TOK_INVALID;
  }
  while (ptr != end) {
    switch ((((struct normal_encoding *)(enc))->type[(unsigned char)*(ptr)])) {
    case BT_NONASCII:
      if (!(0)) {
        *nextTokPtr = ptr;
        return XML_TOK_INVALID;
      }
    case BT_NMSTRT:
    case BT_HEX:
    case BT_DIGIT:
    case BT_NAME:
    case BT_MINUS:
      ptr += 1;
      break;
    case BT_LEAD2:
      if (end - ptr < 2)
        return XML_TOK_PARTIAL_CHAR;
      if (!(((const struct normal_encoding *)(enc))->isName2(enc, ptr))) {
        *nextTokPtr = ptr;
        return XML_TOK_INVALID;
      }
      ptr += 2;
      break;
    case BT_LEAD3:
      if (end - ptr < 3)
        return XML_TOK_PARTIAL_CHAR;
      if (!(((const struct normal_encoding *)(enc))->isName3(enc, ptr))) {
        *nextTokPtr = ptr;
        return XML_TOK_INVALID;
      }
      ptr += 3;
      break;
    case BT_LEAD4:
      if (end - ptr < 4)
        return XML_TOK_PARTIAL_CHAR;
      if (!(((const struct normal_encoding *)(enc))->isName4(enc, ptr))) {
        *nextTokPtr = ptr;
        return XML_TOK_INVALID;
      }
      ptr += 4;
      break;
    case BT_GT:
    case BT_RPAR:
    case BT_COMMA:
    case BT_VERBAR:
    case BT_LSQB:
    case BT_PERCNT:
    case BT_S:
    case BT_CR:
    case BT_LF:
      *nextTokPtr = ptr;
      return tok;
    case BT_COLON:
      ptr += 1;
      switch (tok) {
      case XML_TOK_NAME:
        if (ptr == end)
          return XML_TOK_PARTIAL;
        tok = XML_TOK_PREFIXED_NAME;
        switch ((((struct normal_encoding *)(enc))->type[(unsigned char)*(ptr)])) {
        case BT_NONASCII:
          if (!(0)) {
            *nextTokPtr = ptr;
            return XML_TOK_INVALID;
          }
        case BT_NMSTRT:
        case BT_HEX:
        case BT_DIGIT:
        case BT_NAME:
        case BT_MINUS:
          ptr += 1;
          break;
        case BT_LEAD2:
          if (end - ptr < 2)
            return XML_TOK_PARTIAL_CHAR;
          if (!(((const struct normal_encoding *)(enc))->isName2(enc, ptr))) {
            *nextTokPtr = ptr;
            return XML_TOK_INVALID;
          }
          ptr += 2;
          break;
        case BT_LEAD3:
          if (end - ptr < 3)
            return XML_TOK_PARTIAL_CHAR;
          if (!(((const struct normal_encoding *)(enc))->isName3(enc, ptr))) {
            *nextTokPtr = ptr;
            return XML_TOK_INVALID;
          }
          ptr += 3;
          break;
        case BT_LEAD4:
          if (end - ptr < 4)
            return XML_TOK_PARTIAL_CHAR;
          if (!(((const struct normal_encoding *)(enc))->isName4(enc, ptr))) {
            *nextTokPtr = ptr;
            return XML_TOK_INVALID;
          }
          ptr += 4;
          break;
        default:
          tok = XML_TOK_NMTOKEN;
          break;
        }
        break;
      case XML_TOK_PREFIXED_NAME:
        tok = XML_TOK_NMTOKEN;
        break;
      }
      break;
    case BT_PLUS:
      if (tok == XML_TOK_NMTOKEN) {
        *nextTokPtr = ptr;
        return XML_TOK_INVALID;
      }
      *nextTokPtr = ptr + 1;
      return XML_TOK_NAME_PLUS;
    case BT_AST:
      if (tok == XML_TOK_NMTOKEN) {
        *nextTokPtr = ptr;
        return XML_TOK_INVALID;
      }
      *nextTokPtr = ptr + 1;
      return XML_TOK_NAME_ASTERISK;
    case BT_QUEST:
      if (tok == XML_TOK_NMTOKEN) {
        *nextTokPtr = ptr;
        return XML_TOK_INVALID;
      }
      *nextTokPtr = ptr + 1;
      return XML_TOK_NAME_QUESTION;
    default:
      *nextTokPtr = ptr;
      return XML_TOK_INVALID;
    }
  }
  return -tok;
}
