// Functions of lib/expat-2.1.0/xmlrole in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/Extra.h"

// @f4 0x14244d110
namespace ns_element6 {
struct encoding;
typedef struct encoding ENCODING;

// tokens of the prolog tokenizer (xmltok.h)
enum
{
    XML_TOK_PROLOG_S = 15,
    XML_TOK_NAME = 18,
    XML_TOK_OPEN_PAREN = 23,
    XML_TOK_NAME_QUESTION = 30,
    XML_TOK_NAME_ASTERISK = 31,
    XML_TOK_NAME_PLUS = 32,
    XML_TOK_PREFIXED_NAME = 41
};

// roles reported to the parser (xmlrole.h)
enum
{
    XML_ROLE_ELEMENT_NONE = 39,
    XML_ROLE_GROUP_OPEN = 44,
    XML_ROLE_CONTENT_ELEMENT = 51,
    XML_ROLE_CONTENT_ELEMENT_REP = 52,
    XML_ROLE_CONTENT_ELEMENT_OPT = 53,
    XML_ROLE_CONTENT_ELEMENT_PLUS = 54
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

int element7(PROLOG_STATE* state, int tok, const char* ptr, const char* end, const ENCODING* enc);
int xmlrole_common(PROLOG_STATE* state, int tok);   // expat "common": the token is not allowed here

// element7 is the expat state "element7"
// src: expat 2.1.0 xmlrole.c
int element6(PROLOG_STATE* state, int tok, const char* ptr, const char* end, const ENCODING* enc)
{
    switch (tok) {
    case XML_TOK_PROLOG_S:
        return XML_ROLE_ELEMENT_NONE;
    case XML_TOK_OPEN_PAREN:
        state->level += 1;
        return XML_ROLE_GROUP_OPEN;
    case XML_TOK_NAME:
    case XML_TOK_PREFIXED_NAME:
        state->handler = element7;
        return XML_ROLE_CONTENT_ELEMENT;
    case XML_TOK_NAME_QUESTION:
        state->handler = element7;
        return XML_ROLE_CONTENT_ELEMENT_OPT;
    case XML_TOK_NAME_ASTERISK:
        state->handler = element7;
        return XML_ROLE_CONTENT_ELEMENT_REP;
    case XML_TOK_NAME_PLUS:
        state->handler = element7;
        return XML_ROLE_CONTENT_ELEMENT_PLUS;
    }
    return xmlrole_common(state, tok);
}
}   // namespace ns_element6

// @f4 0x14244d4f0
namespace ns_element2 {
extern const char str_PCDATA[];  // "PCDATA"

extern "C" void element7();  // src: reasoned - fallback query handler
extern "C" void element3();  // src: reasoned - handler for found data
extern "C" void element6_2();  // src: reasoned - handler for mode query
extern "C" __int64 xmlrole_common(__int64 a1, int a2);

struct QueryResultHandler {
    void (*handler)();  // +0x00
    int subMode;        // +0x08
};

typedef unsigned int(__fastcall *DataLookupFn)(void *context, __int64 keyBase, __int64 data, const char *name);

struct QueryContext {
    char reserved0[0x38];  // +0x00
    DataLookupFn lookup;   // +0x38
    char reserved1[0x48];  // +0x40
    int keyOffset;         // +0x88
};

__int64 element2(__int64 a1, int a2, __int64 a3, __int64 a4, QueryContext *a5)
{
    QueryResultHandler *out = (QueryResultHandler *)a1;
    switch (a2) {
    case 15:
        return 39;
    case 20:
        if (a5->lookup(a5, a3 + a5->keyOffset, a4, str_PCDATA) == 0)
            break;
        out->handler = element3;
        return 43;
    case 23:
        out->subMode = 2;
        out->handler = element6_2;
        return 44;
    case 18:
    case 41:
        out->handler = element7;
        return 51;
    case 30:
        out->handler = element7;
        return 53;
    case 31:
        out->handler = element7;
        return 52;
    case 32:
        out->handler = element7;
        return 54;
    default:
        break;
    }
    return xmlrole_common(a1, a2);
}
}   // namespace ns_element2

// @f4 0x14244dc80

int externalSubset1(void** handler, int code, void* a, void* b, Extra c);

// Installs the default handler, answers code 12 directly and forwards everything else to it.
int externalSubset0(void** handler, int code, void* a, void* b, Extra c)
{
    *handler = externalSubset1;
    if (code == 12)
    {
        return 0x39;
    }
    return externalSubset1(handler, code, a, b, c);
}

// @f4 0x14244dcc0
namespace ns_XmlPrologStateInitExternalEntity {
// The routine being installed. It reads its first argument as the object it was installed into and
// compares its second with a small constant, and it reads one more argument from the stack than the
// four passed in registers, so it takes at least five; the two in between are never read, so only
// their presence is claimed here. Nothing in the executable calls it: it is reached only through the
// address stored below, which is why its signature matters to this file only as a type.
void externalSubset0(void* self, unsigned long code, void* third, void* fourth, void* fifth);

typedef void (*Entry)(void* self, unsigned long code, void* third, void* fourth, void* fifth);

// What this is called on: the routine to call back, eight bytes this leaves alone, and one more
// address, which this drops.
struct Block
{
    Entry entry;        // +0x00  the routine to call back
    uint8_t gap_08[8];  // +0x08  neither read nor written here
    void* slot;         // +0x10  an address, cleared
};

// XmlPrologStateInitExternalEntity  // src: unknown
//
// Gives a block its callback and drops the address it was holding. The block arrives as the only
// argument and nothing comes back: the installed address and the cleared qword are the whole effect,
// and the eight bytes between them keep whatever they had.

void XmlPrologStateInitExternalEntity(Block* block)
{
    block->entry = externalSubset0;
    memset(&block->slot, 0, sizeof(block->slot));
}
}   // namespace ns_XmlPrologStateInitExternalEntity

// @f4 0x14244de50
extern "C" {
extern const char str_DOCTYPE[];  // "DOCTYPE"
void doctype0();
void xmlrole_error();
int xmlrole_common(__int64* out, int code);
}

// Parser state: a dispatch table entry at +0x38 and a token count at +0x88.
struct DocTypeParser
{
    char reserved[0x38];
    int (__fastcall* isDocType)(DocTypeParser*, __int64, __int64, const char*);
    char gap[0x88 - 0x40];
    int tokenCount;
};

int prolog1(__int64* out, int code, __int64 a3, __int64 a4, __int64 a5)
{
    switch (code)
    {
    case 14:
    case 15:
        return 0;
    case 11:
        return 55;
    case 13:
        return 56;
    case 16:
    {
        DocTypeParser* parser = (DocTypeParser*)a5;
        if (parser->isDocType(parser, a3 + 2 * parser->tokenCount, a4, str_DOCTYPE) != 0)
        {
            *out = (__int64)&doctype0;
            return 3;
        }
        break;
    }
    case 29:
        *out = (__int64)&xmlrole_error;
        return 2;
    default:
        break;
    }
    return xmlrole_common(out, code);
}

// @f4 0x14244e0d0
void create_node();

struct Slot {
    void (*handler)(); // 0x00
    uint64_t unk08;
    uint32_t count;    // 0x10
    uint32_t weight;   // 0x14
    uint32_t extra;    // 0x18

    void XmlPrologStateInit();
};

void Slot::XmlPrologStateInit()
{
    weight = 1;
    extra = 0;
    handler = create_node;
    memset(&count, 0, 4);
}
