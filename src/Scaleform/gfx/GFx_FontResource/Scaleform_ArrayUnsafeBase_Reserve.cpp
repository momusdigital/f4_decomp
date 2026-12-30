#include "f4_common.h"

namespace Scaleform {

struct AllocInfo
{
    uint32_t heapId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void Free(void* data);
    virtual void vf13();
    virtual void* Alloc(void* owner, uint64_t size, AllocInfo* info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T, unsigned N>
struct AllocatorLH_POD
{
};

template <class T, class A>
class ArrayUnsafeBase;

template <>
class ArrayUnsafeBase<unsigned char, AllocatorLH_POD<unsigned char, 261> >
{
public:
    unsigned char* Data;
    uint64_t Size;
    uint64_t Capacity;

    void Reserve(uint64_t cap, uint64_t extraTail);
};

// src: PC_PDB_2019 0x1423107d0
void ArrayUnsafeBase<unsigned char, AllocatorLH_POD<unsigned char, 261> >::Reserve(uint64_t cap, uint64_t extraTail)
{
    if (cap > Capacity)
    {
        Scaleform_Memory_pGlobalHeap->Free(Data);
        Capacity = cap + extraTail;
        if (cap + extraTail != 0)
        {
            AllocInfo info;
            info.heapId = 261;
            unsigned char* newData = (unsigned char*)Scaleform_Memory_pGlobalHeap->Alloc(this, cap + extraTail, &info);
            Data = (Size = 0, newData);
        }
        else
        {
            memset(this, 0, 16);
        }
    }
    else { Size = (0, 0); }
}

}
