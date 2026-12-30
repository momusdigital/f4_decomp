// Functions of bnet/HttpTransport in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <string.h>
#include <new>
#include <stdint.h>
#include <vector>
#include <windows.h>
#include <winhttp.h>
#include <stddef.h>
#include <algorithm>

// @f4 0x1426b6670
struct StringSource {
    const char* text;
    const char* fallbackText;
    uint64_t unk10;
    uint64_t unk18;
    char inlineBuffer[1];
};

struct StringView {
    const char* text;
    uint64_t length;
};

void bnet_HttpTransport_LogResponse(void* a, void* b, void* c, StringView* view);

void bnet_HttpTransport_LogResponse_8096_8096(void* a, void* b, void* c, StringSource* source)
{
    StringView view;
    StringView copy;
    uint64_t length = source->unk18;
    const char* text = source->text;
    if (text == source->fallbackText)
        text = (const char*)&source->inlineBuffer;
    view.text = text;
    view.length = length;
    copy = view;
    bnet_HttpTransport_LogResponse(a, b, c, &copy);
}

// @f4 0x1426b6920
namespace bnet_Job_ctor {
    struct Base { Base(); virtual ~Base(); void* unk08; void* unk10; };
}
namespace bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_ctor {
    struct Obs { Obs(); virtual ~Obs(); void* ptr; void* unk10; void* unk18; void* unk20; };
}

struct OptionalNumber {
    unsigned value;
    bool flag;

    OptionalNumber() : flag(false) {}
    ~OptionalNumber();
};

// Takes the client over from the caller.
struct ClientPtr {
    void* p0;
    void* p1;

    ClientPtr(ClientPtr&& other) : p0(other.p0), p1(other.p1)
    {
        other.p0 = 0;
        other.p1 = 0;
    }
    ~ClientPtr();
};

struct Src3 { void* p0; };

struct OptionalPointer {
    void* p0;
    bool flag;

    OptionalPointer(const OptionalPointer& other)
    {
        flag = other.flag;
        if (other.flag)
            p0 = other.p0;
    }
    ~OptionalPointer() { if (flag) flag = false; }
};

typedef void (*PFN)(void*, void*);

namespace bnet_HttpTransport_ctor {
struct HttpTransport : bnet_Job_ctor::Base, bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_ctor::Obs {
    OptionalNumber m_number;
    ClientPtr m_client;
    void* m_b0;
    bool m_f1;
    OptionalPointer m_c0;

    HttpTransport(ClientPtr*, Src3*, OptionalPointer);
    virtual ~HttpTransport();
};
}

// src: RTTI -- bnet::HttpTransport vftables at 0x14306ea78 (Job) and
bnet_HttpTransport_ctor::HttpTransport::HttpTransport(ClientPtr* a2, Src3* a3, OptionalPointer a4)
    : m_client(static_cast<ClientPtr&&>(*a2)), m_b0(a3->p0), m_f1(false), m_c0(a4)
{
    void* p = m_client.p0;
    PFN* vt = *(PFN**)p;
    vt[8](p, ptr);
}

// @f4 0x1426b6ce0
namespace ns_bnet_HttpTransport_dtor {
extern char bnet_HttpTransport_vftable_Job[],bnet_HttpTransport_vftable_Observable[],bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_vftable[],bnet_impl_AsyncOperation_vftable[];
extern void bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(void*);
extern void bnet_Job_dtor(void*);
struct TransportState {unsigned __int64 field00,field08,field10,field18,field20; long active;};
extern TransportState* bnet_HttpTransport_GetDataMapHeap(void*);
struct JobStorage {void* vtable; unsigned __int64 field08,field10; ~JobStorage(){bnet_Job_dtor(this);}};
struct AsyncStorage {void* vtable; ~AsyncStorage(){vtable=bnet_impl_AsyncOperation_vftable;}};
struct ObservableStorage:AsyncStorage {unsigned __int64 field08,field10,field18,field20; ~ObservableStorage(){vtable=bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_vftable;bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(this);}};
struct ActiveFlag {bool active; ~ActiveFlag(){if(active)active=false;}};
struct CallbackHandle {void* pointer; void(*destroy)(void*); ~CallbackHandle(){if(destroy)destroy(pointer);pointer=0;}};
class bnet_HttpTransport_dtor:public JobStorage {public:ObservableStorage operation; unsigned field40; ActiveFlag observerActive; CallbackHandle callback; unsigned __int64 field58; bool registered; unsigned __int64 field68; ActiveFlag requestActive; ~bnet_HttpTransport_dtor();};
// src: RTTI HttpTransport destructor, 0x1426b6ce0
bnet_HttpTransport_dtor::~bnet_HttpTransport_dtor(){vtable=bnet_HttpTransport_vftable_Job;operation.vtable=bnet_HttpTransport_vftable_Observable;if(registered){_InterlockedExchange(&bnet_HttpTransport_GetDataMapHeap(this)->active,0);registered=false;}}
}   // namespace ns_bnet_HttpTransport_dtor

// @f4 0x1426b7200
namespace ns_bnet_HttpTransport_CheckAcquireDataMapHeap {
// Tries to take the shared lock (state from bnet_HttpTransport_GetDataMapHeap, flag at +0x28) once: on success the state records the
// current holder (+0x20 = +0x10). Returns whether this object holds it (remembered at +0x60). Real names unknown.

struct SharedState
{
    bool TryLock() { return _InterlockedExchange(&locked, 1) == 0; }

    char unk00[0x10];
    void* current;        // 10
    char unk18[0x20 - 0x18];
    void* holder;         // 20
    long locked;          // 28
};

SharedState* bnet_HttpTransport_GetDataMapHeap();

struct Locker
{
    bool TryAcquire();

    char unk00[0x60];
    bool acquired;   // 60
};

bool Locker::TryAcquire()
{
    if (!acquired) {
        acquired = bnet_HttpTransport_GetDataMapHeap()->TryLock();
        if (acquired) {
            SharedState* state = bnet_HttpTransport_GetDataMapHeap();
            state->holder = state->current;
        }
    }
    return acquired;
}
}   // namespace ns_bnet_HttpTransport_CheckAcquireDataMapHeap

// @f4 0x1426b7cf0
struct Source
{
    uint8_t pad0[0x68];
    uint64_t value; // +0x68
    uint8_t hasValue; // +0x70
};

struct Dest
{
    uint64_t value; // +0x0
    uint8_t hasValue; // +0x8
};

struct ZeroCell
{
    volatile int value;
    int a;
    int b;
};

Dest* bnet_HttpTransport_GetTimeout(Source* src, Dest* dst)
{
    ZeroCell cell;
    cell.value = 0;
    dst->hasValue = src->hasValue;
    if (src->hasValue)
    {
        dst->value = src->value;
    }
    return dst;
}

// @f4 0x1426b7dc0
namespace ns_bnet_HttpTransport_OnCompleted {
struct Cls {
    void* vtable;
    uint8_t unk08[0x30];
    void* unk38;
    uint8_t unk40[0x18];
    void* unk58;
};

struct Cls_arg {
    void* vtable;
};

extern "C" void* bnet_HttpTransport_OnCompleted(Cls* self, Cls_arg** arg)
{
    void* obj = *arg;
    void** vtbl = *reinterpret_cast<void***>(obj);
    void* result = reinterpret_cast<void*(*)(void*)>(vtbl[3])(obj);
    self->unk38 = result;
    void* obj2 = *arg;
    void** vtbl2 = *reinterpret_cast<void***>(obj2);
    void* result2 = reinterpret_cast<void*(*)(void*)>(vtbl2[3])(obj2);
    if (result2 != nullptr) {
        void* obj3 = *arg;
        void** vtbl3 = *reinterpret_cast<void***>(obj3);
        void* result3 = reinterpret_cast<void*(*)(void*)>(vtbl3[3])(obj3);
        void** selfVtbl = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(void*, void*)>(selfVtbl[4])(self, result3);
    }
    void* p = self->unk58;
    if (p != nullptr) {
        void** vtbl4 = *reinterpret_cast<void***>(p);
        return reinterpret_cast<void*(*)(void*, void*)>(vtbl4[3])(p, arg);
    }
    void* obj4 = *arg;
    void** vtbl5 = *reinterpret_cast<void***>(obj4);
    return reinterpret_cast<void*(*)(void*)>(vtbl5[1])(obj4);
}
}   // namespace ns_bnet_HttpTransport_OnCompleted

// @f4 0x1426b8390
namespace ns_bnet_HttpTransport_ReleaseDataMapHeap {
uint64_t bnet_HttpTransport_GetDataMapHeap();

void bnet_HttpTransport_ReleaseDataMapHeap(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x60);
    if (value1 == 0) {
        return;
    }
    const uint64_t callResult1 = bnet_HttpTransport_GetDataMapHeap();
    reinterpret_cast<std::atomic<uint32_t>*>(callResult1 + 0x28)->exchange(0);
    *reinterpret_cast<uint8_t*>(arg1 + 0x60) = 0;
    return;
}
}   // namespace ns_bnet_HttpTransport_ReleaseDataMapHeap

// @f4 0x1426d8b50
namespace ns_bnet_HttpTransport_Cancel {
class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Set(uint64_t value);  // slot 4
};

// Calls slot 4 of the object 0x18 bytes before this member with the constant 0x3000000000008.
void bnet_HttpTransport_Cancel(char* member)
{
    reinterpret_cast<Object*>(member - 0x18)->Set(0x3000000000008ull);
}
}   // namespace ns_bnet_HttpTransport_Cancel

// @f4 0x1426d8c50
namespace ns_bnet_HttpTransport_DoStart {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);
typedef void (*StoredCallback4)(uint64_t, uint64_t);

void bnet_HttpTransport_DoStart(int64_t *argument1)

{

  int64_t *value1;

  int64_t value2;

  value1 = (int64_t *)argument1[9];

  if ((char)value1[0x42b9] != '\0') {

    (*reinterpret_cast<const StoredCallback1*>((*argument1 + 0x20)))((uint64_t)(argument1), (uint64_t)(0x2000000000001));

    return;

  }

  (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x10)))((uint64_t)(value1));

  value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 8)))((uint64_t)(value1));

  if (value2 != 0) {

    (*reinterpret_cast<const StoredCallback4*>((*argument1 + 0x20)))((uint64_t)(argument1), (uint64_t)(value2));

  }

  return;

}
}   // namespace ns_bnet_HttpTransport_DoStart

// @f4 0x1426d8cc0
extern char* bnet_g_bnet;

// Address of the member at +0x1a670 of the object the global at 0x1466a3978 points to.
void* bnet_HttpTransport_GetDataMapHeap()
{
    return bnet_g_bnet + 0x1A670;
}

// @f4 0x1426d8cd0
namespace ns_bnet_HttpTransport_GetProgress {
class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual bool IsSet();  // slot 5
};
extern float real_3f800000;

// 1 (the constant at 0x142c48d60) when the object 0x18 bytes before is set, otherwise 0.
float bnet_HttpTransport_GetProgress(char* member)
{
    Object* object = reinterpret_cast<Object*>(member - 0x18);
    return object->IsSet() ? real_3f800000 : 0.0f;
}
}   // namespace ns_bnet_HttpTransport_GetProgress

// @f4 0x1426d8d10
namespace ns_bnet_HttpTransport_IsReady {
extern "C" __declspec(dllimport) uint64_t __stdcall _Xtime_get_ticks();
extern "C" void* bnet_g_bnet;

struct Cls {
    uint8_t unk00[0x48];
    uint8_t* ptr48;
};

struct Cls_b {
    uint8_t unk00[0x215c9];
    uint8_t flag215c9;
    uint8_t unk215ca[6];
    uint64_t val215d0;
};

extern "C" bool bnet_HttpTransport_IsReady(Cls* self)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(&bnet_g_bnet);
    if (base[0x1a7f8] == 0) {
        return true;
    }
    Cls_b* b = reinterpret_cast<Cls_b*>(self->ptr48);
    if (b->flag215c9 == 0) {
        return true;
    }
    uint64_t val = b->val215d0;
    uint64_t ticks = _Xtime_get_ticks();
    return static_cast<int64_t>(ticks) >= static_cast<int64_t>(val);
}
}   // namespace ns_bnet_HttpTransport_IsReady
