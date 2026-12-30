// Functions of bnet/CallbackBind in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <new>
#include <utility>
#include <vector>
#include <atomic>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <memory>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <string.h>
#include <algorithm>
#include <cstring>
#include <xutility>
#include "shared/CallbackBase.h"
#include "shared/Tail.h"
#include "shared/bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor.h"
#include "shared/bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo.h"

// @f4 0x142616b30
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackBind_dtor_bnet_std_ChunkedUploadFlow(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x142616b40
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackBind_dtor_uint64(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x1426170f0
namespace ns_bnet_CallbackBind_Call_bnet_std_ChunkedUploadFlow {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void bnet_CallbackBind_Call_bnet_std_ChunkedUploadFlow(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace ns_bnet_CallbackBind_Call_bnet_std_ChunkedUploadFlow

// @f4 0x142617130
struct bnet_CallbackBind_Call_uint64_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11[7];
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28[0x428];
    uint64_t unk450;
    void* unk458;
    int32_t unk460;
};

extern "C" void bnet_CallbackBind_Call_uint64(bnet_CallbackBind_Call_uint64_Struct* self)
{
    bnet_CallbackBind_Call_uint64_Struct* r10 = self;
    if (self->unk10 == 0) {
        self->unk18 = 0;
    }
    uint64_t r9 = r10->unk20;
    uint64_t r8 = r10->unk18;
    uint64_t rdx = r10->unk08;
    void* rax = reinterpret_cast<uint8_t*>(self) + 0x28;
    int64_t rcx = static_cast<int64_t>(self->unk460);
    rcx += r10->unk450;
    typedef void (*Func)(int64_t, uint64_t, uint64_t, uint64_t, void*);
    Func func = reinterpret_cast<Func>(r10->unk458);
    func(rcx, rdx, r8, r9, rax);
}

// @f4 0x142617340
namespace ns_bnet_CallbackBind_Clone_bnet_std_ChunkedUploadFlow {
class CallbackBind_142617340;

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142617340Ptr
{
public:
    ~CallbackBind_142617340Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142617340* m_ptr;
    void (*m_deleter)(CallbackBind_142617340*);
};

CallbackBind_142617340Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std(const CallbackBind_142617340& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_bnet_std_ChunkedUploadFlow(CallbackBind_142617340Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142617340.
class CallbackBind_142617340
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x142617340
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackBind_142617340::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_bnet_std_ChunkedUploadFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_bnet_std_ChunkedUploadFlow

// @f4 0x1426173a0
namespace ns_bnet_CallbackBind_Clone_uint64 {
class CallbackBind_1426173a0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426173a0Ptr
{
public:
    ~CallbackBind_1426173a0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426173a0* m_ptr;
    void (*m_deleter)(CallbackBind_1426173a0*);
};

CallbackBind_1426173a0Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_uint64(const CallbackBind_1426173a0& source);
bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_uint64_ChunkedUploadFlow(CallbackBind_1426173a0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426173a0.
class CallbackBind_1426173a0
{
public:
    virtual bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x1426173a0
bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor CallbackBind_1426173a0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_uint64_ChunkedUploadFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_uint64(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_uint64

// @f4 0x142617b00
namespace ns_bnet_CallbackBind_MakePtr_bnet_std_ChunkedUploadFlow {
namespace BSPlatform { class BSCreationClubManager; }
namespace bnet_std { struct void_t {}; }
namespace bnet {
class HttpResponseInfo;
namespace _impl {
template <class T> class StdAllocator {};
template <class T, int N, int G, class A> class FixedVector {};
}
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;
    Deleter m_deleter;
};
namespace _impl {
struct UniquePtrFactory {
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& p);
};
}
class CallbackFactory {
public:
    template <class T, class A>
    static UniquePtr<T> Create(A&& arg);
};
class BaseCallback {
public:
    virtual ~BaseCallback();
};
template <class T, class S>
class Callback : public BaseCallback {
public:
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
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
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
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
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
};
template <class CB, class L>
class CallbackBind : public CB {
public:
    virtual UniquePtr<CB> MakePtr();
    UniquePtr<CB> bnet_CallbackBind_MakePtr();
    L* m_listener;   // 458
    void* m_fct;     // 460
};
}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> LegalCallback;
typedef bnet::CallbackBind<LegalCallback, BSPlatform::BSCreationClubManager> LegalCallbackBind;

bnet::UniquePtr<LegalCallbackBind> bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_2(LegalCallbackBind&& arBind);              // CallbackFactory::Create<...>
bnet::UniquePtr<LegalCallback> bnet_impl_UniquePtrFactory_StaticCast_bnet_std_ChunkedUploadFlow(bnet::UniquePtr<LegalCallbackBind>&& arPtr);   // UniquePtrFactory::StaticCast<...>

// unnamed CallbackBind<...>::MakePtr instantiation (same shape as 0x1425d6380)
template <>
bnet::UniquePtr<LegalCallback> LegalCallbackBind::bnet_CallbackBind_MakePtr() {
    return bnet_impl_UniquePtrFactory_StaticCast_bnet_std_ChunkedUploadFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_2(std::move(*this)));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_bnet_std_ChunkedUploadFlow

// @f4 0x142617b60
namespace ns_bnet_CallbackBind_MakePtr_uint64 {
class CallbackBind_142617b60;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142617b60Ptr
{
public:
    ~CallbackBind_142617b60Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142617b60* m_ptr;
    void (*m_deleter)(CallbackBind_142617b60*);
};

CallbackBind_142617b60Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_uint64_2(CallbackBind_142617b60& source);
bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_uint64_ChunkedUploadFlow(CallbackBind_142617b60Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142617b60.
class CallbackBind_142617b60
{
public:
    virtual bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x142617b60
bnet_UniquePtr_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_dtor CallbackBind_142617b60::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_uint64_ChunkedUploadFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_uint64_2(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_uint64

// @f4 0x14261b610
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackBind_dtor_DownloadFlow(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x14261b620
namespace ns_bnet_CallbackBind_dtor_CdpFileInfoResult {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_CdpFileInfoResult

// @f4 0x14261b670
namespace ns_bnet_CallbackBind_dtor_CdpKeyResult {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_CdpKeyResult

// @f4 0x14261b6c0
namespace ns_bnet_CallbackBind_dtor_FileChunk_DownloadFlow {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_FileChunk_DownloadFlow

// @f4 0x14261c370
namespace ns_bnet_CallbackBind_Call_bnet_std_DownloadFlow {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void bnet_CallbackBind_Call_DownloadFlow(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace ns_bnet_CallbackBind_Call_bnet_std_DownloadFlow

// @f4 0x14261c3b0
namespace ns_bnet_CallbackBind_Call_CdpFileInfoResult {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_CdpFileInfoResult

// @f4 0x14261c440
namespace ns_bnet_CallbackBind_Call_CdpKeyResult {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_CdpKeyResult

// @f4 0x14261c4d0
namespace ns_bnet_CallbackBind_Call_FileChunk_DownloadFlow {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_FileChunk_DownloadFlow

// @f4 0x14261c600
namespace ns_bnet_CallbackBind_Clone_bnet_std_DownloadFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_3(const LocalCallbackBind& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_bnet_std_DownloadFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14261c600.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x14261c600
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_bnet_std_DownloadFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_3(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_bnet_std_DownloadFlow

// @f4 0x14261c660
namespace ns_bnet_CallbackBind_Clone_CdpFileInfoResult {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_CdpFileInfoResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_CdpFileInfoResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_CdpFileInfoResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_CdpFileInfoResult_DownloadFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14261c660.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_CdpFileInfoResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x14261c660
bnet_UniquePtr_dtor_CdpFileInfoResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_CdpFileInfoResult_DownloadFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_CdpFileInfoResult

// @f4 0x14261c6c0
namespace ns_bnet_CallbackBind_Clone_CdpKeyResult {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_CdpKeyResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_CdpKeyResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_3(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_CdpKeyResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_CdpKeyResult_DownloadFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14261c6c0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_CdpKeyResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x14261c6c0
bnet_UniquePtr_dtor_CdpKeyResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_CdpKeyResult_DownloadFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_3(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_CdpKeyResult

// @f4 0x14261c720
namespace ns_bnet_CallbackBind_Clone_FileChunk_DownloadFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_5(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_FileChunk_DownloadFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14261c720.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x14261c720
bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_FileChunk_DownloadFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_5(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_FileChunk_DownloadFlow

// @f4 0x14261d6f0
namespace ns_bnet_CallbackBind_MakePtr_bnet_std_DownloadFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_4(LocalCallbackBind& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_bnet_std_DownloadFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14261d6f0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x14261d6f0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_bnet_std_DownloadFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_4(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_bnet_std_DownloadFlow

// @f4 0x14261d750
namespace ns_bnet_CallbackBind_MakePtr_CdpFileInfoResult {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_CdpFileInfoResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_CdpFileInfoResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_2(LocalCallbackBind& source);
bnet_UniquePtr_dtor_CdpFileInfoResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_CdpFileInfoResult_DownloadFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14261d750.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_CdpFileInfoResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x14261d750
bnet_UniquePtr_dtor_CdpFileInfoResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_CdpFileInfoResult_DownloadFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_2(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_CdpFileInfoResult

// @f4 0x14261d7b0
namespace ns_bnet_CallbackBind_MakePtr_CdpKeyResult {
class CallbackBind;

// bnet::UniquePtr<bnet::Callback<...>>, named after its destructor.
class bnet_UniquePtr_dtor_CdpKeyResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_CdpKeyResult_HttpResponseInfo();

    void* ptr;
    void (*deleter)(void*);
};
typedef bnet_UniquePtr_dtor_CdpKeyResult_HttpResponseInfo CallbackPtr;

// bnet::UniquePtr of the concrete callback.
class BindPtr
{
public:
    ~BindPtr()
    {
        if (deleter)
            deleter(ptr);
    }

    CallbackBind* ptr;
    void (*deleter)(CallbackBind*);
};

BindPtr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_4(CallbackBind& source);
CallbackPtr bnet_impl_UniquePtrFactory_StaticCast_CdpKeyResult_DownloadFlow(BindPtr&& source);

// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::CdpKeyResult>, bnet::HttpResponseInfo>, bnet::DownloadFlow>
class CallbackBind
{
public:
    virtual CallbackPtr MakePtr();
};

// src: PDB 1.10.155 0x14261d7b0
CallbackPtr CallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_CdpKeyResult_DownloadFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_4(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_CdpKeyResult

// @f4 0x14261d810
namespace ns_bnet_CallbackBind_MakePtr_FileChunk_DownloadFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_6(LocalCallbackBind& source);
bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_FileChunk_DownloadFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14261d810.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x14261d810
bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_FileChunk_DownloadFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_6(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_FileChunk_DownloadFlow

// @f4 0x14264ece0
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackBind_dtor_bnet_std_ListLegalDocumentsFlow(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x14264ecf0
namespace ns_bnet_CallbackBind_dtor_LegalDocument_ListLegalDocumentsFlow {
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1,
// bnet::_impl::StdAllocator<bnet::LegalDocument> > >, bnet::HttpResponseInfo>,
// bnet::ListLegalDocumentsFlow>::~CallbackBind  // src: PDB 1.10.155

namespace bnet
{
class LegalDocument;
class HttpResponseInfo;

namespace _impl
{
template <class T>
class StdAllocator
{
};

template <class T, int N, int B, class A>
class FixedVector;
}  // namespace _impl

// Owns a heap object through its destroy function.  // src: PDB 1.10.155
template <class T>
class UniquePtr
{
public:
    T* object;               // 0x00
    void (*destroy)(void*);  // 0x08

    ~UniquePtr()
    {
        if (destroy)
            destroy(object);
        object = 0;
    }
};

// Common base of every callback.  // src: PDB 1.10.155
class BaseCallback
{
public:
    virtual ~BaseCallback()
    {
    }

    char pad08[0x10];  // 0x08
};

// A callback binding a callable to the object it was bound to.  // src: PDB 1.10.155
template <class R, class A>
class Callback : public BaseCallback
{
public:
    R payload;  // 0x18

    ~Callback();
};

template <class R, class A>
Callback<R, A>::~Callback()
{
}

typedef UniquePtr<_impl::FixedVector<LegalDocument, 5, 1, _impl::StdAllocator<LegalDocument> > > LegalDocsPayload;
typedef Callback<LegalDocsPayload, HttpResponseInfo> LegalDocsCallback;
}  // namespace bnet

// src: PDB 1.10.155
void bnet_CallbackBind_dtor_UniquePtr_FixedVector(bnet::LegalDocsCallback* self)
{
    self->bnet::Callback<bnet::LegalDocsPayload, bnet::HttpResponseInfo>::~Callback();
}
}   // namespace ns_bnet_CallbackBind_dtor_LegalDocument_ListLegalDocumentsFlow

// @f4 0x14264f020
namespace ns_bnet_CallbackBind_Call_bnet_std_ListLegalDocumentsFlow {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void bnet_CallbackBind_Call_bnet_std_ListLegalDocumentsFlow(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace ns_bnet_CallbackBind_Call_bnet_std_ListLegalDocumentsFlow

// @f4 0x14264f060
namespace ns_bnet_CallbackBind_Call_LegalDocument_ListLegalDocumentsFlow {
namespace {

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);

    UniquePtr() : ptr(nullptr), deleter(nullptr) {}

    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }

    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }

    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = nullptr;
    }
};

struct HttpResponseInfo {
    uint8_t data[0x428];
};

struct FlowBaseA {
    uint64_t a;
};

struct FlowBaseB {
    uint64_t b;
};

struct ListLegalDocumentsFlow : FlowBaseA, FlowBaseB {
};

struct CallbackBind {
    void* vftable;
    uint64_t arg1;
    bool hasResult;
    uint8_t pad11[7];
    UniquePtr result;
    uint64_t arg3;
    HttpResponseInfo response;
    ListLegalDocumentsFlow* target;
    void (ListLegalDocumentsFlow::*method)(uint64_t, UniquePtr&, uint64_t, const HttpResponseInfo&);
};

} // namespace

void bnet_CallbackBind_Call_FixedVector(CallbackBind* self) {
    uint64_t arg3 = self->arg3;
    if (!self->hasResult) {
        UniquePtr tmp;
        tmp.Take(self->result);
        tmp.Reset();
    }
    UniquePtr& res = self->result;
    (self->target->*self->method)(self->arg1, res, arg3, self->response);
}
}   // namespace ns_bnet_CallbackBind_Call_LegalDocument_ListLegalDocumentsFlow

// @f4 0x14264f100
namespace ns_bnet_CallbackBind_Clone_bnet_std_ListLegalDocumentsFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_5(const LocalCallbackBind& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_bnet_std_ListLegalDocumentsFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14264f100.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x14264f100
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_bnet_std_ListLegalDocumentsFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_5(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_bnet_std_ListLegalDocumentsFlow

// @f4 0x14264f160
namespace ns_bnet_CallbackBind_Clone_LegalDocument_ListLegalDocumentsFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument
{
public:
    ~bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_7(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_ListLegalDocumentsFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14264f160.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument Clone() const;
};

// src: PDB 1.10.155 0x14264f160
bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_ListLegalDocumentsFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_7(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_LegalDocument_ListLegalDocumentsFlow

// @f4 0x14264f2b0
namespace ns_bnet_CallbackBind_MakePtr_bnet_std_ListLegalDocumentsFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_6(LocalCallbackBind& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_bnet_std_ListLegalDocumentsFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14264f2b0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x14264f2b0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_bnet_std_ListLegalDocumentsFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_6(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_bnet_std_ListLegalDocumentsFlow

// @f4 0x14264f310
namespace ns_bnet_CallbackBind_MakePtr_LegalDocument_ListLegalDocumentsFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument
{
public:
    ~bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_8(LocalCallbackBind& source);
bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_ListLegalDocumentsFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14264f310.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument MakePtr();
};

// src: PDB 1.10.155 0x14264f310
bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_ListLegalDocumentsFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_8(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_LegalDocument_ListLegalDocumentsFlow

// @f4 0x1426527f0

struct BaseCallbackStub {
    virtual ~BaseCallbackStub() {}

    uint64_t m_unk08;
    uint64_t m_unk10;
};

struct bnet_CallbackBind_dtor_AccountQuickCreateFlow : public BaseCallbackStub {
    void* m_context;
    void (*m_cleanup)(void*);

    virtual ~bnet_CallbackBind_dtor_AccountQuickCreateFlow();
};

bnet_CallbackBind_dtor_AccountQuickCreateFlow::~bnet_CallbackBind_dtor_AccountQuickCreateFlow() {
    if (m_cleanup) {
        m_cleanup(m_context);
    }
    m_context = nullptr;
}

// @f4 0x142652840
namespace ns_bnet_CallbackBind_dtor_BeamUserData {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_BeamUserData

// @f4 0x142653000
namespace ns_bnet_CallbackBind_Call_LegalDocument_AccountQuickCreateFlow {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_LegalDocument_AccountQuickCreateFlow

// @f4 0x142653090
namespace ns_bnet_CallbackBind_Call_BeamUserData {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_BeamUserData

// @f4 0x142653170
namespace ns_bnet_CallbackBind_Clone_LegalDocument_AccountQuickCreateFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument
{
public:
    ~bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_9(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_AccountQuickCreateFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142653170.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument Clone() const;
};

// src: PDB 1.10.155 0x142653170
bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_AccountQuickCreateFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_9(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_LegalDocument_AccountQuickCreateFlow

// @f4 0x1426531d0
namespace ns_bnet_CallbackBind_Clone_BeamUserData {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BeamUserData_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_BeamUserData_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_11(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_BeamUserData_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_BeamUserData_AccountQuickCreateFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426531d0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_BeamUserData_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x1426531d0
bnet_UniquePtr_dtor_BeamUserData_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_BeamUserData_AccountQuickCreateFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_11(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_BeamUserData

// @f4 0x142653330
namespace ns_bnet_CallbackBind_MakePtr_LegalDocument_AccountQuickCreateFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument
{
public:
    ~bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_10(LocalCallbackBind& source);
bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_AccountQuickCreateFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142653330.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument MakePtr();
};

// src: PDB 1.10.155 0x142653330
bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_AccountQuickCreateFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_10(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_LegalDocument_AccountQuickCreateFlow

// @f4 0x142653390
namespace ns_bnet_CallbackBind_MakePtr_BeamUserData {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BeamUserData_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_BeamUserData_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_12(LocalCallbackBind& source);
bnet_UniquePtr_dtor_BeamUserData_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_BeamUserData_AccountQuickCreateFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142653390.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_BeamUserData_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x142653390
bnet_UniquePtr_dtor_BeamUserData_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_BeamUserData_AccountQuickCreateFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_12(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_BeamUserData

// @f4 0x142654080
namespace ns_bnet_CallbackBind_ctor {
extern const void* const bnet_CallbackBind_vftable_AnonymousAuthenticationFlow[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_AnonymousAuthenticationFlow;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor

// @f4 0x1426540e0
namespace ns_bnet_CallbackBind_ctor_AnonymousAuthenticationFlow_uint64 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_AnonymousAuthenticationFlow[];
    void __fastcall bnet_SessionAuthResult_ctor_2(void* p);
}

struct Pair {
    uint64_t a;
    uint64_t b;
};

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

    Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_2(inner18);
    }
};

struct CallbackBind : public Base {
    uint64_t a40;
    Sub1 s1;
    uint8_t padA50[8];
    Sub2 s2;
    uint8_t padA68[0x200];
    Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    Pair fn;

    CallbackBind(void* tgt, const Pair* method);
};

// src: reasoned name
CallbackBind::CallbackBind(void* tgt, const Pair* method)
    : Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_AnonymousAuthenticationFlow;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_AnonymousAuthenticationFlow_uint64

// @f4 0x142654180
namespace ns_bnet_CallbackBind_ctor_2 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_AnonymousAuthenticationFlow[];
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
    vtbl = bnet_CallbackBind_vftable_AnonymousAuthenticationFlow;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_2

// @f4 0x142654460
namespace ns_bnet_CallbackBind_dtor_AnonymousAuthenticationFlow {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_AnonymousAuthenticationFlow(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_AnonymousAuthenticationFlow

// @f4 0x142654590
namespace ns_bnet_CallbackBind_Call_AnonymousAuthenticationFlow {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint8_t unknown018[0xa28];
    void* unknowna40;
    uint8_t unknowna48[0x428];
    uint8_t* unknowne70;
    void (*unknowne78)(uint8_t*, void*, uint8_t*, void*, uint8_t*);
    int32_t unknowne80;
};

void bnet_Callback_DefaultData_SessionAuthResult(Object* object);

void bnet_CallbackBind_Call_AnonymousAuthenticationFlow(Object* object)
{
    void* field = object->unknowna40;
    if (object->unknown010 == 0)
        bnet_Callback_DefaultData_SessionAuthResult(object);
    object->unknowne78(object->unknowne80 + object->unknowne70, object->unknown008, object->unknown018, field, object->unknowna48);
}
}   // namespace ns_bnet_CallbackBind_Call_AnonymousAuthenticationFlow

// @f4 0x1426545f0
namespace ns_bnet_CallbackBind_Clone_AnonymousAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_AnonymousAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426545f0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x1426545f0
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_AnonymousAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_AnonymousAuthenticationFlow

// @f4 0x142654650
namespace ns_bnet_CallbackBind_MakePtr_AnonymousAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_2(LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_AnonymousAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142654650.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x142654650
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_AnonymousAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_2(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_AnonymousAuthenticationFlow

// @f4 0x142654a80
namespace ns_bnet_CallbackBind_ctor_3 {
extern "C" void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(void* self, const void* other);
extern "C" uint8_t bnet_CallbackBind_vftable_SessionAnonymousCreateFlow[];

// A callback binding: the shared base has its own copy step, and this class
// keeps three pointers above it.  src: RTTI (class key
// ??_7?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@bnet@@6B@)
struct CallbackBind
{
    void* m_pVtable;               // 0x0000
    uint8_t m_auRest[0xe70 - 8];   // 0x0008
    uint64_t m_uiFieldE70;         // 0x0e70
    uint64_t m_uiFieldE78;         // 0x0e78
    uint64_t m_uiFieldE80;         // 0x0e80
};

CallbackBind* CopyCallbackBind(CallbackBind* self, const CallbackBind* other)
{
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(self, other);
    self->m_pVtable = bnet_CallbackBind_vftable_SessionAnonymousCreateFlow;
    self->m_uiFieldE70 = other->m_uiFieldE70;
    self->m_uiFieldE78 = other->m_uiFieldE78;
    self->m_uiFieldE80 = other->m_uiFieldE80;
    return self;
}
}   // namespace ns_bnet_CallbackBind_ctor_3

// @f4 0x142654ae0
namespace ns_bnet_CallbackBind_ctor_SessionAnonymousCreateFlow_uint64 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_SessionAnonymousCreateFlow[];
    void __fastcall bnet_SessionAuthResult_ctor_2(void* p);
}

struct Pair {
    uint64_t a;
    uint64_t b;
};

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

    Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_2(inner18);
    }
};

struct CallbackBind : public Base {
    uint64_t a40;
    Sub1 s1;
    uint8_t padA50[8];
    Sub2 s2;
    uint8_t padA68[0x200];
    Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    Pair fn;

    CallbackBind(void* tgt, const Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
CallbackBind::CallbackBind(void* tgt, const Pair* method)
    : Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_SessionAnonymousCreateFlow;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_SessionAnonymousCreateFlow_uint64

// @f4 0x142654b80
namespace ns_bnet_CallbackBind_ctor_4 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_SessionAnonymousCreateFlow[];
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
    vtbl = bnet_CallbackBind_vftable_SessionAnonymousCreateFlow;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_4

// @f4 0x142654e50
namespace ns_bnet_CallbackBind_dtor_SessionAnonymousCreateFlow {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_SessionAnonymousCreateFlow(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_SessionAnonymousCreateFlow

// @f4 0x142654f80
namespace ns_bnet_CallbackBind_Call_SessionAnonymousCreateFlow {
extern "C" void bnet_Callback_DefaultData_SessionAuthResult(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_SessionAnonymousCreateFlow(Obj* self) {
    void* pA402 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData_SessionAuthResult(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, pA402, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_SessionAnonymousCreateFlow

// @f4 0x142654fe0
namespace ns_bnet_CallbackBind_Clone_SessionAnonymousCreateFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_3(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_SessionAnonymousCreateFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142654fe0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x142654fe0
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_SessionAnonymousCreateFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_3(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_SessionAnonymousCreateFlow

// @f4 0x142655040
namespace ns_bnet_CallbackBind_MakePtr_SessionAnonymousCreateFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_4(LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_SessionAnonymousCreateFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142655040.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x142655040
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_SessionAnonymousCreateFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_4(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_SessionAnonymousCreateFlow

// @f4 0x142655490
namespace ns_bnet_CallbackBind_ctor_5 {
extern const void* const bnet_CallbackBind_vftable_SessionQuickCreateFlow[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_SessionQuickCreateFlow;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_5

// @f4 0x1426554f0
namespace ns_bnet_CallbackBind_ctor_SessionQuickCreateFlow_uint64 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_SessionQuickCreateFlow[];
    void __fastcall bnet_SessionAuthResult_ctor_2(void* p);
}

struct Pair {
    uint64_t a;
    uint64_t b;
};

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

    Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_2(inner18);
    }
};

struct CallbackBind : public Base {
    uint64_t a40;
    Sub1 s1;
    uint8_t padA50[8];
    Sub2 s2;
    uint8_t padA68[0x200];
    Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    Pair fn;

    CallbackBind(void* tgt, const Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
CallbackBind::CallbackBind(void* tgt, const Pair* method)
    : Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_SessionQuickCreateFlow;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_SessionQuickCreateFlow_uint64

// @f4 0x142655590
namespace ns_bnet_CallbackBind_ctor_6 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_SessionQuickCreateFlow[];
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
    vtbl = bnet_CallbackBind_vftable_SessionQuickCreateFlow;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_6

// @f4 0x1426558c0
namespace ns_bnet_CallbackBind_dtor_SessionQuickCreateFlow {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_SessionQuickCreateFlow(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_SessionQuickCreateFlow

// @f4 0x1426559f0
namespace ns_bnet_CallbackBind_Call_SessionQuickCreateFlow {
extern "C" void bnet_Callback_DefaultData_SessionAuthResult(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_SessionQuickCreateFlow(Obj* self) {
    void* pA402 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData_SessionAuthResult(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, pA402, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_SessionQuickCreateFlow

// @f4 0x142655a50
namespace ns_bnet_CallbackBind_Clone_SessionQuickCreateFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_5(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_SessionQuickCreateFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142655a50.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x142655a50
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_SessionQuickCreateFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_5(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_SessionQuickCreateFlow

// @f4 0x142655ac0
namespace ns_bnet_CallbackBind_MakePtr_SessionQuickCreateFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_6(LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_SessionQuickCreateFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142655ac0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x142655ac0
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_SessionQuickCreateFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_6(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_SessionQuickCreateFlow

// @f4 0x142657070
namespace ns_bnet_CallbackBind_ctor_7 {
extern const void* const bnet_CallbackBind_vftable_SessionAuthResult_UserCredentialsAuthenticationFlow[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_SessionAuthResult_UserCredentialsAuthenticationFlow;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_7

// @f4 0x1426570d0
namespace ns_bnet_CallbackBind_ctor_UserCredentialsAuthenticationFlow_uint64 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_SessionAuthResult_UserCredentialsAuthenticationFlow[];
    void __fastcall bnet_SessionAuthResult_ctor_2(void* p);
}

struct Pair {
    uint64_t a;
    uint64_t b;
};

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

    Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_2(inner18);
    }
};

struct CallbackBind : public Base {
    uint64_t a40;
    Sub1 s1;
    uint8_t padA50[8];
    Sub2 s2;
    uint8_t padA68[0x200];
    Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    Pair fn;

    CallbackBind(void* tgt, const Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
CallbackBind::CallbackBind(void* tgt, const Pair* method)
    : Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_SessionAuthResult_UserCredentialsAuthenticationFlow;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_UserCredentialsAuthenticationFlow_uint64

// @f4 0x142657170
namespace ns_bnet_CallbackBind_ctor_8 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_SessionAuthResult_UserCredentialsAuthenticationFlow[];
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
    vtbl = bnet_CallbackBind_vftable_SessionAuthResult_UserCredentialsAuthenticationFlow;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_8

// @f4 0x142657660
namespace ns_bnet_CallbackBind_dtor_BeamAuthResult_UserCredentialsAuthenticationFlow {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_BeamAuthResult_UserCredentialsAuthenticationFlow

// @f4 0x1426576b0
namespace ns_bnet_CallbackBind_dtor_SessionAuthResult_UserCredentialsAuthenticationFlow {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_UserCredentialsAuthenticationFlow(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_SessionAuthResult_UserCredentialsAuthenticationFlow

// @f4 0x142657a10
namespace ns_bnet_CallbackBind_Call_BeamAuthResult_UserCredentialsAuthenticationFlow {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_BeamAuthResult_UserCredentialsAuthenticationFlow

// @f4 0x142657aa0
namespace ns_bnet_CallbackBind_Call_SessionAuthResult_UserCredentialsAuthenticationFlow {
extern "C" void bnet_Callback_DefaultData_SessionAuthResult(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_UserCredentialsAuthenticationFlow(Obj* self) {
    void* pA402 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData_SessionAuthResult(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, pA402, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_SessionAuthResult_UserCredentialsAuthenticationFlow

// @f4 0x142657b00
namespace ns_bnet_CallbackBind_Clone_BeamAuthResult_UserCredentialsAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_13(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_UserCredentialsAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142657b00.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x142657b00
bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_UserCredentialsAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_13(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_BeamAuthResult_UserCredentialsAuthenticationFlow

// @f4 0x142657b60
namespace ns_bnet_CallbackBind_Clone_SessionAuthResult_UserCredentialsAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_7(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_UserCredentialsAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142657b60.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x142657b60
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_UserCredentialsAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_7(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_SessionAuthResult_UserCredentialsAuthenticationFlow

// @f4 0x142657c10
namespace ns_bnet_CallbackBind_MakePtr_BeamAuthResult_UserCredentialsAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_14(LocalCallbackBind& source);
bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_UserCredentialsAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142657c10.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x142657c10
bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_UserCredentialsAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_14(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_BeamAuthResult_UserCredentialsAuthenticationFlow

// @f4 0x142657c70
namespace ns_bnet_CallbackBind_MakePtr_SessionAuthResult_UserCredentialsAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_8(LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_UserCredentialsAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142657c70.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x142657c70
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_UserCredentialsAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_8(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_SessionAuthResult_UserCredentialsAuthenticationFlow

// @f4 0x142658e10
namespace ns_bnet_CallbackBind_ctor_9 {
extern const void* const bnet_CallbackBind_vftable_SessionAuthResult_ExternalAuthenticationFlow[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_SessionAuthResult_ExternalAuthenticationFlow;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_9

// @f4 0x142658e70
namespace ns_bnet_CallbackBind_ctor_ExternalAuthenticationFlow_uint64 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_SessionAuthResult_ExternalAuthenticationFlow[];
    void __fastcall bnet_SessionAuthResult_ctor_2(void* p);
}

struct Pair {
    uint64_t a;
    uint64_t b;
};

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

    Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_2(inner18);
    }
};

struct CallbackBind : public Base {
    uint64_t a40;
    Sub1 s1;
    uint8_t padA50[8];
    Sub2 s2;
    uint8_t padA68[0x200];
    Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    Pair fn;

    CallbackBind(void* tgt, const Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
CallbackBind::CallbackBind(void* tgt, const Pair* method)
    : Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_SessionAuthResult_ExternalAuthenticationFlow;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_ExternalAuthenticationFlow_uint64

// @f4 0x142658f10
namespace ns_bnet_CallbackBind_ctor_10 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_SessionAuthResult_ExternalAuthenticationFlow[];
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
    vtbl = bnet_CallbackBind_vftable_SessionAuthResult_ExternalAuthenticationFlow;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_10

// @f4 0x142659720
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackBind_dtor_bnet_std_ExternalAuthenticationFlow(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x142659730
namespace ns_bnet_CallbackBind_dtor_BeamAuthResult_ExternalAuthenticationFlow {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_BeamAuthResult_ExternalAuthenticationFlow

// @f4 0x142659780
namespace ns_bnet_CallbackBind_dtor_SessionAuthResult_ExternalAuthenticationFlow {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_SessionAuthResult_ExternalAuthenticationFlow(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_SessionAuthResult_ExternalAuthenticationFlow

// @f4 0x142659a90
namespace ns_bnet_CallbackBind_Call_bnet_std_ExternalAuthenticationFlow {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void bnet_CallbackBind_Call_bnet_std_ExternalAuthenticationFlow(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace ns_bnet_CallbackBind_Call_bnet_std_ExternalAuthenticationFlow

// @f4 0x142659ad0
namespace ns_bnet_CallbackBind_Call_BeamAuthResult_ExternalAuthenticationFlow {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_BeamAuthResult_ExternalAuthenticationFlow

// @f4 0x142659b60
namespace ns_bnet_CallbackBind_Call_SessionAuthResult_ExternalAuthenticationFlow {
extern "C" void bnet_Callback_DefaultData_SessionAuthResult(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_SessionAuthResult_ExternalAuthenticationFlow(Obj* self) {
    void* pA402 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData_SessionAuthResult(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, pA402, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_SessionAuthResult_ExternalAuthenticationFlow

// @f4 0x142659bc0
namespace ns_bnet_CallbackBind_Clone_bnet_std_ExternalAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_7(const LocalCallbackBind& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_bnet_std_ExternalAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142659bc0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x142659bc0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_bnet_std_ExternalAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_7(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_bnet_std_ExternalAuthenticationFlow

// @f4 0x142659c20
namespace ns_bnet_CallbackBind_Clone_BeamAuthResult_ExternalAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_15(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_ExternalAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142659c20.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x142659c20
bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_ExternalAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_15(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_BeamAuthResult_ExternalAuthenticationFlow

// @f4 0x142659c80
namespace ns_bnet_CallbackBind_Clone_SessionAuthResult_ExternalAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_9(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_ExternalAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142659c80.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x142659c80
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_ExternalAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_9(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_SessionAuthResult_ExternalAuthenticationFlow

// @f4 0x142659d70
namespace ns_bnet_CallbackBind_MakePtr_bnet_std_ExternalAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_8(LocalCallbackBind& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_bnet_std_ExternalAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142659d70.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x142659d70
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_bnet_std_ExternalAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_8(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_bnet_std_ExternalAuthenticationFlow

// @f4 0x142659dd0
namespace ns_bnet_CallbackBind_MakePtr_BeamAuthResult_ExternalAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_16(LocalCallbackBind& source);
bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_ExternalAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142659dd0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x142659dd0
bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_ExternalAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_16(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_BeamAuthResult_ExternalAuthenticationFlow

// @f4 0x142659e30
namespace ns_bnet_CallbackBind_MakePtr_SessionAuthResult_ExternalAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_10(LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_ExternalAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142659e30.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x142659e30
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_ExternalAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_10(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_SessionAuthResult_ExternalAuthenticationFlow

// @f4 0x14265a5d0
namespace ns_bnet_CallbackBind_ctor_11 {
extern const void* const bnet_CallbackBind_vftable_GameCodeAuthenticationFlow[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_GameCodeAuthenticationFlow;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_11

// @f4 0x14265a630
namespace ns_bnet_CallbackBind_ctor_GameCodeAuthenticationFlow_uint64 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_GameCodeAuthenticationFlow[];
    void __fastcall bnet_SessionAuthResult_ctor_2(void* p);
}

struct Pair {
    uint64_t a;
    uint64_t b;
};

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

    Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_2(inner18);
    }
};

struct CallbackBind : public Base {
    uint64_t a40;
    Sub1 s1;
    uint8_t padA50[8];
    Sub2 s2;
    uint8_t padA68[0x200];
    Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    Pair fn;

    CallbackBind(void* tgt, const Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
CallbackBind::CallbackBind(void* tgt, const Pair* method)
    : Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_GameCodeAuthenticationFlow;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_GameCodeAuthenticationFlow_uint64

// @f4 0x14265a6d0
namespace ns_bnet_CallbackBind_ctor_12 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_GameCodeAuthenticationFlow[];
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
    vtbl = bnet_CallbackBind_vftable_GameCodeAuthenticationFlow;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_12

// @f4 0x14265a980
namespace ns_bnet_CallbackBind_dtor_GameCodeAuthenticationFlow {

void bnet_SessionAuthResult_dtor(void*);

// The callback's own class: its base only holds the two words after the table.
struct BaseCallback {
    virtual ~BaseCallback() {}

    uint64_t unk08;
    uint64_t unk10;
};

struct Obj : BaseCallback {
    virtual ~Obj() { bnet_SessionAuthResult_dtor(&m_sub); }

    uint64_t m_sub;
    uint64_t m_f20;
    uint64_t m_f28;
    uint64_t m_f30;
};

// src: PC_PDB_2019 0x14265a980
void bnet_CallbackBind_dtor_GameCodeAuthenticationFlow(Obj* self)
{
    self->Obj::~Obj();
}

}   // namespace ns_bnet_CallbackBind_dtor_GameCodeAuthenticationFlow

// @f4 0x14265aab0
namespace ns_bnet_CallbackBind_Call_GameCodeAuthenticationFlow {
extern "C" void bnet_Callback_DefaultData_SessionAuthResult(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_GameCodeAuthenticationFlow(Obj* self) {
    void* pA402 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData_SessionAuthResult(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, pA402, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_GameCodeAuthenticationFlow

// @f4 0x14265ab10
namespace ns_bnet_CallbackBind_Clone_GameCodeAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_11(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_GameCodeAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14265ab10.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x14265ab10
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_GameCodeAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_11(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_GameCodeAuthenticationFlow

// @f4 0x14265ab70
namespace ns_bnet_CallbackBind_MakePtr_GameCodeAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_12(LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_GameCodeAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14265ab70.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x14265ab70
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_GameCodeAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_12(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_GameCodeAuthenticationFlow

// @f4 0x14265bf00
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackBind_dtor_UnlinkAccountFlow(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x14265bf10
namespace ns_bnet_CallbackBind_dtor_UpgradeTokenResult {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_UpgradeTokenResult

// @f4 0x14265c380
namespace ns_bnet_CallbackBind_Call_bnet_std_UnlinkAccountFlow {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void bnet_CallbackBind_Call_UnlinkAccountFlow(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace ns_bnet_CallbackBind_Call_bnet_std_UnlinkAccountFlow

// @f4 0x14265c3c0
namespace ns_bnet_CallbackBind_Call_UpgradeTokenResult {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_UpgradeTokenResult

// @f4 0x14265c460
namespace ns_bnet_CallbackBind_Clone_bnet_std_UnlinkAccountFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_9(const LocalCallbackBind& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_bnet_std_UnlinkAccountFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14265c460.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x14265c460
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_bnet_std_UnlinkAccountFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_9(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_bnet_std_UnlinkAccountFlow

// @f4 0x14265c4c0
namespace ns_bnet_CallbackBind_Clone_UpgradeTokenResult {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_UpgradeTokenResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_UpgradeTokenResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_17(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_UpgradeTokenResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_UpgradeTokenResult_UnlinkAccountFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14265c4c0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_UpgradeTokenResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x14265c4c0
bnet_UniquePtr_dtor_UpgradeTokenResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_UpgradeTokenResult_UnlinkAccountFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_17(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_UpgradeTokenResult

// @f4 0x14265c5f0
namespace ns_bnet_CallbackBind_MakePtr_bnet_std_UnlinkAccountFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_10(LocalCallbackBind& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_bnet_std_UnlinkAccountFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14265c5f0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x14265c5f0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_bnet_std_UnlinkAccountFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_10(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_bnet_std_UnlinkAccountFlow

// @f4 0x14265c650
namespace ns_bnet_CallbackBind_MakePtr_UpgradeTokenResult {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_UpgradeTokenResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_UpgradeTokenResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_18(LocalCallbackBind& source);
bnet_UniquePtr_dtor_UpgradeTokenResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_UpgradeTokenResult_UnlinkAccountFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14265c650.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_UpgradeTokenResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x14265c650
bnet_UniquePtr_dtor_UpgradeTokenResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_UpgradeTokenResult_UnlinkAccountFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_18(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_UpgradeTokenResult

// @f4 0x142661cd0
namespace ns_bnet_CallbackBind_dtor_ExternalAccountInfo {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_ExternalAccountInfo

// @f4 0x142662150
namespace ns_bnet_CallbackBind_Call_ExternalAccountInfo {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_ExternalAccountInfo

// @f4 0x142662200
namespace ns_bnet_CallbackBind_Clone_ExternalAccountInfo {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_ExternalAccountInfo_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_ExternalAccountInfo_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_19(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_ExternalAccountInfo_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_RetrieveExternalAccountJob(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142662200.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_ExternalAccountInfo_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x142662200
bnet_UniquePtr_dtor_ExternalAccountInfo_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_RetrieveExternalAccountJob(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_19(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_ExternalAccountInfo

// @f4 0x142662560
namespace ns_bnet_CallbackBind_MakePtr_ExternalAccountInfo {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_ExternalAccountInfo_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_ExternalAccountInfo_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_20(LocalCallbackBind& source);
bnet_UniquePtr_dtor_ExternalAccountInfo_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_RetrieveExternalAccountJob(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142662560.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_ExternalAccountInfo_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x142662560
bnet_UniquePtr_dtor_ExternalAccountInfo_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_RetrieveExternalAccountJob(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_20(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_ExternalAccountInfo

// @f4 0x142668af0
namespace ns_bnet_CallbackBind_ctor_13 {
extern const void* const bnet_CallbackBind_vftable_GameAccountLinkFlow[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_GameAccountLinkFlow;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_13

// @f4 0x142668b50
namespace ns_bnet_CallbackBind_ctor_GameAccountLinkFlow_uint64 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_GameAccountLinkFlow[];
    void __fastcall bnet_SessionAuthResult_ctor_2(void* p);
}

struct Pair {
    uint64_t a;
    uint64_t b;
};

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

    Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_2(inner18);
    }
};

struct CallbackBind : public Base {
    uint64_t a40;
    Sub1 s1;
    uint8_t padA50[8];
    Sub2 s2;
    uint8_t padA68[0x200];
    Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    Pair fn;

    CallbackBind(void* tgt, const Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
CallbackBind::CallbackBind(void* tgt, const Pair* method)
    : Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_GameAccountLinkFlow;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_GameAccountLinkFlow_uint64

// @f4 0x142668bf0
namespace ns_bnet_CallbackBind_ctor_14 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_GameAccountLinkFlow[];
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
    vtbl = bnet_CallbackBind_vftable_GameAccountLinkFlow;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_14

// @f4 0x142668eb0
namespace ns_bnet_CallbackBind_dtor_GameAccountLinkFlow {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_GameAccountLinkFlow(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_GameAccountLinkFlow

// @f4 0x142668fe0
namespace ns_bnet_CallbackBind_Call_GameAccountLinkFlow {
extern "C" void bnet_Callback_DefaultData_SessionAuthResult(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_GameAccountLinkFlow(Obj* self) {
    void* pA402 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData_SessionAuthResult(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, pA402, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_GameAccountLinkFlow

// @f4 0x142669040
namespace ns_bnet_CallbackBind_Clone_GameAccountLinkFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_13(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_GameAccountLinkFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142669040.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x142669040
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_GameAccountLinkFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_13(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_GameAccountLinkFlow

// @f4 0x1426690a0
namespace ns_bnet_CallbackBind_MakePtr_GameAccountLinkFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_14(LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_GameAccountLinkFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426690a0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x1426690a0
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_GameAccountLinkFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_14(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_GameAccountLinkFlow

// @f4 0x1426695a0
namespace ns_bnet_CallbackBind_ctor_15 {
extern const void* const bnet_CallbackBind_vftable_GameAccountLinkConflictResolveFlow[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_GameAccountLinkConflictResolveFlow;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_15

// @f4 0x142669600
namespace ns_bnet_CallbackBind_ctor_GameAccountLinkConflictResolveFlow_uint64 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_GameAccountLinkConflictResolveFlow[];
    void __fastcall bnet_SessionAuthResult_ctor_2(void* p);
}

struct Pair {
    uint64_t a;
    uint64_t b;
};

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

    Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_2(inner18);
    }
};

struct CallbackBind : public Base {
    uint64_t a40;
    Sub1 s1;
    uint8_t padA50[8];
    Sub2 s2;
    uint8_t padA68[0x200];
    Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    Pair fn;

    CallbackBind(void* tgt, const Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
CallbackBind::CallbackBind(void* tgt, const Pair* method)
    : Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_GameAccountLinkConflictResolveFlow;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_GameAccountLinkConflictResolveFlow_uint64

// @f4 0x1426696a0
namespace ns_bnet_CallbackBind_ctor_16 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_GameAccountLinkConflictResolveFlow[];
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
    vtbl = bnet_CallbackBind_vftable_GameAccountLinkConflictResolveFlow;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_16

// @f4 0x142669920
namespace ns_bnet_CallbackBind_dtor_GameAccountLinkConflictResolveFlow {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_GameAccountLinkConflictResolveFlow(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_GameAccountLinkConflictResolveFlow

// @f4 0x142669a50
namespace ns_bnet_CallbackBind_Call_GameAccountLinkConflictResolveFlow {
extern "C" void bnet_Callback_DefaultData_SessionAuthResult(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_GameAccountLinkConflictResolveFlow(Obj* self) {
    void* pA402 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData_SessionAuthResult(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, pA402, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_GameAccountLinkConflictResolveFlow

// @f4 0x142669ab0
namespace ns_bnet_CallbackBind_Clone_GameAccountLinkConflictResolveFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_15(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_GameAccountLinkConflictResolveFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142669ab0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x142669ab0
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_GameAccountLinkConflictResolveFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_15(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_GameAccountLinkConflictResolveFlow

// @f4 0x142669b10
namespace ns_bnet_CallbackBind_MakePtr_GameAccountLinkConflictResolveFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_16(LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_GameAccountLinkConflictResolveFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142669b10.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x142669b10
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_GameAccountLinkConflictResolveFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_16(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_GameAccountLinkConflictResolveFlow

// @f4 0x14266a010
namespace ns_bnet_CallbackBind_ctor_17 {
extern const void* const bnet_CallbackBind_vftable_GameAccountExternalLinkConflictResolveFlow[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_GameAccountExternalLinkConflictResolveFlow;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_17

// @f4 0x14266a070
namespace ns_bnet_CallbackBind_ctor_GameAccountExternalLinkConflictResolveFlow_uint64 {
// Constructor of the callback bind that owns a GameAccountExternalLinkConflictResolveFlow result.
// Its object starts with the bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo> base and ends with
// the bnet::CallbackBind<Callback<...>, bnet::GameAccountExternalLinkConflictResolveFlow> vtable the constructor
// installs last.
// src: RTTI (both vtable class keys and their RTTI records are present in the executable)

// Vtables written by the constructor.
extern char bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];   // the Callback base's vtable
extern char bnet_CallbackBind_vftable_GameAccountExternalLinkConflictResolveFlow[];   // this CallbackBind's vtable

// Builds the callback state subobject at offset 0x18.
void bnet_SessionAuthResult_ctor_2(void* state);

// The state subobject at 0x18. The constructor only hands its address to bnet_SessionAuthResult_ctor_2; nothing else is
// modelled because this function never reads or writes it directly.
struct GaeLinkCallbackState {
    uint8_t storage[0xa28];
};

// A fresh handle, reset to zero.
struct GaeLinkHandle {
    int64_t value;
    GaeLinkHandle() : value(0) {}
};

// A handle that starts out invalid.
struct GaeLinkInvalidHandle {
    int64_t value;
    GaeLinkInvalidHandle() : value(-1) {}
};

// A counter together with an enable flag, both cleared.
struct GaeLinkValueWithFlag {
    int64_t value;
    bool flag;
    GaeLinkValueWithFlag() : value(0), flag(false) {}
};

// Two values captured by the bind.
struct GaeLinkCapturedValues {
    void* first;
    void* second;
};

// Head of the object: the Callback base's vtable, request id, bound flag and state.
struct GaeLinkCallbackHead {
    void* vtable;                    // 0x00
    int64_t requestId;               // 0x08
    bool bound;                      // 0x10
    uint8_t unk11;                   // 0x11
    uint8_t unk12;                   // 0x12
    uint8_t unk13;                   // 0x13
    int32_t unk14;                   // 0x14
    GaeLinkCallbackState state;      // 0x18

    GaeLinkCallbackHead()
    {
        requestId = -1;
        bound = false;
        vtable = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        bnet_SessionAuthResult_ctor_2(&state);
    }
};

// Bookkeeping members of the bind, from 0xa40 through 0xe68.
struct GaeLinkCallbackFields {
    GaeLinkHandle pendingId;              // 0xa40
    GaeLinkInvalidHandle invalidId;       // 0xa48
    int64_t unkA50;                       // 0xa50
    GaeLinkValueWithFlag stateValue;      // 0xa58
    uint8_t storageA68[0x200];            // 0xa68, not touched by this constructor
    GaeLinkValueWithFlag pendingState;    // 0xc68
    uint8_t storageC78[0x1f8];            // 0xc78, not touched by this constructor

    GaeLinkCallbackFields() : pendingId(), invalidId(), stateValue(), pendingState() {}
};

struct GaeLinkCallbackBind : GaeLinkCallbackHead, GaeLinkCallbackFields {
    void* owner;            // 0xe70
    void* captured0;        // 0xe78
    void* captured1;        // 0xe80

    GaeLinkCallbackBind(void* owner, const GaeLinkCapturedValues* captured);
};

GaeLinkCallbackBind::GaeLinkCallbackBind(void* owner_, const GaeLinkCapturedValues* captured)
    : owner(owner_)
{
    vtable = bnet_CallbackBind_vftable_GameAccountExternalLinkConflictResolveFlow;
    captured0 = captured->first;
    captured1 = captured->second;
}
}   // namespace ns_bnet_CallbackBind_ctor_GameAccountExternalLinkConflictResolveFlow_uint64

// @f4 0x14266a110
namespace ns_bnet_CallbackBind_ctor_18 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_GameAccountExternalLinkConflictResolveFlow[];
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
    vtbl = bnet_CallbackBind_vftable_GameAccountExternalLinkConflictResolveFlow;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_18

// @f4 0x14266a390
namespace ns_bnet_CallbackBind_dtor_GameAccountExternalLinkConflictResolveFlow {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_GameAccountExternalLinkConflictResolveFlow(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_GameAccountExternalLinkConflictResolveFlow

// @f4 0x14266a4c0
namespace ns_bnet_CallbackBind_Call_GameAccountExternalLinkConflictResolveFlow {
extern "C" void bnet_Callback_DefaultData_SessionAuthResult(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_GameAccountExternalLinkConflictResolveFlow(Obj* self) {
    void* pA402 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData_SessionAuthResult(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, pA402, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_GameAccountExternalLinkConflictResolveFlow

// @f4 0x14266a520
namespace ns_bnet_CallbackBind_Clone_GameAccountExternalLinkConflictResolveFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_17(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_GameAccountExternalLinkConflictResolveFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266a520.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x14266a520
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_GameAccountExternalLinkConflictResolveFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_17(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_GameAccountExternalLinkConflictResolveFlow

// @f4 0x14266a580
namespace ns_bnet_CallbackBind_MakePtr_GameAccountExternalLinkConflictResolveFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_18(LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_GameAccountExternalLinkConflictResolveFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266a580.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x14266a580
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_GameAccountExternalLinkConflictResolveFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_18(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_GameAccountExternalLinkConflictResolveFlow

// @f4 0x14266afc0
namespace ns_bnet_CallbackBind_ctor_19 {
extern const void* const bnet_CallbackBind_vftable_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_19

// @f4 0x14266b020
namespace ns_bnet_CallbackBind_ctor_GameAccountUserCredentialsAuthenticationFlow_uint64 {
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
extern const void* bnet_CallbackBind_vftable_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow[];
void bnet_SessionAuthResult_ctor_2(ResponseState* response);

AuthenticationCallback* bnet_CallbackBind_ctor_GameAccountUserCredentialsAuthenticationFlow_uint64(AuthenticationCallback* callback, AuthenticationFlow* receiver,
                                      const CallbackMethod& method)
{
    callback->header.requestId = -1;
    callback->header.cancelled = false;
    callback->header.vtable = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
    bnet_SessionAuthResult_ctor_2(&callback->response);

    callback->metadata.Reset();
    callback->responseText.Clear();
    callback->diagnosticText.Clear();

    callback->receiver = receiver;
    callback->header.vtable = bnet_CallbackBind_vftable_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow;
    callback->method = method;
    return callback;
}
}   // namespace ns_bnet_CallbackBind_ctor_GameAccountUserCredentialsAuthenticationFlow_uint64

// @f4 0x14266b0c0
namespace ns_bnet_CallbackBind_ctor_20 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow[];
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
    vtbl = bnet_CallbackBind_vftable_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_20

// @f4 0x14266b4e0
namespace ns_bnet_CallbackBind_dtor_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow

// @f4 0x14266b530
namespace ns_bnet_CallbackBind_dtor_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_GameAccountUserCredentialsAuthenticationFlow(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow

// @f4 0x14266b710
namespace ns_bnet_CallbackBind_Call_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow

// @f4 0x14266b7a0
namespace ns_bnet_CallbackBind_Call_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow {
extern "C" void bnet_Callback_DefaultData_SessionAuthResult(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_GameAccountUserCredentialsAuthenticationFlow(Obj* self) {
    void* pA402 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData_SessionAuthResult(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, pA402, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow

// @f4 0x14266b800
namespace ns_bnet_CallbackBind_Clone_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_21(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266b800.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x14266b800
bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_21(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow

// @f4 0x14266b860
namespace ns_bnet_CallbackBind_Clone_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_19(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266b860.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x14266b860
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_19(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow

// @f4 0x14266b8c0
namespace ns_bnet_CallbackBind_MakePtr_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_22(LocalCallbackBind& source);
bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266b8c0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x14266b8c0
bnet_UniquePtr_dtor_BeamAuthResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_22(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow

// @f4 0x14266b920
namespace ns_bnet_CallbackBind_MakePtr_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_20(LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266b920.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x14266b920
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_20(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow

// @f4 0x14266c480
extern const void* const bnet_CallbackBind_vftable_SessionAuthResult_GameAccountExternalAuthenticationFlow[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_SessionAuthResult_GameAccountExternalAuthenticationFlow;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}

// @f4 0x14266c4e0
namespace ns_bnet_CallbackBind_ctor_GameAccountExternalAuthenticationFlow_uint64 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_SessionAuthResult_GameAccountExternalAuthenticationFlow[];
    void __fastcall bnet_SessionAuthResult_ctor_2(void* p);
}

struct Pair {
    uint64_t a;
    uint64_t b;
};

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

    Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_2(inner18);
    }
};

struct CallbackBind : public Base {
    uint64_t a40;
    Sub1 s1;
    uint8_t padA50[8];
    Sub2 s2;
    uint8_t padA68[0x200];
    Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    Pair fn;

    CallbackBind(void* tgt, const Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
CallbackBind::CallbackBind(void* tgt, const Pair* method)
    : Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_SessionAuthResult_GameAccountExternalAuthenticationFlow;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_GameAccountExternalAuthenticationFlow_uint64

// @f4 0x14266c580
namespace ns_bnet_CallbackBind_ctor_22 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_SessionAuthResult_GameAccountExternalAuthenticationFlow[];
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
    vtbl = bnet_CallbackBind_vftable_SessionAuthResult_GameAccountExternalAuthenticationFlow;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_22

// @f4 0x14266c890
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackBind_dtor_bnet_std_GameAccountExternalAuthenticationFlow(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x14266c8a0
namespace ns_bnet_CallbackBind_dtor_SessionAuthResult_GameAccountExternalAuthenticationFlow {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_SessionAuthResult_GameAccountExternalAuthenticationFlow(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_SessionAuthResult_GameAccountExternalAuthenticationFlow

// @f4 0x14266cae0
namespace ns_bnet_CallbackBind_Call_bnet_std_GameAccountExternalAuthenticationFlow {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void bnet_CallbackBind_Call_bnet_std_GameAccountExternalAuthenticationFlow(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace ns_bnet_CallbackBind_Call_bnet_std_GameAccountExternalAuthenticationFlow

// @f4 0x14266cb20
namespace ns_bnet_CallbackBind_Call_SessionAuthResult_GameAccountExternalAuthenticationFlow {
extern "C" void bnet_Callback_DefaultData_SessionAuthResult(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_SessionAuthResult_GameAccountExternalAuthenticationFlow(Obj* self) {
    void* pA402 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData_SessionAuthResult(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, pA402, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_SessionAuthResult_GameAccountExternalAuthenticationFlow

// @f4 0x14266cb80
namespace ns_bnet_CallbackBind_Clone_bnet_std_GameAccountExternalAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_11(const LocalCallbackBind& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_bnet_std_GameAccountExternalAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266cb80.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x14266cb80
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_bnet_std_GameAccountExternalAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_11(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_bnet_std_GameAccountExternalAuthenticationFlow

// @f4 0x14266cbe0
namespace ns_bnet_CallbackBind_Clone_SessionAuthResult_GameAccountExternalAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_21(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_GameAccountExternalAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266cbe0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x14266cbe0
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_GameAccountExternalAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_21(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_SessionAuthResult_GameAccountExternalAuthenticationFlow

// @f4 0x14266cc40
namespace ns_bnet_CallbackBind_MakePtr_bnet_std_GameAccountExternalAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_12(LocalCallbackBind& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_bnet_std_GameAccountExternalAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266cc40.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x14266cc40
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_bnet_std_GameAccountExternalAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_12(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_bnet_std_GameAccountExternalAuthenticationFlow

// @f4 0x14266cca0
namespace ns_bnet_CallbackBind_MakePtr_SessionAuthResult_GameAccountExternalAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_22(LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_GameAccountExternalAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266cca0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x14266cca0
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_GameAccountExternalAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_22(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_SessionAuthResult_GameAccountExternalAuthenticationFlow

// @f4 0x14266d420
namespace ns_bnet_CallbackBind_ctor_23 {
extern const void* const bnet_CallbackBind_vftable_GameAccountExternalLinkFlow[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_GameAccountExternalLinkFlow;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_23

// @f4 0x14266d480
namespace ns_bnet_CallbackBind_ctor_GameAccountExternalLinkFlow_uint64 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_GameAccountExternalLinkFlow[];
    void __fastcall bnet_SessionAuthResult_ctor_2(void* p);
}

struct Pair {
    uint64_t a;
    uint64_t b;
};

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

    Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_2(inner18);
    }
};

struct CallbackBind : public Base {
    uint64_t a40;
    Sub1 s1;
    uint8_t padA50[8];
    Sub2 s2;
    uint8_t padA68[0x200];
    Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    Pair fn;

    CallbackBind(void* tgt, const Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
CallbackBind::CallbackBind(void* tgt, const Pair* method)
    : Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_GameAccountExternalLinkFlow;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_GameAccountExternalLinkFlow_uint64

// @f4 0x14266d520
namespace ns_bnet_CallbackBind_ctor_24 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_GameAccountExternalLinkFlow[];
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
    vtbl = bnet_CallbackBind_vftable_GameAccountExternalLinkFlow;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_24

// @f4 0x14266d7f0
namespace ns_bnet_CallbackBind_dtor_GameAccountExternalLinkFlow {
namespace bnet {

class SessionAuthResult;
class HttpResponseInfo;

void bnet_SessionAuthResult_dtor(SessionAuthResult* result);

class SessionAuthResult
{
public:
    ~SessionAuthResult() { bnet_SessionAuthResult_dtor(this); }

    void* pBuffer;
};

class BaseCallback
{
public:
    virtual ~BaseCallback() {}

    void* unk08;
    void* unk10;
};

template <class R, class I>
class Callback : public BaseCallback
{
public:
    virtual ~Callback();

    R result;
};

// src: RTTI
template <>
Callback<SessionAuthResult, HttpResponseInfo>::~Callback()
{
}

} // namespace bnet
}   // namespace ns_bnet_CallbackBind_dtor_GameAccountExternalLinkFlow

// @f4 0x14266d920
namespace ns_bnet_CallbackBind_Call_GameAccountExternalLinkFlow {
extern "C" void bnet_Callback_DefaultData_SessionAuthResult(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_GameAccountExternalLinkFlow(Obj* self) {
    void* pA402 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData_SessionAuthResult(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, pA402, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_GameAccountExternalLinkFlow

// @f4 0x14266d980
namespace ns_bnet_CallbackBind_Clone_GameAccountExternalLinkFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_23(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_GameAccountExternalLinkFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266d980.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x14266d980
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_GameAccountExternalLinkFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_23(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_GameAccountExternalLinkFlow

// @f4 0x14266d9e0
namespace ns_bnet_CallbackBind_MakePtr_GameAccountExternalLinkFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_24(LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_GameAccountExternalLinkFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266d9e0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x14266d9e0
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_GameAccountExternalLinkFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_24(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_GameAccountExternalLinkFlow

// @f4 0x14266dee0
namespace ns_bnet_CallbackBind_ctor_25 {
extern const void* const bnet_CallbackBind_vftable_GameAccountGameCodeAuthenticationFlow[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_GameAccountGameCodeAuthenticationFlow;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_25

// @f4 0x14266df40
namespace ns_bnet_CallbackBind_ctor_GameAccountGameCodeAuthenticationFlow_uint64 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_GameAccountGameCodeAuthenticationFlow[];
    void __fastcall bnet_SessionAuthResult_ctor_2(void* p);
}

struct Pair {
    uint64_t a;
    uint64_t b;
};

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

    Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_2(inner18);
    }
};

struct CallbackBind : public Base {
    uint64_t a40;
    Sub1 s1;
    uint8_t padA50[8];
    Sub2 s2;
    uint8_t padA68[0x200];
    Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    Pair fn;

    CallbackBind(void* tgt, const Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
CallbackBind::CallbackBind(void* tgt, const Pair* method)
    : Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_GameAccountGameCodeAuthenticationFlow;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_GameAccountGameCodeAuthenticationFlow_uint64

// @f4 0x14266dfe0
namespace ns_bnet_CallbackBind_ctor_26 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_GameAccountGameCodeAuthenticationFlow[];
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
    vtbl = bnet_CallbackBind_vftable_GameAccountGameCodeAuthenticationFlow;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_26

// @f4 0x14266e290
namespace ns_bnet_CallbackBind_dtor_GameAccountGameCodeAuthenticationFlow {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_GameAccountGameCodeAuthenticationFlow(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_GameAccountGameCodeAuthenticationFlow

// @f4 0x14266e3c0
namespace ns_bnet_CallbackBind_Call_GameAccountGameCodeAuthenticationFlow {
extern "C" void bnet_Callback_DefaultData_SessionAuthResult(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_GameAccountGameCodeAuthenticationFlow(Obj* self) {
    void* pA402 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData_SessionAuthResult(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, pA402, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_GameAccountGameCodeAuthenticationFlow

// @f4 0x14266e420
namespace ns_bnet_CallbackBind_Clone_GameAccountGameCodeAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_25(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_GameAccountGameCodeAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266e420.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x14266e420
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_GameAccountGameCodeAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_25(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_GameAccountGameCodeAuthenticationFlow

// @f4 0x14266e480
namespace ns_bnet_CallbackBind_MakePtr_GameAccountGameCodeAuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_26(LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_GameAccountGameCodeAuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266e480.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x14266e480
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_GameAccountGameCodeAuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_26(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_GameAccountGameCodeAuthenticationFlow

// @f4 0x14266e960
namespace ns_bnet_CallbackBind_ctor_27 {
extern const void* const bnet_CallbackBind_vftable_SessionResumeFlow[];
extern uint8_t* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = bnet_CallbackBind_vftable_SessionResumeFlow;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace ns_bnet_CallbackBind_ctor_27

// @f4 0x14266e9c0
namespace ns_bnet_CallbackBind_ctor_SessionResumeFlow_uint64 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_SessionResumeFlow[];
    void __fastcall bnet_SessionAuthResult_ctor_2(void* p);
}

struct Pair {
    uint64_t a;
    uint64_t b;
};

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

    Base() {
        vtbl = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor_2(inner18);
    }
};

struct CallbackBind : public Base {
    uint64_t a40;
    Sub1 s1;
    uint8_t padA50[8];
    Sub2 s2;
    uint8_t padA68[0x200];
    Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    Pair fn;

    CallbackBind(void* tgt, const Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
CallbackBind::CallbackBind(void* tgt, const Pair* method)
    : Base()
    , a40(0)
    , target(tgt)
{
    vtbl = bnet_CallbackBind_vftable_SessionResumeFlow;
    fn = *method;
}
}   // namespace ns_bnet_CallbackBind_ctor_SessionResumeFlow_uint64

// @f4 0x14266ea60
namespace ns_bnet_CallbackBind_ctor_28 {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_SessionResumeFlow[];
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
    vtbl = bnet_CallbackBind_vftable_SessionResumeFlow;
    tail = o.tail;
}
}   // namespace ns_bnet_CallbackBind_ctor_28

// @f4 0x14266ed10
namespace ns_bnet_CallbackBind_dtor_SessionResumeFlow {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_SessionResumeFlow(Obj* self) { self->Obj::~Obj(); }
}   // namespace ns_bnet_CallbackBind_dtor_SessionResumeFlow

// @f4 0x14266ee40
namespace ns_bnet_CallbackBind_Call_SessionResumeFlow {
extern "C" void bnet_Callback_DefaultData_SessionAuthResult(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_SessionResumeFlow(Obj* self) {
    void* pA402 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData_SessionAuthResult(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, pA402, &self->uA48);
}
}   // namespace ns_bnet_CallbackBind_Call_SessionResumeFlow

// @f4 0x14266eea0
namespace ns_bnet_CallbackBind_Clone_SessionResumeFlow {
class LocalCallbackBind;


// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_27(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_SessionResumeFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266eea0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x14266eea0
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_SessionResumeFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_27(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_SessionResumeFlow

// @f4 0x14266ef00
namespace ns_bnet_CallbackBind_MakePtr_SessionResumeFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_28(LocalCallbackBind& source);
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_SessionResumeFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266ef00.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x14266ef00
bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_SessionResumeFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_28(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_SessionResumeFlow

// @f4 0x14266f960
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackBind_dtor_NewGameSessionFlow(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x14266fb10
namespace ns_bnet_CallbackBind_Call_NewGameSessionFlow {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void bnet_CallbackBind_Call_NewGameSessionFlow(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace ns_bnet_CallbackBind_Call_NewGameSessionFlow

// @f4 0x14266fb70
namespace ns_bnet_CallbackBind_Clone_NewGameSessionFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_13(const LocalCallbackBind& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_NewGameSessionFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266fb70.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x14266fb70
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_NewGameSessionFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_13(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_NewGameSessionFlow

// @f4 0x14266fd10
namespace ns_bnet_CallbackBind_MakePtr_NewGameSessionFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_14(LocalCallbackBind& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_NewGameSessionFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266fd10.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x14266fd10
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_NewGameSessionFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_14(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_NewGameSessionFlow

// @f4 0x142688bb0
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackBind_dtor_UgcMtxPurchaseFlow(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x142688bc0
namespace ns_bnet_CallbackBind_dtor_PurchaseResult_UgcMtxPurchaseFlow {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_PurchaseResult_UgcMtxPurchaseFlow

// @f4 0x1426893a0
namespace ns_bnet_CallbackBind_Call_bnet_std_UgcMtxPurchaseFlow {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void bnet_CallbackBind_Call_bnet_std_UgcMtxPurchaseFlow(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace ns_bnet_CallbackBind_Call_bnet_std_UgcMtxPurchaseFlow

// @f4 0x1426893e0
namespace ns_bnet_CallbackBind_Call_PurchaseResult_UgcMtxPurchaseFlow {
// bnet_CallbackBind_Call_VCCS: virtual slot 1 of CallbackBind<Callback<UniquePtr<PurchaseResult>, HttpResponseInfo>, UgcMtxPurchaseFlow>.
// // src: RTTI (owner string in pack.json)

namespace bnet {
struct Slots { void* arg; void* out; };
typedef void (__cdecl *Fn0)(void*) throw(...);
typedef void (__cdecl *Fn1)(void*, void*, void*, void*, void*) throw(...);
struct FnGuard {
    void* arg;
    Fn0 fn;
    ~FnGuard() throw(...) { if (fn) fn(0); }
};
class CallbackBind {
public:
    void*       m_ptr8;
    char        m_flag;
    char        m_pad11[0x7];
    void*       m_arg;
    Fn0         m_fn;
    void*       m_ptr28;
    char        m_out30;
    char        m_pad31[0x427];
    void*       m_table458;
    Fn1         m_vfn460;
    int         m_idx468;
    virtual void Invoke();
};
void CallbackBind::Invoke()
{
    void* ptr28 = m_ptr28;
    if (!m_flag)
    {
        FnGuard g;
        Fn0 fn = m_fn;
        m_fn = 0;
        g.fn = fn;
        void* arg = m_arg;
        m_arg = 0;
        g.arg = arg;
        if (g.fn) g.fn(g.arg);
    }
    void* target = (char*)m_table458 + (int64_t)(int)m_idx468;
    void* p8 = m_ptr8;
    Slots s = { &m_arg, &m_out30 };
    m_vfn460(target, p8, s.arg, ptr28, s.out);
}
}
}   // namespace ns_bnet_CallbackBind_Call_PurchaseResult_UgcMtxPurchaseFlow

// @f4 0x1426894f0
namespace ns_bnet_CallbackBind_Clone_bnet_std_UgcMtxPurchaseFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_15(const LocalCallbackBind& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_bnet_std_UgcMtxPurchaseFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426894f0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x1426894f0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_bnet_std_UgcMtxPurchaseFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_15(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_bnet_std_UgcMtxPurchaseFlow

// @f4 0x142689550
namespace ns_bnet_CallbackBind_Clone_PurchaseResult_UgcMtxPurchaseFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_23(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_PurchaseResult_UgcMtxPurchaseFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142689550.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x142689550
bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_PurchaseResult_UgcMtxPurchaseFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_23(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_PurchaseResult_UgcMtxPurchaseFlow

// @f4 0x142689790
namespace ns_bnet_CallbackBind_MakePtr_bnet_std_UgcMtxPurchaseFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_16(LocalCallbackBind& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_bnet_std_UgcMtxPurchaseFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142689790.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x142689790
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_bnet_std_UgcMtxPurchaseFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_16(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_bnet_std_UgcMtxPurchaseFlow

// @f4 0x1426897f0
namespace ns_bnet_CallbackBind_MakePtr_PurchaseResult_UgcMtxPurchaseFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_24(LocalCallbackBind& source);
bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_PurchaseResult_UgcMtxPurchaseFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426897f0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x1426897f0
bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_PurchaseResult_UgcMtxPurchaseFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_24(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_PurchaseResult_UgcMtxPurchaseFlow

// @f4 0x1426bac20
namespace ns_bnet_CallbackBind_dtor_FileChunk_LegalDocument {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_FileChunk_LegalDocument

// @f4 0x1426bae60
typedef void (*ChunkDeleter)(void* chunk);

struct FileChunkPtr
{
    void* chunk;
    ChunkDeleter deleter;

    FileChunkPtr() : chunk(0), deleter(0) {}
    __forceinline void Take(FileChunkPtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.chunk;
        other.chunk = 0;
        chunk = takenPtr;
    }
    ~FileChunkPtr()
    {
        if (deleter)
            deleter(chunk);
    }
    void Reset()
    {
        if (deleter)
            deleter(chunk);
        chunk = 0;
    }
};

typedef void (*ResultHandler)(void* context, void* request, FileChunkPtr* chunk, void* responseInfo, void* document);

struct LegalDocumentCallbackBind
{
    void* vtable;
    void* request;
    bool cancelled;
    FileChunkPtr chunk;
    void* responseInfo;
    char document[0x428];
    void* handlerContext;
    ResultHandler handler;

    void bnet_CallbackBind_Call_FileChunk();
};

void LegalDocumentCallbackBind::bnet_CallbackBind_Call_FileChunk()
{
    void* info = responseInfo;
    if (!cancelled)
    {
        FileChunkPtr discarded;
        discarded.Take(chunk);
        discarded.Reset();
    }
    handler(handlerContext, request, &chunk, info, document);
}

// @f4 0x1426baef0
namespace ns_bnet_CallbackBind_Clone_FileChunk_LegalDocument {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_25(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_FileChunk_LegalDocument(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426baef0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x1426baef0
bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_FileChunk_LegalDocument(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_25(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_FileChunk_LegalDocument

// @f4 0x1426bb260
namespace ns_bnet_CallbackBind_MakePtr_FileChunk_LegalDocument {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_26(LocalCallbackBind& source);
bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_FileChunk_LegalDocument(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426bb260.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x1426bb260
bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_FileChunk_LegalDocument(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_26(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_FileChunk_LegalDocument

// @f4 0x1426be260
namespace ns_bnet_CallbackBind_ctor_AuthenticationFlow {
struct Object
{
	void** pVtable;
	char pad08[0x488];
	unsigned __int64 u490;
	unsigned __int64 u498;
	unsigned __int64 u4a0;
};

struct Source
{
	char pad00[0x490];
	unsigned __int64 u490;
	unsigned __int64 u498;
	unsigned __int64 u4a0;
};

void bnet_Callback_ctor_FixedString_40(Object* apThis, Source* apOther);
extern void* bnet_CallbackBind_vftable_FixedString_40[];

Object* bnet_CallbackBind_ctor_AuthenticationFlow(Object* apThis, Source* apOther)
{
	bnet_Callback_ctor_FixedString_40(apThis, apOther);
	apThis->pVtable = bnet_CallbackBind_vftable_FixedString_40;
	apThis->u490 = apOther->u490;
	apThis->u498 = apOther->u498;
	apThis->u4a0 = apOther->u4a0;
	return apThis;
}
}   // namespace ns_bnet_CallbackBind_ctor_AuthenticationFlow

// @f4 0x1426bec50
namespace ns_bnet_CallbackBind_dtor_FixedString_40 {
// bnet::Callback<bnet::_impl::FixedString<40,1,1,bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo>::~Callback
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p); // bnet free

namespace bnet {

namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString;
}

class HttpResponseInfo;

class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    void* pad[2];
};

// The stored result's heap block.
struct CallbackBuffer
{
    void* first;
    void* last;
    void* end;
    ~CallbackBuffer()
    {
        if (first)
        {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

template <class Result, class Info> class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}
    CallbackBuffer result;
};

}

typedef bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo> LocalCallback;

void bnet_CallbackBind_dtor_FixedString(LocalCallback* p)
{
    p->LocalCallback::~Callback();
}
}   // namespace ns_bnet_CallbackBind_dtor_FixedString_40

// @f4 0x1426beca0
namespace ns_bnet_CallbackBind_dtor_LegalDocument_AuthenticationFlow {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_LegalDocument_AuthenticationFlow

// @f4 0x1426becf0
namespace ns_bnet_CallbackBind_dtor_CdpAuthenticationResult {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_CdpAuthenticationResult

// @f4 0x1426bfb10
namespace ns_bnet_CallbackBind_Call_FixedString_40 {
struct HttpResponseInfo
{
    uint8_t data[0x48];
};

struct ResponseBody
{
    uint8_t data[0x428];
};

struct RequestHandle;
struct ResponseText;

class FlowBase
{
public:
    virtual ~FlowBase();
};

class FlowListener
{
public:
    virtual ~FlowListener();
};

// Login flow that receives HTTP responses.
class AuthenticationFlow : public FlowBase, public FlowListener
{
};

typedef void (AuthenticationFlow::*ResponseHandler)(RequestHandle* request, HttpResponseInfo* info, ResponseText* text,
                                                     ResponseBody* body);

// Callback bound to a flow member: stores the response and forwards it when invoked.
class BoundResponseCallback
{
public:
    virtual ~BoundResponseCallback();
    virtual void bnet_CallbackBind_Call_FixedString();

    RequestHandle* request;    // 0x08
    bool prepared;             // 0x10
    uint8_t pad11[7];
    HttpResponseInfo info;     // 0x18
    ResponseText* text;        // 0x60
    ResponseBody body;         // 0x68
    AuthenticationFlow* flow;  // 0x490
    ResponseHandler handler;   // 0x498
};

void bnet_Callback_DefaultData_FixedString_40(BoundResponseCallback* callback);

// Prepares the stored response if needed, then calls the bound member of the flow with it.
void BoundResponseCallback::bnet_CallbackBind_Call_FixedString()
{
    ResponseText* responseText = text;
    if (!prepared)
        bnet_Callback_DefaultData_FixedString_40(this);
    (flow->*handler)(request, &info, responseText, &body);
}
}   // namespace ns_bnet_CallbackBind_Call_FixedString_40

// @f4 0x1426bfb60
namespace ns_bnet_CallbackBind_Call_LegalDocument_AuthenticationFlow {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_LegalDocument_AuthenticationFlow

// @f4 0x1426bfbf0
namespace ns_bnet_CallbackBind_Call_CdpAuthenticationResult {
// src: PDB 1.10.155

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3 {
    uint8_t data[0x428];
};

struct BaseA { int a; };
struct BaseB { int b; };
struct TargetObj : BaseA, BaseB {};

struct CallbackBind {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr up;
    void* arg2;
    Arg3 arg3;
    TargetObj* obj;
    void (TargetObj::*fn)(void*, UniquePtr&, void*, const Arg3&);

    void Call();
};

void CallbackBind::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace ns_bnet_CallbackBind_Call_CdpAuthenticationResult

// @f4 0x1426bfca0
namespace ns_bnet_CallbackBind_Clone_FixedString_40 {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_FixedString_40
{
public:
    ~bnet_UniquePtr_dtor_FixedString_40();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_FixedString(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_FixedString_40 bnet_impl_UniquePtrFactory_StaticCast_40_AuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426bfca0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_FixedString_40 Clone() const;
};

// src: PDB 1.10.155 0x1426bfca0
bnet_UniquePtr_dtor_FixedString_40 LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_40_AuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_FixedString(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_FixedString_40

// @f4 0x1426bfd00
namespace ns_bnet_CallbackBind_Clone_LegalDocument_AuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument
{
public:
    ~bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_27(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_AuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426bfd00.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument Clone() const;
};

// src: PDB 1.10.155 0x1426bfd00
bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_AuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_27(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_LegalDocument_AuthenticationFlow

// @f4 0x1426bfd60
namespace ns_bnet_CallbackBind_Clone_CdpAuthenticationResult {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_CdpAuthenticationResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_CdpAuthenticationResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_29(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_CdpAuthenticationResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_CdpAuthenticationResult_AuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426bfd60.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_CdpAuthenticationResult_HttpResponseInfo Clone() const;
};

// src: PDB 1.10.155 0x1426bfd60
bnet_UniquePtr_dtor_CdpAuthenticationResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_CdpAuthenticationResult_AuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_29(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_CdpAuthenticationResult

// @f4 0x1426c0120
namespace ns_bnet_CallbackBind_MakePtr_FixedString_40 {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_FixedString_40
{
public:
    ~bnet_UniquePtr_dtor_FixedString_40();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_FixedString_2(LocalCallbackBind& source);
bnet_UniquePtr_dtor_FixedString_40 bnet_impl_UniquePtrFactory_StaticCast_40_AuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426c0120.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_FixedString_40 MakePtr();
};

// src: PDB 1.10.155 0x1426c0120
bnet_UniquePtr_dtor_FixedString_40 LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_40_AuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_FixedString_2(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_FixedString_40

// @f4 0x1426c0180
namespace ns_bnet_CallbackBind_MakePtr_LegalDocument_AuthenticationFlow {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument
{
public:
    ~bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_28(LocalCallbackBind& source);
bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_AuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426c0180.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument MakePtr();
};

// src: PDB 1.10.155 0x1426c0180
bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_AuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_28(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_LegalDocument_AuthenticationFlow

// @f4 0x1426c01e0
namespace ns_bnet_CallbackBind_MakePtr_CdpAuthenticationResult {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_CdpAuthenticationResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_CdpAuthenticationResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_30(LocalCallbackBind& source);
bnet_UniquePtr_dtor_CdpAuthenticationResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_CdpAuthenticationResult_AuthenticationFlow(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426c01e0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_CdpAuthenticationResult_HttpResponseInfo MakePtr();
};

// src: PDB 1.10.155 0x1426c01e0
bnet_UniquePtr_dtor_CdpAuthenticationResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_CdpAuthenticationResult_AuthenticationFlow(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_30(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_CdpAuthenticationResult
