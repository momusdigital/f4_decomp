/* src: expat 2.1.0 lib/xmlrole.h and lib/xmltok.h (names, enumerators and layout) */
#define XML_TOK_PROLOG_S 15
#define XML_TOK_DECL_CLOSE 17
#define XML_TOK_NAME 18
#define XML_TOK_NMTOKEN 19
#define XML_TOK_OR 21
#define XML_TOK_PERCENT 22
#define XML_TOK_OPEN_PAREN 23
#define XML_TOK_CLOSE_PAREN 24
#define XML_TOK_OPEN_BRACKET 25
#define XML_TOK_LITERAL 27
#define XML_TOK_CLOSE_PAREN_ASTERISK 36
#define XML_TOK_PREFIXED_NAME 41

enum {
  XML_ROLE_DOCTYPE_NONE = 3,
  XML_ROLE_DOCTYPE_NAME = 4,
  XML_ROLE_DOCTYPE_INTERNAL_SUBSET = 7,
  XML_ROLE_DOCTYPE_CLOSE = 8,
  XML_ROLE_GENERAL_ENTITY_NAME = 9,
  XML_ROLE_PARAM_ENTITY_NAME = 10,
  XML_ROLE_ENTITY_NONE = 11,
  XML_ROLE_ENTITY_PUBLIC_ID = 14,
  XML_ROLE_NOTATION_NONE = 17,
  XML_ROLE_NOTATION_NAME = 18,
  XML_ROLE_NOTATION_PUBLIC_ID = 21,
  XML_ROLE_ATTRIBUTE_NAME = 22,
  XML_ROLE_ATTRIBUTE_ENUM_VALUE = 31,
  XML_ROLE_ATTRIBUTE_NOTATION_VALUE = 32,
  XML_ROLE_ATTLIST_NONE = 33,
  XML_ROLE_ATTLIST_ELEMENT_NAME = 34,
  XML_ROLE_ELEMENT_NONE = 39,
  XML_ROLE_ELEMENT_NAME = 40,
  XML_ROLE_GROUP_CLOSE = 45,
  XML_ROLE_GROUP_CLOSE_REP = 46,
  XML_ROLE_CONTENT_ELEMENT = 51
};

struct encoding;
struct prolog_state;
typedef int PROLOG_HANDLER(struct prolog_state *state, int tok, const char *ptr, const char *end, const struct encoding *enc);

typedef struct prolog_state {
  PROLOG_HANDLER *handler;
  unsigned level;
  int role_none;
  unsigned includeLevel;
  int documentEntity;
} PROLOG_STATE;

int xmlrole_common(PROLOG_STATE *state, int tok); /* common */
int declClose(PROLOG_STATE *state, int tok, const char *ptr, const char *end, const struct encoding *enc);
int element4(PROLOG_STATE *state, int tok, const char *ptr, const char *end, const struct encoding *enc); /* element4 */

/* src: expat 2.1.0 lib/xmlrole.c */
int element3(PROLOG_STATE *state, int tok, const char *ptr, const char *end, const struct encoding *enc)
{
  switch (tok) {
  case XML_TOK_PROLOG_S:
    return XML_ROLE_ELEMENT_NONE;
  case XML_TOK_CLOSE_PAREN:
    state->handler = declClose;
    state->role_none = XML_ROLE_ELEMENT_NONE;
    return XML_ROLE_GROUP_CLOSE;
  case XML_TOK_CLOSE_PAREN_ASTERISK:
    state->handler = declClose;
    state->role_none = XML_ROLE_ELEMENT_NONE;
    return XML_ROLE_GROUP_CLOSE_REP;
  case XML_TOK_OR:
    state->handler = element4;
    return XML_ROLE_ELEMENT_NONE;
  }
  return xmlrole_common(state, tok);
}
