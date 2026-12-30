// Functions of bnet/HttpRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <vector>
#include <cstdint>
#include <xmemory>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <utility>
#include <string.h>
#include <atomic>
#include <stdarg.h>
#include <cstdarg>
#include <xutility>
#include <intrin.h>
#include <algorithm>
#include <stddef.h>
#include <cstring>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "shared/CbBase.h"
#include "shared/CbSlot.h"
#include "shared/Nested.h"
#include "shared/StandInStruct.h"

// @f4 0x14260aed0
namespace ns_bnet_HttpRequest_ctor_bnet_std {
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

namespace bnet_std { struct void_t {}; }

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
bnet::HttpRequest<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_bnet_std

// @f4 0x14260bd40
namespace ns_bnet_HttpRequest_dtor_bnet_std {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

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
}   // namespace ns_bnet_HttpRequest_dtor_bnet_std

// @f4 0x14260e7e0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_bnet_std {
struct LargeObject
{
    uint8_t pad00[0x22648];
    void* unk22648;
};

void* bnet_BaseHttpRequest_GetAdditionalInfo();

void* bnet_HttpRequest_GetAdditionalInfo_bnet_std(LargeObject* obj)
{
    if (obj->unk22648 != 0)
        return (char*)obj->unk22648 + 0x248;
    return bnet_BaseHttpRequest_GetAdditionalInfo();
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_bnet_std

// @f4 0x14260e810
namespace ns_bnet_HttpRequest_GetBody_bnet_std {
struct Object
{
    uint8_t unknown000[0x215d8];
    uint64_t unknown215d8;
    uint8_t unknown215e0[8];
    uint64_t unknown215e8;
    uint8_t unknown215f0[8];
    uint8_t unknown215f8;
};

uint64_t bnet_HttpRequest_GetBody_bnet_std(Object* object)
{
    uint64_t stored = object->unknown215d8;
    if (object->unknown215e8 == stored)
        return (uint64_t)&object->unknown215f8;
    return stored;
}
}   // namespace ns_bnet_HttpRequest_GetBody_bnet_std

// @f4 0x14260e830
void* bnet_HttpRequest_GetBodySize_bnet_std(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x14260e8c0
struct Struct_8
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct Struct_22648
{
    uint8_t unknown000[0x22648];
    Struct_8* unknown22648;
};

void* bnet_HttpRequest_GetOperationId_bnet_std(Struct_22648* object)
{
    return object->unknown22648->unknown008;
}

// @f4 0x14260e960
namespace ns_bnet_HttpRequest_GetSetupError_bnet_std {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_bnet_std(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_bnet_std

// @f4 0x14260eac0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_bnet_std {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_bnet_std(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_bnet_std

// @f4 0x14260f140
namespace ns_bnet_HttpRequest_SetAdditionalInfo_bnet_std {
struct SubObject
{
    uint8_t unknown000[8];
    uint64_t unknown238;
    uint8_t unknown240;
};

struct Object
{
    uint8_t unknown000[0x238];
    SubObject sub;
};

struct Root
{
    uint8_t unknown000[0x22648];
    Object* unknown22648;
};

void bnet_impl_detail_FixedString_Append_char_512(SubObject* sub);

void bnet_HttpRequest_SetAdditionalInfo_bnet_std(Root* root)
{
    Object* object = root->unknown22648;
    if (object->sub.unknown238 != 0)
        return;
    SubObject* sub = &object->sub;
    sub->unknown238 = 0;
    sub->unknown240 = 0;
    bnet_impl_detail_FixedString_Append_char_512(sub);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_bnet_std

// @f4 0x14260f210
namespace ns_bnet_HttpRequest_SetError_bnet_std {
struct Nested {
    uint8_t unknown000[0x18];
    void* unknown018;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_bnet_std(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown018 = value;
    bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_bnet_std

// @f4 0x14260f240
namespace ns_bnet_HttpRequest_SetOperationId_bnet_std {
struct Target
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x22648];
    Target* unknown22648;
};

void bnet_HttpRequest_SetOperationId_bnet_std(Object* object, uint64_t value)
{
    object->unknown22648->unknown008 = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_bnet_std

// @f4 0x14260f3a0
namespace ns_bnet_HttpRequest_SetSetupError_bnet_std {
// Setter for the pointer at +0x22660.
// src: reasoned name unknown; kept as the placeholder.

struct Object {
    uint8_t unk00[0x22660];
    void* unk22660;

    void bnet_HttpRequest_SetSetupError_bnet_std(void* value);
};

void Object::bnet_HttpRequest_SetSetupError_bnet_std(void* value)
{
    unk22660 = value;
}
}   // namespace ns_bnet_HttpRequest_SetSetupError_bnet_std

// @f4 0x142621a40
namespace ns_bnet_HttpRequest_ctor_UgcPagedContentListResult {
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
class UgcPagedContentListResult;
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_UgcPagedContentListResult

// @f4 0x142622410
namespace ns_bnet_HttpRequest_dtor_UgcPagedContentListResult {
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
}   // namespace ns_bnet_HttpRequest_dtor_UgcPagedContentListResult

// @f4 0x1426239b0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_UgcPagedContentListResult {
struct InnerData
{
    uint8_t unknown000[0x258];
    uint8_t unknown258;
};

struct OuterObject
{
    uint8_t unknown000[0x22648];
    InnerData* unknown22648;
};

uint8_t* bnet_BaseHttpRequest_GetAdditionalInfo(OuterObject* object);

uint8_t* bnet_HttpRequest_GetAdditionalInfo_UgcPagedContentListResult(OuterObject* object)
{
    InnerData* data = object->unknown22648;
    if (data != NULL)
        return &data->unknown258;
    return bnet_BaseHttpRequest_GetAdditionalInfo(object);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_UgcPagedContentListResult

// @f4 0x1426239d0
namespace ns_bnet_HttpRequest_GetBody_UgcPagedContentListResult {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_UgcPagedContentListResult(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_UgcPagedContentListResult

// @f4 0x1426239f0
void* bnet_HttpRequest_GetBodySize_UgcPagedContentListResult(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x142623a00
namespace ns_bnet_HttpRequest_GetOperationId_UgcPagedContentListResult {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_UgcPagedContentListResult(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_UgcPagedContentListResult

// @f4 0x142623ab0
namespace ns_bnet_HttpRequest_GetSetupError_UgcPagedContentListResult {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_UgcPagedContentListResult(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_UgcPagedContentListResult

// @f4 0x142623ac0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_UgcPagedContentListResult {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_UgcPagedContentListResult(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_UgcPagedContentListResult

// @f4 0x142623af0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_UgcPagedContentListResult {
struct SubObject
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
};

struct Object
{
    uint8_t unknown000[0x248];
    SubObject sub;
};

struct Root
{
    uint8_t unknown000[0x22648];
    Object* unknown22648;
};

void bnet_impl_detail_FixedString_Append_char_512(SubObject* sub);

void bnet_HttpRequest_SetAdditionalInfo_UgcPagedContentListResult(Root* root)
{
    Object* object = root->unknown22648;
    if (object->sub.unknown008 != 0)
        return;
    SubObject* sub = &object->sub;
    sub->unknown008 = 0;
    sub->unknown010 = 0;
    bnet_impl_detail_FixedString_Append_char_512(sub);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_UgcPagedContentListResult

// @f4 0x142623b30
namespace ns_bnet_HttpRequest_SetError_UgcPagedContentListResult {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcPagedContentListResult(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_UgcPagedContentListResult(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcPagedContentListResult(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_UgcPagedContentListResult

// @f4 0x142623b70
namespace ns_bnet_HttpRequest_SetOperationId_UgcPagedContentListResult {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_UgcPagedContentListResult(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_UgcPagedContentListResult

// @f4 0x142623cd0
void bnet_HttpRequest_SetSetupError_UgcPagedContentListResult(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x142625850
namespace ns_bnet_HttpRequest_ctor_Count {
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::Count<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > >, 40, 1, bnet::_impl::StdAllocator<bnet::Count<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > >> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_Count

// @f4 0x142625c20
namespace ns_bnet_HttpRequest_dtor_Count {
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
}   // namespace ns_bnet_HttpRequest_dtor_Count

// @f4 0x142626660
namespace ns_bnet_HttpRequest_GetAdditionalInfo_Count {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_Count();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_Count()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_Count

// @f4 0x142626680
namespace ns_bnet_HttpRequest_GetBody_Count {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_Count(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_Count

// @f4 0x1426266a0
void *bnet_HttpRequest_GetBodySize_Count(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<void *const *>(bytes + 0x215f0);
}

// @f4 0x1426266d0
namespace ns_bnet_HttpRequest_GetOperationId_Count {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_Count(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_Count

// @f4 0x142626720
namespace ns_bnet_HttpRequest_GetSetupError_Count {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_Count(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_Count

// @f4 0x142626760
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_Count {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_Count(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_Count

// @f4 0x142626790
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_Count(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x1426267e0
namespace ns_bnet_HttpRequest_SetError_Count {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_Count(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_Count(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_Count(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_Count

// @f4 0x142626820
namespace ns_bnet_HttpRequest_SetOperationId_Count {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_Count(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_Count

// @f4 0x142626980
void bnet_HttpRequest_SetSetupError_Count(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x142627c20
namespace ns_bnet_HttpRequest_ctor_UgcType {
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
namespace UgcType { enum UploadStatus { kZero = 0 }; }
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
bnet::HttpRequest<bnet::Callback<bnet::UgcType::UploadStatus, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_UgcType

// @f4 0x142627f30
namespace ns_bnet_HttpRequest_dtor_UgcType {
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
}   // namespace ns_bnet_HttpRequest_dtor_UgcType

// @f4 0x1426286a0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_UgcType {
struct LargeObject
{
    uint8_t pad00[0x22648];
    void* unk22648;
};

void* bnet_BaseHttpRequest_GetAdditionalInfo();

void* bnet_HttpRequest_GetAdditionalInfo_UgcType(LargeObject* obj)
{
    if (obj->unk22648 != 0)
        return (char*)obj->unk22648 + 0x248;
    return bnet_BaseHttpRequest_GetAdditionalInfo();
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_UgcType

// @f4 0x1426286c0
namespace ns_bnet_HttpRequest_GetBody_UgcType {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_UgcType(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_UgcType

// @f4 0x1426286f0
void* bnet_HttpRequest_GetBodySize_UgcType(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x142628720
namespace ns_bnet_HttpRequest_GetOperationId_UgcType {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_UgcType(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_UgcType

// @f4 0x142628730
namespace ns_bnet_HttpRequest_GetSetupError_UgcType {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_UgcType(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_UgcType

// @f4 0x142628760
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_UgcType {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_UgcType(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_UgcType

// @f4 0x142628980
namespace ns_bnet_HttpRequest_SetAdditionalInfo_UgcType {
struct SubObject
{
    uint8_t unknown000[8];
    uint64_t unknown238;
    uint8_t unknown240;
};

struct Object
{
    uint8_t unknown000[0x238];
    SubObject sub;
};

struct Root
{
    uint8_t unknown000[0x22648];
    Object* unknown22648;
};

void bnet_impl_detail_FixedString_Append_char_512(SubObject* sub);

void bnet_HttpRequest_SetAdditionalInfo_UgcType(Root* root)
{
    Object* object = root->unknown22648;
    if (object->sub.unknown238 != 0)
        return;
    SubObject* sub = &object->sub;
    sub->unknown238 = 0;
    sub->unknown240 = 0;
    bnet_impl_detail_FixedString_Append_char_512(sub);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_UgcType

// @f4 0x1426289c0
namespace ns_bnet_HttpRequest_SetError_UgcType {
struct Nested {
    uint8_t unknown000[0x18];
    void* unknown018;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_UgcType(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_UgcType(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown018 = value;
    bnet_impl_UniquePtrFactory_StaticCast_UgcType(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_UgcType

// @f4 0x142628a00
namespace ns_bnet_HttpRequest_SetOperationId_UgcType {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_UgcType(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_UgcType

// @f4 0x142628b60
void bnet_HttpRequest_SetSetupError_UgcType(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x1426293e0
namespace ns_bnet_HttpRequest_ctor_UniquePtr_UgcContent {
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
class UgcContent;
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_UniquePtr_UgcContent

// @f4 0x142629b00
namespace ns_bnet_HttpRequest_dtor_UniquePtr_UgcContent {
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
}   // namespace ns_bnet_HttpRequest_dtor_UniquePtr_UgcContent

// @f4 0x142629fc0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_UniquePtr_UgcContent {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_UniquePtr_UgcContent();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_UniquePtr_UgcContent()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_UniquePtr_UgcContent

// @f4 0x142629fe0
namespace ns_bnet_HttpRequest_GetBody_UniquePtr_UgcContent {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_UniquePtr_UgcContent(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_UniquePtr_UgcContent

// @f4 0x14262a000
void* bnet_HttpRequest_GetBodySize_UniquePtr_UgcContent(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x14262a010
namespace ns_bnet_HttpRequest_GetOperationId_UniquePtr_UgcContent {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_UniquePtr_UgcContent(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_UniquePtr_UgcContent

// @f4 0x14262a090
// Virtual slot 1 of bnet::UgcContentRequest / bnet::HttpRequest<...> (src: RTTI).
// Returns the request's response value stored at offset 0x22660.
struct UgcContentRequestData
{
    char reserved[0x22660];
    __int64 responseValue;
};

__int64 bnet_HttpRequest_GetSetupError_UniquePtr_UgcContent(UgcContentRequestData* self)
{
    return self->responseValue;
}

// @f4 0x14262a0a0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_UniquePtr_UgcContent {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_UniquePtr_UgcContent(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_UniquePtr_UgcContent

// @f4 0x14262a0d0
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_UniquePtr_UgcContent(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x14262a110
namespace ns_bnet_HttpRequest_SetError_UniquePtr_UgcContent {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcContent(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_UniquePtr_UgcContent(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcContent(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_UniquePtr_UgcContent

// @f4 0x14262a150
namespace ns_bnet_HttpRequest_SetOperationId_UniquePtr_UgcContent {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_UniquePtr_UgcContent(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_UniquePtr_UgcContent

// @f4 0x14262a2b0
void bnet_HttpRequest_SetSetupError_UniquePtr_UgcContent(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x14262a4b0
namespace ns_bnet_HttpRequest_ctor_UgcUploadDetails {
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
class UgcUploadDetails;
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UgcUploadDetails>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_UgcUploadDetails

// @f4 0x14262a770
namespace ns_bnet_HttpRequest_dtor_UgcUploadDetails {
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
}   // namespace ns_bnet_HttpRequest_dtor_UgcUploadDetails

// @f4 0x14262ade0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_UgcUploadDetails {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_UgcUploadDetails();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_UgcUploadDetails()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_UgcUploadDetails

// @f4 0x14262ae00
namespace ns_bnet_HttpRequest_GetBody_UgcUploadDetails {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_UgcUploadDetails(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_UgcUploadDetails

// @f4 0x14262ae20
void* bnet_HttpRequest_GetBodySize_UgcUploadDetails(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x14262ae40
namespace ns_bnet_HttpRequest_GetOperationId_UgcUploadDetails {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_UgcUploadDetails(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_UgcUploadDetails

// @f4 0x14262af70
namespace ns_bnet_HttpRequest_GetSetupError_UgcUploadDetails {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_UgcUploadDetails(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_UgcUploadDetails

// @f4 0x14262af90
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_UgcUploadDetails {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_UgcUploadDetails(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_UgcUploadDetails

// @f4 0x14262afa0
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_UgcUploadDetails(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x14262afe0
namespace ns_bnet_HttpRequest_SetError_UgcUploadDetails {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_UgcUploadDetails(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_UgcUploadDetails(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_UgcUploadDetails(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_UgcUploadDetails

// @f4 0x14262b020
namespace ns_bnet_HttpRequest_SetOperationId_UgcUploadDetails {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_UgcUploadDetails(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_UgcUploadDetails

// @f4 0x14262b180
void bnet_HttpRequest_SetSetupError_UgcUploadDetails(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x14262bcb0
namespace ns_bnet_HttpRequest_ctor_UgcCreationResult {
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
class UgcCreationResult;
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_UgcCreationResult

// @f4 0x14262c8a0
struct Member_14262c8a0 {
    ~Member_14262c8a0();   // 0x14260c2a0
};

struct Base_14262c8a0 {
    virtual ~Base_14262c8a0();   // 0x14260c030
};

struct HttpRequest_14262c8a0 : public Base_14262c8a0 {
    char unk08[0x215d0];
    Member_14262c8a0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14262c8a0();
};

// src: PDB 1.10.155
HttpRequest_14262c8a0::~HttpRequest_14262c8a0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}

// @f4 0x14262d020
namespace ns_bnet_HttpRequest_GetAdditionalInfo_UgcCreationResult {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_UgcCreationResult();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_UgcCreationResult()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_UgcCreationResult

// @f4 0x14262d040
namespace ns_bnet_HttpRequest_GetBody_UgcCreationResult {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_UgcCreationResult(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_UgcCreationResult

// @f4 0x14262d060
void* bnet_HttpRequest_GetBodySize_UgcCreationResult(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x14262d090
namespace ns_bnet_HttpRequest_GetOperationId_UgcCreationResult {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_UgcCreationResult(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_UgcCreationResult

// @f4 0x14262d0c0
namespace ns_bnet_HttpRequest_GetSetupError_UgcCreationResult {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_UgcCreationResult(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_UgcCreationResult

// @f4 0x14262d0e0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_UgcCreationResult {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_UgcCreationResult(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_UgcCreationResult

// @f4 0x14262d0f0
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_UgcCreationResult(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x14262d130
namespace ns_bnet_HttpRequest_SetError_UgcCreationResult {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcCreationResult(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_UgcCreationResult(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcCreationResult(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_UgcCreationResult

// @f4 0x14262d170
namespace ns_bnet_HttpRequest_SetOperationId_UgcCreationResult {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_UgcCreationResult(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_UgcCreationResult

// @f4 0x14262d2d0
void bnet_HttpRequest_SetSetupError_UgcCreationResult(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x14262e470
namespace ns_bnet_HttpRequest_ctor_UgcContent_25 {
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
class UgcContent;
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_UgcContent_25

// @f4 0x14262e600
namespace ns_bnet_HttpRequest_dtor_UgcContent_25 {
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
}   // namespace ns_bnet_HttpRequest_dtor_UgcContent_25

// @f4 0x14262eac0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_UgcContent_25 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_UgcContent_25();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_UgcContent_25()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_UgcContent_25

// @f4 0x14262eae0
namespace ns_bnet_HttpRequest_GetBody_UgcContent_25 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_UgcContent_25(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_UgcContent_25

// @f4 0x14262eb00
void* bnet_HttpRequest_GetBodySize_UgcContent_25(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x14262eb10
namespace ns_bnet_HttpRequest_GetOperationId_UgcContent_25 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_UgcContent_25(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_UgcContent_25

// @f4 0x14262eb20
namespace ns_bnet_HttpRequest_GetSetupError_UgcContent_25 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_UgcContent_25(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_UgcContent_25

// @f4 0x14262eb30
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_UgcContent_25 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_UgcContent_25(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_UgcContent_25

// @f4 0x14262eb40
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_UgcContent_25(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x14262eb80
namespace ns_bnet_HttpRequest_SetError_UgcContent_25 {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_FixedVector_UgcContent_25(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_UgcContent_25(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_FixedVector_UgcContent_25(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_UgcContent_25

// @f4 0x14262ebc0
namespace ns_bnet_HttpRequest_SetOperationId_UgcContent_25 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_UgcContent_25(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_UgcContent_25

// @f4 0x14262ed20
void bnet_HttpRequest_SetSetupError_UgcContent_25(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x14262f680
namespace ns_bnet_HttpRequest_ctor_UgcListCategoriesResult {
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
class UgcListCategoriesResult;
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_UgcListCategoriesResult

// @f4 0x14262f980
namespace ns_bnet_HttpRequest_dtor_UgcListCategoriesResult {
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
}   // namespace ns_bnet_HttpRequest_dtor_UgcListCategoriesResult

// @f4 0x1426302c0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_UgcListCategoriesResult {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_UgcListCategoriesResult();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_UgcListCategoriesResult()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_UgcListCategoriesResult

// @f4 0x1426302e0
namespace ns_bnet_HttpRequest_GetBody_UgcListCategoriesResult {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_UgcListCategoriesResult(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_UgcListCategoriesResult

// @f4 0x142630300
void* bnet_HttpRequest_GetBodySize_UgcListCategoriesResult(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x142630310
namespace ns_bnet_HttpRequest_GetOperationId_UgcListCategoriesResult {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_UgcListCategoriesResult(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_UgcListCategoriesResult

// @f4 0x142630340
namespace ns_bnet_HttpRequest_GetSetupError_UgcListCategoriesResult {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_UgcListCategoriesResult(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_UgcListCategoriesResult

// @f4 0x142630380
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_UgcListCategoriesResult {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_UgcListCategoriesResult(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_UgcListCategoriesResult

// @f4 0x1426303b0
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_UgcListCategoriesResult(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x1426303f0
namespace ns_bnet_HttpRequest_SetError_UgcListCategoriesResult {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcListCategoriesResult(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_UgcListCategoriesResult(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcListCategoriesResult(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_UgcListCategoriesResult

// @f4 0x142630430
namespace ns_bnet_HttpRequest_SetOperationId_UgcListCategoriesResult {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_UgcListCategoriesResult(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_UgcListCategoriesResult

// @f4 0x142630590
void bnet_HttpRequest_SetSetupError_UgcListCategoriesResult(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x142631970
namespace ns_bnet_HttpRequest_ctor_32_16 {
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> >, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> >> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_32_16

// @f4 0x142631bc0
namespace ns_bnet_HttpRequest_dtor_32_16 {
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
}   // namespace ns_bnet_HttpRequest_dtor_32_16

// @f4 0x142632600
namespace ns_bnet_HttpRequest_GetAdditionalInfo_32_16 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_32_16();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_32_16()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_32_16

// @f4 0x142632620
namespace ns_bnet_HttpRequest_GetBody_32_16 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_32_16(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_32_16

// @f4 0x142632640
void* bnet_HttpRequest_GetBodySize_32_16(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x142632660
namespace ns_bnet_HttpRequest_GetOperationId_32_16 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_32_16(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_32_16

// @f4 0x142632690
namespace ns_bnet_HttpRequest_GetSetupError_32_16 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_32_16(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_32_16

// @f4 0x1426326d0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_32_16 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_32_16(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_32_16

// @f4 0x1426326f0
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_32_16(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x142632730
namespace ns_bnet_HttpRequest_SetError_32_16 {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_32_16(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_32_16(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_32_16(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_32_16

// @f4 0x142632770
namespace ns_bnet_HttpRequest_SetOperationId_32_16 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_32_16(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_32_16

// @f4 0x1426328d0
void bnet_HttpRequest_SetSetupError_32_16(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x142633960
namespace ns_bnet_HttpRequest_ctor_Platform {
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
enum Platform { kZero = 0 };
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_Platform

// @f4 0x142633b30
namespace ns_bnet_HttpRequest_dtor_Platform {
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
}   // namespace ns_bnet_HttpRequest_dtor_Platform

// @f4 0x142634360
namespace ns_bnet_HttpRequest_GetAdditionalInfo_Platform {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_Platform();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_Platform()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_Platform

// @f4 0x142634380
namespace ns_bnet_HttpRequest_GetBody_Platform {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_Platform(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_Platform

// @f4 0x1426343a0
void* bnet_HttpRequest_GetBodySize_Platform(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x1426343c0
namespace ns_bnet_HttpRequest_GetOperationId_Platform {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_Platform(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_Platform

// @f4 0x1426343f0
namespace ns_bnet_HttpRequest_GetSetupError_Platform {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_Platform(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_Platform

// @f4 0x142634420
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_Platform {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_Platform(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_Platform

// @f4 0x1426345c0
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_Platform(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x142634600
namespace ns_bnet_HttpRequest_SetError_Platform {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_Platform(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_Platform(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_Platform(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_Platform

// @f4 0x142634640
namespace ns_bnet_HttpRequest_SetOperationId_Platform {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_Platform(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_Platform

// @f4 0x1426347a0
void bnet_HttpRequest_SetSetupError_Platform(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x142635770
namespace ns_bnet_HttpRequest_ctor_128_8 {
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> >, 8, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> >> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_128_8

// @f4 0x142635950
namespace ns_bnet_HttpRequest_dtor_128_8 {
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
}   // namespace ns_bnet_HttpRequest_dtor_128_8

// @f4 0x1426362b0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_128_8 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_128_8();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_128_8()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_128_8

// @f4 0x1426362d0
namespace ns_bnet_HttpRequest_GetBody_128_8 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_128_8(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_128_8

// @f4 0x1426362f0
void* bnet_HttpRequest_GetBodySize_128_8(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x142636310
namespace ns_bnet_HttpRequest_GetOperationId_128_8 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_128_8(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_128_8

// @f4 0x142636340
namespace ns_bnet_HttpRequest_GetSetupError_128_8 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_128_8(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_128_8

// @f4 0x142636370
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_128_8 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_128_8(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_128_8

// @f4 0x142636390
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_128_8(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x1426363d0
namespace ns_bnet_HttpRequest_SetError_128_8 {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_128_8(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_128_8(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_128_8(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_128_8

// @f4 0x142636410
namespace ns_bnet_HttpRequest_SetOperationId_128_8 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_128_8(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_128_8

// @f4 0x142636570
void bnet_HttpRequest_SetSetupError_128_8(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x142637320
namespace ns_bnet_HttpRequest_ctor_UgcAuthor {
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
class UgcAuthor;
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcAuthor, 20, 1, bnet::_impl::StdAllocator<bnet::UgcAuthor> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_UgcAuthor

// @f4 0x142637570
namespace ns_bnet_HttpRequest_dtor_UgcAuthor {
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
}   // namespace ns_bnet_HttpRequest_dtor_UgcAuthor

// @f4 0x142637c60
namespace ns_bnet_HttpRequest_GetAdditionalInfo_UgcAuthor {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_UgcAuthor();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_UgcAuthor()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_UgcAuthor

// @f4 0x142637c80
namespace ns_bnet_HttpRequest_GetBody_UgcAuthor {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_UgcAuthor(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_UgcAuthor

// @f4 0x142637ca0
void* bnet_HttpRequest_GetBodySize_UgcAuthor(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x142637cc0
namespace ns_bnet_HttpRequest_GetOperationId_UgcAuthor {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_UgcAuthor(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_UgcAuthor

// @f4 0x142637cf0
namespace ns_bnet_HttpRequest_GetSetupError_UgcAuthor {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_UgcAuthor(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_UgcAuthor

// @f4 0x142637d10
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_UgcAuthor {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_UgcAuthor(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_UgcAuthor

// @f4 0x142637d30
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_UgcAuthor(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x142637d70
namespace ns_bnet_HttpRequest_SetError_UgcAuthor {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_UgcAuthor(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_UgcAuthor(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_UgcAuthor(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_UgcAuthor

// @f4 0x142637db0
namespace ns_bnet_HttpRequest_SetOperationId_UgcAuthor {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_UgcAuthor(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_UgcAuthor

// @f4 0x142637f10
void bnet_HttpRequest_SetSetupError_UgcAuthor(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x142638520
namespace ns_bnet_HttpRequest_ctor_UgcNotification {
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
class UgcNotification;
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcNotification, 20, 1, bnet::_impl::StdAllocator<bnet::UgcNotification> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_UgcNotification

// @f4 0x1426388c0
namespace ns_bnet_HttpRequest_dtor_UgcNotification {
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
}   // namespace ns_bnet_HttpRequest_dtor_UgcNotification

// @f4 0x1426390a0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_UgcNotification {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_UgcNotification();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_UgcNotification()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_UgcNotification

// @f4 0x1426390c0
namespace ns_bnet_HttpRequest_GetBody_UgcNotification {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_UgcNotification(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_UgcNotification

// @f4 0x1426390e0
namespace ns_bnet_HttpRequest_GetBodySize_UgcNotification {
struct Value;

struct Object
{
    Value* bnet_HttpRequest_GetBodySize_UgcNotification() const;

    uint8_t          unk00000[0x215F0];
    Value* value; // 0x215F0
};

// Returns the value at 0x215F0.
Value* Object::bnet_HttpRequest_GetBodySize_UgcNotification() const
{
    return value;
}
}   // namespace ns_bnet_HttpRequest_GetBodySize_UgcNotification

// @f4 0x142639100
namespace ns_bnet_HttpRequest_GetOperationId_UgcNotification {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_UgcNotification(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_UgcNotification

// @f4 0x142639230
namespace ns_bnet_HttpRequest_GetSetupError_UgcNotification {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_UgcNotification(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_UgcNotification

// @f4 0x142639250
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_UgcNotification {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_UgcNotification(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_UgcNotification

// @f4 0x142639270
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_UgcNotification(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x1426392b0
namespace ns_bnet_HttpRequest_SetError_UgcNotification {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_UgcNotification(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_UgcNotification(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_UgcNotification(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_UgcNotification

// @f4 0x1426392f0
namespace ns_bnet_HttpRequest_SetOperationId_UgcNotification {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_UgcNotification(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_UgcNotification

// @f4 0x142639450
void bnet_HttpRequest_SetSetupError_UgcNotification(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x14263b280
namespace ns_bnet_HttpRequest_ctor_10_16 {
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

void bnet_HttpRequest_AddUserAgentHeader_FixedVector(void* self, const void* globalInfo);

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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<const bnet::_impl::FixedVector<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> >, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> >> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    bnet_HttpRequest_AddUserAgentHeader_FixedVector(this, globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_10_16

// @f4 0x14263b470
namespace ns_bnet_HttpRequest_dtor_10_16 {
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
}   // namespace ns_bnet_HttpRequest_dtor_10_16

// @f4 0x14263be10
namespace ns_bnet_HttpRequest_GetAdditionalInfo_10_16 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_10_16();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_10_16()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_10_16

// @f4 0x14263be30
namespace ns_bnet_HttpRequest_GetBody_10_16 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_10_16(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_10_16

// @f4 0x14263be50
void* bnet_HttpRequest_GetBodySize_10_16(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x14263be60
namespace ns_bnet_HttpRequest_GetOperationId_10_16 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_10_16(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_10_16

// @f4 0x14263be70
namespace ns_bnet_HttpRequest_GetSetupError_10_16 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_10_16(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_10_16

// @f4 0x14263be90
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_10_16 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_10_16(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_10_16

// @f4 0x14263bea0
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_10_16(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x14263bee0
namespace ns_bnet_HttpRequest_SetError_10_16 {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_10_16(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_10_16

// @f4 0x14263bf20
namespace ns_bnet_HttpRequest_SetOperationId_10_16 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_10_16(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_10_16

// @f4 0x14263c080
void bnet_HttpRequest_SetSetupError_10_16(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x14263e390
namespace ns_bnet_HttpRequest_ctor_UgcReleaseNote {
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
class UgcReleaseNote;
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
bnet::HttpRequest<bnet::Callback<bnet::UgcReleaseNote, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_UgcReleaseNote

// @f4 0x14263e5a0
namespace ns_bnet_HttpRequest_dtor_UgcReleaseNote {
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
}   // namespace ns_bnet_HttpRequest_dtor_UgcReleaseNote

// @f4 0x14263f240
namespace ns_bnet_HttpRequest_GetAdditionalInfo_UgcReleaseNote {
struct Inner {
    char pad00[0x578];
    char member[1];  // 578
};
struct Object {
    char pad00[0x22648];
    Inner* inner;  // 22648
};
void* bnet_BaseHttpRequest_GetAdditionalInfo(Object* object);

// The member at +0x578 of the inner object, or bnet_BaseHttpRequest_GetAdditionalInfo's answer when there is none.
void* bnet_HttpRequest_GetAdditionalInfo_UgcReleaseNote(Object* object)
{
    Inner* inner = object->inner;
    if (inner) {
        return inner->member;
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(object);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_UgcReleaseNote

// @f4 0x14263f260
namespace ns_bnet_HttpRequest_GetBody_UgcReleaseNote {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_UgcReleaseNote(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_UgcReleaseNote

// @f4 0x14263f280
void* bnet_HttpRequest_GetBodySize_UgcReleaseNote(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x14263f2a0
namespace ns_bnet_HttpRequest_GetOperationId_UgcReleaseNote {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_UgcReleaseNote(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_UgcReleaseNote

// @f4 0x14263f2b0
namespace ns_bnet_HttpRequest_GetSetupError_UgcReleaseNote {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_UgcReleaseNote(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_UgcReleaseNote

// @f4 0x14263f2d0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_UgcReleaseNote {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_UgcReleaseNote(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_UgcReleaseNote

// @f4 0x14263f2e0
void bnet_impl_detail_FixedString_Append_char_512(void* request);

// Resets the request slot embedded in the inner object and forwards it when no request is active.
void bnet_HttpRequest_SetAdditionalInfo_UgcReleaseNote(void* self)
{
    char* inner = *(char**)((char*)self + 0x22648);
    if (*(void**)(inner + 0x570) == nullptr) {
        char* slot = inner + 0x568;
        *(void**)(slot + 8) = nullptr;
        *(bool*)(slot + 0x10) = false;
        return bnet_impl_detail_FixedString_Append_char_512(slot);
    }
}

// @f4 0x14263f320
uint64_t bnet_impl_UniquePtrFactory_StaticCast_UgcReleaseNote(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t bnet_HttpRequest_SetError_UgcReleaseNote(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x22648);
    *reinterpret_cast<uint64_t*>(value1 + 0x348) = arg3;
    bnet_impl_UniquePtrFactory_StaticCast_UgcReleaseNote(arg2, arg1 + 0x22648, arg3, arg4, 0);
    return arg2;
}

// @f4 0x14263f370
namespace ns_bnet_HttpRequest_SetOperationId_UgcReleaseNote {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_UgcReleaseNote(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_UgcReleaseNote

// @f4 0x14263f4d0
void bnet_HttpRequest_SetSetupError_UgcReleaseNote(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x14264c750
namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_ctor {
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
bnet::HttpRequest<bnet::Callback<bool, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_ctor

// @f4 0x14264c950
namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_dtor {
namespace bnet
{
    class HttpResponseInfo;

    template <typename Sig, typename Arg>
    class Callback;

    class HttpRequestBase_bnet_BaseHttpRequest_dtor
    {
    public:
        ~HttpRequestBase_bnet_BaseHttpRequest_dtor();
        virtual void* FUN_vdtor(uint32_t flags);
        char base[0x215d0];
    };

    class Buffer_bnet_impl_JsonBuilder_dtor
    {
    public:
        ~Buffer_bnet_impl_JsonBuilder_dtor();
        char data[0x70];
    };

    template <typename T>
    class HttpRequest : public HttpRequestBase_bnet_BaseHttpRequest_dtor
    {
    public:
        virtual ~HttpRequest();

        Buffer_bnet_impl_JsonBuilder_dtor buffer;    // 0x215d8
        char pad[0x22648 - 0x215d8 - 0x70];
        void* callbackContext;          // 0x22648
        void (*callbackRelease)(void*); // 0x22650
    };

    template <typename T>
    HttpRequest<T>::~HttpRequest()
    {
        if (callbackRelease)
            callbackRelease(callbackContext);
        callbackContext = 0;
    }

    template class HttpRequest<Callback<bool, HttpResponseInfo> >;
}
}   // namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_dtor

// @f4 0x14264cd20
namespace ns_bnet_HttpRequest_GetAdditionalInfo_bool {
struct LargeObject
{
    uint8_t pad00[0x22648];
    void* unk22648;
};

void* bnet_BaseHttpRequest_GetAdditionalInfo();

void* bnet_HttpRequest_GetAdditionalInfo_bool(LargeObject* obj)
{
    if (obj->unk22648 != 0)
        return (char*)obj->unk22648 + 0x248;
    return bnet_BaseHttpRequest_GetAdditionalInfo();
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_bool

// @f4 0x14264cd80
namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_GetBody {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_GetBody(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_GetBody

// @f4 0x14264cda0
void* bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x14264cdb0
namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_GetOperationId {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_GetOperationId

// @f4 0x14264cdc0
namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_GetSetupError {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_GetSetupError

// @f4 0x14264cdd0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_bool {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_bool(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_bool

// @f4 0x14264cde0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_bool {
struct SubObject
{
    uint8_t unknown000[8];
    uint64_t unknown238;
    uint8_t unknown240;
};

struct Object
{
    uint8_t unknown000[0x238];
    SubObject sub;
};

struct Root
{
    uint8_t unknown000[0x22648];
    Object* unknown22648;
};

void bnet_impl_detail_FixedString_Append_char_512(SubObject* sub);

void bnet_HttpRequest_SetAdditionalInfo_bool(Root* root)
{
    Object* object = root->unknown22648;
    if (object->sub.unknown238 != 0)
        return;
    SubObject* sub = &object->sub;
    sub->unknown238 = 0;
    sub->unknown240 = 0;
    bnet_impl_detail_FixedString_Append_char_512(sub);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_bool

// @f4 0x14264ce20
namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_SetError {
struct Nested {
    uint8_t unknown000[0x18];
    void* unknown018;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_bool(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_SetError(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown018 = value;
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_bool(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_SetError

// @f4 0x14264ce60
namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_SetOperationId {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_SetOperationId(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_SetOperationId

// @f4 0x14264cfc0
void bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x142650240
namespace ns_bnet_HttpRequest_ctor_AccountLinkingResult {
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
class AccountLinkingResult;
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_AccountLinkingResult

// @f4 0x1426505e0
namespace ns_bnet_HttpRequest_dtor_AccountLinkingResult {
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
}   // namespace ns_bnet_HttpRequest_dtor_AccountLinkingResult

// @f4 0x142650e40
namespace ns_bnet_HttpRequest_GetAdditionalInfo_AccountLinkingResult {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_AccountLinkingResult();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_AccountLinkingResult()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_AccountLinkingResult

// @f4 0x142650ec0
namespace ns_bnet_HttpRequest_GetBody_AccountLinkingResult {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_AccountLinkingResult(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_AccountLinkingResult

// @f4 0x142650ee0
void* bnet_HttpRequest_GetBodySize_AccountLinkingResult(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x142650ef0
namespace ns_bnet_HttpRequest_GetOperationId_AccountLinkingResult {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_AccountLinkingResult(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_AccountLinkingResult

// @f4 0x142650f10
namespace ns_bnet_HttpRequest_GetSetupError_AccountLinkingResult {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_AccountLinkingResult(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_AccountLinkingResult

// @f4 0x142650f50
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_AccountLinkingResult {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_AccountLinkingResult(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_AccountLinkingResult

// @f4 0x142650f60
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_AccountLinkingResult(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x142651000
namespace ns_bnet_HttpRequest_SetError_AccountLinkingResult {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_AccountLinkingResult(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_AccountLinkingResult(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_AccountLinkingResult(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_AccountLinkingResult

// @f4 0x142651040
namespace ns_bnet_HttpRequest_SetOperationId_AccountLinkingResult {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_AccountLinkingResult(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_AccountLinkingResult

// @f4 0x1426511a0
void bnet_HttpRequest_SetSetupError_AccountLinkingResult(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x14265d9c0
namespace ns_bnet_HttpRequest_ctor_TwitchAccountInfoResult {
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
class TwitchAccountInfoResult;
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::TwitchAccountInfoResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_TwitchAccountInfoResult

// @f4 0x14265dc90
namespace ns_bnet_HttpRequest_dtor_TwitchAccountInfoResult {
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
}   // namespace ns_bnet_HttpRequest_dtor_TwitchAccountInfoResult

// @f4 0x14265e330
namespace ns_bnet_HttpRequest_GetAdditionalInfo_TwitchAccountInfoResult {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_TwitchAccountInfoResult();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_TwitchAccountInfoResult()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_TwitchAccountInfoResult

// @f4 0x14265e380
namespace ns_bnet_HttpRequest_GetBody_TwitchAccountInfoResult {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_TwitchAccountInfoResult(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_TwitchAccountInfoResult

// @f4 0x14265e3a0
void* bnet_HttpRequest_GetBodySize_TwitchAccountInfoResult(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x14265e3c0
namespace ns_bnet_HttpRequest_GetOperationId_TwitchAccountInfoResult {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_TwitchAccountInfoResult(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_TwitchAccountInfoResult

// @f4 0x14265e3d0
namespace ns_bnet_HttpRequest_GetSetupError_TwitchAccountInfoResult {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_TwitchAccountInfoResult(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_TwitchAccountInfoResult

// @f4 0x14265e440
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_TwitchAccountInfoResult {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_TwitchAccountInfoResult(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_TwitchAccountInfoResult

// @f4 0x14265e450
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_TwitchAccountInfoResult(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x14265e490
namespace ns_bnet_HttpRequest_SetError_TwitchAccountInfoResult {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_TwitchAccountInfoResult(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_TwitchAccountInfoResult(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_TwitchAccountInfoResult(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_TwitchAccountInfoResult

// @f4 0x14265e4d0
namespace ns_bnet_HttpRequest_SetOperationId_TwitchAccountInfoResult {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_TwitchAccountInfoResult(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_TwitchAccountInfoResult

// @f4 0x14265e630
void bnet_HttpRequest_SetSetupError_TwitchAccountInfoResult(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x14265f410
namespace ns_bnet_HttpRequest_ctor_SessionValidateResult {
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
class SessionValidateResult;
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::SessionValidateResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_SessionValidateResult

// @f4 0x14265f740
namespace ns_bnet_HttpRequest_dtor_SessionValidateResult {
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
}   // namespace ns_bnet_HttpRequest_dtor_SessionValidateResult

// @f4 0x14265fe20
namespace ns_bnet_HttpRequest_GetAdditionalInfo_SessionValidateResult {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_SessionValidateResult();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_SessionValidateResult()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_SessionValidateResult

// @f4 0x14265fe40
namespace ns_bnet_HttpRequest_GetBody_SessionValidateResult {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_SessionValidateResult(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_SessionValidateResult

// @f4 0x14265fe60
void* bnet_HttpRequest_GetBodySize_SessionValidateResult(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x14265fe80
namespace ns_bnet_HttpRequest_GetOperationId_SessionValidateResult {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_SessionValidateResult(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_SessionValidateResult

// @f4 0x14265fe90
namespace ns_bnet_HttpRequest_GetSetupError_SessionValidateResult {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_SessionValidateResult(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_SessionValidateResult

// @f4 0x14265feb0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_SessionValidateResult {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_SessionValidateResult(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_SessionValidateResult

// @f4 0x14265fec0
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_SessionValidateResult(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x14265ff00
namespace ns_bnet_HttpRequest_SetError_SessionValidateResult {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_SessionValidateResult(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_SessionValidateResult(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_SessionValidateResult(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_SessionValidateResult

// @f4 0x14265ff40
namespace ns_bnet_HttpRequest_SetOperationId_SessionValidateResult {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_SessionValidateResult(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_SessionValidateResult

// @f4 0x1426600a0
void bnet_HttpRequest_SetSetupError_SessionValidateResult(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x1426603d0
namespace ns_bnet_HttpRequest_ctor_AccountInfoResult {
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
class AccountInfoResult;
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::AccountInfoResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_AccountInfoResult

// @f4 0x1426605d0
namespace ns_bnet_HttpRequest_dtor_AccountInfoResult {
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
}   // namespace ns_bnet_HttpRequest_dtor_AccountInfoResult

// @f4 0x142660c30
namespace ns_bnet_HttpRequest_GetAdditionalInfo_AccountInfoResult {
struct LocalCallback {
    char pad000[0x258];
    char response[8];  // 258
};

// The shared empty response.
void* bnet_BaseHttpRequest_GetAdditionalInfo();

// Stand-in for bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::AccountInfoResult>, bnet::HttpResponseInfo>>.
struct LocalHttpRequest {
    char pad00000[0x22648];
    LocalCallback* callback;  // 22648

    void* bnet_HttpRequest_GetAdditionalInfo_AccountInfoResult();
};

// src: RTTI - bnet::HttpRequest<...AccountInfoResult...>, virtual function slot 5: the callback's response info,
// or the shared empty one.
void* LocalHttpRequest::bnet_HttpRequest_GetAdditionalInfo_AccountInfoResult()
{
    if (callback != NULL)
    {
        return callback->response;
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo();
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_AccountInfoResult

// @f4 0x142660c80
// A large object that keeps its payload either in the heap block it points at or in its own inline area.
// src: reasoned name
struct BigBuffer {
    char pad00000[0x215d8];
    void* data;            // 0x215d8
    char pad215e0[8];
    void* inlineMark;      // 0x215e8
    char pad215f0[8];
    char inlineStorage[1]; // 0x215f8
};

// Returns the inline area while the object still points at the marker, otherwise the heap block.
// src: reasoned name
void* BigBuffer_GetData(BigBuffer* self)
{
    void* data = self->data;
    if (self->inlineMark == data)
        return self->inlineStorage;
    return data;
}

// @f4 0x142660ca0
void* bnet_HttpRequest_GetBodySize_AccountInfoResult(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x142660cc0
namespace ns_bnet_HttpRequest_GetOperationId_AccountInfoResult {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_AccountInfoResult(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_AccountInfoResult

// @f4 0x142660cd0
namespace ns_bnet_HttpRequest_GetSetupError_AccountInfoResult {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_AccountInfoResult(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_AccountInfoResult

// @f4 0x142660cf0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_AccountInfoResult {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_AccountInfoResult(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_AccountInfoResult

// @f4 0x142660d00
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_AccountInfoResult(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x142660d40
namespace ns_bnet_HttpRequest_SetError_AccountInfoResult {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_AccountInfoResult(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_AccountInfoResult(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_AccountInfoResult(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_AccountInfoResult

// @f4 0x142660d80
namespace ns_bnet_HttpRequest_SetOperationId_AccountInfoResult {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_AccountInfoResult(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_AccountInfoResult

// @f4 0x142660ee0
void bnet_HttpRequest_SetSetupError_AccountInfoResult(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x142664e80
namespace ns_bnet_HttpRequest_ctor_ExternalIdAccountInfo {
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
class ExternalIdAccountInfo;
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::ExternalIdAccountInfo, 4, 1, bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_ExternalIdAccountInfo

// @f4 0x1426654a0
namespace ns_bnet_HttpRequest_dtor_ExternalIdAccountInfo {
extern void bnet_BaseHttpRequest_dtor(void* self);
extern void bnet_impl_JsonBuilder_dtor(void* member);

struct __declspec(novtable) HttpRequestBase {
    virtual void vfn0();
    ~HttpRequestBase() {
        bnet_BaseHttpRequest_dtor(this);
    }
    uint8_t pad08[0x215d0];
};

struct HttpRequestMember {
    ~HttpRequestMember() {
        bnet_impl_JsonBuilder_dtor(this);
    }
    uint8_t pad00[0x1070];
};

namespace bnet {
class ExternalIdAccountInfo;
class HttpResponseInfo;

namespace _impl {
template <typename T>
class StdAllocator {};

template <typename T, int N, int M, typename Alloc>
class FixedVector {};
} // namespace _impl

template <typename T>
class UniquePtr {};

template <typename T1, typename T2>
class Callback {};

template <typename CallbackT>
class HttpRequest : public HttpRequestBase {
public:
    HttpRequestMember member;
    void* callbackCtx;
    void (*callbackDestroy)(void*);

    virtual ~HttpRequest();
};
} // namespace bnet

// src: RTTI (vtable at 0x1426654b6)
template <>
bnet::HttpRequest<
    bnet::Callback<
        bnet::UniquePtr<
            bnet::_impl::FixedVector<
                bnet::ExternalIdAccountInfo,
                4,
                1,
                bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo>
            >
        >,
        bnet::HttpResponseInfo
    >
>::~HttpRequest() {
    if (callbackDestroy != 0) {
        callbackDestroy(callbackCtx);
    }
    callbackCtx = 0;
}
}   // namespace ns_bnet_HttpRequest_dtor_ExternalIdAccountInfo

// @f4 0x142666420
namespace ns_bnet_HttpRequest_GetAdditionalInfo_ExternalIdAccountInfo {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_ExternalIdAccountInfo();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_ExternalIdAccountInfo()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_ExternalIdAccountInfo

// @f4 0x142666440
namespace ns_bnet_HttpRequest_GetBody_ExternalIdAccountInfo {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_ExternalIdAccountInfo(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_ExternalIdAccountInfo

// @f4 0x142666460
void* bnet_HttpRequest_GetBodySize_ExternalIdAccountInfo(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x142666490
namespace ns_bnet_HttpRequest_GetOperationId_ExternalIdAccountInfo {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_ExternalIdAccountInfo(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_ExternalIdAccountInfo

// @f4 0x1426664e0
namespace ns_bnet_HttpRequest_GetSetupError_ExternalIdAccountInfo {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_ExternalIdAccountInfo(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_ExternalIdAccountInfo

// @f4 0x142666520
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_ExternalIdAccountInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_ExternalIdAccountInfo(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_ExternalIdAccountInfo

// @f4 0x142666580
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_ExternalIdAccountInfo(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x1426665c0
namespace ns_bnet_HttpRequest_SetError_ExternalIdAccountInfo {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_ExternalIdAccountInfo(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_ExternalIdAccountInfo(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_ExternalIdAccountInfo(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_ExternalIdAccountInfo

// @f4 0x142666600
namespace ns_bnet_HttpRequest_SetOperationId_ExternalIdAccountInfo {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_ExternalIdAccountInfo(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_ExternalIdAccountInfo

// @f4 0x142666760
void bnet_HttpRequest_SetSetupError_ExternalIdAccountInfo(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x142667a20
namespace ns_bnet_HttpRequest_ctor_FixedString_2000 {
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
bnet::HttpRequest<bnet::Callback<bnet::_impl::FixedString<2000, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_FixedString_2000

// @f4 0x142667dd0
namespace ns_bnet_HttpRequest_dtor_FixedString_2000 {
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
}   // namespace ns_bnet_HttpRequest_dtor_FixedString_2000

// @f4 0x142668300
namespace ns_bnet_HttpRequest_GetAdditionalInfo_FixedString_2000 {
struct TargetObject
{
    uint8_t unk00[0x22648];
    void* unk_22648;
};

struct SubObject
{
    uint8_t unk00[0xa38];
};

extern "C" void* bnet_BaseHttpRequest_GetAdditionalInfo(TargetObject* self);

extern "C" void* bnet_HttpRequest_GetAdditionalInfo_FixedString_2000(TargetObject* self)
{
    void* ptr = self->unk_22648;

    if (ptr != nullptr)
    {
        return (void*)((uintptr_t)ptr + 0xa38);
    }

    return bnet_BaseHttpRequest_GetAdditionalInfo(self);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_FixedString_2000

// @f4 0x142668320
namespace ns_bnet_HttpRequest_GetBody_FixedString_2000 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_FixedString_2000(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_FixedString_2000

// @f4 0x142668340
void* bnet_HttpRequest_GetBodySize_FixedString_2000(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x142668360
namespace ns_bnet_HttpRequest_GetOperationId_FixedString_2000 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_FixedString_2000(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_FixedString_2000

// @f4 0x142668370
namespace ns_bnet_HttpRequest_GetSetupError_FixedString_2000 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_FixedString_2000(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_FixedString_2000

// @f4 0x142668390
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_FixedString_2000 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_FixedString_2000(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_FixedString_2000

// @f4 0x1426683a0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_FixedString_2000 {
extern "C" void bnet_impl_detail_FixedString_Append_char_512(void* self);

struct Cls {
    uint8_t unk00[0x22648];
    uint8_t* unk22648;
};

extern "C" void bnet_HttpRequest_SetAdditionalInfo_FixedString_2000(Cls* self)
{
    uint8_t* rcx = self->unk22648;
    if (*reinterpret_cast<uint64_t*>(rcx + 0xa30) != 0) {
        return;
    }
    rcx += 0xa28;
    *reinterpret_cast<uint64_t*>(rcx + 8) = 0;
    *(rcx + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(rcx);
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_FixedString_2000

// @f4 0x1426683e0
uint64_t bnet_impl_UniquePtrFactory_StaticCast_FixedString_2000(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t bnet_HttpRequest_SetError_FixedString_2000(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x22648);
    *reinterpret_cast<uint64_t*>(value1 + 0x808) = arg3;
    bnet_impl_UniquePtrFactory_StaticCast_FixedString_2000(arg2, arg1 + 0x22648, arg3, arg4, 0);
    return arg2;
}

// @f4 0x142668430
namespace ns_bnet_HttpRequest_SetOperationId_FixedString_2000 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_FixedString_2000(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_FixedString_2000

// @f4 0x142668590
void bnet_HttpRequest_SetSetupError_FixedString_2000(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x142670610
namespace ns_bnet_HttpRequest_ctor_Vector {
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
namespace Entitlements { class Item; }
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_Vector

// @f4 0x142670d70
namespace ns_bnet_HttpRequest_dtor_Vector {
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
}   // namespace ns_bnet_HttpRequest_dtor_Vector

// @f4 0x142671b80
namespace ns_bnet_HttpRequest_GetAdditionalInfo_Vector {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_Vector();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_Vector()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_Vector

// @f4 0x142671ba0
namespace ns_bnet_HttpRequest_GetBody_Vector {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_Vector(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_Vector

// @f4 0x142671bc0
void* bnet_HttpRequest_GetBodySize_Vector(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x142671bd0
namespace ns_bnet_HttpRequest_GetOperationId_Vector {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_Vector(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_Vector

// @f4 0x142671c20
namespace ns_bnet_HttpRequest_GetSetupError_Vector {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_Vector(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_Vector

// @f4 0x142671c30
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_Vector {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_Vector(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_Vector

// @f4 0x142671c80
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_Vector(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x142671cc0
namespace ns_bnet_HttpRequest_SetError_Vector {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_Vector_Entitlements_Item(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_Vector(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_Vector_Entitlements_Item(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_Vector

// @f4 0x142671d00
namespace ns_bnet_HttpRequest_SetOperationId_Vector {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_Vector(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_Vector

// @f4 0x142671e60
void bnet_HttpRequest_SetSetupError_Vector(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x142672640
namespace ns_bnet_HttpRequest_ctor_ConsumeResponse {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_142672640;
void bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(SmallVec_142672640* self, size_t cap);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec_142672640* self, const char* const* val);

struct SmallVec_142672640 {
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

struct CbSlot_142672640 {
    uint8_t unk00[0x18];
    ~CbSlot_142672640();
};

struct CbBase_142672640 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142672640 Clone() const;
};

struct Member215d8_142672640;
void bnet_impl_JsonBuilder_ctor(Member215d8_142672640* self);
struct Member215d8_142672640 {
    uint8_t unk00[0x1070];
    Member215d8_142672640() { bnet_impl_JsonBuilder_ctor(this); }
    ~Member215d8_142672640();
};

struct HttpRequestBase_142672640;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_142672640* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142672640 {
    virtual ~HttpRequestBase_142672640();
    uint8_t unk08[0x1158];
    SmallVec_142672640 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142672640(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142673b20 { void AddUserAgentHeader(const void* globalInfo); };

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
namespace Entitlements { class ConsumeResponse; }
template <class Cb>
class HttpRequest : public HttpRequestBase_142672640 {
public:
    Member215d8_142672640 m_215d8;
    CbSlot_142672640 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142672640& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::Entitlements::ConsumeResponse, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142672640& cb, bool a7)
    : HttpRequestBase_142672640(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142673b20*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_ConsumeResponse

// @f4 0x142672cd0
struct Member_142672cd0 {
    ~Member_142672cd0();   // 0x14260c2a0
};

struct Base_142672cd0 {
    virtual ~Base_142672cd0();   // 0x14260c030
};

struct HttpRequest_142672cd0 : public Base_142672cd0 {
    char unk08[0x215d0];
    Member_142672cd0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142672cd0();
};

// src: PDB 1.10.155
HttpRequest_142672cd0::~HttpRequest_142672cd0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}

// @f4 0x142674190
namespace ns_bnet_HttpRequest_GetAdditionalInfo_ConsumeResponse {
struct TargetStruct
{
    uint8_t unk00[0x22648];
    void* unk22648;
};

extern "C" void* bnet_BaseHttpRequest_GetAdditionalInfo(void* self);

extern "C" void* bnet_HttpRequest_GetAdditionalInfo_ConsumeResponse(TargetStruct* self)
{
    void* ptr = self->unk22648;

    if (ptr != nullptr)
    {
        return (void*)((uintptr_t)ptr + 0xA08);
    }

    return bnet_BaseHttpRequest_GetAdditionalInfo(self);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_ConsumeResponse

// @f4 0x1426741b0
namespace ns_bnet_HttpRequest_GetBody_ConsumeResponse {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_ConsumeResponse(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_ConsumeResponse

// @f4 0x1426741d0
void* bnet_HttpRequest_GetBodySize_ConsumeResponse(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x1426741f0
namespace ns_bnet_HttpRequest_GetOperationId_ConsumeResponse {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_ConsumeResponse(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_ConsumeResponse

// @f4 0x142674200
namespace ns_bnet_HttpRequest_GetSetupError_ConsumeResponse {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_ConsumeResponse(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_ConsumeResponse

// @f4 0x142674220
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_ConsumeResponse {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_ConsumeResponse(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_ConsumeResponse

// @f4 0x142674260
// name: vtable bnet::Entitlements::ConsumeRequest slot 6

void bnet_impl_detail_FixedString_Append_char_512(void* sub);

// src: reasoned name (clears a sub-object of the manager stored at this+0x22648, then tail-calls its reset)
void ConsumeRequest_ResetResponse(void* self)
{
    char* manager = *(char**)((char*)self + 0x22648);
    if (*(void**)(manager + 0xa00) != 0)
        return;
    char* sub = manager + 0x9f8;
    *(void**)(sub + 8) = 0;
    *(uint8_t*)(sub + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(sub);
}

// @f4 0x1426742a0
uint64_t bnet_impl_UniquePtrFactory_StaticCast_ConsumeResponse(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t bnet_HttpRequest_SetError_ConsumeResponse(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x22648);
    *reinterpret_cast<uint64_t*>(value1 + 0x7d8) = arg3;
    bnet_impl_UniquePtrFactory_StaticCast_ConsumeResponse(arg2, arg1 + 0x22648, arg3, arg4, 0);
    return arg2;
}

// @f4 0x1426742f0
namespace ns_bnet_HttpRequest_SetOperationId_ConsumeResponse {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_ConsumeResponse(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_ConsumeResponse

// @f4 0x142674450
void bnet_HttpRequest_SetSetupError_ConsumeResponse(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x142684db0
namespace ns_bnet_HttpRequest_ctor_Balance {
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
class CCS { public: class Wallet { public: class Balance; }; };
extern const void* bnet_HttpRequest_vftable_Balance;
struct VtStore { VtStore(void* self, const void* vt) { *reinterpret_cast<const void**>(self) = vt; } };
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class __declspec(novtable) HttpRequest : public HttpRequestBase, public VtStore {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::CCS::Wallet::Balance>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , VtStore(this, &bnet_HttpRequest_vftable_Balance)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_Balance

// @f4 0x1426850f0
namespace ns_bnet_HttpRequest_dtor_Balance {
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
}   // namespace ns_bnet_HttpRequest_dtor_Balance

// @f4 0x142685770
namespace ns_bnet_HttpRequest_GetAdditionalInfo_Balance {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_Balance();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_Balance()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_Balance

// @f4 0x142685790
namespace ns_bnet_HttpRequest_GetBody_Balance {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_Balance(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_Balance

// @f4 0x1426857b0
void* bnet_HttpRequest_GetBodySize_Balance(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x1426857c0
namespace ns_bnet_HttpRequest_GetOperationId_Balance {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_Balance(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_Balance

// @f4 0x1426857d0
namespace ns_bnet_HttpRequest_GetSetupError_Balance {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_Balance(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_Balance

// @f4 0x1426857e0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_Balance {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_Balance(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_Balance

// @f4 0x1426857f0
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_Balance(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x142685830
namespace ns_bnet_HttpRequest_SetError_Balance {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_VCCS_Wallet_Balance(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_Balance(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_VCCS_Wallet_Balance(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_Balance

// @f4 0x142685870
namespace ns_bnet_HttpRequest_SetOperationId_Balance {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_Balance(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_Balance

// @f4 0x1426859d0
void bnet_HttpRequest_SetSetupError_Balance(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x142685de0
namespace ns_bnet_HttpRequest_ctor_PurchaseResult {
// HttpRequest<Callback<UniquePtr<VCCS::Wallet::PurchaseResult>, HttpResponseInfo>> vftable
extern const unsigned char bnet_HttpRequest_vftable_PurchaseResult[];
// "application/json" in wide characters
extern const unsigned char bnet_MediaTypes_APPLICATION_JSON[];

// bnet::BaseHttpRequest::BaseHttpRequest(bnet::GlobalInfo&, bnet::BNetServer, char*, bnet::HttpMethod, bool)
// src: PDB 1.10.155
void bnet_BaseHttpRequest_ctor(void* self, void* info, int server, char* url, int method, bool flag);
// bnet::BaseHttpRequest::~BaseHttpRequest()
// src: PDB 1.10.155
void bnet_BaseHttpRequest_dtor(void* self);
// bnet::_impl::JsonBuilder::JsonBuilder()
// src: PDB 1.10.155
void bnet_impl_JsonBuilder_ctor(void* builder);
// bnet::_impl::JsonBuilder::~JsonBuilder()
// src: PDB 1.10.155
void bnet_impl_JsonBuilder_dtor(void* builder);
// bnet::_impl::FixedVector<wchar_t*,3,1,StdAllocator<wchar_t*>>::CopyStaticToDynamic(unsigned __int64)
// src: PDB 1.10.155
void bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(void* values, unsigned __int64 newCapacity);
// std::vector<wchar_t*,bnet::_impl::StdAllocator<wchar_t*>>::push_back(wchar_t*&)
// src: PDB 1.10.155
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(void* values, wchar_t* const* value);
// bnet::HttpRequest<...>::AddUserAgentHeader(bnet::GlobalInfo&)
// src: PDB 1.10.155
void bnet_HttpRequest_AddUserAgentHeader_VCCS(void* self, void* info);
// bnet::Callback<...>::~Callback()
// src: PDB 1.10.155
void bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo(void* callback);

namespace bnet {

// bnet::GlobalInfo  // src: PDB 1.10.155
class GlobalInfo;

// bnet::_impl::FixedVector<wchar_t*,3,1,bnet::_impl::StdAllocator<wchar_t*>>  // src: PDB 1.10.155
// Keeps up to three pointers inline and switches to a heap vector beyond that.
class HeaderList
{
public:
    void push_back(wchar_t* const& value)
    {
        if (m_begin != m_end)
        {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &value);
            m_size = m_end - m_begin;
            return;
        }

        unsigned __int64 newSize = m_size + 1;
        if (newSize > 3)
        {
            bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(this, newSize);
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(this, &value);
            m_size = m_end - m_begin;
            return;
        }

        wchar_t** slot = &m_staticData[newSize - 1];
        if (slot != nullptr)
            *slot = value;
        ++m_size;
    }

private:
    wchar_t** m_begin;          // 0x00  heap storage, first element
    wchar_t** m_end;            // 0x08  heap storage, last element
    wchar_t** m_endAllocated;   // 0x10  heap storage end
    unsigned __int64 m_size;    // 0x18  element count
    wchar_t* m_staticData[3];   // 0x20  inline storage
};

// bnet::_impl::JsonBuilder  // src: PDB 1.10.155
class JsonBuilder
{
public:
    JsonBuilder() { bnet_impl_JsonBuilder_ctor(this); }
    ~JsonBuilder() { bnet_impl_JsonBuilder_dtor(this); }

private:
    unsigned char m_builder[0x1070];
};

class CallbackSlot;

// The callback object handed to the request; it is copied into the request through its own vtable.
// bnet::Callback<bnet::UniquePtr<bnet::VCCS::Wallet::PurchaseResult>,bnet::HttpResponseInfo>
// src: PDB 1.10.155
class CallbackSource
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void CopyTo(CallbackSlot& destination);   // slot 4, offset 0x20
};

// The callback pair the request keeps.  // src: reasoned
class CallbackSlot
{
public:
    ~CallbackSlot() { bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo(this); }

    void* m_argument;   // 0x00
    void* m_function;   // 0x08
    void* m_owner;      // 0x10
};

// Installs the completed object's vftable at its construction point.
// src: reasoned
struct VftableInstaller
{
    explicit VftableInstaller(void* object, const unsigned char* vftable)
    {
        *(const unsigned char**)object = vftable;
    }
};

// bnet::BaseHttpRequest  // src: PDB 1.10.155
class BaseHttpRequest
{
public:
    BaseHttpRequest(GlobalInfo& info, int server, char* url, int method, bool flag)
    {
        bnet_BaseHttpRequest_ctor(this, &info, server, url, method, flag);
    }
    ~BaseHttpRequest() { bnet_BaseHttpRequest_dtor(this); }

    const unsigned char* m_vftable;          // 0x0000
    unsigned char m_request[0x1160 - 0x08];  // 0x0008  request state owned by the base class
    HeaderList m_headers;                    // 0x1160
    unsigned char m_transport[0x215d8 - 0x1198];   // 0x1198  transport state owned by the base class
};

// bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::VCCS::Wallet::PurchaseResult>,bnet::HttpResponseInfo>>
// src: PDB 1.10.155
class HttpRequest : public BaseHttpRequest, private VftableInstaller
{
public:
    HttpRequest(int server, GlobalInfo& info, char* url, int method, CallbackSource& callback, bool flag);

    JsonBuilder m_json;          // 0x215d8
    CallbackSlot m_callback;     // 0x22648
    __int64 m_responseValue;     // 0x22660
};

// src: PDB 1.10.155
HttpRequest::HttpRequest(int server, GlobalInfo& info, char* url, int method, CallbackSource& callback,
                         bool flag)
    : BaseHttpRequest(info, server, url, method, flag)
    , VftableInstaller(this, bnet_HttpRequest_vftable_PurchaseResult)
    , m_json()
    , m_callback()
{
    callback.CopyTo(m_callback);
    __nop();
    m_responseValue = 0;
    bnet_HttpRequest_AddUserAgentHeader_VCCS(this, &info);

    m_headers.push_back(reinterpret_cast<wchar_t*>(const_cast<unsigned char*>(bnet_MediaTypes_APPLICATION_JSON)));
}

}   // namespace bnet
}   // namespace ns_bnet_HttpRequest_ctor_PurchaseResult

// @f4 0x142686150
namespace ns_bnet_HttpRequest_dtor_PurchaseResult {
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
}   // namespace ns_bnet_HttpRequest_dtor_PurchaseResult

// @f4 0x142686770
namespace ns_bnet_HttpRequest_GetAdditionalInfo_PurchaseResult {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_PurchaseResult();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_PurchaseResult()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_PurchaseResult

// @f4 0x142686790
namespace ns_bnet_HttpRequest_GetBody_PurchaseResult {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_PurchaseResult(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_PurchaseResult

// @f4 0x1426867b0
void* bnet_HttpRequest_GetBodySize_PurchaseResult(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x1426867c0
namespace ns_bnet_HttpRequest_GetOperationId_PurchaseResult {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_PurchaseResult(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_PurchaseResult

// @f4 0x1426867d0
namespace ns_bnet_HttpRequest_GetSetupError_PurchaseResult {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_PurchaseResult(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_PurchaseResult

// @f4 0x1426867e0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_PurchaseResult {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_PurchaseResult(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_PurchaseResult

// @f4 0x142686810
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_PurchaseResult(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x142686850
namespace ns_bnet_HttpRequest_SetError_PurchaseResult {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_VCCS_Wallet_PurchaseResult(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_PurchaseResult(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_VCCS_Wallet_PurchaseResult(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_PurchaseResult

// @f4 0x142686890
namespace ns_bnet_HttpRequest_SetOperationId_PurchaseResult {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_PurchaseResult(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_PurchaseResult

// @f4 0x1426869f0
void bnet_HttpRequest_SetSetupError_PurchaseResult(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x14268b3b0
namespace ns_bnet_HttpRequest_ctor_Catalog_Item {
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
class CCS { public: class Wallet { public: class Balance; };
class Catalog { public: class Item; }; };
extern const void* bnet_HttpRequest_vftable_Item;
struct VtStore { VtStore(void* self, const void* vt) { *reinterpret_cast<const void**>(self) = vt; } };
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class __declspec(novtable) HttpRequest : public HttpRequestBase, public VtStore {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::CCS::Catalog::Item>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , VtStore(this, &bnet_HttpRequest_vftable_Item)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_Catalog_Item

// @f4 0x14268be60
namespace ns_bnet_HttpRequest_dtor_Catalog_Item {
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
}   // namespace ns_bnet_HttpRequest_dtor_Catalog_Item

// @f4 0x14268ca10
namespace ns_bnet_HttpRequest_GetAdditionalInfo_Catalog_Item {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_Catalog_Item();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_Catalog_Item()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_Catalog_Item

// @f4 0x14268ca30
namespace ns_bnet_HttpRequest_GetBody_Catalog_Item {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_Catalog_Item(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_Catalog_Item

// @f4 0x14268ca50
void* bnet_HttpRequest_GetBodySize_Catalog_Item(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x14268ca70
namespace ns_bnet_HttpRequest_GetOperationId_Catalog_Item {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_Catalog_Item(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_Catalog_Item

// @f4 0x14268caf0
namespace ns_bnet_HttpRequest_GetSetupError_Catalog_Item {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_Catalog_Item(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_Catalog_Item

// @f4 0x14268cb20
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_Catalog_Item {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_Catalog_Item(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_Catalog_Item

// @f4 0x14268cb60
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_Catalog(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x14268cba0
namespace ns_bnet_HttpRequest_SetError_Catalog_Item {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_VCCS_Catalog_Item(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_Catalog_Item(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_VCCS_Catalog_Item(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_Catalog_Item

// @f4 0x14268cbe0
namespace ns_bnet_HttpRequest_SetOperationId_Catalog_Item {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_Catalog_Item(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_Catalog_Item

// @f4 0x14268cd40
void bnet_HttpRequest_SetSetupError_Catalog_Item(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x14268e910
namespace ns_bnet_HttpRequest_ctor_ListItemsResult {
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
class CCS { public: class Wallet { public: class Balance; };
class Catalog { public: class Item; class ListItemsResult; }; };
extern const void* bnet_HttpRequest_vftable_ListItemsResult;
struct VtStore { VtStore(void* self, const void* vt) { *reinterpret_cast<const void**>(self) = vt; } };
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class __declspec(novtable) HttpRequest : public HttpRequestBase, public VtStore {
public:
    Member215d8 m_215d8;
    CbSlot m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::CCS::Catalog::ListItemsResult, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , VtStore(this, &bnet_HttpRequest_vftable_ListItemsResult)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_ListItemsResult

// @f4 0x14268f700
namespace ns_bnet_HttpRequest_dtor_ListItemsResult {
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
}   // namespace ns_bnet_HttpRequest_dtor_ListItemsResult

// @f4 0x1426916c0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_ListItemsResult {
struct Inner {
    char pad00[0x268];
    char member[1];  // 268
};
struct Object {
    char pad00[0x22648];
    Inner* inner;  // 22648
};
void* bnet_BaseHttpRequest_GetAdditionalInfo(Object* object);

// The member at +0x268 of the inner object, or bnet_BaseHttpRequest_GetAdditionalInfo's answer when there is none.
void* bnet_HttpRequest_GetAdditionalInfo_ListItemsResult(Object* object)
{
    Inner* inner = object->inner;
    if (inner) {
        return inner->member;
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(object);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_ListItemsResult

// @f4 0x1426916e0
namespace ns_bnet_HttpRequest_GetBody_ListItemsResult {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_ListItemsResult(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_ListItemsResult

// @f4 0x142691700
void* bnet_HttpRequest_GetBodySize_ListItemsResult(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x142691740
void *bnet_HttpRequest_GetOperationId_ListItemsResult(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  void *nested = *reinterpret_cast<void *const *>(bytes + 0x22648);
  return *reinterpret_cast<void *const *>(static_cast<char *>(nested) + 8);
}

// @f4 0x142691760
namespace ns_bnet_HttpRequest_GetSetupError_ListItemsResult {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_ListItemsResult(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_ListItemsResult

// @f4 0x142691790
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_ListItemsResult {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_ListItemsResult(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_ListItemsResult

// @f4 0x1426917d0
// name: vtable bnet::VCCS::Catalog::ListItemsRequest slot 6

void bnet_impl_detail_FixedString_Append_char_512(void* list);

// src: reasoned name (clears a list on the manager and hands it to the reset routine)
void ListItemsRequest_ResetResponse(void* manager)
{
    char* owner = *(char**)((char*)manager + 0x22648);
    if (*(void**)(owner + 0x260) != 0)
        return;
    char* list = owner + 0x258;
    *(void**)(list + 8) = 0;
    *(uint8_t*)(list + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(list);
}

// @f4 0x142691810
uint64_t bnet_impl_UniquePtrFactory_StaticCast_ListItemsResult(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t bnet_HttpRequest_SetError_ListItemsResult(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x22648);
    *reinterpret_cast<uint64_t*>(value1 + 0x38) = arg3;
    bnet_impl_UniquePtrFactory_StaticCast_ListItemsResult(arg2, arg1 + 0x22648, arg3, arg4, 0);
    return arg2;
}

// @f4 0x142691850
namespace ns_bnet_HttpRequest_SetOperationId_ListItemsResult {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_ListItemsResult(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_ListItemsResult

// @f4 0x1426919b0
void bnet_HttpRequest_SetSetupError_ListItemsResult(void *object, void *value) {
  char *bytes = static_cast<char *>(object);
  *reinterpret_cast<void **>(bytes + 0x22660) = value;
}

// @f4 0x142693070
namespace ns_bnet_HttpRequest_ctor_CMS {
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
namespace CMS { class Message; }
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_CMS

// @f4 0x142693830
namespace ns_bnet_HttpRequest_dtor_CMS {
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
}   // namespace ns_bnet_HttpRequest_dtor_CMS

// @f4 0x1426941a0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_CMS {
struct LocalCallback {
    char pad000[0x258];
    char response[8];  // 258
};

// The shared empty response.
void* bnet_BaseHttpRequest_GetAdditionalInfo();

// Stand-in for bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::AccountInfoResult>, bnet::HttpResponseInfo>>.
struct LocalHttpRequest {
    char pad00000[0x22648];
    LocalCallback* callback;  // 22648

    void* bnet_HttpRequest_GetAdditionalInfo_CMS();
};

// src: RTTI - bnet::HttpRequest<...AccountInfoResult...>, virtual function slot 5: the callback's response info,
// or the shared empty one.
void* LocalHttpRequest::bnet_HttpRequest_GetAdditionalInfo_CMS()
{
    if (callback != NULL)
    {
        return callback->response;
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo();
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_CMS

// @f4 0x1426941c0
namespace ns_bnet_HttpRequest_GetBody_CMS {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_CMS(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_CMS

// @f4 0x1426941e0
void* bnet_HttpRequest_GetBodySize_CMS(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x142694200
namespace ns_bnet_HttpRequest_GetOperationId_CMS {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_CMS(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_CMS

// @f4 0x142694230
namespace ns_bnet_HttpRequest_GetSetupError_CMS {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_CMS(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_CMS

// @f4 0x142694260
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_CMS {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_CMS(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_CMS

// @f4 0x142694280
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_CMS(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x1426942c0
namespace ns_bnet_HttpRequest_SetError_CMS {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_CMS_Message_5(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_CMS(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_CMS_Message_5(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_CMS

// @f4 0x142694300
namespace ns_bnet_HttpRequest_SetOperationId_CMS {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_CMS(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_CMS

// @f4 0x142694460
void bnet_HttpRequest_SetSetupError_CMS(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x142695620
namespace ns_bnet_HttpRequest_ctor_Status {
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
namespace Status { class ExtServerStatusResult; }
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_Status

// @f4 0x1426959d0
namespace ns_bnet_HttpRequest_dtor_Status {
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
}   // namespace ns_bnet_HttpRequest_dtor_Status

// @f4 0x142696530
namespace ns_bnet_HttpRequest_GetAdditionalInfo_Status {
struct LocalCallback {
    char pad000[0x258];
    char response[8];  // 258
};

// The shared empty response.
void* bnet_BaseHttpRequest_GetAdditionalInfo();

// Stand-in for bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::AccountInfoResult>, bnet::HttpResponseInfo>>.
struct LocalHttpRequest {
    char pad00000[0x22648];
    LocalCallback* callback;  // 22648

    void* bnet_HttpRequest_GetAdditionalInfo_Status();
};

// src: RTTI - bnet::HttpRequest<...AccountInfoResult...>, virtual function slot 5: the callback's response info,
// or the shared empty one.
void* LocalHttpRequest::bnet_HttpRequest_GetAdditionalInfo_Status()
{
    if (callback != NULL)
    {
        return callback->response;
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo();
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_Status

// @f4 0x142696550
namespace ns_bnet_HttpRequest_GetBody_Status {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_Status(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_Status

// @f4 0x142696570
void* bnet_HttpRequest_GetBodySize_Status(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x142696590
// Callback payload held by the HTTP request; the returned pointer lives at offset 8.
struct ExtServerStatusCallback
{
    void* pad;
    void* result;
};

// Object whose layout supplies the callback pointer at offset 0x22648.
struct ExtServerStatusRequest
{
    char pad[0x22648];
    ExtServerStatusCallback* callback;
};

// Virtual slot 7 of HttpRequest<Callback<UniquePtr<ExtServerStatusResult>>, HttpResponseInfo>.  // src: RTTI
void* bnet_HttpRequest_GetOperationId_Status(ExtServerStatusRequest* request)
{
    return request->callback->result;
}

// @f4 0x1426965b0
namespace ns_bnet_HttpRequest_GetSetupError_Status {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_Status(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_Status

// @f4 0x1426965d0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_Status {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_Status(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_Status

// @f4 0x142696650
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_Status(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x142696690
namespace ns_bnet_HttpRequest_SetError_Status {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_Status_ExtServerStatusResult(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_Status(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_Status_ExtServerStatusResult(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_Status

// @f4 0x1426966d0
namespace ns_bnet_HttpRequest_SetOperationId_Status {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_Status(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_Status

// @f4 0x142696830
void bnet_HttpRequest_SetSetupError_Status(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x142697a10
namespace ns_bnet_HttpRequest_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_ctor {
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
bnet::HttpRequest<bnet::Callback<uint64_t, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_ctor

// @f4 0x142697c40
namespace ns_bnet_HttpRequest_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor {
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
}   // namespace ns_bnet_HttpRequest_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor

// @f4 0x142698020
namespace ns_bnet_HttpRequest_GetAdditionalInfo_uint64 {
struct TargetStruct
{
    uint8_t unk00[0x22648];
    void* unk22648;
};

extern "C" void* bnet_BaseHttpRequest_GetAdditionalInfo(void* self);

extern "C" void* bnet_HttpRequest_GetAdditionalInfo_uint64(TargetStruct* self)
{
    void* ptr = self->unk22648;

    if (ptr != nullptr)
    {
        return (void*)((uintptr_t)ptr + 0x250);
    }

    return bnet_BaseHttpRequest_GetAdditionalInfo(self);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_uint64

// @f4 0x142698040
namespace ns_bnet_HttpRequest_GetBody_uint64 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_uint64(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_uint64

// @f4 0x142698060
void* bnet_HttpRequest_GetBodySize_uint64(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x142698080
namespace ns_bnet_HttpRequest_GetOperationId_uint64 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_uint64(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_uint64

// @f4 0x142698090
namespace ns_bnet_HttpRequest_GetSetupError_uint64 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_uint64(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_uint64

// @f4 0x1426980a0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_uint64 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_uint64(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_uint64

// @f4 0x1426980b0
namespace ns_bnet_HttpRequest_SetAdditionalInfo_uint64 {
struct Buffer {
    void* begin;  // 00
    void* data;   // 08
    bool flag;    // 10
};
struct Inner {
    char pad00[0x240];
    Buffer buffer;  // 240
};
struct Object {
    char pad00[0x22648];
    Inner* inner;  // 22648
};
void bnet_impl_detail_FixedString_Append_char_512(Buffer* buffer);

// Sets up the inner object's buffer at +0x240 when it has no data yet.
void bnet_HttpRequest_SetAdditionalInfo_uint64(Object* object)
{
    Inner* inner = object->inner;
    if (!inner->buffer.data) {
        Buffer* buffer = &inner->buffer;
        buffer->data = 0;
        buffer->flag = false;
        bnet_impl_detail_FixedString_Append_char_512(buffer);
    }
}
}   // namespace ns_bnet_HttpRequest_SetAdditionalInfo_uint64

// @f4 0x1426980f0
uint64_t bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_uint64(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t bnet_HttpRequest_SetError_uint64(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x22648);
    *reinterpret_cast<uint64_t*>(value1 + 0x20) = arg3;
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_uint64(arg2, arg1 + 0x22648, arg3, arg4, 0);
    return arg2;
}

// @f4 0x142698130
namespace ns_bnet_HttpRequest_SetOperationId {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId

// @f4 0x142698290
void bnet_HttpRequest_SetSetupError_uint64(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x14269a500
namespace ns_bnet_HttpRequest_ctor_CdpFileInfoResult {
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
class CdpFileInfoResult;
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::CdpFileInfoResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_CdpFileInfoResult

// @f4 0x14269aaa0
namespace ns_bnet_HttpRequest_dtor_CdpFileInfoResult {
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
}   // namespace ns_bnet_HttpRequest_dtor_CdpFileInfoResult

// @f4 0x14269ba30
namespace ns_bnet_HttpRequest_GetAdditionalInfo_CdpFileInfoResult {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_CdpFileInfoResult();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_CdpFileInfoResult()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_CdpFileInfoResult

// @f4 0x14269ba50
namespace ns_bnet_HttpRequest_GetBody_CdpFileInfoResult {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody_CdpFileInfoResult(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace ns_bnet_HttpRequest_GetBody_CdpFileInfoResult

// @f4 0x14269ba70
void* bnet_HttpRequest_GetBodySize_CdpFileInfoResult(StandInStruct* obj)
{
    return obj->field;
}

// @f4 0x14269bb80
namespace ns_bnet_HttpRequest_GetOperationId_CdpFileInfoResult {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId_CdpFileInfoResult(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace ns_bnet_HttpRequest_GetOperationId_CdpFileInfoResult

// @f4 0x14269bbc0
namespace ns_bnet_HttpRequest_GetSetupError_CdpFileInfoResult {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError_CdpFileInfoResult(Object* obj)
{
    return obj->field;
}
}   // namespace ns_bnet_HttpRequest_GetSetupError_CdpFileInfoResult

// @f4 0x14269bbf0
namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_CdpFileInfoResult {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored_CdpFileInfoResult(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace ns_bnet_HttpRequest_IsSslCertificateIgnored_CdpFileInfoResult

// @f4 0x14269bc10
void bnet_impl_detail_FixedString_Append_char_512(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo_CdpFileInfoResult(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512(apArg1);
}

// @f4 0x14269bc50
namespace ns_bnet_HttpRequest_SetError_CdpFileInfoResult {
struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpFileInfoResult(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError_CdpFileInfoResult(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpFileInfoResult(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace ns_bnet_HttpRequest_SetError_CdpFileInfoResult

// @f4 0x14269bc90
namespace ns_bnet_HttpRequest_SetOperationId_CdpFileInfoResult {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId_CdpFileInfoResult(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace ns_bnet_HttpRequest_SetOperationId_CdpFileInfoResult

// @f4 0x14269bdf0
void bnet_HttpRequest_SetSetupError_CdpFileInfoResult(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}

// @f4 0x14269cf00
namespace ns_bnet_HttpRequest_ctor_CdpKeyResult {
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
class CdpKeyResult;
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
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::CdpKeyResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase& cb, bool a7)
    : HttpRequestBase(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<LocalHttpRequest*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace ns_bnet_HttpRequest_ctor_CdpKeyResult

// @f4 0x14269d280
namespace ns_bnet_HttpRequest_dtor_CdpKeyResult {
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
}   // namespace ns_bnet_HttpRequest_dtor_CdpKeyResult

// @f4 0x14269dcd0
namespace ns_bnet_HttpRequest_GetAdditionalInfo_CdpKeyResult {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo_CdpKeyResult();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo_CdpKeyResult()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace ns_bnet_HttpRequest_GetAdditionalInfo_CdpKeyResult

// @f4 0x14269dcf0
struct Owner {
    char pad00[0x215d8];
    void* value;
    char padE0[8];
    void* other;
    char padF0[8];
    void* result;
};

void* bnet_HttpRequest_GetBody_CdpKeyResult(Owner* self)
{
    void* p = self->value;
    if (self->other == p)
        return &self->result;
    return p;
}
