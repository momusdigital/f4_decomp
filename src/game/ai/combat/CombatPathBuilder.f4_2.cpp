// Functions of game/ai/combat/CombatPathBuilder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BSPathingLockData.h"
#include "types/ScrapHeap.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingDoor.h"
#include "shared/CombatPathBuilder.h"

// @f4 0x1411e3c20  game/ai/combat/CombatPathBuilder.cpp:601
namespace ns_CombatPathBuilder_FindCloseLocation {
// src: reasoned name unknown; kept as the placeholder.
// Collects candidates into a scrap array (CombatPathBuilder_FindCloseEdges) and, when there are any, lets CombatPathBuilder_FindCloseLocation_BSScrapArray pick from them.

void BSTArrayBase_ctor(BSTArrayBase* base);   // BSTArrayBase's constructor
void BSTArrayBase_dtor(BSTArrayBase* base);   // BSTArrayBase's destructor


// The block of a BSScrapArray: the scrap heap it came from, the data and its capacity.
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

struct ScrapArray
{
    ScrapArray() { BSTArrayBase_ctor(&base); }
    ~ScrapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

bool CombatPathBuilder_FindCloseEdges(void* owner, void* source, float radius, ScrapArray* candidates);
bool CombatPathBuilder_FindCloseLocation_BSScrapArray(void* owner, void* source, float radius, void* filter, ScrapArray* candidates,
                   void* result);

bool CombatPathBuilder_FindCloseLocation(void* owner, void* arLocation, float afRadius, void* arStartLocation, void* arCloseLocation)
{
    bool found = false;
    ScrapArray edgeArray;
    if (CombatPathBuilder_FindCloseEdges(owner, arLocation, afRadius, &edgeArray))
        found = CombatPathBuilder_FindCloseLocation_BSScrapArray(owner, arLocation, afRadius, arStartLocation, &edgeArray, arCloseLocation);
    return found;
}
}   // namespace ns_CombatPathBuilder_FindCloseLocation

// @f4 0x1411e5560  game/ai/combat/CombatPathBuilder.cpp:1026
namespace ns_CombatPathBuilderStandard_BuildHighLevelPath {
// src: PC_PDB_2019 0x1411e5560

// Builds the navmesh-info level path from the start to the goal location. When
// the goal cannot be reached directly, retries through close edges around it;
// then trims the virtual path at the first node outside a loaded cell.


struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

class BSPathingCell
{
public:
    virtual ~BSPathingCell();
    virtual void GetType();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID();
    virtual void IsEqual();
    virtual void GetSpace();
    virtual void GetBhkWorld();
    virtual void QValid();
    virtual bool IsLoaded() const;
};

struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool IsValidTri();
};

struct FindTriangleForLocationWaterFilter : public FindTriangleForLocationFilter
{
    FindTriangleForLocationWaterFilter(float afWaterHeight, uint8_t aucTraversalType, float afMinZ, float afMaxZ);
    virtual bool IsValidTri();

    uint64_t unk08[2];
};

class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& arLocation);
    BSPathingLocation(const NiPoint3& arLocation, const BSNavmeshInfo* apNavmeshInfo, uint16_t ausTriangle);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arLocation);

    const BSNavmeshInfo* GetBestNavMeshInfo() const;
    const BSTSmartPointer<BSPathingCell>& GetCell() const;
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);

    NiPoint3 Location;
    uint8_t unk0c[0x24];
};

class BSVirtualPathingNode : public BSPathingLocation
{
public:
    bool IsVirtualTeleportDoorNode() const;

    uint64_t spActionAtNode_pPtr;
};

class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pAllocator(0), pBuffer(0), uiCapacity(0) {}
    void Deallocate();

    ScrapHeap* pAllocator;
    void* pBuffer;
    uint32_t uiCapacity;
};

void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }
    ~BSScrapArray()
    {
        if (pBuffer) {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T& operator[](uint32_t auiIndex) { return ((T*)pBuffer)[auiIndex]; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();
    template <class U>
    uint32_t Add(U aItem);
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity;
    union
    {
        void* pHeap;
        char LocalBuffer[N];
    };
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> >
{
public:
    T& operator[](uint32_t auiIndex)
    {
        T* pdata = (this->uiCapacity & 0x80000000) ? (T*)this->LocalBuffer : (T*)this->pHeap;
        return pdata[auiIndex];
    }
};


class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    void SetLoadedVirtualNodeIndices(int aiFirst, int aiLast);


    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
};

class BSPathingRequest
{
public:
    uint8_t unk00[0xd0];
    BSPathingLockData* pLockData;     // +0xd0
    BSPathingLockData* GetLockData() const { return pLockData; }
    uint32_t ActorAttributes_uiData;
    uint8_t ucTraversalType;          // +0xdc
    uint8_t unkdd[0x67];
    int iFlags;                       // +0x144
};

struct BSNavmeshEdgeLocation
{
    const BSNavmeshInfo* pNavmeshInfo;
    uint16_t usTriangle;
    uint8_t unk0a[0xe];
    NiPoint3 Location;
    uint32_t unk24;
};

struct BSScrapNavmeshInfoPath
{
public:
    BSScrapNavmeshInfoPath();

    BSScrapArray<const BSNavmeshInfo*> NavmeshInfos;
    BSTArray<BSTSmartPointer<BSPathingDoor>, BSScrapArrayAllocator> Doors;
};

namespace BSPathing
{
    enum DOOR_LOCK_DISPOSITION
    {
        DLD_NONE = 0
    };
}

template <class T, class U, uint32_t N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void ClearSearchData();
};

class BSNavmeshInfoSearch : public AStarSearch<const BSNavmeshInfo*, BSTSmartPointer<BSPathingDoor>, 22>
{
public:
    BSNavmeshInfoSearch();
    virtual ~BSNavmeshInfoSearch();

    bool Pathfind(BSPathingLockData* apLockData, const NiPoint3& arStart, const BSNavmeshInfo* apStartInfo, const NiPoint3& arGoal, const BSNavmeshInfo* apGoalInfo, BSScrapNavmeshInfoPath& arPath, BSPathing::DOOR_LOCK_DISPOSITION aeDisposition, bool abFlag);

    uint8_t unk08[0x236];
    bool bAllowLockedDoors;      // +0x23e
    uint8_t unk23f;
};

class PathingWaterInterface
{
public:
    virtual ~PathingWaterInterface();
    virtual void GetPotentialNavMeshInfoForLocation();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void GetSelectedDebugRef();
    virtual void GetPathingDoorFromCollision();
    virtual float GetWaterHeight(const BSPathingLocation& arLocation);
};

class Pathing
{
public:
    uint64_t unk00[7];
    PathingWaterInterface Water;      // +0x38
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

class CombatPathBuilder
{
public:
    virtual ~CombatPathBuilder();
    virtual void BuildPath();
    virtual void CheckSearchFinished();
    virtual float GetCloseEdgeRadius();

    bool FindCloseEdges(BSPathingLocation& arLocation, float afRadius, BSScrapArray<BSNavmeshEdgeLocation>& arEdges) const;
    bool CheckPathingDistance(const NiPoint3& arStart, const NiPoint3& arGoal, float afDistance) const;

protected:
    bool ConstructVirtualPath(const BSScrapNavmeshInfoPath& arPath, const BSPathingLocation& arGoal);

public:
    BSPathingRequest* pRequest;       // +0x08
    BSPathingSolution* pSolution;     // +0x10
    BSPathingLocation StartLocation;  // +0x18
    int iStatus;                      // +0x48
    uint8_t unk4c[0x34];
};

class CombatPathBuilderStandard : public CombatPathBuilder
{
public:
    BSPathingLocation GoalLocation;   // +0x80
    NiPoint3 GoalRadiusLocation;      // +0xb0
    float fGoalRadiusOverride;        // +0xbc
    uint8_t RayCastPathArray[0x110];  // +0xc0

protected:
    void BuildHighLevelPath();
};

void CombatPathBuilderStandard::BuildHighLevelPath()
{
    const BSNavmeshInfo* pstartInfo = StartLocation.GetBestNavMeshInfo();
    const BSNavmeshInfo* pgoalInfo = GoalLocation.GetBestNavMeshInfo();
    if (pstartInfo && pgoalInfo) {
        if (!((pRequest->iFlags >> 30) & 3)) {
            bool bfound = false;
            BSPathingSolution* psolution = pSolution;
            psolution->VirtualPathingNodes.Add(BSPathingLocation(StartLocation));
            if (pstartInfo == pgoalInfo) {
                BSPathingSolution* psolution = pSolution;
                psolution->VirtualPathingNodes.Add(BSPathingLocation(GoalLocation));
                bfound = true;
            } else {
                BSScrapNavmeshInfoPath infoPath;
                BSNavmeshInfoSearch infoSearch;
                infoSearch.bAllowLockedDoors = ((uint32_t)pRequest->iFlags >> 23) & 1;
                if (infoSearch.Pathfind(pRequest->GetLockData(), StartLocation.Location, pstartInfo, GoalLocation.Location, pgoalInfo, infoPath, BSPathing::DLD_NONE, false)
                    && ConstructVirtualPath(infoPath, GoalLocation)) {
                    bfound = true;
                } else {
                    BSScrapArray<BSNavmeshEdgeLocation> edgeArray;
                    float fradius = GetCloseEdgeRadius();
                    if (FindCloseEdges(GoalLocation, fradius, edgeArray)) {
                        for (uint32_t i = 0; i < edgeArray.size; ++i) {
                            if (CheckPathingDistance(edgeArray[i].Location, GoalLocation.Location, fradius)) {
                                infoSearch.ClearSearchData();
                                BSPathingLockData* plockData = pRequest->GetLockData();
                                if (infoSearch.Pathfind(plockData, StartLocation.Location, pstartInfo, edgeArray[i].Location, edgeArray[i].pNavmeshInfo, infoPath, BSPathing::DLD_NONE, false)
                                    && ConstructVirtualPath(infoPath, GoalLocation)) {
                                    GoalLocation = BSPathingLocation(edgeArray[i].Location, edgeArray[i].pNavmeshInfo, edgeArray[i].usTriangle);
                                    bfound = true;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            if (bfound) {
                const BSTSmartPointer<BSPathingCell>& spstartCell = StartLocation.GetCell();
                if (spstartCell.pObject && spstartCell.pObject->IsLoaded()) {
                    uint32_t ulastIndex = pSolution->VirtualPathingNodes.size - 1;
                    for (uint32_t i = 1; i < pSolution->VirtualPathingNodes.size; ++i) {
                        BSVirtualPathingNode& rnode = pSolution->VirtualPathingNodes[i];
                        const BSTSmartPointer<BSPathingCell>& spcell = rnode.GetCell();
                        if (!spcell.pObject || !spcell.pObject->IsLoaded() || rnode.IsVirtualTeleportDoorNode()) {
                            ulastIndex = i;
                            GoalLocation = rnode;
                            uint8_t uctraversalType = pRequest->ucTraversalType;
                            FindTriangleForLocationWaterFilter filter(BSTSingletonSDMBase_pinstanceS_Pathing->Water.GetWaterHeight(GoalLocation), uctraversalType, 0.0f, 64.0f);
                            GoalLocation.ResolveNavMeshInfo(filter);
                            GoalRadiusLocation = GoalLocation.Location;
                            if (rnode.IsVirtualTeleportDoorNode())
                                fGoalRadiusOverride = 80.0f;
                            break;
                        }
                    }
                    pSolution->SetLoadedVirtualNodeIndices(0, ulastIndex);
                } else {
                    iStatus = 4;
                }
            } else {
                iStatus = 5;
            }
        }
    } else {
        iStatus = 5;
    }
}
}   // namespace ns_CombatPathBuilderStandard_BuildHighLevelPath

// @f4 0x1411e9e30  game/ai/combat/CombatEvent.inl:157
namespace ns_CombatEventSource_NotifyInternal_CombatPathTeleportEvent {
struct Callback;
struct CombatEventSource;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArray_CopyTo_CombatDelegateBase(void* list, void* array);
bool CombatEventSource_IsRegistered_CombatPathTeleportEvent(CombatEventSource* table, Callback* callback);

extern uint32_t CombatEventT_CombatPathTeleportEvent_uiEventID;

// Holds a spin lock for the life of the object.
struct ScopedLock {
    ScopedLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }

    ~ScopedLock()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            if (lockCount - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// One registered callback: two words of context and the function to call.
struct Callback {
    void* field_00;
    void* field_08;
    void (*function)(Callback* callback, void* argument);
};

// An array of callbacks with room for 16 in place before it uses the heap.
struct CallbackArray {
    struct Allocator {
        Allocator() : capacity(0), local(1) {}

        uint32_t capacity : 31;
        uint32_t local : 1;
        union {
            Callback* heap;
            Callback buffer[16];
        };
    };

    CallbackArray() { BSTArrayBase_ctor(&base); }

    ~CallbackArray()
    {
        if (data()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    Callback* data() { return allocator.local ? allocator.buffer : allocator.heap; }

    Allocator allocator;
    BSTArrayBase base;
};

// One bucket entry of the key-to-list table.
struct TableEntry {
    uint32_t key;
    void* value;
    TableEntry* next;
};

// The result of a lookup: the entry and whether there was one.
struct TableLookup {
    TableEntry* entry;
    bool found;
};

struct CombatEventSource {
    uint8_t field_00[0xc];
    uint32_t Map_uiSize;
    uint8_t field_10[0x8];
    TableEntry* Map_pTerminator;
    uint8_t field_20[0x8];
    TableEntry* Map_pTable;
    BSSpinLock lock;
    uint32_t uiRegisteredEvents;
    uint32_t uiModifiedCount;

    TableEntry* entryFor(uint32_t key, uint32_t hash)
    {
        TableEntry* result = NULL;
        if (Map_pTable) {
            TableEntry* entry = &Map_pTable[hash & (Map_uiSize - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != Map_pTerminator);
            }
        }
        return result;
    }

    TableLookup find(uint32_t key, uint32_t hash)
    {
        TableLookup result;
        result.entry = entryFor(key, hash);
        result.found = result.entry != NULL;
        return result;
    }
    bool NotifyInternal(void* argument);
};

// Calls every callback registered under the current key, under the table's lock.
bool CombatEventSource::NotifyInternal(void* arEvent)
{
    bool called = false;
    if ((uiRegisteredEvents & (1 << CombatEventT_CombatPathTeleportEvent_uiEventID)) > 0) {
        ScopedLock guard(&lock);

        uint32_t key = CombatEventT_CombatPathTeleportEvent_uiEventID;
        uint32_t stamp = uiModifiedCount;
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);

        TableLookup found = find(key, hash);
        if (found.found) {
            void* list = found.entry->value;
            CallbackArray arrayCopy;
            BSTArray_CopyTo_CombatDelegateBase(list, &arrayCopy);

            for (uint32_t i = 0; i < arrayCopy.base.size; ++i) {
                Callback* callback = &arrayCopy.data()[i];
                if (uiModifiedCount == stamp || CombatEventSource_IsRegistered_CombatPathTeleportEvent(this, callback)) {
                    callback->function(callback, arEvent);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace ns_CombatEventSource_NotifyInternal_CombatPathTeleportEvent
