#include "f4_common.h"

// src: PC_PDB_2019 0x142180430

// The global memory router; only the allocation slot this wrapper reaches is described.
class MemoryHeap
{
public:
    virtual void V00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void V09();
    virtual void V10();
    virtual void Realloc();
    virtual void Free();
    virtual void V13();
    virtual void* Alloc(const void* p, unsigned __int64 size, const int* alignment);  // 0x70
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{

template <int Alignment>
class AllocatorBaseLH
{
public:
    static void* Alloc(const void* pheapAddr, unsigned __int64 size, const char* file, int line)
    {
        int alignment = Alignment;
        return Scaleform_Memory_pGlobalHeap->Alloc(pheapAddr, size, &alignment);
    }
};

}  // namespace Scaleform

template class Scaleform::AllocatorBaseLH<328>;
