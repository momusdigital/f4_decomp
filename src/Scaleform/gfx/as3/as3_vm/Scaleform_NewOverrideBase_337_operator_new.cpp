#include "f4_common.h"

namespace Scaleform {

class SysAllocPaged;
// Where an object lives; operator new uses it to pick the owner's heap.  class key unknown (no RTTI)
struct MemAddressStub;

// The statistics tag of one allocation.  src: modding community (CommonLibF4)
struct AllocInfo {
    AllocInfo(uint32_t statId) : StatId(statId) {}

    uint32_t StatId;
};

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, uint64_t newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* owner, uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* owner, uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

// Gives a class operator new that allocates from the heap of the object it is placed in, under statistic Stat.
// src: modding community (Buffout 4 PDB)
template <int Stat>
class NewOverrideBase {
public:
    static void* operator new(size_t size, MemAddressStub* owner);
    static void operator delete(void*, MemAddressStub*) {}
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from.  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

// Allocates size bytes from the owner's heap, counted under statistic 337.  src: modding community (Buffout 4 PDB)
template <>
void* NewOverrideBase<337>::operator new(size_t size, MemAddressStub* owner)
{
    AllocInfo info(337);
    return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(owner, size, &info);
}

}
