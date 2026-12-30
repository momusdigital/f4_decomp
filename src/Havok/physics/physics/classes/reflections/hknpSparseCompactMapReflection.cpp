// Functions of Havok/physics/physics/classes/reflections/hknpSparseCompactMapReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <time.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/AllocatorVtable.h"

// @f4 0x1419325b0  Havok/physics/physics/classes/reflections/hknpSparseCompactMapReflection.cpp:68
void finishLoadedObjecthknpSparseCompactMapunsignedshort()
{
}

// @f4 0x1419325c0  Havok/physics/physics/classes/reflections/hknpSparseCompactMapReflection.cpp:74
void hknpSparseCompactMap_unsigned_short_dtor();

void cleanupLoadedObjecthknpSparseCompactMapunsignedshort(void)
{
    hknpSparseCompactMap_unsigned_short_dtor();
    return;
}

// @f4 0x1419325d0  Havok/physics/physics/collide/shape/composite/hknpSparseCompactMap.h:35
// src: PC_PDB_2019 0x1419325d0  static void* hknpSparseCompactMap<unsigned short>::operator new(unsigned __int64, void* p)
void* hknpSparseCompactMap_unsigned_short_operator_new(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x1419325e0  Havok/physics/physics/collide/shape/composite/hknpSparseCompactMap.h:35
namespace ns_hknpSparseCompactMap_unsigned_short_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

void hknpSparseCompactMap_unsigned_short_operator_delete(void* p)
{
    if (p != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, p, 0x28);
    }
}
}   // namespace ns_hknpSparseCompactMap_unsigned_short_operator_delete

// @f4 0x141932620
namespace ns_hknpSparseCompactMap_unsigned_short_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpSparseCompactMap_unsigned_short_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hknpSparseCompactMap_unsigned_short_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace ns_hknpSparseCompactMap_unsigned_short_scalar_deleting_dtor

// @f4 0x142ae3140  Havok/physics/physics/classes/reflections/hknpSparseCompactMapReflection.cpp:62
extern unsigned char hknpSparseCompactMapunsignedshort_typenameClass_Members[];
extern unsigned char hknpSparseCompactMapunsignedshortClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpSparseCompactMapunsignedshortClass()
{
    hkClass_ctor(hknpSparseCompactMapunsignedshortClass, "hknpSparseCompactMapunsignedshort", 0, 40, 0, 0, 0, 0, hknpSparseCompactMapunsignedshort_typenameClass_Members, 4, 0, 0, 0, 0);
}
