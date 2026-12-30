#include "f4_common.h"

namespace Scaleform {

template<class T, int N> struct AllocatorLH_POD {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity) throw();
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize) throw();
    T* Data;
    uint64_t Size;
    P Policy;
};

// src: PC_PDB_2019 0x1421b49b0
template<>
void ArrayDataBase<int, AllocatorLH_POD<int, 338>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, uint64_t newSize) throw()
{
    if (newSize < Size)
    {
        if (newSize < (Policy.Capacity >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}
