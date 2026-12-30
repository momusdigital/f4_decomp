// Functions of bnet/Entitlements/ConsumeRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdexcept>
#include <vector>
#include <new>
#include <string.h>

// @f4 0x142672e70
struct Member_142672e70 {
    ~Member_142672e70();   // 0x14260c2a0
};

struct Base_142672e70 {
    virtual ~Base_142672e70();   // 0x14260c030
};

struct HttpRequest_142672e70 : public Base_142672e70 {
    char unk08[0x215d0];
    Member_142672e70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142672e70();
};

// src: PDB 1.10.155
HttpRequest_142672e70::~HttpRequest_142672e70() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
