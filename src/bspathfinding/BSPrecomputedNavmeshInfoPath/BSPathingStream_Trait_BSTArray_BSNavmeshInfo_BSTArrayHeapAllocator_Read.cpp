#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "shared/BSPathingStreamRead.h"

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x142517900 (function name, parameter names)
// src: PDB 1.10.155 (class, member and layout of the stand-in types)

class BSNavmeshInfo;

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, operator[] and Clear)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

namespace BSPathingStream
{
    // src: PDB 1.10.155 (struct Trait, the inner array type's Read)
    template <class T>
    struct Trait;

    // src: PDB 1.10.155 (the inner array type's Trait: its Read)
    template <>
    struct Trait<BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator> >
    {
        static bool Read(BSPathingStreamRead& arStream, BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>& arVal);
    };

    // src: PC_PDB_2019 0x142517900
    template <>
    struct Trait<BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>*>
    {
        static bool Read(BSPathingStreamRead& arStream, BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>*& arVal);
    };
}

// src: PC_PDB_2019 0x142517900 (function name, parameter names)
bool BSPathingStream::Trait<BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>*>::Read(
    BSPathingStreamRead& arStream, BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>*& arVal)
{
    arVal = new BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>;
    BSPathingStream::Trait<BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator> >::Read(arStream, *arVal);

    if (arVal->size == 0)
    {
        delete arVal;
        arVal = 0;
    }
    else
    {
        bool bValid = true;  // Q14: the valid flag in the loop's exit test, kept for the bytes (the PDB lists no such local; a break in the loop, or the index tested after it, makes the target DIFFER)
        for (unsigned int uiIndex = 0; bValid && uiIndex < arVal->size; ++uiIndex)
            bValid = (*arVal)[uiIndex] != 0;

        if (!bValid)
        {
            delete arVal;
            arVal = 0;
        }
    }
    return true;
}
