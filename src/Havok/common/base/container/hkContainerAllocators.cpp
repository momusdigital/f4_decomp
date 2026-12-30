// Functions of Havok/common/base/container/hkContainerAllocators in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <stdint.h>
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141505020  Havok/common/base/container/hkContainerAllocators.cpp:36
namespace ns_hkContainerHeapAllocator_Allocator_getAllocatedSize {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerHeapAllocator_Allocator_getAllocatedSize(uint64_t self,uint64_t obj,uint32_t nbytes)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x48)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(obj), (uint64_t)(nbytes));
  return;
}
}   // namespace ns_hkContainerHeapAllocator_Allocator_getAllocatedSize

// @f4 0x141505060  Havok/common/base/container/hkContainerAllocators.cpp:21
namespace ns_hkContainerDebugAllocator_Allocator_blockAlloc {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerDebugAllocator_Allocator_blockAlloc(uint64_t self,uint32_t numBytes)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(numBytes));
  return;
}
}   // namespace ns_hkContainerDebugAllocator_Allocator_blockAlloc

// @f4 0x141505090  Havok/common/base/container/hkContainerAllocators.cpp:22
namespace ns_hkContainerDebugAllocator_Allocator_blockFree {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerDebugAllocator_Allocator_blockFree(uint64_t self,uint64_t p,uint32_t numBytes)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(p), (uint64_t)(numBytes));
  return;
}
}   // namespace ns_hkContainerDebugAllocator_Allocator_blockFree

// @f4 0x1415050d0  Havok/common/base/container/hkContainerAllocators.cpp:23
namespace ns_hkContainerDebugAllocator_Allocator_bufAlloc {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerDebugAllocator_Allocator_bufAlloc(uint64_t self,uint64_t reqNumBytesInOut)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 0x18)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(reqNumBytesInOut));
  return;
}
}   // namespace ns_hkContainerDebugAllocator_Allocator_bufAlloc

// @f4 0x141505100  Havok/common/base/container/hkContainerAllocators.cpp:24
namespace ns_hkContainerDebugAllocator_Allocator_bufFree {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerDebugAllocator_Allocator_bufFree(uint64_t self,uint64_t p,uint32_t numBytes)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 0x20)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(p), (uint64_t)(numBytes));
  return;
}
}   // namespace ns_hkContainerDebugAllocator_Allocator_bufFree

// @f4 0x141505140  Havok/common/base/container/hkContainerAllocators.cpp:25
namespace ns_hkContainerDebugAllocator_Allocator_bufRealloc {
struct Object;
struct hkMemoryAllocator;

struct Object
{
    uint8_t pad0[0x60];
    hkMemoryAllocator* m60; // +0x60
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree();
    virtual void bufRealloc(void*, int, void*);
};

extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int, void*, int, void*);

void hkContainerDebugAllocator_Allocator_bufRealloc(void* apArg1, void* pold, int oldNumBytes, void* reqNumBytesInOut)
{
    ((TlsGetValue(hkMemoryRouter_s_memoryRouter, pold, oldNumBytes, reqNumBytesInOut))->m60)->bufRealloc(pold, oldNumBytes, reqNumBytesInOut);
}
}   // namespace ns_hkContainerDebugAllocator_Allocator_bufRealloc

// @f4 0x141505190  Havok/common/base/container/hkContainerAllocators.cpp:26
namespace ns_hkContainerDebugAllocator_Allocator_getMemoryStatistics {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerDebugAllocator_Allocator_getMemoryStatistics(uint64_t self,uint64_t u)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 0x40)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(u));
  return;
}
}   // namespace ns_hkContainerDebugAllocator_Allocator_getMemoryStatistics

// @f4 0x1415051c0  Havok/common/base/container/hkContainerAllocators.cpp:27
namespace ns_hkContainerDebugAllocator_Allocator_getAllocatedSize {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerDebugAllocator_Allocator_getAllocatedSize(uint64_t self,uint64_t obj,uint32_t nbytes)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 0x48)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(obj), (uint64_t)(nbytes));
  return;
}
}   // namespace ns_hkContainerDebugAllocator_Allocator_getAllocatedSize

// @f4 0x141505280  Havok/common/base/container/hkContainerAllocators.h:60
namespace ns_hkContainerDebugAllocator_Allocator_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerDebugAllocator_Allocator_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkContainerDebugAllocator_Allocator_operator_delete

// @f4 0x1415052c0  Havok/common/base/container/hkContainerAllocators.h:41
namespace ns_hkContainerHeapAllocator_Allocator_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerHeapAllocator_Allocator_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkContainerHeapAllocator_Allocator_operator_delete

// @f4 0x141505300  Havok/common/base/container/hkContainerAllocators.h:22
namespace ns_hkContainerTempAllocator_Allocator_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerTempAllocator_Allocator_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkContainerTempAllocator_Allocator_operator_delete

// @f4 0x141505350
namespace ns_hkContainerDebugAllocator_Allocator_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkMemoryAllocator_dtor();

struct hkMemoryAllocator {
    virtual void unk00() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree(void* object, uint32_t size) = 0;
};

struct ThreadData {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    hkMemoryAllocator* reporter;
};

void* hkContainerDebugAllocator_Allocator_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkMemoryAllocator_dtor();
    if ((flags & 1) != 0 && object != 0) {
        ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        data->reporter->blockFree(object, 8);
    }
    return object;
}
}   // namespace ns_hkContainerDebugAllocator_Allocator_scalar_deleting_dtor

// @f4 0x1415053a0
namespace ns_hkContainerHeapAllocator_Allocator_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkMemoryAllocator_dtor();

struct hkMemoryAllocator {
    virtual void unk00() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree(void* object, uint32_t size) = 0;
};

struct ThreadData {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    hkMemoryAllocator* reporter;
};

void* hkContainerHeapAllocator_Allocator_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkMemoryAllocator_dtor();
    if ((flags & 1) != 0 && object != 0) {
        ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        data->reporter->blockFree(object, 8);
    }
    return object;
}
}   // namespace ns_hkContainerHeapAllocator_Allocator_scalar_deleting_dtor

// @f4 0x1415053f0
namespace ns_hkContainerTempAllocator_Allocator_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkMemoryAllocator_dtor();

struct hkMemoryAllocator {
    virtual void unk00() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree(void* object, uint32_t size) = 0;
};

struct ThreadData {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    hkMemoryAllocator* reporter;
};

void* hkContainerTempAllocator_Allocator_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkMemoryAllocator_dtor();
    if ((flags & 1) != 0 && object != 0) {
        ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        data->reporter->blockFree(object, 8);
    }
    return object;
}
}   // namespace ns_hkContainerTempAllocator_Allocator_scalar_deleting_dtor

// @f4 0x141505440
void hkMemoryAllocator_dtor(void*);

void* hkMemoryAllocator_scalar_deleting_dtor(void* apArg1)
{
    hkMemoryAllocator_dtor(apArg1);
    return apArg1;
}

// @f4 0x141505470  Havok/common/base/memory/allocator/hkMemoryAllocator.h:182
int hkMemoryAllocator_getExtendedInterface()
{
    return 0;
}

// @f4 0x141505480  Havok/common/base/memory/allocator/hkMemoryAllocator.h:179
namespace ns_hkMemoryAllocator_resetPeakMemoryStatistics {
// src: PC_PDB_2019 (hkMemoryAllocator), 8 bytes
class hkMemoryAllocator {
public:
    virtual void resetPeakMemoryStatistics();
};

// src: PC_PDB_2019 0x141505480
void hkMemoryAllocator::resetPeakMemoryStatistics()
{
}
}   // namespace ns_hkMemoryAllocator_resetPeakMemoryStatistics

// @f4 0x141505490  Havok/common/base/memory/router/hkMemoryRouter.h:91
namespace ns_hkMemoryRouter_temp {
// src: PC_PDB_2019 0x141505490
class hkMemoryRouter {
public:
    class hkMemoryAllocator & temp();
};

class hkMemoryAllocator & hkMemoryRouter::temp()
{
    return **reinterpret_cast<class hkMemoryAllocator* const*>(reinterpret_cast<const char*>(this) + 0x50);
}
}   // namespace ns_hkMemoryRouter_temp

// @f4 0x142adfe60  Havok/common/base/container/hkContainerAllocators.cpp:28
void atexit_atonexit(void (*)());
void atexit_hkContainerDebugAllocator_s_alloc();

void init_hkContainerDebugAllocator_s_alloc()
{
    atexit_atonexit(atexit_hkContainerDebugAllocator_s_alloc);
}

// @f4 0x142adfe70  Havok/common/base/container/hkContainerAllocators.cpp:37
void atexit_atonexit(void (*)());
void atexit_hkContainerHeapAllocator_s_alloc();

void init_hkContainerHeapAllocator_s_alloc()
{
    atexit_atonexit(atexit_hkContainerHeapAllocator_s_alloc);
}

// @f4 0x142adfe80  Havok/common/base/container/hkContainerAllocators.cpp:19
void atexit_atonexit(void (*)());
void atexit_hkContainerTempAllocator_s_alloc();

void init_hkContainerTempAllocator_s_alloc()
{
    atexit_atonexit(atexit_hkContainerTempAllocator_s_alloc);
}

// @f4 0x141504d20  Havok/common/base/container/hkContainerAllocators.cpp:12
namespace ns_hkContainerTempAllocator_Allocator_blockAlloc {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerTempAllocator_Allocator_blockAlloc(uint64_t self,uint32_t numBytes)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x50) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x50)), (uint64_t)(numBytes));
  return;
}
}   // namespace ns_hkContainerTempAllocator_Allocator_blockAlloc

// @f4 0x141504d50  Havok/common/base/container/hkContainerAllocators.cpp:13
namespace ns_hkContainerTempAllocator_Allocator_blockFree {
extern "C" unsigned int hkMemoryRouter_s_memoryRouter;                                    // the TLS index
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


// The per-thread Havok context.  src: reasoned
struct ThreadContext
{
    char m_pad000[0x50];
    hkMemoryAllocator* m_p0050;    // 0x50
};

// src: PC_PDB_2019 0x141504d50
extern "C" void hkContainerTempAllocator_Allocator_blockFree(void* pThis, void* p, int numBytes)
{
    ThreadContext* pContext = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    pContext->m_p0050->blockFree(p, numBytes);
}
}   // namespace ns_hkContainerTempAllocator_Allocator_blockFree

// @f4 0x141504d90  Havok/common/base/container/hkContainerAllocators.cpp:14
namespace ns_hkContainerTempAllocator_Allocator_bufAlloc {
extern uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

// Thread-local holder: slot +0x50 points at the allocator reached through a
// four-entry virtual interface (the call uses vtable slot 3).
class hkMemoryAllocator {
public:
    virtual void v00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};


namespace hkContainerTempAllocator {
class Allocator : public hkMemoryAllocator {
public:
    virtual void* bufAlloc(int& reqNumBytesInOut);
};
}

// src: PC_PDB_2019 0x141504d90
void* hkContainerTempAllocator::Allocator::bufAlloc(int& reqNumBytesInOut)
{
    void* block = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator** holder = (hkMemoryAllocator**)((char*)block + 0x50);
    return (*holder)->bufAlloc(reqNumBytesInOut);
}
}   // namespace ns_hkContainerTempAllocator_Allocator_bufAlloc

// @f4 0x141504dc0  Havok/common/base/container/hkContainerAllocators.cpp:15
namespace ns_hkContainerTempAllocator_Allocator_bufFree {
extern "C" unsigned int hkMemoryRouter_s_memoryRouter;                                    // the TLS index
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


// The per-thread Havok context.  src: reasoned
struct ThreadContext
{
    char m_pad000[0x50];
    hkMemoryAllocator* m_p0050;    // 0x50
};

// src: PC_PDB_2019 0x141504dc0
extern "C" void hkContainerTempAllocator_Allocator_bufFree(void* pThis, void* p, int numBytes)
{
    ThreadContext* pContext = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    pContext->m_p0050->bufFree(p, numBytes);
}
}   // namespace ns_hkContainerTempAllocator_Allocator_bufFree

// @f4 0x141504e00  Havok/common/base/container/hkContainerAllocators.cpp:16
namespace ns_hkContainerTempAllocator_Allocator_bufRealloc {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadContext
{
    uint8_t unk00[0x50];
    void* dispatcher;
};

struct DispatchVtbl
{
    uint8_t unk00[0x28];
    void* (*dispatch)(void* self, void* arg1, uint32_t arg2, void* arg3);
};

struct DispatchObject
{
    DispatchVtbl* vtbl;
};

void* hkContainerTempAllocator_Allocator_bufRealloc(void* self, void* pold, int oldNumBytes, void* reqNumBytesInOut)
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadContext* context = (ThreadContext*)tls;
    DispatchObject* object = (DispatchObject*)context->dispatcher;
    return object->vtbl->dispatch(object, pold, oldNumBytes, reqNumBytesInOut);
}
}   // namespace ns_hkContainerTempAllocator_Allocator_bufRealloc

// @f4 0x141504e50  Havok/common/base/container/hkContainerAllocators.cpp:17
namespace ns_hkContainerTempAllocator_Allocator_getMemoryStatistics {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerTempAllocator_Allocator_getMemoryStatistics(uint64_t self,uint64_t u)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x50) + 0x40)))((uint64_t)(*(int64_t **)(value1 + 0x50)), (uint64_t)(u));
  return;
}
}   // namespace ns_hkContainerTempAllocator_Allocator_getMemoryStatistics

// @f4 0x141504e80  Havok/common/base/container/hkContainerAllocators.cpp:18
namespace ns_hkContainerTempAllocator_Allocator_getAllocatedSize {
extern "C" unsigned int hkMemoryRouter_s_memoryRouter;                                    // the TLS index
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


// The per-thread Havok context.  src: reasoned
struct ThreadContext
{
    char m_pad000[0x50];
    hkMemoryAllocator* m_p0050;    // 0x50
};

// src: PC_PDB_2019 0x141504e80
extern "C" int hkContainerTempAllocator_Allocator_getAllocatedSize(void* pThis, void const* obj, int nbytes)
{
    ThreadContext* pContext = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return pContext->m_p0050->getAllocatedSize(obj, nbytes);
}
}   // namespace ns_hkContainerTempAllocator_Allocator_getAllocatedSize

// @f4 0x141504ec0  Havok/common/base/container/hkContainerAllocators.cpp:30
namespace ns_hkContainerHeapAllocator_Allocator_blockAlloc {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerHeapAllocator_Allocator_blockAlloc(uint64_t self,uint32_t numBytes)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(numBytes));
  return;
}
}   // namespace ns_hkContainerHeapAllocator_Allocator_blockAlloc

// @f4 0x141504ef0  Havok/common/base/container/hkContainerAllocators.cpp:31
namespace ns_hkContainerHeapAllocator_Allocator_blockFree {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerHeapAllocator_Allocator_blockFree(uint64_t self,uint64_t p,uint32_t numBytes)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(numBytes));
  return;
}
}   // namespace ns_hkContainerHeapAllocator_Allocator_blockFree

// @f4 0x141504f30  Havok/common/base/container/hkContainerAllocators.cpp:32
namespace ns_hkContainerHeapAllocator_Allocator_bufAlloc {
extern uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

// Thread-local holder: slot +0x58 points at the allocator reached through a
// four-entry virtual interface (the call uses vtable slot 3).
class hkMemoryAllocator {
public:
    virtual void v00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};


namespace hkContainerHeapAllocator {
class Allocator : public hkMemoryAllocator {
public:
    virtual void* bufAlloc(int& reqNumBytesInOut);
};
}

// src: PC_PDB_2019 0x141504f30
void* hkContainerHeapAllocator::Allocator::bufAlloc(int& reqNumBytesInOut)
{
    void* block = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator** holder = (hkMemoryAllocator**)((char*)block + 0x58);
    return (*holder)->bufAlloc(reqNumBytesInOut);
}
}   // namespace ns_hkContainerHeapAllocator_Allocator_bufAlloc

// @f4 0x141504f60  Havok/common/base/container/hkContainerAllocators.cpp:33
namespace ns_hkContainerHeapAllocator_Allocator_bufFree {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerHeapAllocator_Allocator_bufFree(uint64_t self,uint64_t p,uint32_t numBytes)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x20)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(numBytes));
  return;
}
}   // namespace ns_hkContainerHeapAllocator_Allocator_bufFree

// @f4 0x141504fa0  Havok/common/base/container/hkContainerAllocators.cpp:34
namespace ns_hkContainerHeapAllocator_Allocator_bufRealloc {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* object;
};

struct ForwardVtbl
{
    uint8_t unk00[0x28];
    void* (*dispatch)(void* self, void* arg2, uint32_t arg3, void* arg4);
};

struct ForwardObject
{
    ForwardVtbl* vtbl;
};

void* hkContainerHeapAllocator_Allocator_bufRealloc(void* unused, void* pold, int oldNumBytes, void* reqNumBytesInOut)
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ForwardObject* object = (ForwardObject*)((ThreadData*)tls)->object;
    return object->vtbl->dispatch(object, pold, oldNumBytes, reqNumBytesInOut);
}
}   // namespace ns_hkContainerHeapAllocator_Allocator_bufRealloc

// @f4 0x141504ff0  Havok/common/base/container/hkContainerAllocators.cpp:35
namespace ns_hkContainerHeapAllocator_Allocator_getMemoryStatistics {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerHeapAllocator_Allocator_getMemoryStatistics(uint64_t self,uint64_t u)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x40)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(u));
  return;
}
}   // namespace ns_hkContainerHeapAllocator_Allocator_getMemoryStatistics
