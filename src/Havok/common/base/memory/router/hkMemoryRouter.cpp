// Functions of Havok/common/base/memory/router/hkMemoryRouter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <limits.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1414ae8c0  Havok/common/base/memory/router/hkMemoryRouter.cpp:28
namespace ns_hkMemoryRouter_replaceInstance {
class hkMemoryRouter;
extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long, void*);

int hkMemoryRouter_replaceInstance(hkMemoryRouter* a)
{
    return TlsSetValue(hkMemoryRouter_s_memoryRouter, a);
}
}   // namespace ns_hkMemoryRouter_replaceInstance

// @f4 0x1414ae8e0  Havok/common/base/memory/router/hkMemoryRouter.cpp:38
namespace ns_hkMemoryRouter_ctor {
struct hkMemoryRouter;

struct hkMemoryRouter
{
	char pad00[0x50];
	unsigned __int64 m_temp;
	unsigned __int64 m_heap;
	unsigned __int64 m_debug;
	unsigned __int64 m_solver;
	char pad70[0x8];
	unsigned int m_refObjLocalStore;
};

void hkLifoAllocator_ctor(hkMemoryRouter*, unsigned int);

hkMemoryRouter* hkMemoryRouter_ctor(hkMemoryRouter* apThis)
{
	hkLifoAllocator_ctor(apThis, 0x8000);
	apThis->m_temp = 0;
	apThis->m_heap = 0;
	apThis->m_debug = 0;
	apThis->m_solver = 0;
	apThis->m_refObjLocalStore = 0;
	return apThis;
}
}   // namespace ns_hkMemoryRouter_ctor

// @f4 0x1414ae920  Havok/common/base/memory/router/hkMemoryRouter.cpp:104
namespace ns_hkMemoryRouter_resetPeakMemoryStatistics {
struct hkMemoryRouter;
class hkMemoryAllocator;
class Type2_58;
class Type3_68;
class Type4_50;

struct hkMemoryRouter
{
	char pad00[0x50];
	Type4_50* m_temp;
	Type2_58* m_heap;
	hkMemoryAllocator* m_debug;
	Type3_68* m_solver;
    void resetPeakMemoryStatistics();
};

class hkMemoryAllocator
{

public:
	virtual void V0();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void bufFree();
	virtual void bufRealloc();
	virtual void blockAllocBatch();
	virtual void blockFreeBatch();
	virtual void getMemoryStatistics();
	virtual void getAllocatedSize();
	virtual void resetPeakMemoryStatistics();
};

class Type2_58
{

public:
	virtual void V0();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void bufFree();
	virtual void bufRealloc();
	virtual void blockAllocBatch();
	virtual void blockFreeBatch();
	virtual void getMemoryStatistics();
	virtual void getAllocatedSize();
	virtual void resetPeakMemoryStatistics();
};

class Type3_68
{

public:
	virtual void V0();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void bufFree();
	virtual void bufRealloc();
	virtual void blockAllocBatch();
	virtual void blockFreeBatch();
	virtual void getMemoryStatistics();
	virtual void getAllocatedSize();
	virtual void resetPeakMemoryStatistics();
};

class Type4_50
{

public:
	virtual void V0();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void bufFree();
	virtual void bufRealloc();
	virtual void blockAllocBatch();
	virtual void blockFreeBatch();
	virtual void getMemoryStatistics();
	virtual void getAllocatedSize();
	virtual void resetPeakMemoryStatistics();
};

void hkMemoryRouter::resetPeakMemoryStatistics()
{
	m_debug->resetPeakMemoryStatistics();
	m_heap->resetPeakMemoryStatistics();
	m_solver->resetPeakMemoryStatistics();
	m_temp->resetPeakMemoryStatistics();
}
}   // namespace ns_hkMemoryRouter_resetPeakMemoryStatistics

// @f4 0x1414ae960  Havok/common/base/memory/router/hkMemoryRouter.cpp:42
namespace ns_hkMemoryRouter_alignedAlloc {

struct BlockHeader
{
    void* allocator;
    uint32_t totalSize;
    uint32_t offset;
};

void* hkMemoryRouter_alignedAlloc(hkMemoryAllocator* b, uint64_t nbytes, int alignment)
{
    uint32_t totalSize = (uint32_t)(nbytes + alignment);
    void* base = b->blockAlloc(totalSize + 16);

    uint8_t* data = (uint8_t*)(((uint64_t)base + 16 + (uint64_t)(alignment - 1)) & ~(uint64_t)((int64_t)alignment - 1));
    BlockHeader* header = ((BlockHeader*)data) - 1;

    header->allocator = b;
    header->totalSize = totalSize;
    header->offset = (uint32_t)(data - (uint8_t*)base);

    return data;
}
}   // namespace ns_hkMemoryRouter_alignedAlloc

// @f4 0x1414ae9c0  Havok/common/base/memory/router/hkMemoryRouter.cpp:63
namespace ns_hkMemoryRouter_alignedFree {
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* block, uint32_t size);
};

// Header stored just before the user pointer.
struct BlockHeader
{
    void* reserved;     // 0x00
    uint32_t size;      // 0x08
    int32_t offset;     // 0x0C
};

void hkMemoryRouter_alignedFree(hkMemoryAllocator& b, char* p)
{
    if (p)
    {
        BlockHeader* header = (BlockHeader*)(p - sizeof(BlockHeader));
        uint32_t size = header->size;
        int32_t offset = header->offset;
        header->reserved = 0;
        b.Free(p - offset, size + sizeof(BlockHeader));
    }
}
}   // namespace ns_hkMemoryRouter_alignedFree

// @f4 0x1414ae9f0  Havok/common/base/memory/router/hkMemoryRouter.cpp:74
namespace ns_hkMemoryRouter_easyAlloc {
class hkMemoryAllocator;
struct Result0;

class hkMemoryAllocator
{

public:
	virtual void V0();
	virtual Result0* blockAlloc(unsigned int);
};

struct Member10_Result0
{
	char data[0x8];
};

struct Result0
{
	hkMemoryAllocator* p0;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Result0 k10;
};

void* hkMemoryRouter_easyAlloc(hkMemoryAllocator& b, int nbytes)
{
	Result0* r0 = b.blockAlloc((unsigned int)nbytes + 0x10);
	r0->p0 = &b;
	r0->u8 = (unsigned int)nbytes;
	return &r0->k10;
}
}   // namespace ns_hkMemoryRouter_easyAlloc

// @f4 0x1414aea30  Havok/common/base/memory/router/hkMemoryRouter.cpp:82
__int64 hkMemoryRouter_getEasyAllocSize(int a, int *p)
{
    return p[-2];
}

// @f4 0x1414aea40  Havok/common/base/memory/router/hkMemoryRouter.cpp:88
// Returns the second argument shifted back by sixteen bytes.
void* hkMemoryRouter_getEasyAllocStartAddress(void* unused, void* p)
{
    return (char*)p - 16;
}

// @f4 0x1414aea50  Havok/common/base/memory/router/hkMemoryRouter.cpp:94


// src: PC_PDB_2019 0x1414aea50
void hkMemoryRouter::easyFree(hkMemoryAllocator& b, void* p) {
    if (!p) return;
    unsigned int n = *(unsigned int*)((char*)p - 8);
    void* q = (char*)p - 0x10;
    *(void**)q = 0;
    typedef void (*Fn)(hkMemoryAllocator*, void*, int);
    Fn f = (Fn)((void**)*(void**)(&b))[2];
    f(&b, q, (int)(n + 0x10));
}

// @f4 0x1414aea80  Havok/common/base/thread/thread/hkthreadlocaldata.h:87
uint32_t* hkThreadLocalData_hkMemoryRouter_ctor(uint32_t* index)
{
    *index = TlsAlloc();
    return index;
}

// @f4 0x142adfaf0  Havok/common/base/memory/router/hkMemoryRouter.cpp:25
namespace ns_init_hkMemoryRouter_s_memoryRouter {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint32_t atexit_hkMemoryRouter_s_memoryRouter;

void atexit_atonexit(uint32_t* key);

void init_hkMemoryRouter_s_memoryRouter()
{
    uint32_t key = TlsAlloc();
    hkMemoryRouter_s_memoryRouter = key;
    atexit_atonexit(&atexit_hkMemoryRouter_s_memoryRouter);
}
}   // namespace ns_init_hkMemoryRouter_s_memoryRouter

// @f4 0x142bfbfb0
namespace ns_atexit_hkMemoryRouter_s_memoryRouter {
struct RouterCleanup : hkMemoryRouter
{
    static void ReleaseSlot()
    {
        s_memoryRouter.~hkThreadLocalData();
    }
};

void atexit_hkMemoryRouter_s_memoryRouter()
{
    RouterCleanup::ReleaseSlot();
}
}   // namespace ns_atexit_hkMemoryRouter_s_memoryRouter
