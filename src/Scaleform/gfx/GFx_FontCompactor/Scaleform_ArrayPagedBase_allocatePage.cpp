#include "f4_common.h"

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a();
    virtual void* Realloc(void* oldPtr, UPInt newSize);                                  // slot 11
    virtual void v0c(); virtual void v0d();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info); // slot 14
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int Stat>
struct AllocatorPagedLH_POD
{
    UPInt reserved;
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(Stat);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
};

template <class T, int S, int Inc, class Allocator>
class ArrayPagedBase : public Allocator
{
public:
    void allocatePage(UPInt nb);

    UPInt Size;         // 0x08
    UPInt NumPages;     // 0x10
    UPInt MaxPages;     // 0x18
    T** Pages;          // 0x20
};

// src: PC_PDB_2019 0x142429420
template <>
void ArrayPagedBase<unsigned char, 12, 256, AllocatorPagedLH_POD<unsigned char, 261> >::allocatePage(UPInt nb)
{
    if (nb >= MaxPages)
    {
        if (Pages)
            Pages = (unsigned char**)AllocatorPagedLH_POD<unsigned char, 261>::Realloc(Pages, (MaxPages + 256) * sizeof(unsigned char*));
        else
            Pages = (unsigned char**)AllocatorPagedLH_POD<unsigned char, 261>::Alloc(this, 256 * sizeof(unsigned char*));
        MaxPages += 256;
    }
    Pages[nb] = (unsigned char*)AllocatorPagedLH_POD<unsigned char, 261>::Alloc(this, 1 << 12);
    ++NumPages;
}

}
