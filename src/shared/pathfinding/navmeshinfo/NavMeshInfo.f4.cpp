// Functions of shared/pathfinding/navmeshinfo/NavMeshInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include <string.h>
#include <algorithm>
#include <intrin.h>
#include "BSTArray.h"
#include "BSPathingLocation.h"

// @f4 0x14074cd80  shared/pathfinding/navmeshinfo/NavMeshInfo.cpp:318
namespace ns_NavMeshInfo_RemoveDuplicateConnections {
// src: PDB 1.10.155 (base, IncRef and DecRef; a private copy of the flag-only header with the inline count changes)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release): the count is the object's reference-counted base, which a pointer to a
// const object also counts
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (BSTSmartPointer<T, RefCountPolicy>: one pointer)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    // src: reasoned (the conversion to a pointer to const, as IsEqual's parameter needs)
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefCountPolicy>& arspOther) : pPtr(arspOther.pPtr)
    {
        RefCountPolicy<T>::Acquire(arspOther.pPtr);
    }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apRhs)
    {
        T* apOldPtr = pPtr;
        if (apRhs != apOldPtr)
        {
            RefCountPolicy<T>::Acquire(apRhs);
            pPtr = apRhs;
            RefCountPolicy<T>::Release(apOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};


// src: RTTI and the shared map (BSPathingDoor's virtual table: all slots pure; names and signatures from PathingDoor's
// overrides in the map; slots 2, 4, 5 and 12 have no map name and slot 1 is folded with a non-virtual GetType)
class BSPathingDoor : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingDoor();
    virtual unsigned int GetType() = 0;
    virtual void GetNumericID() = 0;
    virtual void Save(void* apStream) = 0;
    virtual void Read() = 0;
    virtual void FixupNumericID() = 0;
    virtual bool IsOpen() const = 0;
    virtual bool IsClosed() const = 0;
    virtual bool IsOpening() const = 0;
    virtual bool IsClosing() const = 0;
    virtual bool GetThisSideDoorLoc(BSPathingLocation& arLocation) const = 0;
    virtual bool GetOtherSideDoorLoc(BSPathingLocation& arLocation) const = 0;
    virtual void GetThisSideHeading() = 0;
    virtual bool GetOtherSideHeading(float& arfHeading) const = 0;
    virtual float GetApproachDistance() const = 0;
    virtual float GetAdditionalPathingCost() const = 0;
    virtual bool GetOtherSideDoor(BSTSmartPointer<BSPathingDoor>& arspDoor) const = 0;
    virtual bool IsEqual(const BSTSmartPointer<const BSPathingDoor>& arspDoor) const = 0;
    virtual void PrintDebugText(char* apBuffer, int aiBufferSize) const = 0;
};

class BSNavmesh;
class BSCompressedNavmeshBounds;
class BSPathingCell;

// src: PC_PDB_2019 (BSNavmeshInfo, 96 bytes)
class BSNavmeshInfo
{
public:
    void PrintDebugText(char* apBuffer, unsigned int auiBufferSize) const;

    unsigned int NavMeshID;                                  // 00
    NiPoint3 ApproxLocation;                                 // 04
    BSTSmartPointer<BSPathingDoor>* pConnectedDoorsA;        // 10
    unsigned int* pAdjacentMeshesA;                          // 18
    BSTArray<unsigned int, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;   // 20
    unsigned short usConnectedDoorCount;                     // 38
    unsigned short usAdjacentMeshCount;                      // 3A
    float fPreferredPercent;                                 // 3C
    BSNavmesh* pNavMesh;                                     // 40
    BSCompressedNavmeshBounds* pBounds;                      // 48
    BSTSmartPointer<BSPathingCell> spCell;                   // 50
    unsigned short usPreferredStartIndex;                    // 58
    unsigned char uiFlags;                                   // 5A
};

// src: PC_PDB_2019 (NavMeshInfo)
class NavMeshInfo : public BSNavmeshInfo
{
public:
    bool RemoveDuplicateConnections();
};

// src: PC_PDB_2019 0x14074cd80
bool NavMeshInfo::RemoveDuplicateConnections()
{
    bool bAdjacentChanged = false;
    for (unsigned short i = 0; i < usAdjacentMeshCount; ++i)
    {
        const unsigned int uiMeshID = pAdjacentMeshesA[i];
        bool bFound = false;
        for (unsigned short j = 0; j < i && !bFound; ++j)
            bFound = pAdjacentMeshesA[j] == uiMeshID;
        if (bFound)
        {
            bAdjacentChanged = true;
            if (i < usAdjacentMeshCount - 1)
            {
                const unsigned short usBytes = (usAdjacentMeshCount - i - 1) * sizeof(unsigned int);
                // Q14: source as the element pointer plus one (an indexed &pAdjacentMeshesA[i + 1] adds the index first)
                memmove_s(pAdjacentMeshesA + i, usBytes, pAdjacentMeshesA + i + 1, usBytes);
            }
            // Q14: the freed slot is filled byte by byte (memset with a literal size stores an immediate instead of the
            // game's hoisted 0xCE pattern register)
            std::fill_n(reinterpret_cast<unsigned char*>(&pAdjacentMeshesA[usAdjacentMeshCount - 1]), sizeof(unsigned int),
                        static_cast<unsigned char>(0xCE));
            if (i < usPreferredStartIndex)
                --usPreferredStartIndex;
            --usAdjacentMeshCount;
            --i;
        }
    }

    bool bDoorsChanged = false;
    for (unsigned short i = 0; i < usConnectedDoorCount; ++i)
    {
        BSTSmartPointer<BSPathingDoor> spDoor(pConnectedDoorsA[i]);
        bool bFound = false;
        for (unsigned short j = 0; j < i && !bFound; ++j)
            bFound = pConnectedDoorsA[j]->IsEqual(spDoor);
        if (bFound)
        {
            bDoorsChanged = true;
            pConnectedDoorsA[i] = 0;
            if (i < usConnectedDoorCount - 1)
            {
                const unsigned short usBytes = (usConnectedDoorCount - i - 1) * sizeof(BSTSmartPointer<BSPathingDoor>);
                memmove_s(pConnectedDoorsA + i, usBytes, pConnectedDoorsA + i + 1, usBytes);
            }
            std::fill_n(reinterpret_cast<unsigned char*>(&pConnectedDoorsA[usConnectedDoorCount - 1]),
                        sizeof(BSTSmartPointer<BSPathingDoor>), static_cast<unsigned char>(0xCE));
            --usConnectedDoorCount;
            --i;
        }
    }

    if (bAdjacentChanged || bDoorsChanged)
    {
        char infoBuffer[260];
        PrintDebugText(infoBuffer, sizeof(infoBuffer));
        return true;
    }
    return false;
}
}   // namespace ns_NavMeshInfo_RemoveDuplicateConnections

// @f4 0x14074d5f0
namespace ns_BSTSmartPointer_vector_deleting_dtor {
// src: PC_PDB_2019 0x14074d5f0

extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
}

class MemoryManager {
public:
    static MemoryManager* GetSingleton() throw() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* apPtr, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

class BSPathingDoor {
public:
    virtual ~BSPathingDoor() throw();
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    static void Release(BSPathingDoor* apPtr) throw() {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() throw() {
        RefCount::Release(pPtr);
    }

    static void operator delete(void* apPtr) throw() {
        MemoryManager::GetSingleton()->Deallocate(apPtr, false);
    }

    static void operator delete[](void* apPtr) throw() {
        MemoryManager::GetSingleton()->Deallocate(apPtr, false);
    }

    T* pPtr;
};

template <int Dummy>
void DestroyPathingDoor(BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* apArray) {
    delete[] apArray;
}

template void DestroyPathingDoor<0>(BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>*);
}   // namespace ns_BSTSmartPointer_vector_deleting_dtor
