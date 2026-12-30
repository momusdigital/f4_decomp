// Functions of bnet/SessionResumeRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include <cstdint>
#include <vector>
#include <string.h>
#include <new>
#include <cstdarg>
#include <stdint.h>

// @f4 0x1426b9ec0
extern unsigned char str_token[];
extern unsigned char str_client_id[];
extern unsigned char str_login_token_login[];
extern unsigned char bnet_SessionResumeRequest_vftable[];
void bnet_impl_JsonBuilder_AddKeyValue_char(__int64, __int64, __int64);
__int64 bnet_GlobalInfo_GetProduct(__int64);
void bnet_impl_JsonBuilder_ObjectBegin(__int64);
void bnet_impl_JsonBuilder_ObjectEnd(__int64);
void bnet_BaseHttpRequest_AddBEAMKey(__int64);
void bnet_BaseHttpRequest_AddPlatform(__int64);
void bnet_SessionTokenRequest_ctor(__int64, __int64, __int64);

struct M0_1426b9ec0_bnet_SessionTokenRequest_dtor { __int64 d[1]; M0_1426b9ec0_bnet_SessionTokenRequest_dtor(__int64 p0, __int64 p1) { bnet_SessionTokenRequest_ctor((__int64)this, p0, p1); } ~M0_1426b9ec0_bnet_SessionTokenRequest_dtor(); };
struct C_1426b9ec0 {
    M0_1426b9ec0_bnet_SessionTokenRequest_dtor m0;
    C_1426b9ec0(__int64 value, __int64 value2);
};
C_1426b9ec0::C_1426b9ec0(__int64 value, __int64 value2)
    : m0(value2, (__int64)str_login_token_login)
{
    __int64 self = (__int64)this;
    __int64 value5;
    *(__int64*)self = (__int64)bnet_SessionResumeRequest_vftable;
    bnet_BaseHttpRequest_AddBEAMKey(self);
    bnet_BaseHttpRequest_AddPlatform(self);
    __int64 value3 = self + 136664;
    bnet_impl_JsonBuilder_ObjectBegin(value3);
    __int64 value4 = self + 136664;
    bnet_impl_JsonBuilder_AddKeyValue_char(value4, (__int64)str_token, value);
    __int64 ptr = bnet_GlobalInfo_GetProduct(value2);
    __int64 ptr2 = ptr + 504;
    if (ptr2 != 0) {
        if (*(unsigned char*)ptr2 != 0) {
            value5 = self + 136664;
            bnet_impl_JsonBuilder_AddKeyValue_char(value5, (__int64)str_client_id, ptr2);
        }
    }
    __int64 value6 = self + 136664;
    bnet_impl_JsonBuilder_ObjectEnd(value6);
}

// @f4 0x1426b9f90
struct Member_1426b9f90 {
    ~Member_1426b9f90();   // 0x14260c2a0
};

struct Base_1426b9f90 {
    virtual ~Base_1426b9f90();   // 0x14260c030
};

struct HttpRequest_1426b9f90 : public Base_1426b9f90 {
    char unk08[0x215d0];
    Member_1426b9f90 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426b9f90();
};

// src: PDB 1.10.155
HttpRequest_1426b9f90::~HttpRequest_1426b9f90() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
