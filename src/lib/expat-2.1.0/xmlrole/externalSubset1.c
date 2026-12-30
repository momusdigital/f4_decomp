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

enum {
    XML_ROLE_NONE = 0,
    XML_TOK_CLOSE_BRACKET = 26,
    XML_TOK_COND_SECT_CLOSE = 34,
    XML_TOK_COND_SECT_OPEN = 33,
    XML_TOK_NONE = -4,
    XML_TOK_PROLOG_S = 15
};

int condSect0(PROLOG_STATE *state, int tok, const char *ptr, const char *end, const struct encoding *enc);  /* condSect0 */
int xmlrole_common(PROLOG_STATE *state, int tok);  /* common */
int internalSubset(PROLOG_STATE *state, int tok, const char *ptr, const char *end, const struct encoding *enc);  /* internalSubset */

/* src: Expat 2.1.0 xmlrole.c */
int externalSubset1(PROLOG_STATE *state,
                int tok,
                const char *ptr,
                const char *end,
                const struct encoding *enc)
{
  switch (tok) {
  case XML_TOK_COND_SECT_OPEN:
    state->handler = condSect0;
    return XML_ROLE_NONE;
  case XML_TOK_COND_SECT_CLOSE:
    if (state->includeLevel == 0)
      break;
    state->includeLevel -= 1;
    return XML_ROLE_NONE;
  case XML_TOK_PROLOG_S:
    return XML_ROLE_NONE;
  case XML_TOK_CLOSE_BRACKET:
    break;
  case XML_TOK_NONE:
    if (state->includeLevel)
      break;
    return XML_ROLE_NONE;
  default:
    return internalSubset(state, tok, ptr, end, enc);
  }
  return xmlrole_common(state, tok);
}
