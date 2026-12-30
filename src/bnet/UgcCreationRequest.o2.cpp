// Functions of bnet/UgcCreationRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x14262c9e0
struct Member_14262c9e0 {
    ~Member_14262c9e0();   // 0x14260c2a0
};

struct Base_14262c9e0 {
    virtual ~Base_14262c9e0();   // 0x14260c030
};

struct HttpRequest_14262c9e0 : public Base_14262c9e0 {
    char unk08[0x215d0];
    Member_14262c9e0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14262c9e0();
};

// src: PDB 1.10.155
HttpRequest_14262c9e0::~HttpRequest_14262c9e0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
