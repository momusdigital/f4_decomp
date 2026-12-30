// Functions of bnet/ListRequiredLegalDocumentsRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>
#include <memory>
#include <stdint.h>

// @f4 0x1426bbe80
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

// @f4 0x1426bc340
extern const char str_Possible_causes_Missing_request_paramete[];  // "Possible causes:\n    -  Missing request parameters"

// bnet_BaseHttpRequest_GetAdditionalInfo: first slot returns a constant string for the null case
__int64 bnet_BaseHttpRequest_GetAdditionalInfo();

// Member layout of the request object: a pointer at +0x22648 that points to
// the response description block whose string sits 0x258 bytes in.
struct HttpRequestLayout {
    char pad_0[0x22648];        // src: reasoned
    const char* pDescription;   // src: reasoned
};

// bnet_ListRequiredLegalDocumentsRequest_GetAdditionalInfo: real name with provenance tag, takes this (rcx) and a2 (edx)
// src: RTTI
__int64 bnet_ListRequiredLegalDocumentsRequest_GetAdditionalInfo(__int64 this_, int a2) {
    if (a2 == 400) {
        return (__int64)str_Possible_causes_Missing_request_paramete;
    }
    HttpRequestLayout* self = (HttpRequestLayout*)this_;
    const char* pInfo = self->pDescription;
    if (pInfo != nullptr) {
        return (__int64)(pInfo + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo();
}
