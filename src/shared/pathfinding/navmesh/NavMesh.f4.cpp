// Functions of shared/pathfinding/navmesh/NavMesh in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include "BSExtraData.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "Setting.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSTIteratorBase.h"
#include "shared/FormFactoryBase.h"
#include "shared/TESChildCell.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "shared/HandleManager.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BSTArrayIterator.h"
#include "types/BSNavmesh.h"
#include "types/BSPathingDoor.h"
#include "types/BSPathingCell.h"
#include "types/BSCompressedNavmeshBounds.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSNavmeshVertex.h"
#include "types/BSNavmeshTriangle.h"

// @f4 0x14073e2b0  shared/pathfinding/navmesh/NavMesh.cpp:513
namespace ns_NavMesh_DeleteDoorPortalFromArray {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned index) { return static_cast<T*>(data)[index]; }
    void RemoveFast(unsigned index, unsigned count);
};

template <class T> class NiPointer;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H { public: NiPointer<T> get() const; };

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};


class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};


class ExtraNavMeshPortal : public BSExtraData
{
public:
    unsigned navMeshID; // inferred from comparison with iFormID
};

class ExtraDataList
{
public:
    void RemoveExtra(BSExtraData*, bool);
};

namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
struct OBJ_REFR
{
    NiPoint3A rotation, position; // inferred transform fields
    class TESBoundObject* baseObject;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer { public: T* pPtr; };

class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<struct BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<struct BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    BSExtraData* GetExtraData(unsigned char) const;
    class TESObjectCELL* pParentCell;
    OBJ_REFR data;
    struct LOADED_REF_DATA* pLoadedData;
    class BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
};

struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

template <class T, class H>
NiPointer<T> BSPointerHandle<T, H>::get() const
{
    NiPointer<T> result;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, result);
    return result;
}

class PathingDoor { public: BSPointerHandle<TESObjectREFR> QDoor() const; };
struct BSNavmeshTriangleDoorPortal
{
    PathingDoor* door; // names inferred from QDoor and GetDoorPortalArrayIndex
    unsigned short triangle;
};
struct BSNavmeshTriangle
{
    unsigned short vertices[3], edges[3]; // triangle corner and edge indices
    float uiUnknown0C; // meaning unknown
    unsigned flags;
    unsigned char uiUnknown14; // meaning unknown
};
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    int GetDoorPortalArrayIndex(unsigned short) const;
    BSTArray<struct BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    BSTArray<struct BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
    BSTArray<BSNavmeshTriangleDoorPortal> DoorPortals;
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
public:
    void DeleteDoorPortalFromArray(unsigned int aiIndex);
};

// src: PC_PDB_2019 0x14073e2b0
void NavMesh::DeleteDoorPortalFromArray(unsigned int aiIndex)
{
    if (aiIndex >= DoorPortals.size)
        return;

    BSNavmeshTriangleDoorPortal* portal = &DoorPortals[aiIndex];
    unsigned short triangle = 0xffff;
    if (portal && portal->door) {
        triangle = portal->triangle;
        NiPointer<TESObjectREFR> spdoor = portal->door->QDoor().get();
        if (spdoor) {
            ExtraNavMeshPortal* extra = static_cast<ExtraNavMeshPortal*>(spdoor->GetExtraData(0x57));
            if (extra && extra->navMeshID == iFormID)
                spdoor->spExtraList.pPtr->RemoveExtra(extra, true);
        }
    }

    DoorPortals.RemoveFast(aiIndex, 1);
    if (triangle != 0xffff && GetDoorPortalArrayIndex(triangle) == -1)
        Triangles[triangle].flags &= ~0x400u;
}
}   // namespace ns_NavMesh_DeleteDoorPortalFromArray

// @f4 0x14073e3f0  shared/pathfinding/navmesh/NavMesh.cpp:3028
namespace ns_NavMesh_UpdateNavMeshInfo {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class NavMesh;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T>
class BSIntrusivePointer {
    T* pointer;
};

class BSNavmeshInfo {
    unsigned int formID;
    NiPoint3 center;
    BSIntrusivePointer<BSPathingDoor>* doors;
    unsigned int* adjacentMeshIDs;
    BSTArray<unsigned int> adjacentDynamicMeshIDs;
    unsigned short doorCount;
    unsigned short adjacentMeshCount;
    float preferredTriangleRatio;
    BSNavmesh* mesh;
    BSCompressedNavmeshBounds* bounds;
    BSIntrusivePointer<BSPathingCell> cell;
    unsigned short nonPreferredAdjacentMeshCount;
    unsigned char flags;

public:
    bool IsIsolated() const
    {
        return doorCount == 0 && static_cast<unsigned short>(adjacentMeshCount + adjacentDynamicMeshIDs.size) == 0;
    }
};

class NavMeshInfo : public BSNavmeshInfo {
public:
    NavMeshInfo();
    void CreateFromNavMesh(const NavMesh& mesh);
    void SetNavMesh(NavMesh* mesh);
};

class NavMeshInfoMap {
public:
    void AddNavMeshInfo(NavMeshInfo* info);
};

class TES {
public:
    NavMeshInfoMap* GetNavMeshInfoMap();
};

extern TES* tes_2;

class NavMesh {
    unsigned char meshState[0x210];
    NavMeshInfo* meshInfo;

public:
    bool UpdateNavMeshInfo();
};

// src: PC_PDB_2019 0x14073e3f0
bool NavMesh::UpdateNavMeshInfo()
{
    if (!meshInfo) {
        void* storage = MemoryManager::GetSingleton()->Allocate(sizeof(NavMeshInfo), 0, false);
        NavMeshInfo* info = storage ? new (storage) NavMeshInfo : nullptr;
        info->CreateFromNavMesh(*this);
        info->SetNavMesh(this);
        tes_2->GetNavMeshInfoMap()->AddNavMeshInfo(info);
        meshInfo = info;
    } else {
        meshInfo->CreateFromNavMesh(*this);
    }
    return !meshInfo->IsIsolated();
}
}   // namespace ns_NavMesh_UpdateNavMeshInfo

// @f4 0x14073e620  shared/pathfinding/navmesh/NavMesh.cpp:3192
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_NavMesh_GetOverlappedNavmeshes {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static null-testing Acquire/Release; the copy constructor acquires through its argument)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
    }
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
    {
        RefManager<T>::Acquire(arRHS.pPtr);
    }
    ~BSTSmartPointer()
    {
        RefManager<T>::Release(pPtr);
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};


class NavMesh;
class TESObjectCELL;
extern BSReadWriteLock NavMeshArray_ArrayAccessLock;   // the lock NavMeshArray::GetNavMeshByIndex takes

class NavMeshArray : public BSTArray<BSTSmartPointer<NavMesh>, BSTArrayHeapAllocator>
{
public:
    // src: PC_PDB_2019 0x1403db070
    BSTSmartPointer<NavMesh> GetNavMeshByIndex(unsigned int auiIndex)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(NavMeshArray_ArrayAccessLock);
        if (auiIndex >= size)
            return BSTSmartPointer<NavMesh>();
        return static_cast<BSTSmartPointer<NavMesh>*>(data)[auiIndex];
    }
};



template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T uiUnknown00[N];  // meaning unknown
        Page* uiUnknown100;  // meaning unknown
    };

    struct Iterator
    {
        Iterator(T* apEntry, Page* apPage) : uiUnknown00(apEntry), uiUnknown08(apPage) {}

        T& operator*() const { return *uiUnknown00; }
        bool operator!=(const Iterator& arOther) const { return uiUnknown00 != arOther.uiUnknown00; }
        Iterator& operator++()
        {
            ++uiUnknown00;
            if (uiUnknown00 >= uiUnknown08->uiUnknown00 + N) {
                uiUnknown08 = uiUnknown08->uiUnknown100;
                if (uiUnknown08)
                    uiUnknown00 = uiUnknown08->uiUnknown00;
            }
            return *this;
        }

        T* uiUnknown00;  // meaning unknown
        Page* uiUnknown08;  // meaning unknown
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

    // src: PC_PDB_2019 0x141db8310
    Iterator Begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? End() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }
    // src: PC_PDB_2019 0x1400ee520
    Iterator End() const
    {
        T* pEntry = reinterpret_cast<T*>(pCurrAddPos);
        if (pCurr && pEntry >= pCurr->uiUnknown00 + N && pCurr->uiUnknown100)
            pEntry = pCurr->uiUnknown100->uiUnknown00;
        return Iterator(pEntry, 0);
    }

    // src: PC_PDB_2019 0x1417197c0
    unsigned int Add(const T& arItem)
    {
        void* pItem = Reserve();
        if (pItem)
            new (pItem) T(arItem);
        return Size - 1;
    }

private:
    void* Reserve();

public:
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

class TESObjectCELL
{
public:
    static void GetOverlappedCells(const NiPoint3& arBoundsMin, const NiPoint3& arBoundsMax,
                                  BSTObjectArena<TESObjectCELL*, BSTObjectArenaScrapAlloc, 32>& arOUTCellsA);
    NavMeshArray* GetNavMeshArray();
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
public:
    static void GetOverlappedNavmeshes(const NiPoint3& arBoundsMin, const NiPoint3& arBoundsMax,
                                       BSTObjectArena<BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>& arOUTOverlappingNavmeshesA);
};

// src: PC_PDB_2019 0x14073e620
void NavMesh::GetOverlappedNavmeshes(const NiPoint3& arBoundsMin, const NiPoint3& arBoundsMax,
                                     BSTObjectArena<BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>& arOUTOverlappingNavmeshesA)
{
    BSTObjectArena<TESObjectCELL*, BSTObjectArenaScrapAlloc, 32> overlappingCellsA;
    TESObjectCELL::GetOverlappedCells(arBoundsMin, arBoundsMax, overlappingCellsA);

    NiPoint3 objAABB[2];
    objAABB[0] = arBoundsMin;
    objAABB[1] = arBoundsMax;

    for (auto it = overlappingCellsA.Begin(), itEnd = overlappingCellsA.End(); it != itEnd; ++it) {
        NavMeshArray* pNavMeshArray = (*it)->GetNavMeshArray();
        if (pNavMeshArray) {
            unsigned int uiCount = pNavMeshArray->size;
            for (unsigned int i = 0; i < uiCount; ++i) {
                BSTSmartPointer<NavMesh> spNavmesh = pNavMeshArray->GetNavMeshByIndex(i);
                bool bDisabled = (spNavmesh->iFormFlags & 0x800) != 0;
                bool bDeleted = (spNavmesh->iFormFlags & 0x20) != 0;
                if (!bDisabled && !bDeleted) {
                    NiPoint3 navmeshMin;
                    NiPoint3 navmeshMax;
                    if (spNavmesh->GetBounds(navmeshMin, navmeshMax)
                        && !(objAABB[0].x > navmeshMax.x) && objAABB[1].x >= navmeshMin.x
                        && !(objAABB[0].y > navmeshMax.y) && objAABB[1].y >= navmeshMin.y
                        && !(objAABB[0].z > navmeshMax.z) && objAABB[1].z >= navmeshMin.z)
                        arOUTOverlappingNavmeshesA.Add(spNavmesh);
                }
            }
        }
    }
}
}   // namespace ns_NavMesh_GetOverlappedNavmeshes
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x14073ee00  shared/pathfinding/navmesh/NavMesh.cpp:1520
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_NavMesh_FixPortalsFromTriangleRemoval {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};




struct BSNavmeshTriangleEdgePortal
{
    uint32_t NavMeshID;
    uint16_t sTriangle;
    uint8_t cEdgeIndex;
};

struct BSNavmeshEdgeExtraInfo
{
    uint32_t eType;                     // EDGE_EXTRA_INFO_TYPE
    BSNavmeshTriangleEdgePortal Portal;
};

class BSNavmeshInfo;

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavMeshID() const;  // src: reasoned (returns the form ID)

    BSNavmeshInfo* QNavmeshInfo();     // QNavmeshInfo, not bound in the symbol map
    void DeleteExtraEdgeInfo(uint16_t asIndex);

    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
};

class BSNavmeshInfo
{
public:
    uint8_t unk00[0x18];                // not used here
    uint32_t* pDoorNavmeshIDs;          // src: reasoned
    BSTArray<uint32_t> ConnectedNavmeshIDs;   // src: reasoned
    uint16_t usConnectedDoorCount;
    uint16_t sDoorCount;                // src: reasoned
};

class BSNavmeshInfoMap
{
public:
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(uint32_t auiNavMeshID);
    virtual BSNavmeshInfo* GetNavMeshInfo(uint32_t auiNavMeshID);      // src: reasoned
    virtual void GetAllNavMeshInfo();
    virtual void GetConnectedNavmeshInfos(BSNavmeshInfo* apInfo, BSTArray<BSNavmeshInfo*>& arInfos);   // src: reasoned
};

extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;   // BSNavmeshInfoMap::pInstanceS

class NavMeshInfoMap
{
public:
    uint8_t unk00[0x20];                // TESForm part, not used here
    BSNavmeshInfoMap InfoMap;
};

class TES
{
public:
    NavMeshInfoMap* GetNavMeshInfoMap();
};

extern TES* tes_2;

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
public:
    static void FixPortalsFromTriangleRemoval(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& apNavmesh, unsigned short aTriIndex);
};

// src: PC_PDB_2019 0x14073ee00
void NavMesh::FixPortalsFromTriangleRemoval(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& apNavmesh, unsigned short aTriIndex)
{
    if (!apNavmesh->QNavmeshInfo())
        return;

    BSTArray<BSNavmeshInfo*> connectedInfos;
    tes_2->GetNavMeshInfoMap()->InfoMap.GetConnectedNavmeshInfos(apNavmesh->QNavmeshInfo(), connectedInfos);

    for (uint16_t i = 0; i < apNavmesh->ExtraEdgeInfo.size; ++i) {
        BSNavmeshEdgeExtraInfo& edge = apNavmesh->ExtraEdgeInfo[i];
        if (edge.Portal.NavMeshID == apNavmesh->GetNavMeshID() && edge.Portal.sTriangle != 0xFFFF) {
            if (aTriIndex == edge.Portal.sTriangle) {
                apNavmesh->DeleteExtraEdgeInfo(i);
                --i;
            } else if (edge.Portal.sTriangle >= apNavmesh->Triangles.size) {
                edge.Portal.sTriangle = aTriIndex;
            }
        }
    }

    for (uint32_t i = 0; i < connectedInfos.size; ++i) {
        BSNavmeshInfo* pInfo = connectedInfos[i];
        for (uint16_t j = 0; j < (uint16_t)(pInfo->ConnectedNavmeshIDs.size + pInfo->sDoorCount); ++j) {
            BSNavmeshInfoMap* pInfoMap = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
            uint32_t uiID = 0;
            if (j < pInfo->sDoorCount) {
                if (pInfo->pDoorNavmeshIDs)
                    uiID = pInfo->pDoorNavmeshIDs[j];
            } else {
                uint16_t k = j - pInfo->sDoorCount;
                if (k < pInfo->ConnectedNavmeshIDs.size)
                    uiID = pInfo->ConnectedNavmeshIDs[k];
            }
            BSNavmeshInfo* pOtherInfo = pInfoMap->GetNavMeshInfo(uiID);
            if (pOtherInfo && pOtherInfo == apNavmesh->QNavmeshInfo()) {
                // the game never loads the connected navmesh here: it reads through a null pointer
                NavMesh* pOther = 0;
                for (uint16_t e = 0; e < pOther->ExtraEdgeInfo.size; ++e) {
                    BSNavmeshEdgeExtraInfo& edge = pOther->ExtraEdgeInfo[e];
                    if (edge.Portal.NavMeshID == apNavmesh->GetNavMeshID() && edge.Portal.sTriangle != 0xFFFF) {
                        if (aTriIndex == edge.Portal.sTriangle) {
                            pOther->DeleteExtraEdgeInfo(e);
                            --e;
                        } else if (edge.Portal.sTriangle >= apNavmesh->Triangles.size) {
                            edge.Portal.sTriangle = aTriIndex;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_NavMesh_FixPortalsFromTriangleRemoval
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140744120  bscore/BSTArray.h:676
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_ForEach_Transformer {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class NiMatrix3 {
public:
    float entry[3][4];
    static void TransformVertices(const NiMatrix3&, const NiPoint3&, unsigned, const NiPoint3*, NiPoint3*);
};
class NiTransform { public: NiMatrix3 rotate; NiPoint3 translate; float scale; };
struct BSNavmeshVertex { NiPoint3 location; };
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
template <class T, class Allocator> class BSTArray;


template <> class BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<BSNavmeshVertex> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : (BSNavmeshVertex*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (BSNavmeshVertex*)data + size); }
    template <class F> BSContainer::ForEachResult ForEach(F& functor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

namespace {
struct Transformer {
    const NiTransform& kTransform;
    BSContainer::ForEachResult operator()(BSNavmeshVertex& arVertex)
    {
        NiPoint3 kScaled(arVertex.location.x, arVertex.location.y, arVertex.location.z); kScaled *= kTransform.scale;
        NiMatrix3::TransformVertices(kTransform.rotate, kTransform.translate, 1, &kScaled, &arVertex.location);
        return BSContainer::kContinue;
    }
};
}

// src: PC_PDB_2019 0x140744120
template BSContainer::ForEachResult BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::ForEach<Transformer>(Transformer&);
}   // namespace ns_BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_ForEach_Transformer
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142a64720  shared/pathfinding/navmesh/NavMesh.cpp:40
namespace ns_init_bFixPortalEdgeindices {
// src: PC_PDB_2019 0x142a64720: bFixPortalEdgeindices. One definition, two functions: its dynamic initializer 0x142a64720 and its atexit
// destructor 0x142bbd880.
SettingT<INISettingCollection> bFixPortalEdgeindices("bFixPortalEdgeindices:NavMeshGeneration", false);
}   // namespace ns_init_bFixPortalEdgeindices

// @f4 0x142bbd880
// src: PC_PDB_2019 0x142a64720: bFixPortalEdgeindices. One definition, two functions: its dynamic initializer 0x142a64720 and its atexit
// destructor 0x142bbd880.
SettingT<INISettingCollection> bFixPortalEdgeindices("bFixPortalEdgeindices:NavMeshGeneration", false);

// @f4 0x142bbd8c0
namespace ns_atexit_sNavMeshFactory {
// Destroys the global ConcreteFormFactory<NavMesh, 76>: clears the factory slot of form type 76 (0x4c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class NavMesh;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for NavMesh (form type 76).
extern ConcreteFormFactory<NavMesh, 76> sNavMeshFactory;

// Destroys the global factory at shutdown.
void atexit_sNavMeshFactory()
{
    sNavMeshFactory.ConcreteFormFactory<NavMesh, 76>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sNavMeshFactory
