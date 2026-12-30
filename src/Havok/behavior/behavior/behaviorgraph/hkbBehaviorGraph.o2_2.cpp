// Functions of Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <windows.h>
#include "shared/StackAlloc.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "fields/hkbBehaviorGraph.h"
#include "types/hkClass.h"
#include "hkbGeneratorOutput.h"

// @f4 0x141743750  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkRefVariant {
// hkArrayUtil_destruct_hkRefVariant: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl



// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefVariant(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefVariant<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefVariant

// @f4 0x141743800  Havok/common/base/memory/router/hkMemoryRouter.h:288
namespace ns_hkAllocate_float {
// src: PC_PDB_2019 0x141743800

// The per-thread allocator index, the router and the allocator it hands out.
extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



struct hkThreadLocalAllocator
{
    unsigned char m_unk000[0x58];      // 0x00
    hkMemoryAllocator* m_allocator;    // 0x58
};

template <typename T>
T* hkAllocate(int numberOfObjects, int cl)
{
    hkThreadLocalAllocator* tls = (hkThreadLocalAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return (T*)hkMemoryRouter::easyAlloc(*tls->m_allocator, numberOfObjects * (int)sizeof(T));
}

template float* hkAllocate<float>(int numberOfObjects, int alignment);
}   // namespace ns_hkAllocate_float

// @f4 0x141743830  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkbNodeInfo {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141743830)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkbNodeInfo(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkbNodeInfo

// @f4 0x141743880  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkbGeneratorOutput_hkbBehaviorGraph {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141743880)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkbGeneratorOutput_hkbBehaviorGraph(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkbGeneratorOutput_hkbBehaviorGraph

// @f4 0x1417438d0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkbNode {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1417438d0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkbNode(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkbNode

// @f4 0x141743920  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkbStateListener {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141743920)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkbStateListener(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkbStateListener

// @f4 0x141743970  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkbGeneratorOutput_hkbBehaviorGraph_2 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141743970)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkbGeneratorOutput_hkbBehaviorGraph_2(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkbGeneratorOutput_hkbBehaviorGraph_2

// @f4 0x1417439c0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkbGeneratorOutput_hkbBehaviorGraph_3 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_hkbGeneratorOutput_hkbBehaviorGraph_3(int n)
{
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(n * 16);
}
}   // namespace ns_hkAllocateStack_hkbGeneratorOutput_hkbBehaviorGraph_3

// @f4 0x141743a10  Havok/common/base/memory/router/hkMemoryRouter.h:296
namespace ns_hkDeallocate_float {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_easyFree(uint64_t, uint64_t);

void hkDeallocate_float(uint64_t ptr)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_easyFree((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(ptr));
  return;
}
}   // namespace ns_hkDeallocate_float

// @f4 0x141743a40  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkbNodeInfo {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141743a40)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkbNodeInfo(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbNodeInfo

// @f4 0x141743ab0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkbGeneratorOutput_hkbBehaviorGraph {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141743ab0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkbGeneratorOutput_hkbBehaviorGraph(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbGeneratorOutput_hkbBehaviorGraph

// @f4 0x141743b20  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkbNode {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141743b20)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkbNode(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbNode

// @f4 0x141743b90  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkbStateListener {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141743b90)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkbStateListener(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbStateListener

// @f4 0x141743c00  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkbGeneratorOutput_hkbBehaviorGraph_2 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141743c00)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkbGeneratorOutput_hkbBehaviorGraph_2(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbGeneratorOutput_hkbBehaviorGraph_2

// @f4 0x141743c70  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkbGeneratorOutput_hkbBehaviorGraph_3 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            hkLifoAllocator_slowBlockFree(this, p, numBytes);
        }
    }
};


// src: PC_PDB_2019 0x141743c70 (hkDeallocateStack<hkbGeneratorOutput>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_hkbGeneratorOutput_hkbBehaviorGraph_3(hkbGeneratorOutput* ptr, int n)
{
    int numBytes = (n * (int)sizeof(hkbGeneratorOutput) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace ns_hkDeallocateStack_hkbGeneratorOutput_hkbBehaviorGraph_3

// @f4 0x141743ce0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:2192
namespace ns_hkbBehaviorGraph_updateSyncOnActiveNodesImplementation_1 {
struct hkbBehaviorGraph;
struct Object2;
struct Object3;
struct hkbContext;
struct hkbGenerator;
struct Object6;
struct hkMemoryAllocator;
struct hkbGeneratorSyncInfo;

struct hkbBehaviorGraph
{
    uint8_t pad0[0xe0];
    Object2* m_activeNodes;
    void updateSyncOnActiveNodesImplementation(hkbContext* apArg2);
};

struct Object2
{
    void* m0;
    int m8;
};

struct Object3
{
    uint8_t pad0[0x8];
    hkbGenerator* m8;
    void* m10;
    uint8_t pad18[0x24];
    int8_t m3c;
};

class hkbCharacter;
struct hkbContext
{
    hkbCharacter* m_character;
    uint8_t pad8[0x8];
    void* m_behavior;
};

struct hkbGenerator
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate();
    virtual void getMaxNumChildren();
    virtual void getChildren();
    virtual unsigned char isValid(void*, void*);
    virtual void precompute();
    virtual void cloneNode();
    virtual void createInternalState();
    virtual void getInternalState();
    virtual void getInternalStateUser();
    virtual void setInternalState();
    virtual void setInternalStateUser();
    virtual void getActiveEvents();
    virtual void getActiveVariablesSpecial();
    virtual void generate();
    virtual void canRecycleOutput();
    virtual void* updateSync(void*);
    uint8_t pad8[0x70];
    hkbGeneratorSyncInfo* m_syncInfo;
};

struct Object6
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58;
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void* blockAlloc(int);
};

struct hkbGeneratorSyncInfo
{
    uint8_t pad0[0x80];
    void* m80;
    int m_playbackSpeed;
    unsigned char m_numSyncPoints;
    uint8_t pad8d[0x13];
    unsigned int m_activeInterval_m_fraction;
    int m_nativePlaybackSpeed;
};

extern int hkMemoryRouter_s_memoryRouter;
extern void* (*imp_TlsGetValue)(int);
void hkStringPtr_ctor(void*);
void hkStringPtr_dtor(void*);
void* hkbGeneratorSyncInfo_ctor(void*);

void hkbBehaviorGraph::updateSyncOnActiveNodesImplementation(hkbContext* context)
{
    __int64 errorString;
    hkStringPtr_ctor(&errorString);
    int count = m_activeNodes->m8;
    int index = 0;
    if (count > 0)
    {
        do
        {
            Object3* node = (Object3*)((void**)m_activeNodes->m0)[index];
            if (((uint8_t)(((uint32_t)node->m3c) >> 1) & 1) != 0)
            {
                hkbGenerator* clone = node->m8;
                if (clone->isValid(context->m_character, &errorString) != 0)
                {
                    context->m_behavior = node->m10;
                    clone->updateSync(context);
                }
                else
                {
                    if (clone->m_syncInfo == 0)
                    {
                        Object6* tls = (Object6*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
                        void* allocated = tls->m58->blockAlloc(0xa8);
                        void* syncInfo = allocated;
                        if (allocated != 0)
                        {
                            syncInfo = hkbGeneratorSyncInfo_ctor(allocated);
                        }
                        else
                        {
                            syncInfo = 0;
                        }
                        clone->m_syncInfo = (hkbGeneratorSyncInfo*)syncInfo;
                    }
                    hkbGeneratorSyncInfo* syncInfo2 = clone->m_syncInfo;
                    syncInfo2->m_numSyncPoints = 0;
                    syncInfo2->m80 = 0;
                    syncInfo2->m_playbackSpeed = 0x3f800000;
                    syncInfo2->m_nativePlaybackSpeed = 0x3f800000;
                    syncInfo2->m_activeInterval_m_fraction = 0xbf800000;
                }
            }
            index++;
        } while (index < count);
    }
    hkStringPtr_dtor(&errorString);
}
}   // namespace ns_hkbBehaviorGraph_updateSyncOnActiveNodesImplementation_1

// @f4 0x141743e10  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:2192
namespace ns_hkbBehaviorGraph_updateSyncOnActiveNodesImplementation_0 {
uint8_t hkStringPtr_ctor(uint8_t *);
void hkStringPtr_dtor(uint8_t *);
inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }

void hkbBehaviorGraph_updateSyncOnActiveNodesImplementation_0(uint8_t *self,uint8_t *context)
{
    int v1;
    int64_t v2;
    int64_t *v3;
    int64_t v4;
    uint64_t home_8;

    hkStringPtr_ctor((uint8_t *)(&home_8));
    v1 = *(int *)(*(int64_t *)&((fields::hkbBehaviorGraph *)self)->m_activeNodes + 8);
    for (v4 = 0; v4 < v1; v4 = v4 + 1) {
        v2 = *(int64_t *)(**(int64_t * *)&((fields::hkbBehaviorGraph *)self)->m_activeNodes + v4 * 8);
        if (bit_1((uint32_t)(int)*(char *)(v2 + 0x3c))) {
            v3 = *(int64_t **)(v2 + 8);
            *(uint64_t *)(context + 0x10) = *(uint64_t *)(v2 + 0x10);
            (*(void (**)(int64_t *, uint8_t *))(*v3 + 200))(v3,context);
        }
    }
    hkStringPtr_dtor((uint8_t *)(&home_8));
    return;
}
}   // namespace ns_hkbBehaviorGraph_updateSyncOnActiveNodesImplementation_0
