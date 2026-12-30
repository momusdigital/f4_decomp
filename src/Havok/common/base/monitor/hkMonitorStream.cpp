// Functions of Havok/common/base/monitor/hkMonitorStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <locale.h>
#include "BSTArray.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"

// @f4 0x141699120  Havok/common/base/monitor/hkMonitorStream.cpp:68
namespace ns_hkMonitorStream_resize {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


class hkMemoryRouter {
public:
    uint8_t pad00[0x60];
    hkMemoryAllocator* m_debug;
};

class hkMonitorStream {
public:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;

    void clear();
    void resize(int newSize);
};

// src: PC_PDB_2019 0x141699120
void hkMonitorStream::resize(int newSize) {
    if (newSize == m_capacity - m_start) {
        return;
    }
    clear();
    if (newSize > 0) {
        m_isBufferAllocatedOnTheHeap = true;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        char* buf = router->m_debug->_bufAlloc<char>(newSize);
        m_start = buf;
        m_end = buf;
        m_capacity = buf + newSize;
        m_capacityMinus16 = m_capacity - 32;
    }
}
}   // namespace ns_hkMonitorStream_resize

// @f4 0x1416991a0  Havok/common/base/monitor/hkMonitorStream.cpp:94
namespace ns_hkMonitorStream_setStaticBuffer {
void hkMonitorStream_clear(void* self);

struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    uint8_t m_isBufferAllocatedOnTheHeap;
    void setStaticBuffer(char* data, int length, bool release);
};

void hkMonitorStream::setStaticBuffer(char* buffer, int bufferSize, bool clearBuffer)
{
    if (clearBuffer) {
        hkMonitorStream_clear(this);
    }

    uint8_t& flagRef = m_isBufferAllocatedOnTheHeap;
    flagRef = 0;

    char* last = buffer + bufferSize;
    m_capacity = last;
    m_capacityMinus16 = last + -0x20;
    m_start = buffer;
    m_end = buffer;
}
}   // namespace ns_hkMonitorStream_setStaticBuffer

// @f4 0x141699200  Havok/common/base/monitor/hkMonitorStream.cpp:43
namespace ns_hkMonitorStream_clear {
class hkMemoryAllocator {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t bufFree(uint64_t, uint32_t) = 0;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

uint32_t hkMonitorStream_clear(uint64_t self)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(self);
    if (!(value101 == 0)) {
        const uint8_t value211 = *reinterpret_cast<const uint8_t*>(self + 0x20);
        if (!(value211 == 0)) {
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(self + 0x10);
            const uint32_t value361 = hkMemoryRouter_s_memoryRouter;
            const uint64_t callResult421 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value361)));
            const uint64_t value531 = *reinterpret_cast<const uint64_t*>(callResult421 + 0x60);
            const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value531);
            reinterpret_cast<hkMemoryAllocator*>(value531)->bufFree(value101, (static_cast<uint32_t>(value321) - static_cast<uint32_t>(value101)));
        }
    }
    *reinterpret_cast<uint8_t*>(self + 0x20) = 0;
    *reinterpret_cast<uint64_t*>(self) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x18) = static_cast<uint64_t>(0);
    return 0;
}
}   // namespace ns_hkMonitorStream_clear

// @f4 0x141699270  Havok/common/base/monitor/hkMonitorStream.cpp:24

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long index, void* value);

class MemoryAllocator
{
public:
    virtual ~MemoryAllocator();
    virtual void* BlockAlloc(int32_t size);
};

struct StackAllocator
{
    void* dispatch;
    void* implementation;
    int32_t slabSize;
    void* cursor;
    void* limit;
    void* firstNonLifoEnd;
    void* cachedEmptySlab;
    MemoryAllocator* slabAllocator;
    MemoryAllocator* largeAllocator;
    MemoryAllocator* internalAllocator;
};

struct MemoryRouter
{
    StackAllocator stack;
    MemoryAllocator* temporary;
    MemoryAllocator* heap;
    MemoryAllocator* debug;
};

struct ThreadDebugState
{
    void* activeScope;
    void* previousScope;
    void* firstRecord;
    void* lastRecord;
    bool enabled;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern unsigned long hkMonitorStream_m_instance;

void hkMonitorStream::init()
{
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    ThreadDebugState* state = static_cast<ThreadDebugState*>(router->debug->BlockAlloc(sizeof(ThreadDebugState)));
    TlsSetValue(hkMonitorStream_m_instance, state);
    state->enabled = false;
    state->activeScope = 0;
    state->firstRecord = 0;
    state->previousScope = 0;
    state->lastRecord = 0;
}


// @f4 0x1416992d0  Havok/common/base/monitor/hkMonitorStream.cpp:57
namespace ns_hkMonitorStream_quit {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(uint32_t index, void* value);
extern "C" void hkMonitorStream_clear(void* self);
extern "C" uint32_t hkMonitorStream_m_instance;
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void hkMonitorStream_quit()
{
    void* value = TlsGetValue(hkMonitorStream_m_instance);
    void* saved = value;
    hkMonitorStream_clear(value);
    void* other = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other) + 0x60);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (__fastcall *Fn)(void*, void*, uint32_t);
    Fn fn = reinterpret_cast<Fn>(vtable[2]);
    fn(obj, saved, 0x28);
    TlsSetValue(hkMonitorStream_m_instance, nullptr);
}
}   // namespace ns_hkMonitorStream_quit

// @f4 0x141699350  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_char_hkMonitorStream {
struct hkMemoryAllocator { virtual void slot0(); virtual void blockAlloc(); virtual void blockFree(); virtual void* Allocate(int& bytes); char* hkMemoryAllocator_bufAlloc_char_hkMonitorStream(int& count); };
char* hkMemoryAllocator::hkMemoryAllocator_bufAlloc_char_hkMonitorStream(int& reqNumInOut) { int n=reqNumInOut; void* p=Allocate(n); reqNumInOut=n; return static_cast<char*>(p); }
}   // namespace ns_hkMemoryAllocator_bufAlloc_char_hkMonitorStream

// @f4 0x141699390  Havok/common/base/memory/router/hkMemoryRouter.h:413
namespace ns_hkMemDebugBlockAlloc_hkMonitorStream {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void* blockAlloc(unsigned int size);
};

// src: reasoned; the per-thread context keeps a second allocator at +0x60
struct ThreadContext {
    char unk00[0x60];
    hkMemoryAllocator* allocator;  // 60
};

// src: Windows import (TlsGetValue); allocates count 40-byte items from this thread +0x60 allocator (slot 1). Name unknown.
void* hkMemDebugBlockAlloc_hkMonitorStream(unsigned int n)
{
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return context->allocator->blockAlloc(n * 40);
}
}   // namespace ns_hkMemDebugBlockAlloc_hkMonitorStream

// @f4 0x1416993c0  Havok/common/base/memory/router/hkMemoryRouter.h:413
namespace ns_hkMemDebugBlockFree_hkMonitorStream {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct TlsBlock {
    uint8_t unk00[0x60];
    void* unk60;
};

struct Target {
    void* vtable;
};

extern "C" void hkMemDebugBlockFree_hkMonitorStream(void* t, uint32_t n)
{
    TlsBlock* tls = static_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    Target* target = static_cast<Target*>(tls->unk60);
    void** vtable = static_cast<void**>(target->vtable);
    typedef void (*Func)(void*, void*, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[2]);
    func(target, t, n * 40);
}
}   // namespace ns_hkMemDebugBlockFree_hkMonitorStream

// @f4 0x141699400  Havok/common/base/memory/router/hkMemoryRouter.h:413
namespace ns_hkMemDebugBufAlloc_char {
class hkMemoryAllocator {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t bufAlloc(uint64_t) = 0;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

uint64_t hkMemDebugBufAlloc_char(uint64_t reqInOut)
{
    uint32_t outputValue1;
    const uint32_t value1 = hkMemoryRouter_s_memoryRouter;
    const uint64_t callResult1 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value1)));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x60);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(reqInOut);
    outputValue1 = value4;
    const uint64_t callResult2 = reinterpret_cast<hkMemoryAllocator*>(value3)->bufAlloc(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value8 = outputValue1;
    *reinterpret_cast<uint32_t*>(reqInOut) = value8;
    return callResult2;
}
}   // namespace ns_hkMemDebugBufAlloc_char

// @f4 0x141699440  Havok/common/base/memory/router/hkMemoryRouter.h:413
namespace ns_hkMemDebugBufFree_char {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);


// Per-thread memory router; the allocator used here sits at 0x60.
struct hkMemoryRouter
{
    uint8_t pad00[0x60];
    hkMemoryAllocator* allocator;  // 0x60
};

// TLS slot holding the current thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Returns a buffer to the current thread's router allocator.
void hkMemDebugBufFree_char(void* t, int n)
{
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    router->allocator->bufFree(t, n);
}
}   // namespace ns_hkMemDebugBufFree_char

// @f4 0x141699480  Havok/common/base/thread/thread/hkthreadlocaldata.h:87
namespace ns_hkThreadLocalData_hkMonitorStream_ctor {
extern "C" __declspec(dllimport) unsigned long __stdcall TlsAlloc();

// src: reasoned layout: a thread-local slot index
struct TlsSlot {
    unsigned long index;  // 00
};

// src: Windows import (TlsAlloc); allocates the slot index and returns the object. Name unknown.
TlsSlot* hkThreadLocalData_hkMonitorStream_ctor(TlsSlot* slot)
{
    slot->index = TlsAlloc();
    return slot;
}
}   // namespace ns_hkThreadLocalData_hkMonitorStream_ctor

// @f4 0x142ae0960  Havok/common/base/monitor/hkMonitorStream.cpp:15
namespace ns_init_hkMonitorStream_m_instance {
extern uint32_t hkMonitorStream_m_instance;
extern uint32_t atexit_hkMonitorStream_m_instance;

void atexit_atonexit(uint32_t* key);

void init_hkMonitorStream_m_instance()
{
    uint32_t key = TlsAlloc();
    hkMonitorStream_m_instance = key;
    atexit_atonexit(&atexit_hkMonitorStream_m_instance);
}
}   // namespace ns_init_hkMonitorStream_m_instance

// @f4 0x142bfc4a0
class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

void atexit_hkMonitorStream_m_instance()
{
    hkMonitorStream__m_instance.~hkThreadLocalData();
}
