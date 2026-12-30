// Functions of bspathfinding/BSPathfind in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include <intrin.h>
#include <emmintrin.h>
#include <float.h>
#include "NiPoint3.h"
#include "Setting.h"
#include <new>
#include "BSScrapArray.h"
#include "BSTSmallArrayHeapAllocator_112.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "shared/BSPathingSearchParameters.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/IPathFollowerAction.h"
#include "shared/MovementMessage.h"
#include "shared/BSPathingLockData.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/BSPathingRequest.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BSVirtualPathingNode.h"
#include "types/BSPathingNode.h"
#include "types/BSNavmeshTriangle.h"
#include "types/BSPathingSearchAreaRestrictions.h"
#include "types/BSPathingRestrictions.h"

// @f4 0x14248c870  bspathfinding/BSPathfind.cpp:2378
namespace ns_BSPathing_BuildPath {
extern __declspec(thread) unsigned etMemContextS;

struct BSTSmartPointerIntrusiveRefCount;

class BSPathingSolution {
public:
    long refCount;
    char pad[0xa8];
    bool bIncompletePath;
    bool IsValid() const;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetTypeID() const;
    long refCount;
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : ptr(aRhs.ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    T* ptr;
};

class IPathBuilderFactoryBase {
public:
    virtual ~IPathBuilderFactoryBase();
    virtual bool BuildPath(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                           BSTSmartPointer<BSPathingSolution> aspRetSolution) const;
};

extern void BSCRC32_GenerateCRC_2(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
struct FactoryEntry {
    unsigned int key;
    IPathBuilderFactoryBase* value;
    FactoryEntry* next;
};

class BSTFactoryManager {
public:
    char pad00[0xc];
    unsigned int uiCapacity;
    char pad10[0x8];
    FactoryEntry* pSentinel;
    char pad20[0x600];
    FactoryEntry* pEntries;

    __forceinline const FactoryEntry* Find(unsigned int aKey) const
    {
        unsigned int uiHash;
        BSCRC32_GenerateCRC_2(uiHash, aKey, 0);
        if (!pEntries)
            return 0;
        const FactoryEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        const FactoryEntry* pFound = 0;
        if (pEntry && pEntry->next) {
            do {
                if (pEntry->key == aKey) {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->next;
            } while (pEntry && pEntry != pSentinel);
        }
        return pFound;
    }
    __forceinline IPathBuilderFactoryBase* Get(unsigned int aKey) const
    {
        const FactoryEntry* pEntry = Find(aKey);
        return pEntry ? pEntry->value : 0;
    }
};

extern BSTFactoryManager& BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
extern bool BSPathingSolution_IsValid(const BSPathingSolution* self);

struct MemoryContext {
    unsigned previous;
    MemoryContext() : previous(etMemContextS) { etMemContextS = 0x4a; }
    ~MemoryContext() { etMemContextS = previous; }
};

class BSPathing {
public:
    bool BuildPath(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                   const BSTSmartPointer<BSPathingSolution>& aspSolution);
};

// src: PC_PDB_2019 0x14248c870
bool BSPathing::BuildPath(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                          const BSTSmartPointer<BSPathingSolution>& aspSolution)
{
    MemoryContext context;
    bool bResult = false;
    if (aspRequest.ptr && aspSolution.ptr) {
        unsigned int uiTypeID = aspRequest.ptr->GetTypeID();
        IPathBuilderFactoryBase* pBuilder = BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase().Get(uiTypeID);
        if (pBuilder) {
            bResult = pBuilder->BuildPath(aspRequest, aspSolution);
            if (bResult || aspSolution.ptr->bIncompletePath) {
                if (!BSPathingSolution_IsValid(aspSolution.ptr))
                    bResult = false;
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSPathing_BuildPath

// @f4 0x14248cb90  bspathfinding/BSPathfind.cpp:151
namespace ns_BSPathing_FindClosestEdges_BSPathfind {
extern __declspec(thread) uint32_t etMemContextS;

class Unknown_Object;
class Unknown_Extra;

// The member at 0x00 of Unknown_Query; built out of line.
struct Unknown_Head {
    uint64_t unk00;
};

// The query filled in by the global collector and then handed on.
struct Unknown_Query {
    Unknown_Head head;
    void* unk08;
    void** unk10;
    uint64_t unk18;
    __m128i unk20;
    uint64_t unk30;
    uint32_t unk38;
};

// The global collector.
class BSPathingCellManager {
public:
    virtual void GetExteriorCellWidth();
    virtual void GetPathingCell();
    virtual void IsCloseTo();
    virtual void Unk18(Unknown_Object* object, float radius, Unknown_Query* query);
};

extern BSPathingCellManager* BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;
extern float fFindClosestEdgesRadius_uValue_str;

void BSPathingLocation_ResolveNavMeshInfo(Unknown_Object* object);
bool BSPathingLocation_HasNavMeshData(Unknown_Object* object);
bool BSPathingLocation_IsTraversable(Unknown_Object* object, bool flag);
void BSTObjectArenaScrapAllocBase_ctor(Unknown_Head* head);
bool FindClosestEdgesInternal_BSTObjectArena(Unknown_Object* object, bool flag, uint32_t value, Unknown_Query* query, float radius, Unknown_Extra* extra);
void BSTObjectArena_dtor_BSNavmesh(Unknown_Query* query);

struct ContextScope {
    ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class BSPathing {
public:
    uint32_t BSPathing_FindClosestEdges_BSPathfind(Unknown_Object* object, bool flag, uint32_t value, Unknown_Extra* extra);
};

// Returns 1 when the object is handled directly, otherwise collects a query around it and returns 2 when that query
// is handled, 0 when not.
uint32_t BSPathing::BSPathing_FindClosestEdges_BSPathfind(Unknown_Object* aLocation, bool aucActorTraversalFlags, uint32_t aiMaxCount, Unknown_Extra* aRetEdges)
{
    ContextScope context(0x47);
    BSPathingLocation_ResolveNavMeshInfo(aLocation);
    uint32_t result;
    if (BSPathingLocation_HasNavMeshData(aLocation) && BSPathingLocation_IsTraversable(aLocation, aucActorTraversalFlags)) {
        result = 1;
    } else {
        float radius = fFindClosestEdgesRadius_uValue_str;
        Unknown_Query navmeshes;
        BSTObjectArenaScrapAllocBase_ctor(&navmeshes.head);
        navmeshes.unk08 = 0;
        navmeshes.unk10 = &navmeshes.unk08;
        navmeshes.unk18 = 0;
        navmeshes.unk20 = _mm_setzero_si128();
        navmeshes.unk30 = 0;
        navmeshes.unk38 = 0;
        BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS->Unk18(aLocation, radius, &navmeshes);
        result = FindClosestEdgesInternal_BSTObjectArena(aLocation, aucActorTraversalFlags, aiMaxCount, &navmeshes, radius, aRetEdges) ? 2 : 0;
        BSTObjectArena_dtor_BSNavmesh(&navmeshes);
    }
    return result;
}
}   // namespace ns_BSPathing_FindClosestEdges_BSPathfind

// @f4 0x14248cd70  bspathfinding/BSPathfind.cpp:464
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSPathing_FindClosestOpenEdge_BSPathingLocation {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (ScopedMemoryContext: sets the thread's memory context for a scope)
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

class BSNavmesh;
struct BSNavmeshTriangle;


// src: PC_PDB_2019 (BSFastNavmeshTriHandle, 16 bytes)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& arOther)
    {
        pNavMesh = arOther.pNavMesh;
        usTriangle = arOther.usTriangle;
        return *this;
    }

    BSNavmesh* pNavMesh;         // 0x00
    unsigned short usTriangle;   // 0x08
};

// src: PC_PDB_2019 (BSFastNavmeshEdgeHandle: a triangle and one of its edges)
struct BSFastNavmeshEdgeHandle
{
    BSFastNavmeshTriHandle Triangle;   // 0x00
    unsigned int uiEdge;               // 0x10
};

// src: PC_PDB_2019 (BSNavmeshEdgeLocation, 40 bytes: an edge and the point Location on it)
struct BSNavmeshEdgeLocation
{
    BSFastNavmeshEdgeHandle Edge;   // 0x00
    NiPoint3 Location;              // 0x18
};

class BSPathing
{
public:
    // src: PC_PDB_2019 (BSPathing::EdgeFoundVisitor)
    struct EdgeFoundVisitor
    {
        virtual ~EdgeFoundVisitor() {}
        virtual bool operator()(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge) = 0;
    };

    bool FindClosestOpenEdge(BSPathingLocation& arLocation, float afMaxRadius, unsigned char aucActorTraversalFlags, BSNavmeshEdgeLocation& arRetEdge);
};

bool GatherOpenEdges_BSNavmesh(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge, const BSNavmeshTriangle& arTriangle, unsigned char aucTraversalFlags);   // (anon)::GatherOpenEdges
void ForEachEdgeWithinRadius_BSPathingLocation(bool (&arFilter)(BSNavmesh*, unsigned short, int, const BSNavmeshTriangle&, unsigned char), BSPathingLocation& arLocation, float afRadius,
    unsigned char aucTraversalFlags, BSPathing::EdgeFoundVisitor& arVisitor);   // (anon)::ForEachEdgeWithinRadius<GatherOpenEdges>

namespace
{
    // Keeps the open edge closest to a point.
    // src: PC_PDB_2019 (FindClosestOpenEdgeFunctor; member names assumed)
    struct FindClosestOpenEdgeFunctor : public BSPathing::EdgeFoundVisitor
    {
        FindClosestOpenEdgeFunctor(const NiPoint3& arPosition, float afRadius) : Position(arPosition), fRadius(afRadius), fBestDistanceSquared(FLT_MAX) {}

        virtual bool operator()(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge);

        NiPoint3 Position;                  // 0x08
        float fRadius;                    // 0x14
        BSNavmeshEdgeLocation BestEdge;   // 0x18
        float fBestDistanceSquared;       // 0x40
    };
}

// Finds the open navmesh edge closest to the location within the radius.
// src: PC_PDB_2019 0x14248cd70
bool BSPathing::FindClosestOpenEdge(BSPathingLocation& arLocation, float afMaxRadius, unsigned char aucActorTraversalFlags, BSNavmeshEdgeLocation& arRetEdge)
{
    ScopedMemoryContext kContext(0x47);
    FindClosestOpenEdgeFunctor findClosestEdgeFunctor(arLocation.Location, afMaxRadius);
    ForEachEdgeWithinRadius_BSPathingLocation(GatherOpenEdges_BSNavmesh, arLocation, afMaxRadius, aucActorTraversalFlags, findClosestEdgeFunctor);
    const bool bFound = findClosestEdgeFunctor.fRadius * findClosestEdgeFunctor.fRadius > findClosestEdgeFunctor.fBestDistanceSquared;
    if (bFound)
    {
        arRetEdge = findClosestEdgeFunctor.BestEdge;
    }
    return bFound;
}
}   // namespace ns_BSPathing_FindClosestOpenEdge_BSPathingLocation
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x14248ce70  bspathfinding/BSPathfind.cpp:480
namespace ns_BSPathing_FindClosestOpenEdge_BSTSmartPointer {
// src: PC_PDB_2019 0x14248ce70

struct BSNavmesh;
struct BSNavmeshTriangle;


class BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class BSNavmeshInfo;
struct BSNavmeshEdgeHandle
{
    BSNavmeshEdgeHandle& operator=(BSNavmeshEdgeHandle const& arOther)
    {
        pMesh = arOther.pMesh;
        usTriangle = arOther.usTriangle;
        uiEdge = arOther.uiEdge;
        return *this;
    }

    BSNavmeshInfo*          pMesh;       // 0x00
    unsigned short usTriangle;  // 0x08
    __declspec(align(8)) unsigned int uiEdge;  // 0x10
};

struct BSNavmeshEdgeLocation
{
    BSNavmeshEdgeHandle Handle;    // 0x00
    NiPoint3            Location;  // 0x18
};

// The functor's dispatch table, owned by the navmesh pathfinding unit.
extern void* const FindClosestOpenEdgeFunctor_vftable[];

// Decides whether an edge that reaches the query point lies inside the search radius.
class FindClosestOpenEdgeFunctor
{
public:
    FindClosestOpenEdgeFunctor(NiPoint3 const& arLocation, float afMaxRadius)
    {
        pDispatch = FindClosestOpenEdgeFunctor_vftable;
        Location = arLocation;
        fMaxRadius = afMaxRadius;
        fClosestDistanceSq = FLT_MAX;
    }

    void* const*          pDispatch;            // 0x00
    NiPoint3              Location;             // 0x08
    float                 fMaxRadius;           // 0x14
    BSNavmeshEdgeLocation ClosestEdge;          // 0x18
    float                 fClosestDistanceSq;   // 0x40
};

// Depth of the edge query this thread is running, tracked in a thread-local slot.
extern "C" __declspec(thread) int etMemContextS_global;

// Marks the edge query as running on this thread for as long as the search lasts.
class NavmeshEdgeQueryScope
{
public:
    NavmeshEdgeQueryScope()
    {
        iSavedQueryState = etMemContextS_global;
        etMemContextS_global = 0x47;
    }
    ~NavmeshEdgeQueryScope() { etMemContextS_global = iSavedQueryState; }

    int iSavedQueryState;
};

typedef bool (*BSEdgePredicate)(BSNavmesh* apMesh, unsigned short ausTriangle, int aiSubIndex,
                                BSNavmeshTriangle const* apTriangle, unsigned char aucTraversalFlags);

bool ForEachEdgeWithinRadius_BSTSmartPointer(BSEdgePredicate apPredicate, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const& aspMesh,
                   NiPoint3 const& arLocation, float afMaxRadius, unsigned char aucTraversalFlags,
                   FindClosestOpenEdgeFunctor& arFunctor);

bool GatherOpenEdges_BSNavmesh(BSNavmesh* apMesh, unsigned short ausTriangle, int aiSubIndex,
                   BSNavmeshTriangle const* apTriangle, unsigned char aucTraversalFlags);

class BSPathing
{
public:
    bool FindClosestOpenEdge(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const& aspMesh,
                             NiPoint3 const& arLocation, float afMaxRadius, unsigned char aucActorTraversalFlags,
                             BSNavmeshEdgeLocation& arRetEdge);
};

bool BSPathing::FindClosestOpenEdge(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const& aspMesh,
                                    NiPoint3 const& arLocation, float afMaxRadius, unsigned char aucActorTraversalFlags,
                                    BSNavmeshEdgeLocation& arRetEdge)
{
    NavmeshEdgeQueryScope guard;

    FindClosestOpenEdgeFunctor findClosestEdgeFunctor(arLocation, afMaxRadius);
    ForEachEdgeWithinRadius_BSTSmartPointer(GatherOpenEdges_BSNavmesh, aspMesh, arLocation, afMaxRadius, aucActorTraversalFlags, findClosestEdgeFunctor);

    bool bFoundEdge = findClosestEdgeFunctor.fMaxRadius * findClosestEdgeFunctor.fMaxRadius >
                      findClosestEdgeFunctor.fClosestDistanceSq;
    if (bFoundEdge)
    {
        arRetEdge.Handle = findClosestEdgeFunctor.ClosestEdge.Handle;
        arRetEdge.Location = findClosestEdgeFunctor.ClosestEdge.Location;
    }

    return bFoundEdge;
}
}   // namespace ns_BSPathing_FindClosestOpenEdge_BSTSmartPointer

// @f4 0x14248e060  bspathfinding/BSPathfind.cpp:1023
namespace ns_BSPathing_CheckLineOfSight_BSNavmesh {
enum MEM_CONTEXT { kPathingMemory = 0x47 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

struct BSIntrusiveRefCounted {
    volatile long refCount;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    ~BSTSmartPointer()
    {
        Policy::Release(pointer);
    }
    T* get() const { return pointer; }

private:
    T* pointer;
};

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLocation {
public:
    BSPathingLocation();
    ~BSPathingLocation();
    bool GetNavMeshAndTriangle(BSTSmartPointer<BSNavmesh>& navmesh, uint16_t& triangle) const;

private:
    NiPoint3 position;
    const BSNavmeshInfo* navmeshInfo;
    const void* navmeshInfos;
    BSPathingCell* cell;
    uint16_t triangleIndex;
    uint8_t flags;
    uint8_t userData;
};

class BSPathing {
public:
    struct CheckLineOfSightFilter;
    bool CheckLineOfSight(BSPathingLocation& start, const NiPoint3& end, BSPathingLocation* result,
        CheckLineOfSightFilter* filter);
    bool CheckLineOfSight(BSPathingLocation& start, const NiPoint3& end, BSNavmesh* endNavmesh,
        uint16_t endTriangle, BSPathingLocation* result, CheckLineOfSightFilter* filter);
};

// src: PC_PDB_2019 0x14248e060
bool BSPathing::CheckLineOfSight(BSPathingLocation& aStartLocation, const NiPoint3& aGoalLocation, BSNavmesh* apGoalNavMesh,
    uint16_t ausGoalTriangle, BSPathingLocation* result, CheckLineOfSightFilter* apFilter)
{
    AutoMemContext context(kPathingMemory);
    BSPathingLocation retLoc;
    BSPathingLocation* location = result ? result : &retLoc;
    bool visible = CheckLineOfSight(aStartLocation, aGoalLocation, location, apFilter);
    if (visible) {
        BSTSmartPointer<BSNavmesh> spmesh;
        uint16_t triangle = UINT16_MAX;
        visible = location->GetNavMeshAndTriangle(spmesh, triangle) && spmesh.get() == apGoalNavMesh &&
            triangle == ausGoalTriangle;
    }
    return visible;
}
}   // namespace ns_BSPathing_CheckLineOfSight_BSNavmesh

// @f4 0x14248e6b0  bspathfinding/BSPathfind.cpp:1126
namespace ns_BSPathing_ComputeLineOfSightMap {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 74; }
  ~MemoryContext() { etMemContextS = previous; }
};
extern unsigned MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
static inline MemoryManager *manager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
  return &MemoryManager_Instance_cbuffer;
}
class BSPathingLOSMap {
public:
  char NavMeshToOffsetMap[48];
  signed char *pTriangleScores;
  char NavMeshes[24];
  unsigned iTotalTriangleCount, iTotalTrianglesSeen, iTotalTrianglesUnseen;
  char extrema[4];
  NiPoint3 Center;
  float fRadius;
  long iRefCount;
  BSPathingLOSMap(NiPoint3, float);
  ~BSPathingLOSMap();
  static void *operator new(size_t n) {
    return MemoryManager_Allocate(manager(), n, 0, false);
  }
  static void operator delete(void *p) { MemoryManager_Deallocate(manager(), p, false); }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  explicit BSTSmartPointer(T *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->iRefCount);
  }
  ~BSTSmartPointer() {
    T *held = ptr;
    if (held && !_InterlockedDecrement(&held->iRefCount))
      delete held;
  }
  T *operator->() const { return ptr; }
};
class BSPathingLOSGridMap {
public:
  char gridData[64];
  BSPathingLocation Center;
  float fRadius, fSightRadius;
  NiPoint3 GetCenter() const { return Center.Location; }
  float GetRadius() const { return fRadius; }
  bool SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap> &);
  bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap> &);
};
template <class T> class BSScrapArray {
public:
  void *heap;
  T *data;
  unsigned capacity, state, size;
  T &operator[](unsigned i) const { return data[i]; }
};
class BSPathing {
public:
  bool ComputeLineOfSightMapForLocation(BSPathingLocation &,
                                        BSTSmartPointer<BSPathingLOSMap> &,
                                        bool, float, float);
  bool ComputeLineOfSightMap(BSTSmartPointer<BSPathingLOSGridMap> &,
                             BSScrapArray<BSPathingLocation> &,
                             BSScrapArray<float> *);
};
// src: PC_PDB_2019 0x14248e6b0
bool BSPathing::ComputeLineOfSightMap(
    BSTSmartPointer<BSPathingLOSGridMap> &aspGridMap,
    BSScrapArray<BSPathingLocation> &aLocations,
    BSScrapArray<float> *apHeadings) {
  MemoryContext context;
  if (aspGridMap->fRadius <= 0.0f)
    return false;
  BSTSmartPointer<BSPathingLOSMap> spLosMap(
      new BSPathingLOSMap(aspGridMap->GetCenter(), aspGridMap->GetRadius()));
  aspGridMap->SetLOSMapFromSeenTriangles(spLosMap);
  __int64 count = aLocations.size;
  int locationIndex = 0;
  for (__int64 index = 0; index < count; ++locationIndex, ++index) {
    BSPathingLocation &location =
        aLocations[static_cast<unsigned>(locationIndex)];
    float heading = apHeadings ? apHeadings->data[index] : -1.0f;
    ComputeLineOfSightMapForLocation(location, spLosMap, true,
                                     aspGridMap->fSightRadius, heading);
  }
  unsigned seen = 0, unseen = 0;
  for (unsigned j = 0; j < spLosMap->iTotalTriangleCount; ++j) {
    signed char score = spLosMap->pTriangleScores[j];
    if (score != 127) {
      if (score > 0)
        ++seen;
      else
        ++unseen;
    }
  }
  spLosMap->iTotalTrianglesSeen = seen;
  spLosMap->iTotalTrianglesUnseen = unseen;
  aspGridMap->SetSeenTrianglesFromLOSMap(spLosMap);
  return true;
}
}   // namespace ns_BSPathing_ComputeLineOfSightMap

// @f4 0x1424911e0  bspathfinding/BSPathfind.cpp:2302
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPathing_MakeSimplePathFromPoints {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned n) : previous(etMemContextS) { etMemContextS = n; }
  ~MemoryContext() { etMemContextS = previous; }
};

class BSPathingLocation {
public:
  BSPathingLocation(const BSPathingLocation &other);
  NiPoint3 Location;
  const BSNavmeshInfo* pNavMesh;
  const void *pNavMeshes;
  BSPathingCell* spCell;
  unsigned short usTriangle;
  unsigned char uiFlags;
  unsigned char uiClientData;
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  template <class A> unsigned int Add(A aP0);
  template <class A, class B> unsigned int Add(A aP0, B aP1);
  T &operator[](unsigned int i) const { return ((T *)this->data)[i]; }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class BSPathingSolution {
public:
  BSPathingSolution();
  static void *operator new(size_t n) {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
  void SetLoadedVirtualNodeIndices(int aiFirst, int aiLast);

  uint32_t refCount;
  BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualNodes;
  char pad88[8];
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> Nodes;
  char padA8[8];
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  const BSTSmartPointer &operator=(T *apRhs);
  T *operator->() const { return pObject; }
  T *pObject;
};

extern float fStaticPathTangentSmoothingFactorC_uValue_str;

class BSPathing {
public:
  bool MakeSimplePathFromPoints(const BSScrapArray<BSPathingLocation> &arPoints,
                                BSTSmartPointer<BSPathingSolution> &aspRetPath) const;
};

// src: PC_PDB_2019 0x1424911e0
bool BSPathing::MakeSimplePathFromPoints(
    const BSScrapArray<BSPathingLocation> &arPoints,
    BSTSmartPointer<BSPathingSolution> &aspRetPath) const {
  MemoryContext context(0x4a);
  if (arPoints.size > 1) {
    aspRetPath = new BSPathingSolution;
    aspRetPath->VirtualNodes.Add(arPoints[0]);
    unsigned int count = arPoints.size;
    for (unsigned int i = 0; i < count; ++i) {
      unsigned int prev = i == 0 ? 0 : i - 1;
      unsigned int next = i == count - 1 ? count - 1 : i + 1;
      NiPoint3 tangent = arPoints[next].Location;
      tangent -= arPoints[prev].Location;
      tangent *= fStaticPathTangentSmoothingFactorC_uValue_str;
      aspRetPath->Nodes.Add(arPoints[i], tangent);
    }
    aspRetPath->VirtualNodes.Add(arPoints[arPoints.size - 1]);
    aspRetPath->SetLoadedVirtualNodeIndices(0, 1);
    return true;
  }
  return false;
}
}   // namespace ns_BSPathing_MakeSimplePathFromPoints
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424913f0  bspathfinding/BSPathfind.cpp:2354
namespace ns_BSPathing_MakeSimpleRequestFromPath {
// src: PC_PDB_2019 0x1424913f0

extern __declspec(thread) int32_t etMemContextS;

struct AutoMemContext
{
    int32_t iPrevContext;

    AutoMemContext(int32_t aiContext)
        : iPrevContext(etMemContextS)
    {
        etMemContextS = aiContext;
    }

    ~AutoMemContext()
    {
        etMemContextS = iPrevContext;
    }
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObj)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&apObj->uiRefCount));
    }

    static void Release(T* apObj)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apObj->uiRefCount)) == 0)
            apObj->DeleteThis();
    }
};

template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;

    T* operator->() const
    {
        return pPtr;
    }

    BSTSmartPointer& operator=(T* apNew)
    {
        T* pOld = pPtr;
        if (apNew != pOld)
        {
            if (apNew)
                Policy<T>::Acquire(apNew);
            pPtr = apNew;
            if (pOld)
                Policy<T>::Release(pOld);
        }
        return *this;
    }
};

class BSPathingAvoidNodeArray;

class BSPathingLocation
{
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;

    BSPathingLocation& operator=(const BSPathingLocation& aRhs);
};

struct BSVirtualPathingNode
{
    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;
};

class BSPathingSolution
{
public:
    uint32_t uiRefCount;
    uint32_t uiPad04;
    uint32_t uiCapacityFlags;
    uint32_t uiPad0c;
    union
    {
        BSVirtualPathingNode* pExternal;
        uint8_t kInternalBuffer[sizeof(BSVirtualPathingNode) * 2];
    };
    uint32_t uiSize;

    const BSVirtualPathingNode* GetData() const
    {
        return (uiCapacityFlags & 0x80000000u)
            ? reinterpret_cast<const BSVirtualPathingNode*>(kInternalBuffer)
            : pExternal;
    }

    const BSPathingLocation& GetLastLocation() const
    {
        uint32_t uiCount = uiSize;
        return GetData()[uiCount - 1].Location;
    }
};

struct BSPathingStart
{
    BSPathingLocation Location;
    float fTangent;
};

struct BSPathingGoal
{
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};




struct BSPathingActorAttributes
{
    uint64_t uiReserved00;
    uint64_t uiReserved08;
    uint64_t spLockData;
    uint32_t uiData;

    void SetFlag(uint32_t auiFlag)
    {
        uiData |= auiFlag;
    }
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    void DeleteThis()
    {
        delete this;
    }

    uint32_t uiRefCount;
    uint32_t uiPad0c;
    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes MovementParameters;
    BSPathingActorAttributes ActorAttributes;
    uint64_t aTrailingData[8];

    BSPathingRequest();

    void SetStartLocation(const BSPathingLocation& aLocation)
    {
        uint8_t uiSaved = Start.Location.uiClientData;
        Start.Location = aLocation;
        Start.Location.uiClientData = uiSaved;
    }

    void SetGoalLocation(const BSPathingLocation& aLocation)
    {
        uint8_t uiSaved = Goal.Location.uiClientData;
        Goal.Location = aLocation;
        Goal.Location.uiClientData = uiSaved;
    }

    static void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    static void operator delete(void* apMem)
    {
        MemoryManager::Instance().Deallocate(apMem, false);
    }
};

class BSPathing
{
public:
    virtual ~BSPathing();

    bool MakeSimpleRequestFromPath(
        const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspPath,
        BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRetRequest) const;
};

bool BSPathing::MakeSimpleRequestFromPath(
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspPath,
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRetRequest) const
{
    AutoMemContext kMemContext(0x4a);

    bool bResult = false;
    BSPathingSolution* pPath = aspPath.pPtr;
    if (pPath && pPath->uiSize > 1)
    {
        aspRetRequest = new BSPathingRequest();
        aspRetRequest->SetStartLocation(aspPath->GetData()[0].Location);
        aspRetRequest->SetGoalLocation(aspPath->GetLastLocation());
        aspRetRequest->MovementParameters.SetFlag(0x800);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSPathing_MakeSimpleRequestFromPath

// @f4 0x142492800  bspathfinding/BSPathfind.cpp:3408
namespace ns_BSPathing_PiecewiseSmoothPath_BSPathfind {
struct BSPathingLockData
{
    virtual ~BSPathingLockData();
    volatile long refCount;
};

struct BSPathSmootherRayCastParams
{
    uint64_t field00;
    BSPathingLockData* ptr;
    uint64_t field10;

    BSPathSmootherRayCastParams() : ptr(0) {}
    ~BSPathSmootherRayCastParams()
    {
        BSPathingLockData* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
        {
            delete p;
        }
    }
};

struct PathSmootherRayCastUsePreferredTris;
void PathSmootherRayCastUsePreferredTris_ctor(PathSmootherRayCastUsePreferredTris* self, const BSPathSmootherRayCastParams& params);
void PathSmootherRayCastUsePreferredTris_dtor(PathSmootherRayCastUsePreferredTris* self);

struct PathSmootherRayCastUsePreferredTris
{
    uint8_t data[0x28];

    explicit PathSmootherRayCastUsePreferredTris(const BSPathSmootherRayCastParams& params)
    {
        PathSmootherRayCastUsePreferredTris_ctor(this, params);
    }

    ~PathSmootherRayCastUsePreferredTris()
    {
        PathSmootherRayCastUsePreferredTris_dtor(this);
    }
};

struct BSPathingRequest;
struct BSPathingSolution;
struct NiPoint3;
struct NodesArray;
struct LinksArray;
struct BSPathing;

void BSPathingRequest_GetSmoothingParameters(const BSPathingRequest* req, BSPathSmootherRayCastParams& outParams);
bool BSPathing_PiecewiseSmoothPath_IPathSmootherRayCast_BSPathfind(
    const BSPathing* pathing,
    BSPathingRequest& arRequest,
    BSPathingSolution& arSolution,
    PathSmootherRayCastUsePreferredTris& arSmoother,
    const NiPoint3& arStartLocation,
    const NiPoint3& arGoalLocation,
    const NodesArray& arNodes,
    const LinksArray& arLinks);

struct BSPathing
{
    // src: PC_PDB_2019 0x142492800
    bool PiecewiseSmoothPath(
        BSPathingRequest& arRequest,
        BSPathingSolution& arSolution,
        const NiPoint3& arStartLocation,
        const NiPoint3& arGoalLocation,
        const NodesArray& arNodes,
        const LinksArray& arLinks) const;
};

bool BSPathing::PiecewiseSmoothPath(
    BSPathingRequest& arRequest,
    BSPathingSolution& arSolution,
    const NiPoint3& arStartLocation,
    const NiPoint3& arGoalLocation,
    const NodesArray& arNodes,
    const LinksArray& arLinks) const
{
    BSPathSmootherRayCastParams params;
    BSPathingRequest_GetSmoothingParameters(&arRequest, params);
    PathSmootherRayCastUsePreferredTris usePreferredTrisCast(params);
    return BSPathing_PiecewiseSmoothPath_IPathSmootherRayCast_BSPathfind(this, arRequest, arSolution, usePreferredTrisCast, arStartLocation, arGoalLocation, arNodes, arLinks);
}
}   // namespace ns_BSPathing_PiecewiseSmoothPath_BSPathfind

// @f4 0x142492af0  bspathfinding/BSPathfind.cpp:3484
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathing_PiecewiseSmoothPath_ITrianglePathSplitter {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// The scrap allocator functor reverts to the base table after each array operation.
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];
struct ScrapFunctor
{
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
    BSTArrayBase::IAllocatorFunctor& GetFunctor() { return *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(this); }
    explicit ScrapFunctor(BSScrapArrayAllocator* owner) : vtable(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), allocator(owner) {}
    void Release() { vtable = BSTArrayBase_IAllocatorFunctor_vftable; }
};
struct IPathSmootherRayCast;
struct ISmoothingRayValidator;
struct IPathingNodeGenerator;

class MovementMessage : public BSIntrusiveRefCounted
{
  public:
    virtual ~MovementMessage();
    virtual void GetMessageType();
    virtual unsigned GetType() const;
};

template <class T> struct BSTSmartPointerIntrusiveRefCount
{
    static void AddRef(T* p) { _InterlockedIncrement(Count(p)); }
    static long* Count(T* p) { return reinterpret_cast<long*>(&p->uiRefCount); }
    static long DecRef(T* p) { return _InterlockedDecrement(Count(p)); }
    static void Release(T* p)
    {
        if (p && DecRef(p) == 0)
            delete p;
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
  public:
    typedef RefCount<T> Policy;
    T* pPtr;
    void Set(T* value) { pPtr = value; }
    BSTSmartPointer() : pPtr(0) {}
    T* get() const { return pPtr; }
    T* operator->() const { return get(); }
    operator bool() const { return get() != 0; }

    ~BSTSmartPointer() { Policy::Release(get()); }
    BSTSmartPointer& operator=(const BSTSmartPointer& r)
    {
        T* old = get();
        T* p = r.get();
        if (p != old)
        {
            if (p)
                Policy::AddRef(p);
            Set(p);
            if (old)
                Policy::Release(old);
        }
        return *this;
    }
    void reset()
    {
        T* old = get();
        if (old)
        {
            Set(0);
            Policy::Release(old);
        }
    }
};

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
  public:
    __forceinline BSScrapArray() {}
    bool HasStorage() { return begin() != 0; }
    T& front() { return (*this)[0]; }
    const T& front() const { return (*this)[0]; }
    void SetSize(unsigned n) { size = n; }
    unsigned GetSize() const { return size; }
    const T& back() const { return (*this)[GetSize() - 1]; }
    __forceinline explicit BSScrapArray(unsigned count)
    {
        SetSize(0);
        ScrapFunctor functor(&GetAllocator());
        bool ok = InitialReserve(functor.GetFunctor(), count, sizeof(T));
        functor.Release();
        if (ok)
        {
            for (unsigned i = 0; i < count; ++i)
                Construct(i);
            SetSize(count);
        }
    }
    __forceinline void Reserve(unsigned count)
    {
        ScrapFunctor functor(&GetAllocator());
        InitialReserve(functor.GetFunctor(), count, sizeof(T));
        functor.Release();
    }
    __forceinline void Construct(unsigned index, const T& item) { new (&(*this)[index]) T(item); }
    __forceinline void Construct(unsigned index) { new (&(*this)[index]) T; }
    __forceinline uint32_t AddSlot()
    {
        ScrapFunctor functor(&GetAllocator());
        uint32_t index = AddUninitialized(functor.GetFunctor(), GetAllocator().QAllocSize(), sizeof(T));
        functor.Release();
        return index;
    }
    __forceinline void Add(const T& item)
    {
        uint32_t index = AddSlot();
        if (index != 0xffffffff)
            Construct(index, item);
    }
    __forceinline void AddDefault()
    {
        uint32_t index = AddSlot();
        if (index != 0xffffffff)
            Construct(index);
    }
    static __forceinline void DestroyRange(T* p, unsigned n)
    {
        for (unsigned i = 0; i < n; ++i)
            p[i].~T();
    }
    __forceinline ~BSScrapArray()
    {
        if (HasStorage())
        {
            DestroyRange(begin(), GetSize());
            Deallocate();
            SetSize(0);
        }
    }
    BSScrapArrayAllocator& GetAllocator() { return *this; }
    const BSScrapArrayAllocator& GetAllocator() const { return *this; }
    const T* GetBuffer() const { return static_cast<const T*>(GetAllocator().data); }
    T* GetBuffer() { return static_cast<T*>(GetAllocator().QBuffer()); }
    T* begin() { return GetBuffer(); }
    const T* begin() const { return GetBuffer(); }
    const T* GetAt(unsigned i) const { return begin() + i; }
    T* GetAt(unsigned i) { return begin() + i; }
    T& operator[](unsigned i) { return *GetAt(i); }
    const T& operator[](unsigned i) const { return *GetAt(i); }
};

struct BSFastNavmeshTriangleHandle
{
    void* pNavmesh;
    unsigned short usTriangle;
    unsigned short GetTriangle() const { return usTriangle; }
    void* GetNavmesh() const { return pNavmesh; }
    BSFastNavmeshTriangleHandle() {}
    BSFastNavmeshTriangleHandle(const BSFastNavmeshTriangleHandle& r)
        : pNavmesh(r.GetNavmesh()), usTriangle(r.GetTriangle())
    {
    }
    BSFastNavmeshTriangleHandle& operator=(const BSFastNavmeshTriangleHandle& r)
    {
        pNavmesh = r.GetNavmesh();
        usTriangle = r.GetTriangle();
        return *this;
    }
};
struct BSFastNavmeshTriLocation
{
    BSFastNavmeshTriangleHandle hTriangle;
    NiPoint3 Location;
    const BSFastNavmeshTriangleHandle& GetHandle() const { return hTriangle; }
    const NiPoint3& GetPosition() const { return Location; }
    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& rhs)
        : hTriangle(rhs.GetHandle()), Location(rhs.GetPosition())
    {
    }
    BSFastNavmeshTriLocation& operator=(const BSFastNavmeshTriLocation& rhs)
    {
        hTriangle = rhs.GetHandle();
        Location = rhs.GetPosition();
        return *this;
    }
};
struct BSFastNavmeshEdgeHandle
{
    BSFastNavmeshTriangleHandle hTriangle;
    int iEdge;
};

struct SplitLocation
{
    BSFastNavmeshTriLocation TriLocation;
    BSTSmartPointer<MovementMessage> spAction;
    SplitLocation() {}
    const BSFastNavmeshTriLocation& GetLocation() const { return TriLocation; }
    const BSTSmartPointer<MovementMessage>& GetAction() const { return spAction; }
    BSFastNavmeshTriLocation& GetLocation() { return TriLocation; }
    BSTSmartPointer<MovementMessage>& GetAction() { return spAction; }
    void CopyPosition(const NiPoint3& pos)
    {
        TriLocation.Location.x = pos.x;
        TriLocation.Location.y = pos.y;
        TriLocation.Location.z = pos.z;
    }
    SplitLocation& operator=(const SplitLocation& r)
    {
        TriLocation.hTriangle = r.GetLocation().GetHandle();
        CopyPosition(r.GetLocation().GetPosition());
        GetAction() = r.GetAction();
        return *this;
    }
};
struct SplitData
{
    SplitLocation First;
    SplitLocation Second;
};
struct Segment
{
    __forceinline Segment() {}
    void SetStart(const SplitLocation& start) { GetStart() = start; }
    void SetEnd(const SplitLocation& end) { GetEnd() = end; }
    SplitLocation& GetStart() { return Start; }
    SplitLocation& GetEnd() { return End; }
    BSScrapArray<BSFastNavmeshTriLocation>& GetNodes() { return Nodes; }
    BSScrapArray<BSFastNavmeshEdgeHandle>& GetLinks() { return Links; }
    void AddNode(const BSFastNavmeshTriLocation& node) { GetNodes().Add(node); }
    void AddLink(const BSFastNavmeshEdgeHandle& link) { GetLinks().Add(link); }
    __forceinline ~Segment() {}
    SplitLocation Start;
    SplitLocation End;
    BSScrapArray<BSFastNavmeshTriLocation> Nodes;
    BSScrapArray<BSFastNavmeshEdgeHandle> Links;
};

class BSPathingNode
{
  public:
    ~BSPathingNode();
    void SetActionAtNode(const BSTSmartPointer<MovementMessage>& aspActionAtNode);
    char pad00[0x30];
    BSTSmartPointer<MovementMessage> spAction;
    char pad38[0x10];
};
// AppendTo receives the destination array at its first member, the node buffer pointer.
extern bool BSTArray_AppendTo_BSPathingNode(const BSScrapArray<BSPathingNode>* self, void* arDestArray);

class BSPathingSolution
{
  public:
    char pad00[0x90];
    BSPathingNode* GetLastNode();
    BSPathingNode* pNodes;
    uint32_t uiNodeCapacity;
    uint32_t pad9c;
    uint32_t uiNodeCount;
};
class MovementMessageJump : public MovementMessage
{
  public:
    static unsigned GetClassType();
};

struct ITrianglePathSplitter
{
    virtual ~ITrianglePathSplitter();
    virtual bool SplitPath(const BSFastNavmeshTriLocation& arFrom, const BSFastNavmeshEdgeHandle& arLink,
                           const BSFastNavmeshTriLocation& arTo, SplitData& arSplitData);
    virtual bool SetupSegment(const Segment& arSegment, BSScrapArray<BSPathingNode>& arNodes,
                              ISmoothingRayValidator*& aprValidator, IPathingNodeGenerator*& aprGenerator);
};

class BSPathSmootherPOVSearch;
extern void BSPathSmootherPOVSearch_ctor(BSPathSmootherPOVSearch* self, BSPathingRequest& arRequest,
                          BSScrapArray<BSFastNavmeshEdgeHandle>& arBadNodes,
                          const BSScrapArray<BSFastNavmeshTriLocation>& arNodes,
                          const BSScrapArray<BSFastNavmeshEdgeHandle>& arLinks, IPathSmootherRayCast& arRayCast,
                          ISmoothingRayValidator& arValidator, IPathingNodeGenerator& arGenerator);
extern void BSPathSmootherPOVSearch_dtor(BSPathSmootherPOVSearch* self);
class BSPathSmootherPOVSearch
{
  public:
    __forceinline BSPathSmootherPOVSearch(BSPathingRequest& arRequest,
                                          BSScrapArray<BSFastNavmeshEdgeHandle>& arBadNodes,
                                          const BSScrapArray<BSFastNavmeshTriLocation>& arNodes,
                                          const BSScrapArray<BSFastNavmeshEdgeHandle>& arLinks,
                                          IPathSmootherRayCast& arRayCast, ISmoothingRayValidator& arValidator,
                                          IPathingNodeGenerator& arGenerator)
    {
        BSPathSmootherPOVSearch_ctor(this, arRequest, arBadNodes, arNodes, arLinks, arRayCast, arValidator, arGenerator);
    }
    __forceinline ~BSPathSmootherPOVSearch() { BSPathSmootherPOVSearch_dtor(this); }
    bool SmoothPath(const BSFastNavmeshTriLocation& arStartTriLocation,
                    const BSFastNavmeshTriLocation& arGoalTriLocation);
    char pad00[0x300];
};

class BSPathing
{
  public:
    bool PiecewiseSmoothPath(BSPathingRequest& arRequest, BSPathingSolution& arSolution,
                             IPathSmootherRayCast& arPreferredRayCast, ITrianglePathSplitter& arPathSplitter,
                             const NiPoint3& arStartLocation, const NiPoint3& arGoalLocation,
                             BSScrapArray<BSFastNavmeshEdgeHandle>& arBadNodes,
                             const BSScrapArray<BSFastNavmeshTriLocation>& arNodes,
                             const BSScrapArray<BSFastNavmeshEdgeHandle>& arLinks) const;
};

// src: PC_PDB_2019 0x142492af0
bool BSPathing::PiecewiseSmoothPath(BSPathingRequest& arRequest, BSPathingSolution& arSolution,
                                    IPathSmootherRayCast& arPreferredRayCast, ITrianglePathSplitter& arPathSplitter,
                                    const NiPoint3& arStartLocation, const NiPoint3& arGoalLocation,
                                    BSScrapArray<BSFastNavmeshEdgeHandle>& arBadNodes,
                                    const BSScrapArray<BSFastNavmeshTriLocation>& arNodes,
                                    const BSScrapArray<BSFastNavmeshEdgeHandle>& arLinks) const
{
    BSScrapArray<Segment> Segments(1);
    Segments.front().GetStart().GetLocation() = arNodes.front();
    Segments.front().GetStart().GetLocation().Location = arStartLocation;
    Segments.front().GetStart().GetAction().reset();
    unsigned currentSegment = 0;
    for (unsigned i = 0; i < arLinks.GetSize(); ++i)
    {
        SplitData splitData;
        const BSFastNavmeshEdgeHandle* links = arLinks.begin();
        const BSFastNavmeshTriLocation& from = arNodes.begin()[i];
        if (!arPathSplitter.SplitPath(from, links[i], arNodes[i + 1], splitData))
        {
            Segments[currentSegment].AddNode(arNodes[i]);
            Segments[currentSegment].AddLink(arLinks[i]);
        }
        else
        {
            Segments[currentSegment].AddNode(arNodes[i]);
            Segments[currentSegment].SetEnd(splitData.First);
            Segments.AddDefault();
            ++currentSegment;
            Segments[currentSegment].SetStart(splitData.Second);
        }
    }
    Segments[currentSegment].AddNode(arNodes.back());
    Segments[currentSegment].GetEnd().GetLocation() = arNodes.back();
    Segments[currentSegment].GetEnd().GetLocation().Location = arGoalLocation;
    Segments[currentSegment].GetEnd().GetAction().reset();
    bool result = true;
    for (unsigned segmentIndex = 0; segmentIndex < Segments.GetSize() && result; ++segmentIndex)
    {
        const Segment& segment = Segments.begin()[segmentIndex];
        BSScrapArray<BSPathingNode> segmentNodes;
        segmentNodes.Reserve(32);
        ISmoothingRayValidator* prayValidator = 0;
        IPathingNodeGenerator* pnodeGenerator = 0;
        result = arPathSplitter.SetupSegment(segment, segmentNodes, prayValidator, pnodeGenerator);
        if (result)
        {
            BSPathSmootherPOVSearch pathSmoother(arRequest, arBadNodes, Segments[segmentIndex].GetNodes(),
                                                 Segments[segmentIndex].GetLinks(), arPreferredRayCast, *prayValidator,
                                                 *pnodeGenerator);
            result = pathSmoother.SmoothPath(Segments[segmentIndex].GetStart().GetLocation(),
                                             Segments[segmentIndex].GetEnd().GetLocation());
            if (segmentNodes.GetSize() >= 2)
            {
                unsigned firstIndex = arSolution.uiNodeCount;
                BSTArray_AppendTo_BSPathingNode(&segmentNodes, &arSolution.pNodes);
                unsigned newCount = arSolution.uiNodeCount;
                arSolution.pNodes[firstIndex].SetActionAtNode(Segments[segmentIndex].GetStart().GetAction());
                if (result)
                    arSolution.pNodes[newCount - 1].SetActionAtNode(Segments[segmentIndex].GetEnd().GetAction());
            }
            else if (segmentIndex != 0 && arSolution.GetLastNode()->spAction &&
                     arSolution.GetLastNode()->spAction->GetType() == MovementMessageJump::GetClassType())
            {
                arSolution.GetLastNode()->SetActionAtNode(BSTSmartPointer<MovementMessage>());
            }
        }
    }
    return result;
}
}   // namespace ns_BSPathing_PiecewiseSmoothPath_ITrianglePathSplitter
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142493f30  bspathfinding/BSPathfind.cpp:3708
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathing_BuildNavmeshInfoPathUsingPrecomputedPaths {
#define BSTARRAY_SPECIAL_MEMBERS

class BSNavmeshInfo;

class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    volatile long uiRefCount;
};

class BSPathingDoor : public BSIntrusiveRefCounted {
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apObject) {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0) {
            delete apObject;
        }
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        RefCountPolicy::Release(pObject);
    }

    T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->QBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
    }

    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& arDest) const;

    void Clear() {
        T* pData = static_cast<T*>(this->QBuffer());
        if (pData) {
            uint32_t uiCount = this->size;
            for (uint32_t i = 0; i < uiCount; ++i) {
                pData[i].~T();
            }
            this->size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) {
        return static_cast<T*>(this->QBuffer())[auiIndex];
    }

    const T& operator[](uint32_t auiIndex) const {
        return this->QBuffer()[auiIndex];
    }
};

template <>
BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::~BSTArray();

template <class Allocator>
struct BSNavmeshInfoPathBase {
    BSTArray<const BSNavmeshInfo*, Allocator> NavmeshInfoA;
    BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, Allocator> DoorsA;
};

struct BSScrapNavmeshInfoPath : public BSNavmeshInfoPathBase<BSScrapArrayAllocator> {
    BSScrapNavmeshInfoPath();
};

class BSPathing {
public:
    enum DOOR_LOCK_DISPOSITION {
        DOOR_LOCK_DISPOSITION_0 = 0
    };

    bool BuildNavmeshInfoPathUsingPrecomputedPaths(
        BSPathingLockData* apActorLockData,
        NiPoint3 const& arStartLocation,
        BSNavmeshInfo const* apStartMesh,
        NiPoint3 const& arGoalLocation,
        BSNavmeshInfo const* apGoalMesh,
        BSScrapNavmeshInfoPath& arOutNavmeshInfoPath,
        BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisposition);
};

class BSNavmeshInfoSearch {
public:
    virtual ~BSNavmeshInfoSearch();

    bool Pathfind(
        BSPathingLockData* apActorLockData,
        NiPoint3 const& arStartLocation,
        BSNavmeshInfo const* apStartMesh,
        NiPoint3 const& arGoalLocation,
        BSNavmeshInfo const* apGoalMesh,
        BSScrapNavmeshInfoPath& arOutNavmeshInfoPath,
        BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisposition,
        bool abReverse);
};

class BSPrecomputedNavmeshInfoSearch : public BSNavmeshInfoSearch {
public:
    BSPrecomputedNavmeshInfoSearch();
    virtual ~BSPrecomputedNavmeshInfoSearch();

    uint8_t m_data[0x238];
};

class BSPrecomputedNavmeshInfoPathMap {
public:
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* GetPrecomputedPath(
        const BSNavmeshInfo* apStart,
        const BSNavmeshInfo* apGoal) const;
};

extern BSPrecomputedNavmeshInfoPathMap* BSTSingletonExplicit_pInstanceS_BSPrecomputedNavmeshInfoPathMap;

namespace BSPrecomputedNavmeshInfoPathUtils {
    bool ReversePath(const BSScrapNavmeshInfoPath& arSource, BSScrapNavmeshInfoPath& arDest);
    bool MergePaths(const BSScrapNavmeshInfoPath& arFirst, const BSScrapNavmeshInfoPath& arSecond, BSScrapNavmeshInfoPath& arDest);
    bool MergePaths(const BSScrapNavmeshInfoPath& arFirst, const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>& arMiddle, const BSScrapNavmeshInfoPath& arSecond, BSScrapNavmeshInfoPath& arDest);
}

// src: PC_PDB_2019 0x142493f30
bool BSPathing::BuildNavmeshInfoPathUsingPrecomputedPaths(
    BSPathingLockData* apActorLockData,
    NiPoint3 const& arStartLocation,
    BSNavmeshInfo const* apStartMesh,
    NiPoint3 const& arGoalLocation,
    BSNavmeshInfo const* apGoalMesh,
    BSScrapNavmeshInfoPath& arOutNavmeshInfoPath,
    BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisposition)
{
    BSPrecomputedNavmeshInfoSearch searchToStartOfPrecomputed;
    bool bFoundPath = searchToStartOfPrecomputed.Pathfind(
        apActorLockData,
        arStartLocation,
        apStartMesh,
        arGoalLocation,
        apGoalMesh,
        arOutNavmeshInfoPath,
        aeDoorLockDisposition,
        false);

    if (bFoundPath) {
        const BSNavmeshInfo* pStartPrecomputed = arOutNavmeshInfoPath.NavmeshInfoA[arOutNavmeshInfoPath.NavmeshInfoA.size - 1];
        if (pStartPrecomputed != apGoalMesh) {
            BSScrapNavmeshInfoPath pathToStart;
            arOutNavmeshInfoPath.NavmeshInfoA.CopyTo(pathToStart.NavmeshInfoA);
            arOutNavmeshInfoPath.DoorsA.CopyTo(pathToStart.DoorsA);
            arOutNavmeshInfoPath.NavmeshInfoA.Clear();
            arOutNavmeshInfoPath.DoorsA.Clear();

            BSScrapNavmeshInfoPath pathToGoal;
            BSPrecomputedNavmeshInfoSearch searchToGoalOfPrecomputed;
            bFoundPath = searchToGoalOfPrecomputed.Pathfind(
                apActorLockData,
                arGoalLocation,
                apGoalMesh,
                arStartLocation,
                apStartMesh,
                pathToGoal,
                aeDoorLockDisposition,
                true);

            if (bFoundPath) {
                const BSNavmeshInfo* pGoalPrecomputed = pathToGoal.NavmeshInfoA[pathToGoal.NavmeshInfoA.size - 1];
                if (pGoalPrecomputed != apStartMesh) {
                    if (pStartPrecomputed == pGoalPrecomputed) {
                        bFoundPath = BSPrecomputedNavmeshInfoPathUtils::MergePaths(pathToStart, pathToGoal, arOutNavmeshInfoPath);
                    } else {
                        const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pPrecomputedPath =
                            BSTSingletonExplicit_pInstanceS_BSPrecomputedNavmeshInfoPathMap->GetPrecomputedPath(pStartPrecomputed, pGoalPrecomputed);
                        bFoundPath = (pPrecomputedPath != 0);
                        if (bFoundPath) {
                            bFoundPath = BSPrecomputedNavmeshInfoPathUtils::MergePaths(
                                pathToStart, *pPrecomputedPath, pathToGoal, arOutNavmeshInfoPath);
                        }
                    }
                } else {
                    bFoundPath = BSPrecomputedNavmeshInfoPathUtils::ReversePath(pathToGoal, arOutNavmeshInfoPath);
                }
            }
        }
    }

    return bFoundPath;
}
}   // namespace ns_BSPathing_BuildNavmeshInfoPathUsingPrecomputedPaths
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424944e0  bspathfinding/BSPathfind.cpp:3171
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TrianglePathWaterAndLedgeSplitter_ShouldSplit {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 edec9b8. Partial navmesh through triangles.
enum EDGE_EXTRA_INFO_TYPE
{
    EIT_INVALID = -1,
    EIT_PORTAL = 0,
    EIT_LEDGE_UP = 1,
    EIT_LEDGE_DOWN = 2,
    EIT_ENABLE_DISABLE_PORTAL = 3
};

template<class T> static __forceinline T& item(const BSTArray<T,BSTArrayHeapAllocator>& a, unsigned index)
{
    return static_cast<T*>(a.data)[index];
}

struct BSNavmeshVertex {
  NiPoint3 Location;
};
struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};

struct BSNavmesh : BSIntrusiveRefCounted {
    virtual ~BSNavmesh();
    BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator> Triangles;

    const BSNavmeshTriangle* getTriangle(unsigned short id) const { return &item(Triangles,id); }
    __forceinline void getCenter(unsigned short id, NiPoint3& out) const {
        const BSNavmeshTriangle& tri = item(Triangles,id);
        out = item(Vertices,tri.Vertices[0]).Location;
        const NiPoint3& b = item(Vertices,tri.Vertices[1]).Location;
        out.x += b.x; out.y += b.y; out.z += b.z;
        const NiPoint3& c = item(Vertices,tri.Vertices[2]).Location;
        out.x += c.x; out.y += c.y; out.z += c.z;
        out.x *= 0.333333f; out.y *= 0.333333f; out.z *= 0.333333f;
    }
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(const struct BSFastNavmeshEdgeHandle& arEdge);
    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle& arEdge, BSFastNavmeshEdgeHandle& arMatch);
    bool GetEdgeVertices(unsigned short ausTri, int aiEdge, NiPoint3* apV1, NiPoint3* apV2);
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

struct BSNavmeshMath {
    static bool LineSegmentToLine2DIntersection(const NiPoint3& a, const NiPoint3& b, const NiPoint3& c, const NiPoint3& d, float& arT);
};

class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage();
};
class MovementMessageJump : public MovementMessage, public IPathFollowerAction {
public:
    MovementMessageJump(float afJumpHeight, bool abClampJumpDistance);
    float fJumpHeight;
    bool ClampJumpDistance;
};
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy> class BSTSmartPointer;
template<> class BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount> {
public:
    const BSTSmartPointer& BSTSmartPointer_operator_assign_MovementMessage_BSTSmartPointerIntrusiveRefCount_MovementControllerNPC_2(MovementMessage*);
    BSTSmartPointer& reset(decltype(nullptr)) {
        if (pPtr != nullptr) {
            MovementMessage* old = pPtr;
            pPtr = nullptr;
            if (old && !_InterlockedDecrement(reinterpret_cast<long*>(&old->uiRefCount))) delete old;
        }
        return *this;
    }
    MovementMessage* pPtr;
};
struct TrianglePathSplitLocationAndAction {
    BSFastNavmeshTriLocation Location;
    BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount> spAction;
};
struct TrianglePathSplitData {
    TrianglePathSplitLocationAndAction Start;
    TrianglePathSplitLocationAndAction End;
};

class BSPathing {
public:
    bool FindBestActorLocationFromTriangleEdge(const BSFastNavmeshEdgeHandle& arEdge, float afA, float afB, BSFastNavmeshTriLocation& arOut);
};
extern "C" BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

void* AllocateDefaultAlignedBytes(unsigned __int64 aSize);

static_assert(sizeof(BSFastNavmeshTriLocation)==32 && sizeof(BSFastNavmeshEdgeHandle)==24,"handles");
static_assert(sizeof(MovementMessageJump)==32 && sizeof(TrianglePathSplitData)==80,"split");
struct ITrianglePathSplitter {
    virtual ~ITrianglePathSplitter();
    virtual bool ShouldSplit(const BSFastNavmeshTriLocation& arSourceNode, const BSFastNavmeshEdgeHandle& arLink, const BSFastNavmeshTriLocation& arDestNode, TrianglePathSplitData& arOutSplitData) = 0;
};

struct TrianglePathWaterAndLedgeSplitter : ITrianglePathSplitter {
    const class BSPathingRequest& rRequest;
    float fActorRadius;
    virtual bool ShouldSplit(const BSFastNavmeshTriLocation& arSourceNode, const BSFastNavmeshEdgeHandle& arLink, const BSFastNavmeshTriLocation& arDestNode, TrianglePathSplitData& arOutSplitData);
};

// src: PC_PDB_2019 0x1424944e0
bool TrianglePathWaterAndLedgeSplitter::ShouldSplit(const BSFastNavmeshTriLocation& arSourceNode, const BSFastNavmeshEdgeHandle& arLink, const BSFastNavmeshTriLocation& arDestNode, TrianglePathSplitData& arOutSplitData)
{
    NiPoint3 vert2;
    NiPoint3 vert1;
    float fpreferredParamFromEdge;
    NiPoint3 prevTriCenter;
    BSFastNavmeshEdgeHandle matchingEdge;
    NiPoint3 nextTriCenter;
    NiPoint3 matchingVert2;
    NiPoint3 matchingVert1;
    BSFastNavmeshTriLocation endLocation;
    float fpreferredParamToMatchingEdge;
    BSFastNavmeshTriLocation startLocation;
    const BSNavmeshTriangle* pSrcTri = arSourceNode.pNavMesh->getTriangle(arSourceNode.usTriangle);
    const BSNavmeshTriangle* pDstTri = arDestNode.pNavMesh->getTriangle(arDestNode.usTriangle);
    BSFastNavmeshEdgeHandle kProbe;
    kProbe.pNavMesh = arSourceNode.pNavMesh;
    kProbe.usTriangle = arSourceNode.usTriangle;
    kProbe.iEdgeIndex = arLink.iEdgeIndex;
    EDGE_EXTRA_INFO_TYPE iType = BSNavmesh::GetEdgeType(kProbe);
    bool bOk;
    if (pSrcTri && pDstTri && (iType == EIT_LEDGE_DOWN || ((pDstTri->ucTraversalFlags ^ pSrcTri->ucTraversalFlags) & 4))) {
        bOk = arLink.pNavMesh->GetEdgeVertices(arLink.usTriangle, arLink.iEdgeIndex, &vert1, &vert2);
        if (bOk) {
            arSourceNode.pNavMesh->getCenter(arSourceNode.usTriangle,prevTriCenter);
            arDestNode.pNavMesh->getCenter(arDestNode.usTriangle,nextTriCenter);
            fpreferredParamFromEdge = FLT_MAX;
            if (!BSNavmeshMath::LineSegmentToLine2DIntersection(vert1, vert2, prevTriCenter, nextTriCenter, fpreferredParamFromEdge))
                fpreferredParamFromEdge = 0.5f;
            bOk = BSNavmesh::GetMatchingEdge(arLink, matchingEdge);
            if (bOk) {
                bOk = matchingEdge.pNavMesh->GetEdgeVertices(matchingEdge.usTriangle, matchingEdge.iEdgeIndex, &matchingVert1, &matchingVert2);
                if (bOk) {
                    fpreferredParamToMatchingEdge = FLT_MAX;
                    if (!BSNavmeshMath::LineSegmentToLine2DIntersection(matchingVert1, matchingVert2, prevTriCenter, nextTriCenter, fpreferredParamToMatchingEdge))
                        fpreferredParamToMatchingEdge = 0.5f;
                    bool bJump = iType == EIT_LEDGE_DOWN;
                    if (BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->FindBestActorLocationFromTriangleEdge(arLink, fpreferredParamFromEdge, bJump ? 1.0f : fActorRadius, startLocation) &&
                        BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->FindBestActorLocationFromTriangleEdge(matchingEdge, fpreferredParamToMatchingEdge, fActorRadius, endLocation)) {
                        arOutSplitData.Start.Location.pNavMesh = startLocation.pNavMesh;
                        arOutSplitData.Start.Location.usTriangle = startLocation.usTriangle;
                        arOutSplitData.Start.Location.Location = startLocation.Location;
                        bOk = true;
                        if (bJump) {
                            void* pMem = AllocateDefaultAlignedBytes(sizeof(MovementMessageJump));
                            MovementMessage* pMsg = pMem ? new (pMem) MovementMessageJump(16.0f, bOk) : 0;
                            arOutSplitData.Start.spAction.BSTSmartPointer_operator_assign_MovementMessage_BSTSmartPointerIntrusiveRefCount_MovementControllerNPC_2(pMsg);
                        } else {
                            arOutSplitData.Start.spAction.reset(nullptr);
                        }
                        arOutSplitData.End.Location.pNavMesh = endLocation.pNavMesh;
                        arOutSplitData.End.Location.usTriangle = endLocation.usTriangle;
                        arOutSplitData.End.Location.Location = endLocation.Location;
                        arOutSplitData.End.spAction.reset(nullptr);
                    } else {
                        bOk = false;
                    }
                }
            }
        }
    } else {
        bOk = false;
    }
    return bOk;
}
}   // namespace ns_TrianglePathWaterAndLedgeSplitter_ShouldSplit
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424959e0  bscore/BSTArray.inl:219
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_AppendTo_BSPathingNode {
// src: PC_PDB_2019 0x1424959e0
#define BSTARRAY_SPECIAL_MEMBERS

class BSPathingNode {
public:
    BSPathingNode(const BSPathingNode& arSource);

    char cData[0x48];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<BSPathingNode, BSScrapArrayAllocator>::AppendTo<BSPathingNode, BSTArrayHeapAllocator>(
    BSTArray<BSPathingNode, BSTArrayHeapAllocator>&) const;
}   // namespace ns_BSTArray_AppendTo_BSPathingNode
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142498480  bspathfinding/BSPathfind.cpp:2156
namespace ns_ForEachEdgeWithinRadius_BSPathingLocation {
struct QueueAllocator {
  void *heap;
  void BSTObjectArenaScrapAllocBase_ctor();
  QueueAllocator() { BSTObjectArenaScrapAllocBase_ctor(); }
};
template <class T> struct ChunkQueue {
  struct Chunk {
    T entries[32];
    Chunk *next;
  };
  struct Iterator {
    T *entry;
    Chunk *block;
    Iterator(T *p, Chunk *c) : entry(p), block(c) {}
    T &operator*() const { return *entry; }
    bool operator!=(const Iterator &other) const {
      return entry != other.entry;
    }
    Iterator &operator++() {
      if (++entry >= block->entries + 32) {
        block = block->next;
        if (block)
          entry = block->entries;
      }
      return *this;
    }
  };
  QueueAllocator allocator;
  Chunk *head, **tailLink, *tail, *freeBlocks;
  T *write, *read;
  unsigned count;
  ChunkQueue()
      : head(0), tailLink(&head), tail(0), freeBlocks(0), write(0), read(0),
        count(0) {}
  Iterator end() const {
    T *limit = write;
    if (tail && limit >= tail->entries + 32 && tail->next)
      limit = tail->next->entries;
    return Iterator(limit, 0);
  }
  Iterator begin() const {
    return read == write ? end() : Iterator(head ? read : 0, head);
  }
};

class BSNavmesh {
public:
  struct Methods {
    void (*destroy)(BSNavmesh *, unsigned);
  } *methods;
  long references;
};
struct MeshRef {
  BSNavmesh *ptr;
  MeshRef(const MeshRef &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->references);
  }
};
struct MeshQueue : ChunkQueue<MeshRef> {
  void BSTObjectArena_dtor_BSNavmesh();
};
struct MeshWorld {
  struct Methods {
    void *other[7];
    void (*nearby)(MeshWorld *, const BSPathingLocation &, float, MeshQueue &);
  } *methods;
};
extern MeshWorld *BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 71; }
  ~MemoryContext() { etMemContextS = previous; }
};
extern const void *FindTriangleForLocationTraversableFilter_vftable[];
struct FindTriangleForLocationTraversableFilter {
  const void **methods;
  float distance, height;
  unsigned char flags;
  FindTriangleForLocationTraversableFilter(unsigned char traversal)
      : methods(FindTriangleForLocationTraversableFilter_vftable), distance(0.0f), height(64.0f),
        flags(traversal) {
    if (traversal & 8)
      distance = FLT_MAX;
  }
};
bool BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(BSPathingLocation *,
                   FindTriangleForLocationTraversableFilter &);
namespace BSPathing {
struct EdgeFoundVisitor;
}
typedef bool SelectEdge(BSNavmesh *, unsigned short, int,
                        const BSNavmeshTriangle &, unsigned char);
bool ForEachEdgeWithinRadius_BSTSmartPointer(SelectEdge &, const MeshRef &, const NiPoint3 &, float,
                   unsigned char, BSPathing::EdgeFoundVisitor &);
namespace {
// src: PC_PDB_2019 0x142498480
template <class F>
void ForEachEdgeWithinRadius(F &arSelectionFunctor,
                             BSPathingLocation &arLocation, float afRadius,
                             unsigned char aucActorTraversalFlags,
                             BSPathing::EdgeFoundVisitor &arVisitor) {
  MemoryContext context;
  FindTriangleForLocationTraversableFilter filter(aucActorTraversalFlags);
  bool more = BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(&arLocation, filter);
  if (more) {
    MeshQueue meshesA;
    BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS->methods->nearby(BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS, arLocation, afRadius,
                                   meshesA);
    for (const MeshRef &source : meshesA) {
      MeshRef cur(source);
      BSNavmesh *owned = cur.ptr;
      if (!more) {
        if (owned && !_InterlockedDecrement(&owned->references))
          cur.ptr->methods->destroy(cur.ptr, 1);
        break;
      }
      more = ForEachEdgeWithinRadius_BSTSmartPointer(arSelectionFunctor, cur, arLocation.Location,
                           afRadius, aucActorTraversalFlags, arVisitor);
      if (owned && !_InterlockedDecrement(&owned->references))
        cur.ptr->methods->destroy(cur.ptr, 1);
    }
    meshesA.BSTObjectArena_dtor_BSNavmesh();
  }
}
template void
ForEachEdgeWithinRadius<SelectEdge>(SelectEdge &, BSPathingLocation &, float,
                                    unsigned char,
                                    BSPathing::EdgeFoundVisitor &);
} // namespace
}   // namespace ns_ForEachEdgeWithinRadius_BSPathingLocation

// @f4 0x1424986e0  bspathfinding/BSPathfind.cpp:2100
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_ForEachEdgeWithinRadius_BSTSmartPointer {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    MemoryContext() : previous(etMemContextS) { etMemContextS = 71; }
    ~MemoryContext() { etMemContextS = previous; }
};

struct BSNavmeshTriangle {
    unsigned short Vertices[3], Triangles[3];
    float fHeight;
    unsigned TriangleFlags;
    unsigned char ucTraversalFlags;
    bool IsDeleted() const { return static_cast<unsigned char>(TriangleFlags >> 5) & 1; }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
  public:
    ~BSScrapArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
    T &operator[](unsigned index) { return static_cast<T *>(this->data)[index]; }
};

struct BSNavmeshVertex;
class BSNavmesh : public BSIntrusiveRefCounted {
  public:
    virtual ~BSNavmesh();
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    BSNavmeshTriangle *GetTriangle(unsigned short index) const {
        return static_cast<BSNavmeshTriangle *>(Triangles.data) + index;
    }
    void GetTrianglesForAABB(const NiPoint3 &, const NiPoint3 &,
                             BSScrapArray<unsigned short> &) const;
};

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer;
template <> class BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> {
  public:
    BSNavmesh *pPtr;
};
typedef BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> MeshRef;

namespace BSPathing {
struct EdgeFoundVisitor {
    virtual ~EdgeFoundVisitor();
    virtual int Visit(BSNavmesh *, unsigned short, int) = 0;
};
} // namespace BSPathing
typedef bool SelectEdge(BSNavmesh *, unsigned short, int, const BSNavmeshTriangle &, unsigned char);
namespace {
template <class F>
bool ForEachEdgeWithinRadius(F &, const MeshRef &, const NiPoint3 &, float, unsigned char,
                             BSPathing::EdgeFoundVisitor &);

// src: PC_PDB_2019 0x1424986e0
template <>
bool ForEachEdgeWithinRadius<SelectEdge>(SelectEdge &arSelectionFunctor, const MeshRef &aspMesh,
                                         const NiPoint3 &arLocation, float afRadius,
                                         unsigned char aucActorTraversalFlags,
                                         BSPathing::EdgeFoundVisitor &arVisitor) {
    MemoryContext context;
    BSNavmesh *mesh = aspMesh.pPtr;
    float bound = afRadius * 1.41421356f;
    BSScrapArray<unsigned short> trianglesA;
    const float &x = arLocation.x;
    const float &y = arLocation.y;
    const float &z = arLocation.z;
    mesh->GetTrianglesForAABB(NiPoint3(x - bound, y - bound, z), NiPoint3(x + bound, y + bound, z),
                              trianglesA);

    bool more = true;
    unsigned count = trianglesA.size;
    for (unsigned i = 0; i < count && more; ++i) {
        unsigned short index = trianglesA[i];
        const BSNavmeshTriangle *triangle = mesh->GetTriangle(index);
        if (triangle && !triangle->IsDeleted()) {
            for (int edge = 0; edge < 3 && more; ++edge) {
                if (arSelectionFunctor(mesh, index, edge, *triangle, aucActorTraversalFlags))
                    more = arVisitor.Visit(mesh, index, edge) == 1;
            }
        }
    }
    return more;
}
} // namespace
}   // namespace ns_ForEachEdgeWithinRadius_BSTSmartPointer
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142499a50  bspathfinding/BSPathfind.cpp:396
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_SortIntersectingEdgesFunctor_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSPathing {
class EdgeFoundVisitor {
public:
    virtual ~EdgeFoundVisitor() {}
};
}

struct IntersectingEdgeArray : BSScrapArrayAllocator, BSTArrayBase {
    ~IntersectingEdgeArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

namespace {
struct SortIntersectingEdgesFunctor : public BSPathing::EdgeFoundVisitor {
public:
    virtual ~SortIntersectingEdgesFunctor();
    IntersectingEdgeArray edges;
};

// src: PC_PDB_2019 0x142499a50
SortIntersectingEdgesFunctor::~SortIntersectingEdgesFunctor() {}
}
}   // namespace ns_SortIntersectingEdgesFunctor_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14249a890
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_SortIntersectingEdgesFunctor_scalar_deleting_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* buffer, uint32_t* initFence);

namespace BSPathing {
class EdgeFoundVisitor {
public:
    virtual ~EdgeFoundVisitor() {}
    static void operator delete(void* memory) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
    }
};
}

struct IntersectingEdgeArray : BSScrapArrayAllocator, BSTArrayBase {
    ~IntersectingEdgeArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

namespace {
struct SortIntersectingEdgesFunctor : public BSPathing::EdgeFoundVisitor {
public:
    virtual ~SortIntersectingEdgesFunctor() {}
    void* SortIntersectingEdgesFunctor_scalar_deleting_dtor(unsigned int flags);
    IntersectingEdgeArray edges;
};
}

// src: PC_PDB_2019 0x14249a890
void* SortIntersectingEdgesFunctor::SortIntersectingEdgesFunctor_scalar_deleting_dtor(unsigned int flags) {
    this->SortIntersectingEdgesFunctor::~SortIntersectingEdgesFunctor();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
}   // namespace ns_SortIntersectingEdgesFunctor_scalar_deleting_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14249b410  bspathfinding/BSPathfind.cpp:2039
namespace ns_GatherOpenEdges_BSNavmesh {

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
	BSTSmartPointer() : pPtr(0) {}
	~BSTSmartPointer()
	{
		T* p = pPtr;
		if (p && _InterlockedExchangeAdd(&p->uiRefCount, -1) - 1 == 0)
			delete p;
	}
	T* operator->() const { return pPtr; }
	T* pPtr;
};

class BSNavmesh {
public:
	virtual ~BSNavmesh();
	volatile long uiRefCount;
	char pad0c[0x28 - 0x0c];
	BSNavmeshTriangle* pTriangles;
	unsigned int uiTrianglesCapacity;
	unsigned int uiTrianglesSize;

	bool GetMatchingTri(unsigned short ausTri, int aiEdge, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspMesh, unsigned short& arusTri);
};

__declspec(noalias) bool TraversalFlagsAreCompatible(unsigned char a, unsigned char b);

// src: PC_PDB_2019 0x14249b410 (`anonymous namespace'::GatherOpenEdges)
bool GatherOpenEdges_BSNavmesh(BSNavmesh* apNavmesh, unsigned short ausTri, int aiEdge, const BSNavmeshTriangle& arTriangle, unsigned char aucActorTraversalFlags)
{
	bool bOpen = arTriangle.Triangles[aiEdge] == 0xFFFF;
	if (!bOpen) {
		bOpen = true;
		BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spotherMesh;
		unsigned short usotherTri = 0xFFFF;
		if (apNavmesh->GetMatchingTri(ausTri, aiEdge, spotherMesh, usotherTri)) {
			const BSNavmeshTriangle* pTri = &spotherMesh->pTriangles[usotherTri];
			if (pTri)
				bOpen = !TraversalFlagsAreCompatible(aucActorTraversalFlags, pTri->ucTraversalFlags);
		}
	}
	return bOpen;
}
}   // namespace ns_GatherOpenEdges_BSNavmesh

// @f4 0x142c01fd0
// src: PC_PDB_2019 0x142b38b10: fTangentMagnitudeForPathEndpoints. One definition, two functions: its dynamic initializer 0x142b38b10 and its atexit
// destructor 0x142c01fd0.
SettingT<INISettingCollection> fTangentMagnitudeForPathEndpoints("fTangentMagnitudeForPathEndpoints:Pathfinding", 1.0f);
