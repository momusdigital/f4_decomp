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

struct encoding;
struct prolog_state;

typedef int (*PrologHandler)(struct prolog_state *state,
                             int tok,
                             const char *ptr,
                             const char *end,
                             const struct encoding *enc);

typedef struct prolog_state {
    PrologHandler handler;
    unsigned level;
    int role_none;
    unsigned includeLevel;
    int documentEntity;
    int inEntityValue;
} PROLOG_STATE;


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

enum {
    XML_ROLE_ATTLIST_NONE = 33,
    XML_ROLE_COMMENT = 56,
    XML_ROLE_DOCTYPE_NONE = 3,
    XML_ROLE_ELEMENT_NONE = 39,
    XML_ROLE_ENTITY_NONE = 11,
    XML_ROLE_NONE = 0,
    XML_ROLE_NOTATION_NONE = 17,
    XML_ROLE_PARAM_ENTITY_REF = 60,
    XML_ROLE_PI = 55,
    XML_TOK_CLOSE_BRACKET = 26,
    XML_TOK_COMMENT = 13,
    XML_TOK_DECL_OPEN = 16,
    XML_TOK_NONE = -4,
    XML_TOK_PARAM_ENTITY_REF = 28,
    XML_TOK_PI = 11,
    XML_TOK_PROLOG_S = 15
};

int doctype5(PROLOG_STATE *state, int tok, const char *ptr, const char *end, const struct encoding *enc);  /* doctype5 */
int xmlrole_common(PROLOG_STATE *state, int tok);  /* common */
int entity0(PROLOG_STATE *state, int tok, const char *ptr, const char *end, const struct encoding *enc);  /* entity0 */
int attlist0(PROLOG_STATE *state, int tok, const char *ptr, const char *end, const struct encoding *enc);  /* attlist0 */
int element0(PROLOG_STATE *state, int tok, const char *ptr, const char *end, const struct encoding *enc);  /* element0 */
int notation0(PROLOG_STATE *state, int tok, const char *ptr, const char *end, const struct encoding *enc);  /* notation0 */

/* src: Expat 2.1.0 xmlrole.c */
int internalSubset(PROLOG_STATE *state,
               int tok,
               const char *ptr,
               const char *end,
               const struct encoding *enc)
{
  switch (tok) {
  case XML_TOK_PROLOG_S:
    return XML_ROLE_NONE;
  case XML_TOK_DECL_OPEN:
    if (enc->nameMatchesAscii(enc,
                            ptr + 2 * enc->minBytesPerChar,
                            end,
                            "ENTITY")) {
      state->handler = entity0;
      return XML_ROLE_ENTITY_NONE;
    }
    if (enc->nameMatchesAscii(enc,
                            ptr + 2 * enc->minBytesPerChar,
                            end,
                            "ATTLIST")) {
      state->handler = attlist0;
      return XML_ROLE_ATTLIST_NONE;
    }
    if (enc->nameMatchesAscii(enc,
                            ptr + 2 * enc->minBytesPerChar,
                            end,
                            "ELEMENT")) {
      state->handler = element0;
      return XML_ROLE_ELEMENT_NONE;
    }
    if (enc->nameMatchesAscii(enc,
                            ptr + 2 * enc->minBytesPerChar,
                            end,
                            "NOTATION")) {
      state->handler = notation0;
      return XML_ROLE_NOTATION_NONE;
    }
    break;
  case XML_TOK_PI:
    return XML_ROLE_PI;
  case XML_TOK_COMMENT:
    return XML_ROLE_COMMENT;
  case XML_TOK_PARAM_ENTITY_REF:
    return XML_ROLE_PARAM_ENTITY_REF;
  case XML_TOK_CLOSE_BRACKET:
    state->handler = doctype5;
    return XML_ROLE_DOCTYPE_NONE;
  case XML_TOK_NONE:
    return XML_ROLE_NONE;
  }
  return xmlrole_common(state, tok);
}
