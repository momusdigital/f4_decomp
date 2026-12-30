#include "f4_common.h"

namespace Scaleform {

template<class T, int N> struct AllocatorLH {};

struct ArrayDefaultPolicy
{
    uint64_t Capacity;
};

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize);

    T* Data;            // 0x00
    uint64_t Size;      // 0x08
    P Policy;           // 0x10
};

template<>
void ArrayDataBase<unsigned char, AllocatorLH<unsigned char, 328>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
{
    uint64_t oldSize = Size;
    if (newSize < oldSize)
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
