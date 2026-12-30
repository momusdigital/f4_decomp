// Functions of bsshader/visibility/BSPrecomputedVisibility in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1427af250  bsshader/visibility/BSPrecomputedVisibility.cpp:1303
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    void clear()
    {
        if (Allocator::data)
        {
            DestructItems(0, size);
            size = 0;
        }
    }

    // Removes the item, keeping the order of the rest.
    void RemoveAt(uint32_t auiIndex)
    {
        if (size == 1)
        {
            clear();
        }
        else
        {
            (*this)[auiIndex].~T();
            MoveItems(Allocator::data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }

private:
    void DestructItems(uint32_t auiStart, uint32_t auiCount);
};

namespace BSPrecomputedVisibility
{
    // src: PC_PDB_2019 (CellVisibilityData: reference counted, the count first; it owns a buffer at 0x08)
    class CellVisibilityData
    {
    public:
        // Frees the data once its last reference is gone.
        __forceinline void DeleteThis()
        {
            if (pBuffer)
            {
                MemoryManager::Instance().Deallocate(pBuffer, true);
                pBuffer = 0;
            }
            MemoryManager::Instance().Deallocate(this, false);
        }

        long iRefCount;   // 0x00
        void* pBuffer;    // 0x08
    };
}

// src: PC_PDB_2019 (BSTSmartPointer with the count in the object)
template <class T>
class BSTSmartPointer
{
public:
    __forceinline ~BSTSmartPointer()
    {
        T* const pDoomed = pObject;
        if (pDoomed && _InterlockedDecrement(&pDoomed->iRefCount) == 0)
            pDoomed->DeleteThis();
    }

    T* pObject;
};

namespace BSPrecomputedVisibility
{
    // src: PC_PDB_2019 (CellVisibilityDataRecord)
    struct CellVisibilityDataRecord
    {
        __forceinline ~CellVisibilityDataRecord() {}

        BSTSmartPointer<CellVisibilityData> spData;   // 0x00
        unsigned int uiCellID;                        // 0x08
    };

    // src: PC_PDB_2019 (MultiCellVisibilityData)
    class MultiCellVisibilityData
    {
    public:
        void RemoveCellVisibilityData(unsigned int auiCellID);

        char cData00[0x70];
        BSTArray<CellVisibilityDataRecord> kCells;   // 0x70
        char cData88[0x105 - 0x88];
        bool bCellsChanged;                          // 0x105
    };

    // Drops the cell's visibility data, if it has some, and notes that the cells changed.
    // src: PC_PDB_2019 0x1427af250
    void MultiCellVisibilityData::RemoveCellVisibilityData(unsigned int aCellID)
    {
        unsigned int uiIndex = static_cast<unsigned int>(-1);
        const unsigned int uiCount = kCells.size;
        for (unsigned int i = 0; i < uiCount; ++i)
        {
            if (kCells[i].uiCellID == aCellID)
            {
                uiIndex = i;
                break;
            }
        }
        if (uiIndex != static_cast<unsigned int>(-1))
        {
            kCells.RemoveAt(uiIndex);
            bCellsChanged = true;
        }
    }
}
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
