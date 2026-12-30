#include "f4_common.h"
#include <new>

// src: PC_PDB_2019 0x1420802b0
namespace Scaleform {

template <class T, int SID> struct AllocatorLH
{
    static void ConstructArray(void* p, unsigned __int64 count, const T* source)
    {
        T* pdata = (T*)p;
        for (unsigned __int64 i = 0; i < count; ++i, ++source, ++pdata)
            ::new (pdata) T(*source);
    }
};

template <int MinCapacity, int Granularity, bool NeverShrink> struct ArrayConstPolicy
{
    unsigned __int64 Capacity;
    unsigned __int64 GetCapacity() const { return Capacity; }
};

template <class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class SizePolicy> struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    void Append(const T other[], unsigned __int64 count);
};

template <>
void ArrayData<unsigned char, AllocatorLH<unsigned char, 327>, ArrayConstPolicy<0, 4, 1> >::Append(const unsigned char other[], unsigned __int64 count)
{
    if (count)
    {
        unsigned __int64 size = Size;
        ResizeNoConstruct(this, size + count);
        AllocatorLH<unsigned char, 327>::ConstructArray(Data + size, count, other);
    }
}

}
