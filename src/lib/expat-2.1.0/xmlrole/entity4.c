struct encoding;
typedef struct encoding ENCODING;

// tokens of the prolog tokenizer (xmltok.h)
enum
{
    XML_TOK_PROLOG_S = 15,
    XML_TOK_LITERAL = 27
};

// roles reported to the parser (xmlrole.h)
enum
{
    XML_ROLE_ENTITY_NONE = 11,
    XML_ROLE_ENTITY_SYSTEM_ID = 13
};

typedef struct prolog_state
{
    int (*handler)(struct prolog_state* state, int tok, const char* ptr, const char* end, const ENCODING* enc);
    unsigned level;
    int role_none;
    unsigned includeLevel;
    int documentEntity;
    int inEntityValue;
} PROLOG_STATE;

int entity5(PROLOG_STATE* state, int tok, const char* ptr, const char* end, const ENCODING* enc);
int xmlrole_common(PROLOG_STATE* state, int tok);   // expat "common": the token is not allowed here

// src: expat 2.1.0 xmlrole.c
int entity4(PROLOG_STATE* state, int tok, const char* ptr, const char* end, const ENCODING* enc)
{
    switch (tok) {
    case XML_TOK_PROLOG_S:
        return XML_ROLE_ENTITY_NONE;
    case XML_TOK_LITERAL:
        state->handler = entity5;
        return XML_ROLE_ENTITY_SYSTEM_ID;
    }
    return xmlrole_common(state, tok);
}
