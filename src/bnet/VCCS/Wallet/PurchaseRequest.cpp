// Functions of bnet/VCCS/Wallet/PurchaseRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <intrin.h>
#include <vector>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x142685f00
namespace ns_bnet_VCCS_Wallet_PurchaseRequest_ctor {
extern unsigned char str_application_json[];
extern unsigned char str_mtx_purchase[];
extern unsigned char bnet_VCCS_Wallet_PurchaseRequest_vftable[];
extern unsigned char str_price_id[];
void bnet_impl_JsonBuilder_ObjectBegin(__int64);
void bnet_impl_JsonBuilder_ObjectEnd(__int64);
void bnet_BaseHttpRequest_AddBNETKey(__int64);
void bnet_BaseHttpRequest_AddContentType(__int64, __int64);
void bnet_BaseHttpRequest_AddFingerprint(__int64);
void bnet_BaseHttpRequest_AddUserToken_User(__int64, __int64);
void bnet_impl_JsonBuilder_AddKeyValue_bnet_VCCS_Price_Id(__int64, __int64, int);
void bnet_HttpRequest_ctor_PurchaseResult(__int64, int, __int64, __int64, int, __int64, unsigned char);

struct M0_bnet_HttpRequest_dtor_UniquePtr { __int64 d[1]; M0_bnet_HttpRequest_dtor_UniquePtr(int p0, __int64 p1, __int64 p2, int p3, __int64 p4, unsigned char p5) { bnet_HttpRequest_ctor_PurchaseResult((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_bnet_HttpRequest_dtor_UniquePtr(); };
struct LocalC {
    M0_bnet_HttpRequest_dtor_UniquePtr m0;
    LocalC(__int64 value, __int64 arg2, int value2, __int64 arg4);
};
LocalC::LocalC(__int64 value, __int64 arg2, int value2, __int64 arg4)
    : m0(10, arg2, (__int64)str_mtx_purchase, 1, arg4, 0)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)bnet_VCCS_Wallet_PurchaseRequest_vftable;
    bnet_BaseHttpRequest_AddBNETKey(self);
    bnet_BaseHttpRequest_AddUserToken_User(self, value);
    bnet_BaseHttpRequest_AddContentType(self, (__int64)str_application_json);
    bnet_BaseHttpRequest_AddFingerprint(self);
    bnet_impl_JsonBuilder_ObjectBegin(self + 136664);
    bnet_impl_JsonBuilder_AddKeyValue_bnet_VCCS_Price_Id(self + 136664, (__int64)str_price_id, (unsigned int)value2);
    bnet_impl_JsonBuilder_ObjectEnd(self + 136664);
}
}   // namespace ns_bnet_VCCS_Wallet_PurchaseRequest_ctor

// @f4 0x142685fd0
namespace ns_bnet_VCCS_Wallet_PurchaseRequest_ctor_char {
extern unsigned char str_application_json[];
extern unsigned char str_mtx_purchase[];
extern unsigned char bnet_VCCS_Wallet_PurchaseRequest_vftable[];
extern unsigned char str_price_id[];
extern unsigned char str_annotation[];
void bnet_impl_JsonBuilder_AddKeyValue_char(__int64, __int64, __int64);
void bnet_impl_JsonBuilder_ObjectBegin(__int64);
void bnet_impl_JsonBuilder_ObjectEnd(__int64);
void bnet_BaseHttpRequest_AddBNETKey(__int64);
void bnet_BaseHttpRequest_AddContentType(__int64, __int64);
void bnet_BaseHttpRequest_AddFingerprint(__int64);
void bnet_BaseHttpRequest_AddUserToken_User(__int64, __int64);
void bnet_impl_JsonBuilder_AddKeyValue_bnet_VCCS_Price_Id(__int64, __int64, int);
void bnet_HttpRequest_ctor_PurchaseResult(__int64, int, __int64, __int64, int, __int64, unsigned char);

struct M0_bnet_HttpRequest_dtor_UniquePtr { __int64 d[1]; M0_bnet_HttpRequest_dtor_UniquePtr(int p0, __int64 p1, __int64 p2, int p3, __int64 p4, unsigned char p5) { bnet_HttpRequest_ctor_PurchaseResult((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_bnet_HttpRequest_dtor_UniquePtr(); };
struct LocalC {
    M0_bnet_HttpRequest_dtor_UniquePtr m0;
    LocalC(__int64 value, __int64 arg2, int value2, __int64 value3, __int64 arg5);
};
LocalC::LocalC(__int64 value, __int64 arg2, int value2, __int64 value3, __int64 arg5)
    : m0(10, arg2, (__int64)str_mtx_purchase, 1, arg5, 0)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)bnet_VCCS_Wallet_PurchaseRequest_vftable;
    bnet_BaseHttpRequest_AddBNETKey(self);
    bnet_BaseHttpRequest_AddUserToken_User(self, value);
    bnet_BaseHttpRequest_AddContentType(self, (__int64)str_application_json);
    bnet_BaseHttpRequest_AddFingerprint(self);
    bnet_impl_JsonBuilder_ObjectBegin(self + 136664);
    bnet_impl_JsonBuilder_AddKeyValue_bnet_VCCS_Price_Id(self + 136664, (__int64)str_price_id, (unsigned int)value2);
    bnet_impl_JsonBuilder_AddKeyValue_char(self + 136664, (__int64)str_annotation, value3);
    bnet_impl_JsonBuilder_ObjectEnd(self + 136664);
}
}   // namespace ns_bnet_VCCS_Wallet_PurchaseRequest_ctor_char

// @f4 0x1426861f0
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
