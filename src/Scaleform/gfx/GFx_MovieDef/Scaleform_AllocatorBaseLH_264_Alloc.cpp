#include "f4_common.h"

// src: PC_PDB_2019 0x1421f67d0

class MemoryHeap
{
public:
    virtual void Method0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Method9();
    virtual void Method10();
    virtual void Realloc();
    virtual void Free();
    virtual void Method13();
    virtual void* Allocate(void const* ptr, unsigned long long size, unsigned int* align);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    template<int N>
    class AllocatorBaseLH
    {
    public:
        static void* Alloc(void const* ptr, unsigned long long size, char const* file,
            unsigned int line);
    };

    template<int N>
    void* AllocatorBaseLH<N>::Alloc(void const* pheapAddr, unsigned long long size, char const* file,
        unsigned int line)
    {
        unsigned int alignment = N;
        return Scaleform_Memory_pGlobalHeap->Allocate(pheapAddr, size, &alignment);
    }

    template class AllocatorBaseLH<264>;
}