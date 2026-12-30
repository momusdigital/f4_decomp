// Functions of bsplatform/BSAsyncRequest in the original source (src: PDB 1.10.155).
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <stdint.h>
#include <functional>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <bitset>
#include "shared/DynamicMemoryManagementPol.h"

// @f4 0x1425e6000  bsplatform/BSAsyncRequest.cpp:69
namespace ns_BSPlatform_BSUploadRequest_operator_assign {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
void BSPlatform_BSAsyncRequest_operator_assign();
void std_unique_ptr_operator_assign_uchar(uint64_t, uint64_t);

int64_t BSPlatform_BSUploadRequest_operator_assign(int64_t argument1,int64_t rhs)

{

  int64_t *destination1;

  int64_t *destination2;

  uint64_t *value3;

  uint64_t *value4;

  if (argument1 != rhs) {

    BSPlatform_BSAsyncRequest_operator_assign();

    destination1 = (int64_t *)(rhs + 0x60);

    destination2 = (int64_t *)(argument1 + 0x60);

    if (destination2 != destination1) {

      value3 = (uint64_t *)*destination1;

      *destination1 = 0;

      value4 = (uint64_t *)*destination2;

      if (value3 != value4) {

        if (value4 != (uint64_t *)0x0) {

          (*reinterpret_cast<const StoredCallback1*>(*value4))((uint64_t)(value4), (uint64_t)(1));

        }

        *destination2 = (int64_t)value3;

      }

    }

    *(uint64_t *)(argument1 + 0x68) = *(uint64_t *)(rhs + 0x68);

    *(uint64_t *)(rhs + 0x68) = 0;

    std_unique_ptr_operator_assign_uchar((uint64_t)(argument1 + 0x70),(uint64_t)(rhs + 0x70));

    *(uint64_t *)(argument1 + 0x78) = *(uint64_t *)(rhs + 0x78);

    *(uint64_t *)(rhs + 0x78) = 0;

    *(uint64_t *)(argument1 + 0x80) = *(uint64_t *)(rhs + 0x80);

    *(uint64_t *)(rhs + 0x80) = 0;

    *(uint64_t *)(argument1 + 0x88) = *(uint64_t *)(rhs + 0x88);

    *(uint64_t *)(rhs + 0x88) = 0;

    *(uint64_t *)(argument1 + 0x90) = *(uint64_t *)(rhs + 0x90);

    *(uint64_t *)(rhs + 0x90) = 0;

  }

  return argument1;

}
}   // namespace ns_BSPlatform_BSUploadRequest_operator_assign

// @f4 0x1425e60f0  bsplatform/BSAsyncRequest.cpp:102
struct Target {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual int unk20(uint64_t step, void* handle);
};

struct Source {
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
    Target* callback;
    uint64_t total;
    void* handle;
    uint64_t step;
    uint64_t count;
    uint64_t progress;
    uint64_t current;
};

bool BSPlatform_BSUploadRequest_PrepareNextChunk(Source* source)
{
    Target* callback = source->callback;
    bool result = false;
    if (callback != 0)
    {
        void* handle = source->handle;
        if (handle != 0)
        {
            uint64_t step = source->step;
            ++source->current;
            source->progress += step;
            if (source->current == source->count - 1)
                source->step = source->total - source->progress;
            if (!callback->unk20(source->step, handle))
                result = true;
        }
    }
    return result;
}

// @f4 0x1425e6170  bsplatform/BSAsyncRequest.cpp:136
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSDownloadRequest_ctor_bnet {
#define _VARIADIC_MAX 10

extern "C" __declspec(dllimport) long long __cdecl _Xtime_get_ticks(void);

void bnet_AsyncOperationProxy_ctor(void* apThis, void* apRhs);

// src: PDB 1.10.155

// src: PDB 1.10.155
template <class T, int SIZE, class ALLOC>
class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

    bool Set(const T* apString, uint64_t aLen = 0);

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// src: PDB 1.10.155
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const void* data;
};

namespace bnet
{
// src: PDB 1.10.155
class AsyncOperationProxy
{
public:
    AsyncOperationProxy(AsyncOperationProxy&& aRhs) { bnet_AsyncOperationProxy_ctor(this, &aRhs); }
    ~AsyncOperationProxy();

private:
    unsigned char m_observer[0x18];
    uint64_t m_operationId;
};
} // namespace bnet

namespace BSPlatform
{
enum BNetResult
{
    kBNetResult_Success = 0
};

// src: PDB 1.10.155
class BSAsyncRequestBase
{
public:
    BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy);
    virtual ~BSAsyncRequestBase();

    bnet::AsyncOperationProxy asyncProxy;
    int64_t iCreateTime;
    BSFixedString sName;
    uint32_t uNameCrc32;
};

inline BSAsyncRequestBase::BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy)
    : asyncProxy(std::move(aAsyncProxy)), iCreateTime(0), sName(), uNameCrc32(0)
{
    iCreateTime = _Xtime_get_ticks() / 10000;
}

// src: PDB 1.10.155
template <class T>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, T&& aCallback)
        : BSAsyncRequestBase(std::move(aAsyncProxy)), callback(std::move(aCallback))
    {
    }

    virtual ~BSAsyncRequest();

    T callback;
};

typedef std::function<void(BNetResult, unsigned __int64, const char*)> DownloadCallback;

// src: PDB 1.10.155
// Two owned blocks: the download buffer and where the caller wants it.
struct DownloadBuffer
{
    void* pData;

    DownloadBuffer() : pData(0) {}
    ~DownloadBuffer();
};

struct StorageTarget
{
    void* pData;

    StorageTarget() : pData(0) {}
    ~StorageTarget();
};

class BSDownloadRequest : public BSAsyncRequest<DownloadCallback>
{
public:
    BSDownloadRequest(bnet::AsyncOperationProxy&& aAsyncProxy, DownloadCallback&& aCallback);
    virtual ~BSDownloadRequest();

    DownloadBuffer upBuffer;
    uint64_t uiBufferSize;
    uint64_t uiDownloadSize;
    StorageTarget upStorageOut;
    BSStringT<char, -1, DynamicMemoryManagementPol> sFileName;
};

// src: PC_PDB_2019 0x1425e6170
BSDownloadRequest::BSDownloadRequest(bnet::AsyncOperationProxy&& aAsyncProxy, DownloadCallback&& aCallback)
    : BSAsyncRequest<DownloadCallback>(std::move(aAsyncProxy), std::move(aCallback))
    , upBuffer()
    , uiBufferSize(0)
    , uiDownloadSize(0)
    , upStorageOut()
    , sFileName()
{
    sFileName.Set("");
}
} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSDownloadRequest_ctor_bnet
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425e6250  bsplatform/BSAsyncRequest.cpp:150
uint64_t BSPlatform_BSAsyncRequest_ctor_char();

extern unsigned char BSPlatform_BSDownloadRequest_vftable[];

uint64_t BSPlatform_BSDownloadRequest_ctor(uint64_t self, uint64_t rhs)
{
    BSPlatform_BSAsyncRequest_ctor_char();
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSPlatform_BSDownloadRequest_vftable);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(rhs + 0x60);
    *reinterpret_cast<uint64_t*>(rhs + 0x60) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x60) = value3;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(rhs + 0x68);
    *reinterpret_cast<uint64_t*>(self + 0x68) = value6;
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(rhs + 0x70);
    *reinterpret_cast<uint64_t*>(self + 0x70) = value8;
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(rhs + 0x78);
    *reinterpret_cast<uint64_t*>(rhs + 0x78) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x78) = value10;
    *reinterpret_cast<uint64_t*>(self + 0x80) = static_cast<uint64_t>(0);
    const uint16_t value14 = *reinterpret_cast<const uint16_t*>(rhs + 0x88);
    *reinterpret_cast<uint16_t*>(self + 0x88) = static_cast<uint16_t>(static_cast<uint32_t>(value14));
    const uint16_t value16 = *reinterpret_cast<const uint16_t*>(rhs + 0x8a);
    *reinterpret_cast<uint16_t*>(self + 0x8a) = static_cast<uint16_t>(static_cast<uint32_t>(value16));
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(rhs + 0x80);
    *reinterpret_cast<uint64_t*>(rhs + 0x80) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x80) = value18;
    *reinterpret_cast<uint32_t*>(rhs + 0x88) = 0;
    *reinterpret_cast<uint64_t*>(rhs + 0x68) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(rhs + 0x70) = static_cast<uint64_t>(0);
    return self;
}

// @f4 0x1425e6300  bsplatform/BSAsyncRequest.cpp:161
namespace ns_BSPlatform_BSDownloadRequest_operator_assign {
// A reference-counted object whose first virtual method drops one reference.
struct BSStorage {
    virtual void Release(uint32_t count) = 0;
};

// A slot holding a counted pointer that can take the reference from another slot.
struct CountedSlot {
    BSStorage* ptr;

    void takeFrom(CountedSlot& src) {
        if (this == &src)
            return;
        BSStorage* incoming = src.ptr;
        src.ptr = nullptr;
        BSStorage* held = ptr;
        if (incoming != held) {
            if (held)
                held->Release(1);
            ptr = incoming;
        }
    }
};

inline void exchangeFlags(uint16_t& a, uint16_t& b) {
    uint16_t held = b;
    b = a;
    a = held;
}

// Storage ahead of the managed fields.
struct Header {
    uint64_t unk00, unk08, unk10, unk18;
    uint64_t unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
};

class SwapTarget;

void BSPlatform_BSAsyncRequest_operator_assign_char(SwapTarget* a, SwapTarget* b);
void std_unique_ptr_operator_assign_uchar(BSSpinLock* a, BSSpinLock* b);

// The managed object: a lock plus a handful of pointer and flag fields.
class SwapTarget {
public:
    // src: reasoned name - transfers one object's managed state into another.
    SwapTarget* relocate(SwapTarget* other);

    Header header;
    BSSpinLock lock;
    void* first;
    void* second;
    CountedSlot counted;
    void* link;
    uint16_t flags;
    uint16_t flags2;
};

SwapTarget* SwapTarget::relocate(SwapTarget* rhs) {
    if (this != rhs) {
        BSPlatform_BSAsyncRequest_operator_assign_char(this, rhs);
        std_unique_ptr_operator_assign_uchar(&this->lock, &rhs->lock);

        this->first = rhs->first;
        rhs->first = nullptr;
        this->second = rhs->second;
        rhs->second = nullptr;

        this->counted.takeFrom(rhs->counted);

        void* savedLink = rhs->link;
        rhs->link = this->link;
        this->link = savedLink;

        exchangeFlags(this->flags, rhs->flags);
        exchangeFlags(this->flags2, rhs->flags2);
    }
    return this;
}
}   // namespace ns_BSPlatform_BSDownloadRequest_operator_assign

// @f4 0x1425e6440  bsplatform/BSAsyncRequest.h:175
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSAsyncRequest_ctor {
// Move constructor of an async request that carries a std::function completion callback:
// moves the request base (sub-object, id, name, flag) then the callback.
// src: names from shared map: BSPlatform::BSAsyncRequest<std::function<void(BNetResult,unsigned __int64)>> move ctor, BSAsyncRequestBase vtable,
// BSFixedString move ctor, std::function; reasoned: Sub_bnet_AsyncOperationProxy_ctor (unnamed copy ctor), member names
#define _VARIADIC_MAX 10
struct Sub_bnet_AsyncOperationProxy_ctor {
    __int64 data[4];
    Sub_bnet_AsyncOperationProxy_ctor(const Sub_bnet_AsyncOperationProxy_ctor& o);
    ~Sub_bnet_AsyncOperationProxy_ctor();
};
class BSFixedString {
public:
    BSFixedString(BSFixedString&& o);
    void* pStr;
};
namespace BSPlatform {
enum BNetResult { BNetResult_None };
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    BSAsyncRequestBase(BSAsyncRequestBase&& o) : sub(o.sub), id(o.id), name(static_cast<BSFixedString&&>(o.name)), flag(o.flag) {}
protected:
    Sub_bnet_AsyncOperationProxy_ctor sub;
    __int64 id;
    BSFixedString name;
    int flag;
};
template <class F> class BSAsyncRequest : public BSAsyncRequestBase {
public:
    BSAsyncRequest(BSAsyncRequest&& o);
    F callback;
};
template <class F> BSAsyncRequest<F>::BSAsyncRequest(BSAsyncRequest<F>&& o)
    : BSAsyncRequestBase(static_cast<BSAsyncRequestBase&&>(o)), callback(static_cast<F&&>(o.callback)) {}
template class BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)> >;
}
}   // namespace ns_BSPlatform_BSAsyncRequest_ctor
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425e64c0  bsplatform/BSAsyncRequest.h:175
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSAsyncRequest_ctor_char {
// Move constructor of an async request that carries a std::function completion callback:
// moves the request base (sub-object, id, name, flag) then the callback.
// src: names from shared map: BSPlatform::BSAsyncRequest<std::function<void(BNetResult,unsigned __int64)>> move ctor, BSAsyncRequestBase vtable,
// BSFixedString move ctor, std::function; reasoned: Sub_bnet_AsyncOperationProxy_ctor (unnamed copy ctor), member names
#define _VARIADIC_MAX 10
struct Sub_bnet_AsyncOperationProxy_ctor {
    __int64 data[4];
    Sub_bnet_AsyncOperationProxy_ctor(const Sub_bnet_AsyncOperationProxy_ctor& o);
    ~Sub_bnet_AsyncOperationProxy_ctor();
};
class BSFixedString {
public:
    BSFixedString(BSFixedString&& o);
    void* pStr;
};
namespace BSPlatform {
enum BNetResult { BNetResult_None };
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    BSAsyncRequestBase(BSAsyncRequestBase&& o) : sub(o.sub), id(o.id), name(static_cast<BSFixedString&&>(o.name)), flag(o.flag) {}
protected:
    Sub_bnet_AsyncOperationProxy_ctor sub;
    __int64 id;
    BSFixedString name;
    int flag;
};
template <class F> class BSAsyncRequest : public BSAsyncRequestBase {
public:
    BSAsyncRequest(BSAsyncRequest&& o);
    F callback;
};
template <class F> BSAsyncRequest<F>::BSAsyncRequest(BSAsyncRequest<F>&& o)
    : BSAsyncRequestBase(static_cast<BSAsyncRequestBase&&>(o)), callback(static_cast<F&&>(o.callback)) {}
template class BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const char*)> >;
}
}   // namespace ns_BSPlatform_BSAsyncRequest_ctor_char
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425e65b0  bsplatform/BSAsyncRequest.h:63
namespace ns_BSPlatform_BSAsyncRequestBase_ctor {
// BSPlatform::BSAsyncRequestBase's move constructor: moves the bnet operation proxy and the name, copies the rest.
// src: the class and constructor names are from the shared map; member names are reasoned.
class BSFixedString { public: BSFixedString(); BSFixedString(BSFixedString&& other); ~BSFixedString(); const char* data; };
template <class T> inline T&& LocalMove(T& v) { return static_cast<T&&>(v); }
namespace bnet {
class bnet_AsyncOperationProxy_ctor_ {
public:
    bnet_AsyncOperationProxy_ctor_(bnet_AsyncOperationProxy_ctor_&& other);
    ~bnet_AsyncOperationProxy_ctor_();
    void* observer[3];
    void* operation;
};
typedef bnet_AsyncOperationProxy_ctor_ AsyncOperationProxy;
}
namespace BSPlatform {
class BSAsyncRequestBase {
public:
    BSAsyncRequestBase(BSAsyncRequestBase&& other);
    virtual ~BSAsyncRequestBase();
protected:
    bnet::AsyncOperationProxy operation;
    __int64 startTime;
    BSFixedString name;
    int state;
};
BSAsyncRequestBase::BSAsyncRequestBase(BSAsyncRequestBase&& rhs)
    : operation(LocalMove(rhs.operation)), startTime(rhs.startTime), name(LocalMove(rhs.name)),
      state(rhs.state)
{
}
}
}   // namespace ns_BSPlatform_BSAsyncRequestBase_ctor

// @f4 0x1425e66d0
namespace ns_BSPlatform_BSUploadRequest_dtor {
struct BSUploadRequest;
class BSStorage;

struct BSUploadRequest
{
	char pad00[0x60];
	BSStorage* upSource;
	char pad68[0x8];
	unsigned __int64 upChunkBuffer;
};

class BSStorage
{

public:
	virtual void V0(unsigned int);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_BSModsManager(BSUploadRequest*);

void BSPlatform_BSUploadRequest_dtor(BSUploadRequest* apThis)
{
	unsigned __int64 u702 = apThis->upChunkBuffer;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u702, false);
	BSStorage* p602 = apThis->upSource;
	if (p602)
	{
	p602->V0(1);
	}
	BSPlatform_BSAsyncRequest_dtor_BSModsManager(apThis);
}
}   // namespace ns_BSPlatform_BSUploadRequest_dtor

// @f4 0x1425e6740  bsplatform/BSAsyncRequest.h:182
namespace ns_BSPlatform_BSAsyncRequest_operator_assign {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    unsigned int pad0[0x2];
    unsigned char m8;
    uint8_t pad9[0x1f];
    void* m28;
    unsigned char m30;
    uint8_t pad31[0x7];
    int m38;
    uint8_t pad3c[0x4];
    unsigned char m40;
};

struct Object2
{
    uint8_t pad0[0x8];
    uint8_t m8;
    uint8_t pad9[0x1f];
    void* m28;
    unsigned char m30;
    uint8_t pad31[0x7];
    int m38;
    uint8_t pad3c[0x4];
    unsigned char m40;
};

struct Object3
{
    uint8_t pad0[0x18];
    Object4* m18;
};

struct Object4
{
    virtual void _Copy();
    virtual void _Move();
    virtual void _Do_call();
    virtual void _Target_type();
    virtual void _Delete_this(bool);
};

void BSFixedString_operator_assign_2(void*, void*);
void std_Func_class_Resetm_BSPlatform_BNetResult(Object3*, void*);
void bnet_AsyncOperationProxy_operator_assign(void*, void*);

Object2* BSPlatform_BSAsyncRequest_operator_assign(Object2* apArg1, Object* rhs)
{
    if (apArg1 != (void*)rhs)
    {
        bnet_AsyncOperationProxy_operator_assign(&apArg1->m8, &rhs->m8);
        apArg1->m28 = rhs->m28;
        BSFixedString_operator_assign_2(&apArg1->m30, &rhs->m30);
        apArg1->m38 = rhs->m38;
        Object3* rhsCallback = (Object3*)&rhs->m40;
        Object3* lhsCallback = (Object3*)&apArg1->m40;
        if (lhsCallback != rhsCallback)
        {
            if (lhsCallback->m18 != 0)
            {
                Object4* owner = lhsCallback->m18;
                owner->_Delete_this(owner != (Object4*)lhsCallback);
                lhsCallback->m18 = 0;
            }
            std_Func_class_Resetm_BSPlatform_BNetResult(lhsCallback, rhsCallback);
        }
    }
    return apArg1;
}
}   // namespace ns_BSPlatform_BSAsyncRequest_operator_assign

// @f4 0x1425e67e0  bsplatform/BSAsyncRequest.h:182
namespace ns_BSPlatform_BSAsyncRequest_operator_assign_char {
struct Callable
{
    virtual void _Copy(); virtual void _Move(); virtual void _Do_call(); virtual void _Target_type();
    virtual void Release(bool isInline);        // 0x20
};

struct Function
{
    char storage[0x18];
    Callable* impl;       // 0x18
};

void bnet_AsyncOperationProxy_operator_assign(void* dst, const void* src);
void BSFixedString_operator_assign_2(void* dst, const void* src);
void std_Func_class_Resetm_BSPlatform_char(void* dst, const void* src);

struct Object
{
    char pad00[8];
    char first[0x20];               // 0x08
    uint64_t field28;               // 0x28
    char name[8];                   // 0x30
    uint32_t field38;               // 0x38
    char pad3c[4];
    Function callable;    // 0x40

    Object* BSPlatform_BSAsyncRequest_operator_assign_char(const Object& other);
};

Object* Object::BSPlatform_BSAsyncRequest_operator_assign_char(const Object& rhs)
{
    if (this != &rhs) {
        bnet_AsyncOperationProxy_operator_assign(first, rhs.first);
        field28 = rhs.field28;
        BSFixedString_operator_assign_2(name, rhs.name);
        field38 = rhs.field38;
        const Function* src = &rhs.callable;
        Function* dst = &callable;
        if (dst != src) {
            if (dst->impl) {
                dst->impl->Release(dst->impl != (void*)dst);
                dst->impl = 0;
            }
            std_Func_class_Resetm_BSPlatform_char(dst, src);
        }
    }
    return this;
}
}   // namespace ns_BSPlatform_BSAsyncRequest_operator_assign_char

// @f4 0x1425e6880  VC/functional:679
namespace ns_std_function_operator_assign_BSPlatform_BNetResult {
extern "C" void std_Func_class_Resetm_BSPlatform_BNetResult(void* self, void* other);

struct Cls {
    uint8_t unk00[0x18];
    void* ptr18;
};

extern "C" Cls* std_function_operator_assign_BSPlatform_BNetResult(Cls* self, Cls* _Right)
{
    if (self != _Right) {
        void* p = self->ptr18;
        if (p != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(p);
            bool flag = (p != self);
            reinterpret_cast<void(*)(void*, bool)>(vtbl[4])(p, flag);
            self->ptr18 = nullptr;
        }
        std_Func_class_Resetm_BSPlatform_BNetResult(self, _Right);
    }
    return self;
}
}   // namespace ns_std_function_operator_assign_BSPlatform_BNetResult

// @f4 0x1425e68d0  VC/functional:679
namespace ns_std_function_operator_assign_char {
extern "C" void std_Func_class_Resetm_BSPlatform_char(void* self, void* other);

struct Cls {
    uint8_t unk00[0x18];
    void* ptr18;
};

extern "C" Cls* std_function_operator_assign_char(Cls* self, Cls* _Right)
{
    if (self != _Right) {
        void* p = self->ptr18;
        if (p != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(p);
            bool flag = (p != self);
            reinterpret_cast<void(*)(void*, bool)>(vtbl[4])(p, flag);
            self->ptr18 = nullptr;
        }
        std_Func_class_Resetm_BSPlatform_char(self, _Right);
    }
    return self;
}
}   // namespace ns_std_function_operator_assign_char

// @f4 0x1425e6920  bsplatform/BSAsyncRequest.h:75
namespace ns_BSPlatform_BSAsyncRequestBase_operator_assign {
extern "C" void bnet_AsyncOperationProxy_operator_assign(void* a, void* b);
extern "C" void BSFixedString_operator_assign_2(void* a, void* b);

struct Cls {
    uint8_t unk00[0x28];
    uint64_t f28;
    uint8_t unk30[8];
    uint32_t f38;
};

extern "C" Cls* BSPlatform_BSAsyncRequestBase_operator_assign(Cls* self, Cls* rhs)
{
    if (self != rhs) {
        bnet_AsyncOperationProxy_operator_assign(reinterpret_cast<uint8_t*>(self) + 8, reinterpret_cast<uint8_t*>(rhs) + 8);
        self->f28 = rhs->f28;
        BSFixedString_operator_assign_2(&self->unk30, &rhs->unk30);
        self->f38 = rhs->f38;
    }
    return self;
}
}   // namespace ns_BSPlatform_BSAsyncRequestBase_operator_assign

// @f4 0x1425e6970
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSDownloadRequest_dtor(void*, int);

void* BSPlatform_BSDownloadRequest_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPlatform_BSDownloadRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
