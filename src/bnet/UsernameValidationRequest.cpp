// Functions of bnet/UsernameValidationRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x14265cc40
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}

// @f4 0x14265ce30
// The text returned for the special message kind.
// src: string in the executable ("Possible causes:")
extern "C" char str_Possible_causes_Invalid_or_missing_X_Cli_3[];

// Looks up the message text of a child object.
// src: reasoned name
extern "C" char* bnet_BaseHttpRequest_GetAdditionalInfo(void* self, int32_t kind);

// A child object whose message text starts at 0x248.
// src: reasoned name
struct ChildText {
    uint8_t pad00[0x248];
    char text[1];  // 0x248
};

// An object that caches its child at 0x22648.
// src: reasoned name
struct MessageOwner {
    uint8_t pad00[0x22648];
    ChildText* child;  // 0x22648
};

// Returns the message text for the requested kind.
// src: reasoned name
char* MessageOwner_GetText(MessageOwner* self, int32_t kind)
{
    if (kind == 0x191)
        return str_Possible_causes_Invalid_or_missing_X_Cli_3;

    ChildText* child = self->child;
    if (child != NULL) {
        char* text = child->text;
        return text;
    }

    char* text = bnet_BaseHttpRequest_GetAdditionalInfo(self, kind);
    return text;
}
