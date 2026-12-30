// Functions of bnet/ExternalServiceRetrieveAccountRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <stddef.h>
#include <algorithm>
#include <cstring>

// @f4 0x142665610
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
