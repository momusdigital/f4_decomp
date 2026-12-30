// Functions of bnet/CallbackWrapper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include <atomic>
#include <vector>
#include <new>
#include <algorithm>
#include <xutility>
#include <type_traits>
#include <utility>
#include <stdexcept>
#include <cstring>
#include <string.h>
#include <cstdint>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <memory>
#include <bitset>
#include <chrono>
#include "shared/Tail.h"
#include "shared/bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor.h"
#include "shared/bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo.h"

// @f4 0x1425df280
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_lambda_bcae189c(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x1425df290
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_lambda_c211967a(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x1425df7a0
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call_lambda_bcae189c()
{
}

// @f4 0x1425df7b0
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call_lambda_c211967a()
{
}

// @f4 0x1425df7c0
namespace ns_bnet_CallbackWrapper_Clone_lambda_bcae189c {
class LocalCallbackWrapper;

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std(const LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_bcae189c(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425df7c0.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x1425df7c0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_bcae189c(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_lambda_bcae189c

// @f4 0x1425df820
namespace ns_bnet_CallbackWrapper_Clone_lambda_c211967a {
class LocalCallbackWrapper;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_3(const LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_c211967a(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425df820.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x1425df820
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_c211967a(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_3(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_lambda_c211967a

// @f4 0x1425dfe60
namespace ns_bnet_CallbackWrapper_MakePtr_lambda_bcae189c {
class LocalCallbackWrapper;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_2(LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_bcae189c(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1425dfe60.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x1425dfe60
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_bcae189c(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_2(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_lambda_bcae189c

// @f4 0x1425dfec0
namespace ns_bnet_CallbackWrapper_MakePtr_lambda_c211967a {
class LocalCallbackWrapper;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_4(LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_c211967a(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1425dfec0.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x1425dfec0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_c211967a(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_4(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_lambda_c211967a

// @f4 0x1425f1cf0
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_lambda_9399aef1(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x1425f1d00
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_lambda_d7c73fab(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x1425f37f0
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call_lambda_9399aef1()
{
}

// @f4 0x1425f3800
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call_lambda_d7c73fab()
{
}

// @f4 0x1425f3a20
namespace ns_bnet_CallbackWrapper_Clone_lambda_9399aef1 {
class LocalCallbackWrapper;

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_5(const LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_9399aef1(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425f3a20.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x1425f3a20
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_9399aef1(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_5(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_lambda_9399aef1

// @f4 0x1425f3a80
namespace ns_bnet_CallbackWrapper_Clone_lambda_d7c73fab {
class LocalCallbackWrapper;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_7(const LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_d7c73fab(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425f3a80.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x1425f3a80
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_d7c73fab(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_7(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_lambda_d7c73fab

// @f4 0x1425f5170
namespace ns_bnet_CallbackWrapper_MakePtr_lambda_9399aef1 {
class LocalCallbackWrapper;

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_6(LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_9399aef1(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1425f5170.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x1425f5170
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_9399aef1(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_6(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_lambda_9399aef1

// @f4 0x1425f51d0
namespace ns_bnet_CallbackWrapper_MakePtr_lambda_d7c73fab {
class LocalCallbackWrapper;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_8(LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_d7c73fab(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1425f51d0.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x1425f51d0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_d7c73fab(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_8(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_lambda_d7c73fab

// @f4 0x1425f9cc0
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_lambda_ede56f28(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x1425faa30
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call_lambda_ede56f28()
{
}

// @f4 0x1425faaf0
namespace ns_bnet_CallbackWrapper_Clone_lambda_ede56f28 {
class LocalCallbackWrapper;

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_9(const LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_ede56f28(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425faaf0.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x1425faaf0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_ede56f28(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_9(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_lambda_ede56f28

// @f4 0x1425fafc0
namespace ns_bnet_CallbackWrapper_MakePtr_lambda_ede56f28 {
class LocalCallbackWrapper;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_10(LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_ede56f28(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1425fafc0.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x1425fafc0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_ede56f28(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_10(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_lambda_ede56f28

// @f4 0x1425fe370
namespace ns_bnet_CallbackWrapper_ctor {
extern "C" void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(void* self);
extern "C" void* bnet_CallbackWrapper_vftable_lambda_2a3d0974;

struct CallbackWrapper {
    uint64_t unk00;
    uint8_t unk08[0xe68];
    uint64_t unkE70;
    uint64_t unkE78;
    uint64_t unkE80;
};

extern "C" CallbackWrapper* bnet_CallbackWrapper_ctor(CallbackWrapper* self, CallbackWrapper* other)
{
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(self);
    *(void**)self = &bnet_CallbackWrapper_vftable_lambda_2a3d0974;
    self->unkE70 = other->unkE70;
    self->unkE78 = other->unkE78;
    self->unkE80 = other->unkE80;
    return self;
}
}   // namespace ns_bnet_CallbackWrapper_ctor

// @f4 0x1425fe3d0
namespace ns_bnet_CallbackWrapper_ctor_2 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    __int64 m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0xa27];
    void* ma40; // +0xa40
    __int64 ma48; // +0xa48
    uint8_t pada50[0x8];
    void* ma58; // +0xa58
    unsigned char ma60; // +0xa60
    uint8_t pada61[0x207];
    void* mc68; // +0xc68
    unsigned char mc70; // +0xc70
    uint8_t padc71[0x1ff];
    void* me70; // +0xe70
    void* me78; // +0xe78
    void* me80; // +0xe80
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

extern unsigned char bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
extern unsigned char bnet_CallbackWrapper_vftable_lambda_2a3d0974[];
void bnet_SessionAuthResult_ctor_2(void*, void*);

void* bnet_CallbackWrapper_ctor_2(Object* apArg1, Object2* apArg2)
{
    apArg1->m8 = -1;
    apArg1->m10 = 0;
    apArg1->m0 = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
    bnet_SessionAuthResult_ctor_2(&apArg1->m18, apArg2);
    apArg1->ma40 = 0;
    (&apArg1->ma48)[0] = -1;
    apArg1->ma58 = 0;
    apArg1->ma60 = 0;
    apArg1->mc68 = 0;
    apArg1->mc70 = 0;
    apArg1->m0 = bnet_CallbackWrapper_vftable_lambda_2a3d0974;
    apArg1->me70 = apArg2->m0;
    apArg1->me78 = apArg2->m8;
    apArg1->me80 = apArg2->m10;
    return apArg1;
}
}   // namespace ns_bnet_CallbackWrapper_ctor_2

// @f4 0x1425fe470
namespace ns_bnet_CallbackWrapper_ctor_3 {
struct AuthenticationFlow;

struct CallbackHeader
{
    const void* vtable;
    int64_t requestId;
    bool cancelled;
};

struct ResponseState
{
    uint8_t storage[0xa28];
};

template <size_t Capacity>
struct InlineText
{
    uint64_t length;
    char text[Capacity];

    void Clear()
    {
        length = 0;
        text[0] = '\0';
    }
};

struct ResponseMetadata
{
    uint64_t completionTime;
    int64_t responseId;
    uint64_t responseFlags;

    void Reset()
    {
        memset(&completionTime, 0, sizeof(completionTime));
        responseId = -1;
    }
};

struct CallbackMethod
{
    void* function;
    intptr_t thisAdjustment;
};

struct AuthenticationCallback
{
    CallbackHeader header;
    ResponseState response;
    ResponseMetadata metadata;
    InlineText<0x208> responseText;
    InlineText<0x200> diagnosticText;
    AuthenticationFlow* receiver;
    CallbackMethod method;
};

extern const void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
extern const void* bnet_CallbackWrapper_vftable_lambda_2a3d0974[];
void bnet_SessionAuthResult_ctor_2(ResponseState* response);

AuthenticationCallback* bnet_CallbackWrapper_ctor_3(AuthenticationCallback* callback, const AuthenticationCallback& source)
{
    callback->header.vtable = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
    callback->header.requestId = source.header.requestId;
    callback->header.cancelled = source.header.cancelled;
    bnet_SessionAuthResult_ctor_2(&callback->response);

    callback->metadata.Reset();
    callback->responseText.Clear();
    callback->diagnosticText.Clear();

    callback->header.vtable = bnet_CallbackWrapper_vftable_lambda_2a3d0974;
    callback->receiver = source.receiver;
    callback->method = source.method;
    return callback;
}
}   // namespace ns_bnet_CallbackWrapper_ctor_3

// @f4 0x1425fedf0
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_lambda_4a6a5efa(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x1425fee00
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_lambda_934f5db8(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x1425fee10
namespace ns_bnet_CallbackWrapper_dtor_lambda_2a3d0974 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
// src: PDB 1.10.155 0x1425fedb0
// src: PDB 1.10.155 0x1425ff040

namespace bnet {

class SessionAuthResult {
public:
    void bnet_SessionAuthResult_dtor();
};

class HttpResponseInfo {
};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
    void* m_userData;
    void* m_callback;
};

template <class Result, class Response>
class Callback : public BaseCallback {
public:
    virtual ~Callback() { m_result.bnet_SessionAuthResult_dtor(); }
    Result m_result;
};

}

void bnet_CallbackWrapper_dtor_lambda_2a3d0974(bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>* self) {
    self->bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::~Callback();
}
}   // namespace ns_bnet_CallbackWrapper_dtor_lambda_2a3d0974

// @f4 0x1425ffd50
namespace ns_bnet_CallbackWrapper_Call_lambda_4a6a5efa {
struct Value
{
    uint8_t unknown000[0x160];
    float unknown160;
    float unknown164;
    long unknown168;
};

struct Holder
{
    uint8_t unknown000[0x448];
    Value* unknown448;
};

long bnet_CallbackWrapper_Call_lambda_4a6a5efa(Holder* object)
{
    object->unknown448->unknown160 = object->unknown448->unknown164 + object->unknown448->unknown160;
    return _InterlockedExchangeAdd(&object->unknown448->unknown168, -1);
}
}   // namespace ns_bnet_CallbackWrapper_Call_lambda_4a6a5efa

// @f4 0x1425ffd90
namespace ns_bnet_CallbackWrapper_Call_lambda_934f5db8 {
struct Value
{
    uint8_t unknown000[0x160];
    float unknown160;
    float unknown164;
    long unknown168;
};

struct Holder
{
    uint8_t unknown000[0x448];
    Value* unknown448;
};

long bnet_CallbackWrapper_Call_lambda_934f5db8(Holder* object)
{
    object->unknown448->unknown160 = object->unknown448->unknown164 + object->unknown448->unknown160;
    return _InterlockedExchangeAdd(&object->unknown448->unknown168, -1);
}
}   // namespace ns_bnet_CallbackWrapper_Call_lambda_934f5db8

// @f4 0x1425ffdd0
namespace ns_bnet_CallbackWrapper_Call_lambda_2a3d0974 {
struct SessionAuthResult {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
};

struct HttpResponseInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
};

// The stored function of a callback wrapper.
struct StoredCallback {
    void bnet_CallbackWrapper_Call_helper(void* context, SessionAuthResult* result, void* owner, HttpResponseInfo* response);
};

// A callback together with the arguments it is to be called with.
struct CallbackWrapper {
    virtual ~CallbackWrapper();
    virtual void Call();

    void bnet_Callback_DefaultData_SessionAuthResult();

    void* context;
    bool prepared;
    SessionAuthResult result;
    void* owner;
    HttpResponseInfo response;
    StoredCallback callback;
};

// Calls the stored callback with the stored arguments, preparing them first if that has not been done.
void CallbackWrapper::Call()
{
    void* callbackOwner = owner;
    if (!prepared) {
        bnet_Callback_DefaultData_SessionAuthResult();
    }
    callback.bnet_CallbackWrapper_Call_helper(context, &result, callbackOwner, &response);
}
}   // namespace ns_bnet_CallbackWrapper_Call_lambda_2a3d0974

// @f4 0x1425ffe40
namespace ns_bnet_CallbackWrapper_Clone_lambda_4a6a5efa {
class LocalCallbackWrapper;

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_11(const LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_4a6a5efa(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425ffe40.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x1425ffe40
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_4a6a5efa(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_11(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_lambda_4a6a5efa

// @f4 0x1425ffea0
namespace ns_bnet_CallbackWrapper_Clone_lambda_934f5db8 {
class LocalCallbackWrapper;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_13(const LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_934f5db8(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425ffea0.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x1425ffea0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_934f5db8(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_13(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_lambda_934f5db8

// @f4 0x1425fff00
namespace ns_bnet_CallbackWrapper_Clone_lambda_2a3d0974 {
class LocalCallbackWrapper;

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_SessionAuthResult(const LocalCallbackWrapper& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_lambda_2a3d0974(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425fff00.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x1425fff00
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackWrapper::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_2a3d0974(bnet_CallbackFactory_Create_CallbackWrapper_Callback_SessionAuthResult(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_lambda_2a3d0974

// @f4 0x142600230
namespace ns_bnet_CallbackWrapper_MakePtr_lambda_4a6a5efa {
class LocalCallbackWrapper;

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_12(LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_4a6a5efa(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x142600230.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x142600230
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_4a6a5efa(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_12(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_lambda_4a6a5efa

// @f4 0x142600290
namespace ns_bnet_CallbackWrapper_MakePtr_lambda_934f5db8 {
class LocalCallbackWrapper;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_14(LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_934f5db8(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x142600290.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x142600290
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_934f5db8(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_14(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_lambda_934f5db8

// @f4 0x1426002f0
namespace ns_bnet_CallbackWrapper_MakePtr_lambda_2a3d0974 {
class LocalCallbackWrapper;

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_SessionAuthResult_2(LocalCallbackWrapper& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_lambda_2a3d0974(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1426002f0.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x1426002f0
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackWrapper::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_2a3d0974(bnet_CallbackFactory_Create_CallbackWrapper_Callback_SessionAuthResult_2(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_lambda_2a3d0974

// @f4 0x14260b890
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_lambda_761a9567(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x14260b8a0
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_lambda_b03e91aa(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x14260b8b0
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_lambda_cb01a838(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x14260d740
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call_lambda_761a9567()
{
}

// @f4 0x14260d750
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call_lambda_b03e91aa()
{
}

// @f4 0x14260d760
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call_lambda_cb01a838()
{
}

// @f4 0x14260d820
namespace ns_bnet_CallbackWrapper_Clone_lambda_761a9567 {
class LocalCallbackWrapper;

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_15(const LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_761a9567(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x14260d820.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x14260d820
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_761a9567(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_15(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_lambda_761a9567

// @f4 0x14260d880
namespace ns_bnet_CallbackWrapper_Clone_lambda_b03e91aa {
class LocalCallbackWrapper;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_17(const LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_b03e91aa(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x14260d880.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x14260d880
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_b03e91aa(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_17(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_lambda_b03e91aa

// @f4 0x14260d8e0
namespace ns_bnet_CallbackWrapper_Clone_lambda_cb01a838 {
class LocalCallbackWrapper;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_19(const LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_cb01a838(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x14260d8e0.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x14260d8e0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_cb01a838(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_19(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_lambda_cb01a838

// @f4 0x14260eb70
namespace ns_bnet_CallbackWrapper_MakePtr_lambda_761a9567 {
class LocalCallbackWrapper;

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_16(LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_761a9567(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x14260eb70.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x14260eb70
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_761a9567(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_16(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_lambda_761a9567

// @f4 0x14260ebd0
namespace ns_bnet_CallbackWrapper_MakePtr_lambda_b03e91aa {
class LocalCallbackWrapper;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_18(LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_b03e91aa(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x14260ebd0.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x14260ebd0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_b03e91aa(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_18(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_lambda_b03e91aa

// @f4 0x14260ec30
namespace ns_bnet_CallbackWrapper_MakePtr_lambda_cb01a838 {
class LocalCallbackWrapper;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_20(LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_cb01a838(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x14260ec30.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x14260ec30
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_cb01a838(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_20(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_lambda_cb01a838

// @f4 0x142614be0
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_lambda_52f20290(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x142614e30
namespace ns_bnet_CallbackWrapper_Call_lambda_52f20290 {
struct Object;

struct Member11_Object
{
	char data[0x7];
};

struct Member20_Object
{
	char data[0x428];
};

struct Member448_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x1];
	Member11_Object k11;
	unsigned __int64 u18;
	Member20_Object k20;
	Member448_Object k448;
};

void bnet_CallbackWrapper_Call_helper_2(void*, unsigned __int64, void*, unsigned __int64, void*);

void bnet_CallbackWrapper_Call_lambda_52f20290(Object* apThis)
{
	bnet_CallbackWrapper_Call_helper_2(&apThis->k448, apThis->u8, &apThis->k11, apThis->u18, &apThis->k20);
}
}   // namespace ns_bnet_CallbackWrapper_Call_lambda_52f20290

// @f4 0x142614e80
namespace ns_bnet_CallbackWrapper_Clone_lambda_52f20290 {
class LocalCallbackWrapper;

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_21(const LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_52f20290(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x142614e80.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x142614e80
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_52f20290(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_21(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_lambda_52f20290

// @f4 0x142615030
namespace ns_bnet_CallbackWrapper_MakePtr_lambda_52f20290 {
class LocalCallbackWrapper;

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_22(LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_52f20290(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x142615030.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x142615030
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_52f20290(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_22(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_lambda_52f20290

// @f4 0x14264a000
extern const void* const bnet_CallbackWrapper_vftable_lambda_588386b9[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackWrapper_vftable_lambda_588386b9;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}

// @f4 0x14264a060
namespace ns_bnet_CallbackWrapper_ctor_5 {
// src: PC_PDB_2019 0x14264a060 (declaration types; members are read and written at byte offsets)

extern uint8_t bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
extern uint8_t bnet_CallbackWrapper_vftable_lambda_588386b9[];
uint64_t bnet_SessionAuthResult_ctor_2(uint8_t*);

uint64_t bnet_CallbackWrapper_ctor_4(uint8_t* a0, uint64_t a1)
{
    *(uint64_t*)(a0 + 0x8) = 0xffffffffffffffffull;
    *(uint8_t*)(a0 + 0x10) = (uint8_t)0x0;
    *(uint64_t*)(a0) = (uint64_t)bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
    bnet_SessionAuthResult_ctor_2((a0 + 0x18));
    *(uint64_t*)(a0 + 0xa40) = (uint64_t)0;
    ((uint64_t*)(a0 + 0xa48))[0] = 0xffffffffffffffffull;
    *(uint64_t*)(a0 + 0xa58) = (uint64_t)0;
    *(uint8_t*)(a0 + 0xa60) = (uint8_t)0x0;
    *(uint64_t*)(a0 + 0xc68) = (uint64_t)0;
    *(uint8_t*)(a0 + 0xc70) = (uint8_t)0x0;
    *(uint64_t*)(a0) = (uint64_t)bnet_CallbackWrapper_vftable_lambda_588386b9;
    *(uint64_t*)(a0 + 0xe70) = *(uint64_t*)((uint8_t*)(uint8_t*)a1);
    *(uint64_t*)(a0 + 0xe78) = *(uint64_t*)((uint8_t*)(uint8_t*)a1 + 0x8);
    *(uint64_t*)(a0 + 0xe80) = *(uint64_t*)((uint8_t*)(uint8_t*)a1 + 0x10);
    return (uint64_t)a0;
}
}   // namespace ns_bnet_CallbackWrapper_ctor_5

// @f4 0x14264a100
namespace ns_bnet_CallbackWrapper_ctor_6 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackWrapper_vftable_lambda_588386b9[];
    void __fastcall bnet_SessionAuthResult_ctor_2(void* p);
}

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    Base(const Base& o) {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor_2(inner18);
    }
};

struct CallbackWrapper : public Base {
    uint64_t a40;
    Sub1 s1;
    uint8_t padA50[8];
    Sub2 s2;
    uint8_t padA68[0x200];
    Sub2 s3;
    uint8_t padC78[0x1f8];
    Tail tail;

    CallbackWrapper(const CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
CallbackWrapper::CallbackWrapper(const CallbackWrapper& o)
    : Base(o)
    , a40(0)
{
    vtbl = bnet_CallbackWrapper_vftable_lambda_588386b9;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackWrapper_ctor_6

// @f4 0x14264a270
namespace ns_bnet_CallbackWrapper_dtor_lambda_588386b9 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
// src: PDB 1.10.155 0x1425fedb0
// src: PDB 1.10.155 0x1425ff040

namespace bnet {

class SessionAuthResult {
public:
    void bnet_SessionAuthResult_dtor();
};

class HttpResponseInfo {
};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
    void* m_userData;
    void* m_callback;
};

template <class Result, class Response>
class Callback : public BaseCallback {
public:
    virtual ~Callback() { m_result.bnet_SessionAuthResult_dtor(); }
    Result m_result;
};

}

void bnet_CallbackWrapper_dtor_lambda_588386b9(bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>* self) {
    self->bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::~Callback();
}
}   // namespace ns_bnet_CallbackWrapper_dtor_lambda_588386b9

// @f4 0x14264a680
namespace ns_bnet_CallbackWrapper_Call_lambda_588386b9 {
extern "C" void bnet_Callback_DefaultData_SessionAuthResult(void* self);
extern "C" void bnet_CallbackWrapper_Call_helper_3(void* a, void* b, void* c, void* d, void* e);

struct Cls {
    uint8_t unk00[8];
    void* f08;
    uint8_t unk10[0xa30];
    void* f0a40;
    uint8_t unk0a48[0x428];
    uint8_t f0e70;
};

extern "C" void bnet_CallbackWrapper_Call_lambda_588386b9(Cls* self)
{
    void* rdi = self->f0a40;
    if (self->unk10[0] == 0) {
        bnet_Callback_DefaultData_SessionAuthResult(self);
    }
    bnet_CallbackWrapper_Call_helper_3(&self->f0e70, self->f08, &self->unk10[8], rdi, &self->unk0a48[0]);
}
}   // namespace ns_bnet_CallbackWrapper_Call_lambda_588386b9

// @f4 0x14264a6d0
namespace ns_bnet_CallbackWrapper_Clone_lambda_588386b9 {
class LocalCallbackWrapper;

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_SessionAuthResult_3(const LocalCallbackWrapper& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_lambda_588386b9(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x14264a6d0.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x14264a6d0
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackWrapper::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_588386b9(bnet_CallbackFactory_Create_CallbackWrapper_Callback_SessionAuthResult_3(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_lambda_588386b9

// @f4 0x14264a980
namespace ns_bnet_CallbackWrapper_MakePtr_lambda_588386b9 {
class LocalCallbackWrapper;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_SessionAuthResult_4(LocalCallbackWrapper& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_lambda_588386b9(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x14264a980.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x14264a980
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackWrapper::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_588386b9(bnet_CallbackFactory_Create_CallbackWrapper_Callback_SessionAuthResult_4(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_lambda_588386b9

// @f4 0x1426bed40
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_lambda_bfa368bf(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x1426bfc80
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call_lambda_bfa368bf()
{
}

// @f4 0x1426bfdc0
namespace ns_bnet_CallbackWrapper_Clone_lambda_bfa368bf {
class LocalCallbackWrapper;

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_23(const LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_bfa368bf(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1426bfdc0.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x1426bfdc0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_bfa368bf(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_23(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_lambda_bfa368bf

// @f4 0x1426c0240
namespace ns_bnet_CallbackWrapper_MakePtr_lambda_bfa368bf {
class LocalCallbackWrapper;

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_24(LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_lambda_bfa368bf(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1426c0240.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x1426c0240
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackWrapper::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_lambda_bfa368bf(bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_24(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_lambda_bfa368bf
