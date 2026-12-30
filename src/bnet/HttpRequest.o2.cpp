// Functions of bnet/HttpRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdexcept>
#include <new>
#include <stdint.h>
#include <vector>
#include <intrin.h>
#include <stdarg.h>
#include <cstdint>
#include <string.h>
#include <cstdarg>
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <type_traits>
#include "shared/CbBase.h"
#include "shared/CbSlot.h"
#include "shared/Nested.h"
#include "shared/StandInStruct.h"

// @f4 0x14269dd10
void* bnet_HttpRequest_GetBodySize_CdpKeyResult(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x14269de10
namespace ns_bnet_HttpRequest_GetOperationId_CdpKeyResult {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_CdpKeyResult(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_CdpKeyResult

// @f4 0x14269de40
namespace ns_bnet_HttpRequest_GetSetupError_CdpKeyResult {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_CdpKeyResult(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_CdpKeyResult

// @f4 0x14269de70
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_CdpKeyResult {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_CdpKeyResult(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_CdpKeyResult

// @f4 0x14269de90
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_CdpKeyResult(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x14269ded0
namespace ns_bnet_HttpRequest_SetError_CdpKeyResult {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpKeyResult(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_CdpKeyResult(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpKeyResult(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_CdpKeyResult

// @f4 0x14269df10
namespace ns_bnet_HttpRequest_SetOperationId_CdpKeyResult {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_CdpKeyResult(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_CdpKeyResult

// @f4 0x14269e070
void bnet_HttpRequest_SetSetupError_CdpKeyResult(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x1426b9b40
namespace ns_bnet_HttpRequest_dtor_SessionAuthResult {
struct Member_1426b9b40 {
    ~Member_1426b9b40();   // 0x14260c2a0
};

struct Base_1426b9b40 {
    virtual ~Base_1426b9b40();   // 0x14260c030
};

struct HttpRequest_1426b9b40 : public Base_1426b9b40 {
    char unk08[0x215d0];
    Member_1426b9b40 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426b9b40();
};

// src: PDB 1.10.155
HttpRequest_1426b9b40::~HttpRequest_1426b9b40() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_SessionAuthResult

// @f4 0x1426b9d80
namespace ns_bnet_HttpRequest_GetAdditionalInfo_SessionAuthResult {
struct Inner_1426916c0 {
    char pad00[0xc70];
    char member[1];  // C70
};
struct Object_1426916c0 {
    char pad00[0x22648];
    Inner_1426916c0* inner;  // 22648
};
void* bnet_BaseHttpRequest_GetAdditionalInfo(Object_1426916c0* object);

// The member at +0xc70 of the inner object, or bnet_BaseHttpRequest_GetAdditionalInfo's answer when there is none.
void* bnet_HttpRequest_GetAdditionalInfo_SessionAuthResult(Object_1426916c0* object)
{
    Inner_1426916c0* inner = object->inner;
    if (inner) {
        return inner->member;
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(object);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_SessionAuthResult

// @f4 0x1426b9da0
namespace ns_bnet_HttpRequest_GetBody_SessionAuthResult {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_SessionAuthResult(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_SessionAuthResult

// @f4 0x1426b9dc0
void* bnet_HttpRequest_GetBodySize_SessionAuthResult(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x1426b9dd0
namespace ns_bnet_HttpRequest_GetOperationId_SessionAuthResult {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_SessionAuthResult(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_SessionAuthResult

// @f4 0x1426b9de0
namespace ns_bnet_HttpRequest_GetSetupError_SessionAuthResult {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_SessionAuthResult(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_SessionAuthResult

// @f4 0x1426b9df0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_SessionAuthResult {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_SessionAuthResult(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_SessionAuthResult

// @f4 0x1426b9e00
namespace ns_bnet_HttpRequest_SetAdditionalInfo_SessionAuthResult {
extern "C" {
    extern void bnet_impl_detail_FixedString_Append_char_512(void* rcx);
}

struct bnet_HttpRequest_SetAdditionalInfo_SessionAuthResult_Object
{
    uint8_t unk00[0x22648];
    void* ptr;
};

struct bnet_HttpRequest_SetAdditionalInfo_SessionAuthResult_Inner
{
    uint8_t unk00[0xc68];
    uint64_t unk0c68;
};

extern "C" void bnet_HttpRequest_SetAdditionalInfo_SessionAuthResult(bnet_HttpRequest_SetAdditionalInfo_SessionAuthResult_Object* self)
{
    bnet_HttpRequest_SetAdditionalInfo_SessionAuthResult_Inner* inner = (bnet_HttpRequest_SetAdditionalInfo_SessionAuthResult_Inner*)self->ptr;
    if (inner->unk0c68 == 0)
    {
        bnet_HttpRequest_SetAdditionalInfo_SessionAuthResult_Inner* arg_rcx = (bnet_HttpRequest_SetAdditionalInfo_SessionAuthResult_Inner*)((uint8_t*)inner + 0xc60);
        uint64_t* field_0x08 = (uint64_t*)((uint8_t*)arg_rcx + 0x8);
        *field_0x08 = 0;
        arg_rcx->unk00[0x10] = 0;
        bnet_impl_detail_FixedString_Append_char_512(arg_rcx);
    }
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_SessionAuthResult

// @f4 0x1426b9e40
namespace ns_bnet_HttpRequest_SetError_SessionAuthResult {
namespace bnet {

class SessionAuthResult;
class HttpResponseInfo;
template <class R, class A> class Callback;

struct Session_1426b9e40 {
    char pad[0xa40];
    uint64_t value;
};

void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_SessionAuthResult(void* a, Session_1426b9e40** b, uint64_t c, uint64_t d, int e);

template <class T>
class HttpRequest {
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void* bnet_HttpRequest_SetError_SessionAuthResult(void* a, uint64_t b, uint64_t c);

    char pad08[0x22640];
    Session_1426b9e40* session;     // 0x22648
};

template <class T>
void* HttpRequest<T>::bnet_HttpRequest_SetError_SessionAuthResult(void* a, uint64_t b, uint64_t c)
{
    session->value = b;
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_SessionAuthResult(a, &session, b, c, 0);
    return a;
}

template class HttpRequest<Callback<SessionAuthResult, HttpResponseInfo> >;

}
}   // namespace ns_bnet_HttpRequest_SetError_SessionAuthResult

// @f4 0x1426b9e90
namespace ns_bnet_HttpRequest_SetOperationId_SessionAuthResult {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_SessionAuthResult(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_SessionAuthResult

// @f4 0x1426b9ea0
void bnet_HttpRequest_SetSetupError_SessionAuthResult(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x1426bb620
namespace ns_bnet_HttpRequest_ctor_LegalDocument {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct LocalHttpRequest { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class LegalDocument;
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_LegalDocument

// @f4 0x1426bbe20
namespace ns_bnet_HttpRequest_dtor_LegalDocument {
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
}   // namespace ns_bnet_HttpRequest_dtor_LegalDocument

// @f4 0x1426bc320
namespace ns_bnet_HttpRequest_GetAdditionalInfo_LegalDocument {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_LegalDocument();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_LegalDocument()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_LegalDocument

// @f4 0x1426bc370
namespace ns_bnet_HttpRequest_GetBody_LegalDocument {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_LegalDocument(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_LegalDocument

// @f4 0x1426bc390
void* bnet_HttpRequest_GetBodySize_LegalDocument(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x1426bc3a0
namespace ns_bnet_HttpRequest_GetOperationId_LegalDocument {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_LegalDocument(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_LegalDocument

// @f4 0x1426bc3b0
namespace ns_bnet_HttpRequest_GetSetupError_LegalDocument {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_LegalDocument(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_LegalDocument

// @f4 0x1426bc3c0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_LegalDocument {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_LegalDocument(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_LegalDocument

// @f4 0x1426bc3d0
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_LegalDocument(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x1426bc400
namespace ns_bnet_HttpRequest_SetError_LegalDocument {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_5(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_LegalDocument(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_5(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_LegalDocument

// @f4 0x1426bc430
namespace ns_bnet_HttpRequest_SetOperationId_LegalDocument {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_LegalDocument(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_LegalDocument

// @f4 0x1426bc590
void bnet_HttpRequest_SetSetupError_LegalDocument(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x1426c1a50
namespace ns_bnet_HttpRequest_ctor_BeamUserData {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct LocalHttpRequest { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class BeamUserData;
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::BeamUserData>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_BeamUserData

// @f4 0x1426c1df0
namespace ns_bnet_HttpRequest_dtor_BeamUserData {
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
}   // namespace ns_bnet_HttpRequest_dtor_BeamUserData

// @f4 0x1426c2250
namespace ns_bnet_HttpRequest_GetAdditionalInfo_BeamUserData {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_BeamUserData();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_BeamUserData()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_BeamUserData

// @f4 0x1426c22c0
namespace ns_bnet_HttpRequest_GetBody_BeamUserData {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_BeamUserData(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_BeamUserData

// @f4 0x1426c22e0
void* bnet_HttpRequest_GetBodySize_BeamUserData(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x1426c22f0
namespace ns_bnet_HttpRequest_GetOperationId_BeamUserData {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_BeamUserData(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_BeamUserData

// @f4 0x1426c2300
namespace ns_bnet_HttpRequest_GetSetupError_BeamUserData {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_BeamUserData(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_BeamUserData

// @f4 0x1426c2310
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_BeamUserData {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_BeamUserData(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_BeamUserData

// @f4 0x1426c2320
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_BeamUserData(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x1426c2360
namespace ns_bnet_HttpRequest_SetError_BeamUserData {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_BeamUserData(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_BeamUserData(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_BeamUserData(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_BeamUserData

// @f4 0x1426c23a0
namespace ns_bnet_HttpRequest_SetOperationId_BeamUserData {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_BeamUserData(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_BeamUserData

// @f4 0x1426c2500
void bnet_HttpRequest_SetSetupError_BeamUserData(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x1426c30a0
namespace ns_bnet_HttpRequest_dtor_BeamAuthResult {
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
}   // namespace ns_bnet_HttpRequest_dtor_BeamAuthResult

// @f4 0x1426c32e0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_BeamAuthResult {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_BeamAuthResult();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_BeamAuthResult()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_BeamAuthResult

// @f4 0x1426c3300
namespace ns_bnet_HttpRequest_GetBody_BeamAuthResult {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_BeamAuthResult(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_BeamAuthResult

// @f4 0x1426c3320
void* bnet_HttpRequest_GetBodySize_BeamAuthResult(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x1426c3330
namespace ns_bnet_HttpRequest_GetOperationId_BeamAuthResult {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_BeamAuthResult(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_BeamAuthResult

// @f4 0x1426c3340
namespace ns_bnet_HttpRequest_GetSetupError_BeamAuthResult {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_BeamAuthResult(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_BeamAuthResult

// @f4 0x1426c3350
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_BeamAuthResult {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_BeamAuthResult(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_BeamAuthResult

// @f4 0x1426c3360
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_UniquePtr_BeamAuthResult(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x1426c33a0
namespace ns_bnet_HttpRequest_SetError_BeamAuthResult {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_BeamAuthResult(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_BeamAuthResult(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_BeamAuthResult(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_BeamAuthResult

// @f4 0x1426c33e0
namespace ns_bnet_HttpRequest_SetOperationId_BeamAuthResult {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_BeamAuthResult(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_BeamAuthResult

// @f4 0x1426c33f0
void bnet_HttpRequest_SetSetupError_BeamAuthResult(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x1426c3df0
namespace ns_bnet_HttpRequest_ctor_UpgradeTokenResult {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct LocalHttpRequest { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class UpgradeTokenResult;
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UpgradeTokenResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_UpgradeTokenResult

// @f4 0x1426c40b0
namespace ns_bnet_HttpRequest_dtor_UpgradeTokenResult {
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
}   // namespace ns_bnet_HttpRequest_dtor_UpgradeTokenResult

// @f4 0x1426c46e0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_UpgradeTokenResult {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_UpgradeTokenResult();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_UpgradeTokenResult()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_UpgradeTokenResult

// @f4 0x1426c4770
namespace ns_bnet_HttpRequest_GetBody_UpgradeTokenResult {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_UpgradeTokenResult(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_UpgradeTokenResult

// @f4 0x1426c4790
void* bnet_HttpRequest_GetBodySize_UpgradeTokenResult(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x1426c47a0
namespace ns_bnet_HttpRequest_GetOperationId_UpgradeTokenResult {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_UpgradeTokenResult(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_UpgradeTokenResult

// @f4 0x1426c47b0
namespace ns_bnet_HttpRequest_GetSetupError_UpgradeTokenResult {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_UpgradeTokenResult(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_UpgradeTokenResult

// @f4 0x1426c4840
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_UpgradeTokenResult {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_UpgradeTokenResult(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_UpgradeTokenResult

// @f4 0x1426c4850
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_UpgradeTokenResult(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x1426c4890
namespace ns_bnet_HttpRequest_SetError_UpgradeTokenResult {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UpgradeTokenResult(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_UpgradeTokenResult(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UpgradeTokenResult(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_UpgradeTokenResult

// @f4 0x1426c48d0
namespace ns_bnet_HttpRequest_SetOperationId_UpgradeTokenResult {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_UpgradeTokenResult(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_UpgradeTokenResult

// @f4 0x1426c4a30
void bnet_HttpRequest_SetSetupError_UpgradeTokenResult(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x1426c69d0
namespace ns_bnet_HttpRequest_ctor_ExternalAccountInfo {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct LocalHttpRequest { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class ExternalAccountInfo;
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::ExternalAccountInfo>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_ExternalAccountInfo

// @f4 0x1426c6c30
namespace ns_bnet_HttpRequest_dtor_ExternalAccountInfo {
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
}   // namespace ns_bnet_HttpRequest_dtor_ExternalAccountInfo

// @f4 0x1426c7280
namespace ns_bnet_HttpRequest_GetAdditionalInfo_ExternalAccountInfo {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_ExternalAccountInfo();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_ExternalAccountInfo()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_ExternalAccountInfo

// @f4 0x1426c72a0
namespace ns_bnet_HttpRequest_GetBody_ExternalAccountInfo {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_ExternalAccountInfo(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_ExternalAccountInfo

// @f4 0x1426c72c0
void* bnet_HttpRequest_GetBodySize_ExternalAccountInfo(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x1426c72d0
namespace ns_bnet_HttpRequest_GetOperationId_ExternalAccountInfo {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_ExternalAccountInfo(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_ExternalAccountInfo

// @f4 0x1426c72e0
namespace ns_bnet_HttpRequest_GetSetupError_ExternalAccountInfo {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_ExternalAccountInfo(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_ExternalAccountInfo

// @f4 0x1426c72f0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_ExternalAccountInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_ExternalAccountInfo(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_ExternalAccountInfo

// @f4 0x1426c7310
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_ExternalAccountInfo(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x1426c7340
namespace ns_bnet_HttpRequest_SetError_ExternalAccountInfo {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_ExternalAccountInfo(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_ExternalAccountInfo(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_ExternalAccountInfo(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_ExternalAccountInfo

// @f4 0x1426c7370
namespace ns_bnet_HttpRequest_SetOperationId_ExternalAccountInfo {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_ExternalAccountInfo(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_ExternalAccountInfo

// @f4 0x1426c74d0
namespace ns_bnet_HttpRequest_SetSetupError_ExternalAccountInfo {
struct Obj {
    char m_pad_0x0[0x22660];
    void* m_value;
};

void bnet_HttpRequest_SetSetupError_ExternalAccountInfo(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_bnet_HttpRequest_SetSetupError_ExternalAccountInfo

// @f4 0x1426d9e70
namespace ns_bnet_HttpRequest_ctor_SessionAuthResult {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct LocalHttpRequest { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class SessionAuthResult;
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_SessionAuthResult

// @f4 0x1426dc260
namespace ns_bnet_HttpRequest_ctor_CdpAuthenticationResult {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct LocalHttpRequest { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class CdpAuthenticationResult;
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::CdpAuthenticationResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_CdpAuthenticationResult

// @f4 0x1426dc490
namespace ns_bnet_HttpRequest_dtor_CdpAuthenticationResult {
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
}   // namespace ns_bnet_HttpRequest_dtor_CdpAuthenticationResult

// @f4 0x1426dc9c0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_CdpAuthenticationResult {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* GetData();
};

void* DataContainer::GetData()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_CdpAuthenticationResult

// @f4 0x1426dc9e0
namespace ns_bnet_HttpRequest_GetBody_CdpAuthenticationResult {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_CdpAuthenticationResult(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_CdpAuthenticationResult

// @f4 0x1426dca00
void* bnet_HttpRequest_GetBodySize_CdpAuthenticationResult(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x1426dca10
namespace ns_bnet_HttpRequest_GetOperationId_CdpAuthenticationResult {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_CdpAuthenticationResult(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_CdpAuthenticationResult

// @f4 0x1426dca20
namespace ns_bnet_HttpRequest_GetSetupError_CdpAuthenticationResult {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_CdpAuthenticationResult(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_CdpAuthenticationResult

// @f4 0x1426dca30
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_CdpAuthenticationResult {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_CdpAuthenticationResult(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_CdpAuthenticationResult

// @f4 0x1426dca40
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_CdpAuthenticationResult(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x1426dca80
namespace ns_bnet_HttpRequest_SetError_CdpAuthenticationResult {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpAuthenticationResult(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_CdpAuthenticationResult(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpAuthenticationResult(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_CdpAuthenticationResult

// @f4 0x1426dcac0
namespace ns_bnet_HttpRequest_SetOperationId_CdpAuthenticationResult {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_CdpAuthenticationResult(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_CdpAuthenticationResult

// @f4 0x1426dcc20
namespace ns_bnet_HttpRequest_SetSetupError_CdpAuthenticationResult {
struct Obj {
    char m_pad_0x0[0x22660];
    void* m_value;
};

void bnet_HttpRequest_SetSetupError_CdpAuthenticationResult(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_bnet_HttpRequest_SetSetupError_CdpAuthenticationResult

// @f4 0x1426dd5a0
namespace ns_bnet_HttpRequest_ctor_FixedString_40 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct LocalHttpRequest { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_FixedString_40

// @f4 0x1426dd720
namespace ns_bnet_HttpRequest_dtor_FixedString_40 {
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
}   // namespace ns_bnet_HttpRequest_dtor_FixedString_40

// @f4 0x1426ddb30
namespace ns_bnet_HttpRequest_GetAdditionalInfo_FixedString_40 {
struct Inner {
    char pad00[0x290];
    char member[1];  // 290
};
struct Object {
    char pad00[0x22648];
    Inner* inner;  // 22648
};
void* bnet_BaseHttpRequest_GetAdditionalInfo(Object* object);

// The member at +0x290 of the inner object, or bnet_BaseHttpRequest_GetAdditionalInfo's answer when there is none.
void* bnet_HttpRequest_GetAdditionalInfo_FixedString_40(Object* object)
{
    Inner* inner = object->inner;
    if (inner) {
        return inner->member;
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(object);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_FixedString_40

// @f4 0x1426ddb50
namespace ns_bnet_HttpRequest_GetBody_FixedString_40 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_FixedString_40(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_FixedString_40

// @f4 0x1426ddb70
void* bnet_HttpRequest_GetBodySize_FixedString_40(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x1426ddb80
namespace ns_bnet_HttpRequest_GetOperationId_FixedString_40 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_FixedString_40(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_FixedString_40

// @f4 0x1426ddb90
namespace ns_bnet_HttpRequest_GetSetupError_FixedString_40 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_FixedString_40(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_FixedString_40

// @f4 0x1426ddba0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_FixedString_40 {
extern "C" bool bnet_GlobalInfo_IsSslCertificateIgnored(const void* self);

namespace bnet
{
    class HttpResponseInfo;

    namespace _impl
    {
        template<typename T>
        class StdAllocator
        {
        };

        template<int Capacity, bool A, bool B, typename Allocator>
        class FixedString
        {
        };
    }

    template<typename ResultT, typename InfoT>
    class Callback
    {
    };

    template<typename CallbackT>
    class HttpRequest
    {
    public:
        char m_pad[0x22658];
        char m_subobject;

        bool GetResponseState() const;
    };

    // src: RTTI (bnet::HttpRequest<bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char>>, bnet::HttpResponseInfo>>, virtual function slot 12)
    template<>
    bool HttpRequest<Callback<_impl::FixedString<40, true, true, _impl::StdAllocator<char>>, HttpResponseInfo>>::GetResponseState() const
    {
        return bnet_GlobalInfo_IsSslCertificateIgnored(&m_subobject);
    }
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_FixedString_40

// @f4 0x1426ddbb0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_FixedString_40 {
struct LargeStruct {
    uint8_t unk00[0x22648];
};

extern void bnet_impl_detail_FixedString_Append_char_512(void* arg);

void bnet_HttpRequest_SetAdditionalInfo_FixedString_40(LargeStruct* large)
{
    void* inner = *(void**)((uint8_t*)large + 0x22648);
    if (*(uint64_t*)((uint8_t*)inner + 0x288) == 0) {
        uint8_t* block = (uint8_t*)inner + 0x280;
        *(uint64_t*)(block + 8) = 0;
        *(uint8_t*)(block + 0x10) = 0;
        bnet_impl_detail_FixedString_Append_char_512(block);
    }
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_FixedString_40

// @f4 0x1426ddbf0
uint64_t bnet_impl_UniquePtrFactory_StaticCast_FixedString_40(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t bnet_HttpRequest_SetError_FixedString_40(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x22648);
    *reinterpret_cast<uint64_t*>(value1 + 0x60) = arg3;
    bnet_impl_UniquePtrFactory_StaticCast_FixedString_40(arg2, arg1 + 0x22648, arg3, arg4, 0);
    return arg2;
}

// @f4 0x1426ddc30
namespace ns_bnet_HttpRequest_SetOperationId_FixedString_40 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_FixedString_40(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_FixedString_40

// @f4 0x1426ddd90
void bnet_HttpRequest_SetSetupError_FixedString_40(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x1426dddc0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_512_0 {
class Target {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Call(void* argument);  // slot 6
};

// Forwards the member at +0x10 of the argument to the target's slot 6.
void bnet_HttpRequest_SetAdditionalInfo_512_0(Target* target, char* argument)
{
    target->Call(argument + 0x10);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_512_0

// @f4 0x1426dde30
namespace ns_bnet_HttpRequest_ctor_BeamAuthResult {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec;
void bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(SmallVec* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* self, const char* const* val);

struct SmallVec {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(this, next);
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot {
    uint8_t unk00[0x18];
    ~CbSlot();
};

struct CbBase {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot Clone() const;
};

struct Member215d8;
void bnet_impl_JsonBuilder_ctor(Member215d8* self);
struct Member215d8 {
    uint8_t unk00[0x1070];
    Member215d8() { bnet_impl_JsonBuilder_ctor(this); }
    ~Member215d8();
};

struct HttpRequestBase;
void bnet_BaseHttpRequest_ctor(HttpRequestBase* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase {
    virtual ~HttpRequestBase();
    uint8_t unk08[0x1158];
    SmallVec headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct LocalHttpRequest { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class BeamAuthResult;
template <class Cb>
class HttpRequest : public HttpRequestBase {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::BeamAuthResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_BeamAuthResult
