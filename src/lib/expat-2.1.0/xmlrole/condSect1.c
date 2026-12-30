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

enum { XML_ROLE_NONE = 0 };
enum { XML_TOK_PROLOG_S = 15, XML_TOK_OPEN_BRACKET = 25 };

int externalSubset1(PROLOG_STATE *state, int tok, const char *ptr, const char *end,
                  const struct encoding *enc);        /* externalSubset1 */
int xmlrole_common(PROLOG_STATE *state, int tok);      /* common */

/* src: Expat 2.1.0 lib/xmlrole.c, condSect1 (XML_DTD build) */
int condSect1(PROLOG_STATE *state, int tok, const char *ptr, const char *end,
              const struct encoding *enc)
{
    switch (tok) {
    case XML_TOK_PROLOG_S:
        return XML_ROLE_NONE;
    case XML_TOK_OPEN_BRACKET:
        state->handler = externalSubset1;
        state->includeLevel += 1;
        return XML_ROLE_NONE;
    }
    return xmlrole_common(state, tok);
}

