#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// src: PC_PDB_2019 0x14160a5b0
// BSAnimation/BSAnimationGraphManager.cpp

// src: PC_PDB_2019
class BSFixedString
{
public:
    ~BSFixedString() throw();

    void* pData;
};

// src: PC_PDB_2019
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};


// BSTArrayBase::SetAllocSize  src: PC_PDB_2019
bool BSTArrayBase_SetAllocSize(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCapacity, uint32_t auiNewCapacity, uint32_t auiItemSize) throw();

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced to what MoveTo uses)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef T* iterator;

    iterator begin() { return size == 0 ? 0 : (T*)this->data; }
    iterator end() { return size == 0 ? 0 : (T*)this->data + size; }

    void Reserve(uint32_t auiCount)
    {
        if (auiCount > this->capacity)
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            BSTArrayBase_SetAllocSize(this, functor, this->capacity, auiCount, sizeof(T));
        }
    }

    void Clear()
    {
        T* pItems = (T*)this->data;
        if (pItems)
        {
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            size = 0;
        }
    }

    uint32_t Add(const T& arItem) throw();
};

// src: PC_PDB_2019
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace
{
    template <class SOURCE, class DEST>
    void MoveTo(SOURCE& arSource, DEST& arDest)
    {
        arDest.Reserve(arSource.size + arDest.size);
        for (typename SOURCE::iterator it = arSource.begin(), itEnd = arSource.end(); it != itEnd; ++it)
            arDest.Add(*it);
        arSource.Clear();
    }

    template void MoveTo<BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>, BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > >(
        BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>& arSource,
        BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >& arDest);
}
