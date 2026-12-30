#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>


struct BNetPlatformConstIter {
    const unsigned int* p;
    BNetPlatformConstIter() : p(0) {}
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BNetPlatformConstIter BSTArray_unsigned_int_BSTArrayHeapAllocator_begin() const;
    BNetPlatformConstIter BSTArray_unsigned_int_BSTArrayHeapAllocator_end() const;
    bool BSTArray_unsigned_int_BSTArrayHeapAllocator_SetSize(uint32_t newSize);

    BNetPlatformConstIter begin() const { return BSTArray_unsigned_int_BSTArrayHeapAllocator_begin(); }
    BNetPlatformConstIter end() const { return BSTArray_unsigned_int_BSTArrayHeapAllocator_end(); }

    T& operator[](uint32_t index)
    {
        return static_cast<T*>(Allocator::data)[index];
    }

    bool Reserve(uint32_t count)
    {
        if (Allocator::capacity < count)
        {
            return BSTArrayBase::SetAllocSize(
                BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, count, sizeof(T));
        }
        return true;
    }

    void PushBack(const T& item)
    {
        uint32_t idx = BSTArrayBase::AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu)
        {
            new (&(*this)[idx]) T(item);
        }
    }

    template <class U, class DestAlloc>
    bool CopyTo(BSTArray<U, DestAlloc>& arDestArray) const;
};

// src: PC_PDB_2019 0x1425cc170
template <>
template <>
bool BSTArray<unsigned int, BSTArrayHeapAllocator>::CopyTo<unsigned int, BSTArrayHeapAllocator>(
    BSTArray<unsigned int, BSTArrayHeapAllocator>& arDestArray) const
{
    struct Iter {
        const unsigned int* p;
        Iter(const unsigned int* ptr) : p(ptr) {}
        bool operator!=(const Iter& o) const { return p != o.p; }
        Iter& operator++() { ++p; return *this; }
        const unsigned int& operator*() const { return *p; }
    };

    if (arDestArray.size >= size)
    {
        uint32_t index = 0;
        BNetPlatformConstIter itObj = begin();
        BNetPlatformConstIter lastObj = end();
        for (Iter it(itObj.p), last(lastObj.p); it != last; ++it)
        {
            arDestArray[index] = *it;
            ++index;
        }
        arDestArray.BSTArray_unsigned_int_BSTArrayHeapAllocator_SetSize(size);
    }
    else
    {
        if (!arDestArray.Reserve(size))
            return false;

        uint32_t oldSize = arDestArray.size;
        uint32_t index = 0;
        BNetPlatformConstIter itObj = begin();
        BNetPlatformConstIter lastObj = end();
        for (Iter it(itObj.p), last(lastObj.p); it != last; ++it)
        {
            if (index < oldSize)
            {
                arDestArray[index] = *it;
                ++index;
            }
            else
            {
                arDestArray.PushBack(*it);
            }
        }
    }

    return true;
}
