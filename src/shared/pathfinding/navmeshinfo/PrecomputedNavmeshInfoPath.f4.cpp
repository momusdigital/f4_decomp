// Functions of shared/pathfinding/navmeshinfo/PrecomputedNavmeshInfoPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <new>
#include <intrin.h>
#include "TESObjectREFR.h"
#include "BSTSingletonImplicit.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/ForEachReferenceFunc.h"
#include "types/BGSKeyword.h"
#include "types/BSPathingCell.h"
#include "types/BSNavmesh.h"
#include "types/BSCompressedNavmeshBounds.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x140754fc0  shared/pathfinding/navmeshinfo/PrecomputedNavmeshInfoPath.cpp:87
namespace ns_PrecomputedNavmeshInfoPathMap_PrecomputePathsFromRoadMarkers {
class ScrapHeap;
class NavMeshInfoMap;


// The forms the game uses by default.  src: PC_PDB_2019 BGSDefaultObjectManager
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    static TESForm* GetDefaultObject(uint32_t auiIndex) { return QInstance().pObjectArray[auiIndex]; }

    TESForm* pObjectArray[394];
    bool pObjectInitArray[394];
};



// Objects kept in pages of PageSize.  src: PC_PDB_2019 BSTObjectArena, f4decomp_symbols.json (destructor)
template <class T, class Allocator, uint32_t PageSize>
class BSTObjectArena : public Allocator {
public:
    // src: PC_PDB_2019 BSTObjectArena<...>::Page
    struct Page {
        T cBuffer[PageSize];
        Page* pNext;
    };

    // A position in the arena: the item and its page.
    class const_iterator {
    public:
        const_iterator(T* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        const T& operator*() const { return *pPos; }
        const_iterator& operator++()
        {
            T* pEnd = pPage->cBuffer + PageSize;
            ++pPos;
            if (pPos >= pEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return pPos != other.pPos; }

        T* pPos;
        Page* pPage;
    };

    BSTObjectArena() : pHead(nullptr), ppTail(&pHead), pCurr(nullptr), pAvail(nullptr), pCurrAddPos(nullptr), pCurrHeadPos(nullptr), Size(0) {}
    ~BSTObjectArena();

    const_iterator end() const
    {
        T* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->cBuffer + PageSize) {
            Page* pNext = pCurr->pNext;
            if (pNext) {
                pPos = pNext->cBuffer;
            }
        }
        return const_iterator(pPos, nullptr);
    }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : nullptr, pHead);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    uint32_t Size;
};

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout), f4decomp_symbols.json (Deallocate)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// A BSTArray on the scrap allocator.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit BSScrapArray(uint32_t auiReserve)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T* Data() const { return static_cast<T*>(pBuffer); }
    T* begin() const
    {
        T* first = nullptr;
        if (size) {
            first = Data();
        }
        return first;
    }

    int32_t GetItemIndex(const T& arItem) const
    {
        int32_t iIndex = -1;
        for (int32_t i = 0; static_cast<uint32_t>(i) < size && iIndex == -1; ++i) {
            if (Data()[i] == arItem) {
                iIndex = i;
            }
        }
        return iIndex;
    }

    void Add(const T& arItem)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            T* slot = Data() + index;
            if (slot) {
                new (slot) T(arItem);
            }
        }
    }
};

// A navmesh's connection info.  src: PC_PDB_2019 BSNavmeshInfo

// src: PC_PDB_2019 NavMeshInfo, f4decomp_symbols.json (SetAltered)
class NavMeshInfo : public BSNavmeshInfo {
public:
    void SetAltered(bool abAltered);
};

// src: f4decomp_symbols.json (NavMeshInfoMap methods)
class NavMeshInfoMap {
public:
    void ClearAllPrecomputedPathFlags();
    bool GetNavmeshInfo(uint32_t auiNavMeshID, NavMeshInfo*& arpInfo);
};

// src: f4decomp_symbols.json (TES::GetNavMeshInfoMap)
class TES {
public:
    NavMeshInfoMap* GetNavMeshInfoMap();
};

// A point on the navmeshes.  src: PC_PDB_2019 BSPathingLocation, f4decomp_symbols.json (methods)
class BSPathingLocation {
public:
    ~BSPathingLocation();

    bool ResolveNavMeshInfoOnly();
    const BSNavmeshInfo* GetBestNavMeshInfo() const;

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// src: f4decomp_symbols.json (Pathing::MakePathingLocation)
class Pathing {
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR* apRef);
};

extern TES* tes_2;
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

namespace {
// Collects the references that carry the road marker keyword.  src: PC_PDB_2019 (FindRoadMarkersFunctor)
struct FindRoadMarkersFunctor {
    explicit FindRoadMarkersFunctor(BSTObjectArena<const TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>& arRoadMarkers) : rRoadMarkers(arRoadMarkers), pKeyword(nullptr) {}

    BSTObjectArena<const TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>& rRoadMarkers;
    BGSKeyword* pKeyword;
};
}


// src: PC_PDB_2019 TESObjectCELL
class TESObjectCELL : public TESForm {
public:
    // TESObjectCELL::ForEachReference<FindRoadMarkersFunctor>.  src: PC_PDB_2019
    BSContainer::ForEachResult ForEachReference(const FindRoadMarkersFunctor& arFunctor);
};

// src: PC_PDB_2019 TESWorldSpace
class TESWorldSpace : public TESForm {
public:
    // TESWorldSpace::ForEachCell<const ForEachReferenceFunc<FindRoadMarkersFunctor> >.  src: PC_PDB_2019
    BSContainer::ForEachResult ForEachCell(const ForEachReferenceFunc<FindRoadMarkersFunctor>& arFunc, TESObjectCELL* apStartCell);
};

// A BSTArray<TESForm*> of the data handler.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown_FormArray {
    template <class T>
    T** begin() const
    {
        T** first = nullptr;
        if (base.size) {
            first = static_cast<T**>(allocator.data);
        }
        return first;
    }
    template <class T>
    T** end() const
    {
        T** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T**>(allocator.data) + base.size;
        }
        return last;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A primitive array.  src: PC_PDB_2019 (NiTPrimitiveArray, 24 bytes)
struct Unknown_PrimitiveArray {
    void* vtable;
    void* pBase;
    uint16_t usMaxSize;
    uint16_t usSize;
    uint16_t usESize;
    uint16_t usGrowBy;
};

// The event source the data handler starts with.  src: PC_PDB_2019 (BSTEventSource<BGSHotloadCompletedEvent>)
struct Unknown_EventSource {
    BSSpinLock lock;
    Unknown_FormArray sinks;
    Unknown_FormArray pendingRegisters;
    Unknown_FormArray pendingUnregisters;
    int8_t notifying;
};

// The singleton base.  src: PC_PDB_2019 (BSTSingletonSDM<TESDataHandler,BSTSingletonSDMOpStaticBuffer>)
struct Unknown_Singleton {
};

// The game's data: forms and plugin files.  src: PC_PDB_2019 (TESDataHandler)
class TESRegionList;
class TESDataHandler {
public:
    Unknown_EventSource hotloadEvents;
    Unknown_Singleton singleton;
    void* pObjectList;
    Unknown_FormArray pFormArrayA[159];
    TESRegionList* pRegionList;
    Unknown_PrimitiveArray arrayInteriorCells;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// src: PC_PDB_2019 BSPrecomputedNavmeshInfoPathMap, f4decomp_symbols.json (PrecomputePaths)
class BSPrecomputedNavmeshInfoPathMap {
public:
    void PrecomputePaths(const BSScrapArray<const BSNavmeshInfo*>& arInfos);

    Unknown_FormArray AllPaths;
    void* InfoToIndexMap;
};

// src: PC_PDB_2019 PrecomputedNavmeshInfoPathMap
class PrecomputedNavmeshInfoPathMap : public BSPrecomputedNavmeshInfoPathMap {
public:
    void PrecomputePathsFromRoadMarkers();
};

// Finds every road marker reference, marks the navmeshes they stand on and precomputes the paths between them.
// src: PC_PDB_2019 0x140754fc0
void PrecomputedNavmeshInfoPathMap::PrecomputePathsFromRoadMarkers()
{
    tes_2->GetNavMeshInfoMap()->ClearAllPrecomputedPathFlags();
    BSTObjectArena<const TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> roadMarkers;
    FindRoadMarkersFunctor findRoadMarkers(roadMarkers);
    TESForm* pForm = BGSDefaultObjectManager::QInstance().GetDefaultObject(272);
    findRoadMarkers.pKeyword = (pForm && pForm->cFormType == 0x24) ? reinterpret_cast<BGSKeyword*>(pForm) : nullptr;
    {
        TESDataHandler* pDataHandler = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        uint32_t uiCount = pDataHandler->arrayInteriorCells.usSize;
        ForEachReferenceFunc<FindRoadMarkersFunctor> func(findRoadMarkers);
        for (uint32_t i = 0; i < uiCount && eResult == BSContainer::Continue; ++i) {
            TESObjectCELL* pCell = static_cast<TESObjectCELL**>(pDataHandler->arrayInteriorCells.pBase)[i];
            if (pCell) {
                eResult = pCell->ForEachReference(findRoadMarkers);
            }
        }
        if (eResult == BSContainer::Continue) {
            Unknown_FormArray& worldSpaces = BSTSingletonSDMBase_pinstanceS_TESDataHandler->pFormArrayA[74];
            for (TESWorldSpace** it = worldSpaces.begin<TESWorldSpace>(), **last = worldSpaces.end<TESWorldSpace>(); it != last; ++it) {
                if (*it && (*it)->ForEachCell(func, nullptr) == BSContainer::Stop) {
                    break;
                }
            }
        }
    }
    BSScrapArray<const BSNavmeshInfo*> markerInfos(roadMarkers.Size);
    for (BSTObjectArena<const TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>::const_iterator it = roadMarkers.begin(), last = roadMarkers.end(); it != last; ++it) {
        BSPathingLocation markerLoc = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(*it);
        if (markerLoc.ResolveNavMeshInfoOnly()) {
            const BSNavmeshInfo* pInfo = markerLoc.GetBestNavMeshInfo();
            if (pInfo && markerInfos.GetItemIndex(pInfo) == -1) {
                markerInfos.Add(pInfo);
                uint32_t uiNavMeshID = pInfo->NavMeshID;
                NavMeshInfo* pactualInfo = nullptr;
                tes_2->GetNavMeshInfoMap()->GetNavmeshInfo(uiNavMeshID, pactualInfo);
                if (!(pactualInfo->uiFlags & 0x40)) {
                    pactualInfo->uiFlags |= 0x40;
                    pactualInfo->SetAltered(true);
                }
            }
        }
    }
    PrecomputePaths(markerInfos);
}
}   // namespace ns_PrecomputedNavmeshInfoPathMap_PrecomputePathsFromRoadMarkers

// @f4 0x140755ca0  shared/tesforms/world/TESObjectCELL.h:780
void BSSpinLock_Lock(BSSpinLock* lock, int spinCount);
int FindRoadMarkersFunctor_operator_call(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct LockedContainer {
    char field_00[0x70];
    ItemArray items;
    char field_88[0x38];
    BSSpinLock lock;
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int TESObjectCELL_ForEachReference_FindRoadMarkersFunctor(LockedContainer* container, void* context)
{
    SpinLockGuard guard(&container->lock);
    int result = 1;
    for (int64_t index = static_cast<int>(container->items.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(container->items.allocator.data)[index];
        result = FindRoadMarkersFunctor_operator_call(context, item);
    }
    return result;
}
