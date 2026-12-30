#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <float.h>
#include <intrin.h>
#include <new>
#include "shared/BSTArrayIterator.h"
#include "shared/TESChildCell.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "types/TESFullName.h"
#include "types/INTERIOR_DATA.h"
#include "types/TESObjectLAND.h"
#include "types/BSPathingCell.h"

class TESWorldSpace;
class BSNavmeshInfo;

// Reference counting of the pointee itself.  src: PC_PDB_2019 (class key)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject)
    {
        apObject->IncRef();
    }
};

// A reference-counting pointer.  src: PC_PDB_2019 (class key)
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(nullptr) {}
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (apObject)
            RefCount::Acquire(apObject);
    }
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pObject(aRhs.pObject)
    {
        if (T* object = aRhs.pObject)
            RefCount::Acquire(object);
    }
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && object->DecRef() == 0)
            delete object;
    }
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};


// A dynamic array.  src: RTTI (class key)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    explicit BSTArray(uint32_t auiInitialReserve) { InitialReserve(auiInitialReserve); }
    ~BSTArray()
    {
        if (Allocator::QBuffer()) {
            Allocator::Deallocate();
            size = 0;
        }
    }

    T* GetData() { return static_cast<T*>(Allocator::QBuffer()); }
    T& operator[](uint32_t auiIndex) { return GetData()[auiIndex]; }
    uint32_t QSize() const { return size; }

    uint32_t Add(const T& aItem)
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            new (&GetData()[uiIndex]) T(aItem);
        return uiIndex;
    }
    uint32_t Add(T&& aItem)
    {
        uint32_t uiIndex = AddUninitialized();
        new (&GetData()[uiIndex]) T(static_cast<T&&>(aItem));
        return uiIndex;
    }
    template <class U>
    uint32_t Add(U aItem);

    uint32_t GetIndex(const T& aItem)
    {
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiIndex == 0xFFFFFFFF; ++i) {
            if (GetData()[i] == aItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size ? GetData() : nullptr); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size ? GetData() + size : nullptr); }

private:
    uint32_t AddUninitialized() { return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T)); }
    bool InitialReserve(uint32_t auiCount) { return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiCount, sizeof(T)); }
};

// A dynamic array on the thread's scrap heap.  src: PC_PDB_2019 (class key)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
    explicit BSScrapArray(uint32_t auiInitialReserve) : BSTArray<T, BSScrapArrayAllocator>(auiInitialReserve) {}
};


// A navigation mesh, reference counted.  src: PC_PDB_2019 (class key, GetBounds)
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }
    bool GetBounds(NiPoint3& arMin, NiPoint3& arMax) const;

    volatile long uiRefCount;   // 0x08
};


// The navmesh form.  src: PC_PDB_2019 (class key, bases)
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
};



extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

// The navmeshes of a cell, read under one shared lock.  src: PC_PDB_2019 (class key)
class NavMeshArray : public BSTArray<BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> > {
public:
    // The navmesh at the index, or none.  src: PC_PDB_2019 (kept copy 0x1403db070, same code)
    BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> GetNavMeshByIndex(uint32_t auiIndex)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(NavMeshArray_ArrayAccessLock);
        if (auiIndex >= size)
            return BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>();
        return (*this)[auiIndex];
    }
    // Q14: the same lookup with the result built from the raw pointer, as the game's second lookup in the cells loop is
    // (the parameter of the pointer constructor gives its register); the first lookup uses the copy above
    BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> GetNavMeshPtrByIndex(uint32_t auiIndex)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(NavMeshArray_ArrayAccessLock);
        if (auiIndex >= size)
            return BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>();
        return (*this)[auiIndex].get();
    }
};

// src: PC_PDB_2019 (layout)
class ExtraDataList;
class TESObjectCELL : public TESForm, public TESFullName {
public:
    TESWorldSpace* GetWorldSpace() const;
    void GetDataXandY(int& ariX, int& ariY) const;
    NavMeshArray* GetNavMeshArray();
    bool IsInterior() const { return (sCellFlags & 1) != 0; }

    uint64_t GrassCreateLock;   // 0x30
    uint64_t GrassTaskLock;   // 0x38
    unsigned short sCellFlags;   // 0x40
    unsigned short sCellGameFlags;   // 0x42
    unsigned char cCellState;   // 0x44
    bool bAutoWaterLoaded;   // 0x45
    bool bCellDetached;   // 0x46
    ExtraDataList* spExtraList;   // 0x48
    INTERIOR_DATA* pCellData;   // 0x50
    TESObjectLAND* pCellLand;   // 0x58
    float fWaterHeight;   // 0x60
    NavMeshArray* pNavMeshes;   // 0x68
    BSTArray<void*> ReferencesA;   // 0x70
    void* spAutoWater;   // 0x88
    void* unresolved_90;
    void* unresolved_98;
    void* unresolved_a0;
    void* unresolved_a8;
    void* unresolved_b0;
    void* unresolved_b8;
    uint64_t kSpinLock;   // 0xc0
    TESWorldSpace* pWorldSpace;   // 0xc8
};

// src: PC_PDB_2019 (class key, GetCellFromKey)
class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromKey(uint32_t auiKey) const;
    // The cell at the grid coordinates.
    TESObjectCELL* GetCellFromCoordinates(int16_t asX, int16_t asY) const { return GetCellFromKey((asX << 16) | static_cast<uint16_t>(asY)); }
};


// src: PC_PDB_2019 (class key, GetCell)
class PathingCell : public BSPathingCell {
public:
    TESObjectCELL* GetCell() const;
};

class BSNavmeshInfo;

// src: PC_PDB_2019 (layout, members)
class BSPathingLocation {
public:
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;
    bool ResolveNavMeshInfo();
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspNavMesh) const;

    NiPoint3 Location;   // 0x00
    const BSNavmeshInfo* pNavMesh;   // 0x10
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;   // 0x18
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;   // 0x20
    unsigned short usTriangle;   // 0x28
    unsigned char uiFlags;   // 0x2a
    unsigned char uiClientData;   // 0x2b
};

// The navmesh info: the links to other navmeshes.  src: PC_PDB_2019 (class key, GetNavMesh); field names reasoned
class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspNavMesh) const;

    // The id of the navmesh the link leads to, or 0.
    uint32_t GetLinkedNavmeshID(uint16_t ausLink) const
    {
        uint32_t uiID = 0;
        if (ausLink < usConnectionCount) {
            if (pConnections)
                uiID = pConnections[ausLink];
        } else {
            uint16_t usOverlap = ausLink - usConnectionCount;
            if (usOverlap < Overlaps.size)
                uiID = static_cast<const uint32_t*>(Overlaps.QBuffer())[usOverlap];
        }
        return uiID;
    }
    uint16_t GetLinkCount() const { return usConnectionCount + static_cast<uint16_t>(Overlaps.size); }

    uint32_t uiNavmeshID;   // 0x00
    uint32_t unresolved_04;
    void* unresolved_08;
    void* unresolved_10;
    const uint32_t* pConnections;   // 0x18
    BSTArray<uint32_t> Overlaps;   // 0x20
    uint16_t unresolved_38;
    uint16_t usConnectionCount;   // 0x3a
};

// The map of every navmesh info.  src: PC_PDB_2019 (class key); slot names reasoned
class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(uint32_t auiID) = 0;
    virtual BSNavmeshInfo* GetNavmeshInfo(uint32_t auiID) = 0;
};

// src: PC_PDB_2019 (class key, DoAABBsOverlap)
class BSPathing {
public:
    bool DoAABBsOverlap(const NiPoint3& arMin1, const NiPoint3& arMax1, const NiPoint3& arMin2, const NiPoint3& arMax2) const;
};

extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

// BSTSingletonExplicit<BSNavmeshInfoMap>::QInstance
inline BSNavmeshInfoMap* GetNavmeshInfoMap()
{
    return BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
}
extern float CELL_WIDTH_FLOAT;

// BSNavmesh::QNavmeshInfo
const BSNavmeshInfo* BSNavmesh_QNavmeshInfo(const BSNavmesh* apNavmesh);
// the navmesh's parent cell
const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& BSNavmesh_QParentCell(const BSNavmesh* apNavmesh);

namespace {

// src: PC_PDB_2019 0x14076ed30 (the BSTArray instance of 0x14076e5b0)
template <class T>
bool FindNavmeshesForLocation(BSPathingLocation& aLocation, float afRadius, T& arRetNavMeshes, bool abConnected)
{
    // Q14: a named reference to the location, declared before the cell lookup, gives the game's frame (spill and save slots)
    const NiPoint3& rLocation = aLocation.Location;
    TESObjectCELL* pCell = static_cast<const PathingCell*>(aLocation.GetCell().get())->GetCell();
    bool bResult = pCell != nullptr;
    if (bResult) {
        NiPoint3 searchAABBMin;
        searchAABBMin.x = rLocation.x - afRadius;
        searchAABBMin.y = rLocation.y - afRadius;
        searchAABBMin.z = -FLT_MAX;
        NiPoint3 searchAABBMax;
        searchAABBMax.x = rLocation.x + afRadius;
        searchAABBMax.y = rLocation.y + afRadius;
        searchAABBMax.z = FLT_MAX;

        bool bFound;
        if (!abConnected) {
            BSScrapArray<TESObjectCELL*> cells(25);
            if (!pCell->IsInterior()) {
                int icellx;
                int icelly;
                pCell->GetDataXandY(icellx, icelly);
                for (int x = icellx - 1; x < icellx + 2; ++x) {
                    for (int y = icelly - 1; y < icelly + 2; ++y) {
                        NiPoint3 cellmin;
                        cellmin.x = static_cast<float>(x << 12);
                        cellmin.y = static_cast<float>(y << 12);
                        cellmin.z = -FLT_MAX;
                        NiPoint3 cellmax;
                        cellmax.x = CELL_WIDTH_FLOAT + cellmin.x;
                        cellmax.y = CELL_WIDTH_FLOAT + cellmin.y;
                        cellmax.z = FLT_MAX;
                        if (BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->DoAABBsOverlap(cellmin, cellmax, searchAABBMin, searchAABBMax))
                            cells.Add(pCell->GetWorldSpace()->GetCellFromCoordinates(static_cast<int16_t>(x), static_cast<int16_t>(y)));
                    }
                }
            } else {
                cells.Add(static_cast<const PathingCell*>(aLocation.GetCell().get())->GetCell());
            }

            bFound = cells.QSize() != 0;
            if (bFound) {
                for (uint32_t i = 0; i < cells.QSize(); ++i) {
                    TESObjectCELL* pNavCell = cells[i];
                    if (pNavCell && pNavCell->GetNavMeshArray()) {
                        for (uint32_t j = 0; j < pNavCell->GetNavMeshArray()->QSize(); ++j) {
                            if (!pNavCell->GetNavMeshArray()->GetNavMeshByIndex(j)->IsDeleted())
                                arRetNavMeshes.Add(pNavCell->GetNavMeshArray()->GetNavMeshPtrByIndex(j));
                        }
                    }
                }
            }
        } else {
            BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spmesh;
            bFound = aLocation.ResolveNavMeshInfo() && aLocation.GetNavMesh(spmesh) && BSNavmesh_QNavmeshInfo(spmesh.get())
                && arRetNavMeshes.Add(spmesh) != 0xFFFFFFFF;
        }

        bResult = bFound && arRetNavMeshes.QSize() != 0;
        if (bResult) {
            BSTArrayIterator<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > end = arRetNavMeshes.end();
            // Q14: a one-element array keeps the iterator in memory, where the game keeps it
            BSTArrayIterator<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > it[1] = { arRetNavMeshes.begin() };
            for (; it[0] != end; ++it[0]) {
                BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spmesh(*it[0]);
                uint32_t uiLinks = BSNavmesh_QNavmeshInfo(spmesh.get())->GetLinkCount();
                for (uint16_t k = 0; k < uiLinks; ++k) {
                    BSNavmeshInfoMap* pInfoMap = GetNavmeshInfoMap();
                    BSNavmeshInfo* pOtherInfo = pInfoMap->GetNavmeshInfo(BSNavmesh_QNavmeshInfo(spmesh.get())->GetLinkedNavmeshID(k));
                    if (pOtherInfo) {
                        BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spotherMesh;
                        if (pOtherInfo->GetNavMesh(spotherMesh) && arRetNavMeshes.GetIndex(spotherMesh) == 0xFFFFFFFF) {
                            TESObjectCELL* pOtherCell = static_cast<const PathingCell*>(BSNavmesh_QParentCell(spotherMesh.get()).get())->GetCell();
                            if (pOtherCell) {
                                if ((pCell->IsInterior() && pOtherCell == pCell)
                                    || (!pCell->IsInterior() && pCell->GetWorldSpace() == (pOtherCell->IsInterior() ? nullptr : pOtherCell->pWorldSpace))) {
                                    NiPoint3 boundsMin;
                                    NiPoint3 boundsMax;
                                    if (spotherMesh->GetBounds(boundsMin, boundsMax)
                                        && BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->DoAABBsOverlap(boundsMin, boundsMax, searchAABBMin, searchAABBMax))
                                        arRetNavMeshes.Add(spotherMesh);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return bResult;
}

template bool FindNavmeshesForLocation<BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> >(
    BSPathingLocation& aLocation, float afRadius, BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>& arRetNavMeshes,
    bool abConnected);

}
