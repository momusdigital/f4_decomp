// Functions of bspathfinding/BSDynamicNavmesh in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPointer.h"

// @f4 0x1424da5d0  bspathfinding/BSDynamicNavmesh.cpp:1066
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// src: PC_PDB_2019 (NavMeshInfo, a counted object; element type assumed)
class NavMeshInfo : public NiRefObject
{
};


// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    void reset()
    {
        T* pOld = pObject;
        if (pOld)
        {
            pObject = 0;
            if (_InterlockedDecrement(&pOld->iRefCount) == 0)
            {
                delete pOld;
            }
        }
    }

    T* pObject;
};

// src: PC_PDB_2019 (NavMesh: its reference count at 0x30)
class NavMesh
{
public:
    virtual ~NavMesh();

    char cData08[0x28];
    long iRefCount;   // 0x30
};


// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apCurrent) : pCurrent(apCurrent) {}
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        iterator& operator++() { ++pCurrent; return *this; }
        T& operator*() const { return *pCurrent; }

        T* pCurrent;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    // Destroys every element.
    void Clear()
    {
        const uint32_t uiCount = size;
        T* pItem = static_cast<T*>(this->data);
        for (uint32_t i = 0; i < uiCount; ++i)
        {
            pItem->~T();
            ++pItem;
        }
    }

    // Destroys every element and frees the buffer.
    void clear()
    {
        if (this->data)
        {
            Clear();
            Allocator::Deallocate();
            size = 0;
        }
    }
};

namespace DynamicNavmesh
{
    // src: PC_PDB_2019 (DynamicNavmesh::BuildThread: the navmesh replacements at 0x50)
    class BuildThread
    {
    public:
        // src: PC_PDB_2019 (NavmeshReplacementRecord, 48 bytes; field names assumed)
        struct NavmeshReplacementRecord
        {
            void* pInfo;                                                     // 0x00
            BSTSmartPointer<NavMesh> spReplacement;                          // 0x08
            BSTSmartPointer<NavMesh> spOriginal;                             // 0x10
            BSTArray<NiPointer<NavMeshInfo>, BSTArrayHeapAllocator> InfosA;  // 0x18
        };

    private:
        void ResetAllNavmeshReplacements();

        char cData00[0x50];
        BSTArray<NavmeshReplacementRecord, BSTArrayHeapAllocator> CurrentNavmeshReplacementsA;   // 0x50
    };

    // Drops every replacement navmesh and the infos kept with it.
    // src: PC_PDB_2019 0x1424da5d0
    void BuildThread::ResetAllNavmeshReplacements()
    {
        ScopedMemoryContext kContext(0x4a);
        for (BSTArray<NavmeshReplacementRecord, BSTArrayHeapAllocator>::iterator it = CurrentNavmeshReplacementsA.begin(), itEnd = CurrentNavmeshReplacementsA.end(); it != itEnd; ++it)
        {
            NavmeshReplacementRecord& rRecord = *it;
            rRecord.spReplacement.reset();
            BSTArray<NiPointer<NavMeshInfo>, BSTArrayHeapAllocator>& rInfos = rRecord.InfosA;
            rInfos.clear();
        }
    }
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
