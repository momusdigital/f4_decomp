// Functions of shared/pathfinding/searches/PathingRequestClosestGoal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include <new>
#include <intrin.h>
#include "shared/BSPathingSearchParameters.h"
#include "shared/INavmeshSearchFilterSet.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/BSPathingLockData.h"
#include "shared/BSPathingActorAttributes.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include "BSPathingLocation.h"
#include "shared/IBSTCreator.h"
#include "BSScrapArray.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BSPathingRestrictions.h"
#include "types/BSVirtualPathingNode.h"
#include "types/IMovementParameters.h"
#include "types/BSPathingStart.h"
#include "types/BSPathingGoal.h"
#include "types/BSPathingSearchAreaRestrictions.h"

// @f4 0x14078f150  shared/pathfinding/searches/PathingRequestClosestGoal.cpp:113
namespace ns_PathingRequestClosestGoal_PathBuilder_BuildPath {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout), f4decomp_symbols.json (Deallocate)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The reference manager of an intrusively counted smart pointer.  src: PC_PDB_2019 (BSTSmartPointer argument)
struct BSTSmartPointerIntrusiveRefCount {
};

// A smart pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

    T* pObject;
};




class BSPathingAvoidNodeArray;

// A BSTArray on the heap allocator.  src: PC_PDB_2019 BSTArray layout
template <class T>
class Unknown_HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A place on the navmesh.  src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const Unknown_HeapArray<const BSNavmeshInfo*>* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// Where a path starts.  src: PC_PDB_2019 BSPathingStart
struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};

// Where a path ends.  src: PC_PDB_2019 BSPathingGoal
struct BSPathingGoal {
    // Moves the goal; the client data of the old location stays.
    void SetLocation(const BSPathingLocation& arLocation)
    {
        uint8_t uiClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = uiClientData;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};




// A BSTSmallArray<unsigned int, 1>.  src: PC_PDB_2019 BSTSmallArray layout
struct Unknown_SmallArray {
    uint32_t capacityAndFlag;
    union {
        void* heap;
        uint32_t local;
    };
    BSTArrayBase base;
};

// The actors a path avoids.  src: PC_PDB_2019 MovementActorAvoidanceParameters
struct MovementActorAvoidanceParameters {
    Unknown_SmallArray Actors;
    uint32_t uiFlags;
};

// How a path meanders.  src: PC_PDB_2019 MeanderSettingsData
struct MeanderSettingsData {
    int32_t eType;
    NiPoint2 AmplitudeRange;
    NiPoint2 WavelengthRange;
};

// A request for a path.  src: PC_PDB_2019 BSPathingRequest, f4decomp_symbols.json (CopyTo)
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    virtual void CopyTo(BSPathingRequest* apOther) const;

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    Unknown_HeapArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

// A request for a path of the game.  src: PC_PDB_2019 PathingRequest, f4decomp_symbols.json
class PathingRequest : public BSPathingRequest {
public:
    PathingRequest();
    virtual ~PathingRequest();
};

class MovementMessage;

// A BSVirtualPathingNode as stored in a small array.  src: PC_PDB_2019 BSVirtualPathingNode
struct Unknown_VirtualNode {
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
    MovementMessage* spActionAtNode;
};

// A BSTSmallArray<BSVirtualPathingNode, 2>.  src: PC_PDB_2019 BSTSmallArray layout
struct Unknown_VirtualNodeArray {
    uint32_t capacityAndFlag;
    union {
        void* heap;
        Unknown_VirtualNode local[2];
    };
    BSTArrayBase base;
};

// A found path.  src: PC_PDB_2019 BSPathingSolution, f4decomp_symbols.json
class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    BSPathingSolution();
    ~BSPathingSolution();

    float ComputeDetailedPathLength() const;
    void CopyTo(BSPathingSolution* apOther) const;

    Unknown_VirtualNodeArray VirtualPathingNodes;
    int32_t iFirstLoadedVirtualNodeIndex;
    int32_t iLastLoadedVirtualNodeIndex;
    Unknown_HeapArray<void*> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

// A BSScrapArray<BSPathingSolution>.  src: PC_PDB_2019 BSTArray<BSPathingSolution,BSScrapArrayAllocator>
class Unknown_SolutionArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown_SolutionArray()
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
    }
    ~Unknown_SolutionArray()
    {
        BSPathingSolution* item = static_cast<BSPathingSolution*>(pBuffer);
        if (item) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSPathingSolution();
                ++item;
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    BSPathingSolution& operator[](uint32_t index) { return static_cast<BSPathingSolution*>(pBuffer)[index]; }
};

// A request for a path to the closest of several goals.  src: PC_PDB_2019 PathingRequestClosestGoal
class PathingRequestClosestGoal : public PathingRequest {
public:
    // Builds paths for a request.  src: PC_PDB_2019 PathingRequestClosestGoal::PathBuilder
    class PathBuilder {
    public:
        bool BuildPathToGoal(PathingRequest& arRequest, BSPathingSolution& arSolution) const;
        bool BuildPath(const BSTSmartPointer<PathingRequestClosestGoal>& aspRequest, BSTSmartPointer<BSPathingSolution>& aspRetSolution) const;
    };

    Unknown_HeapArray<BSPathingLocation> Goals;
    uint32_t uiClosestGoal;
};

// Builds a path to every goal of the request and keeps the shortest one; false when no goal can be reached.
// src: PC_PDB_2019 0x14078f150
bool PathingRequestClosestGoal::PathBuilder::BuildPath(const BSTSmartPointer<PathingRequestClosestGoal>& aspRequest, BSTSmartPointer<BSPathingSolution>& aspRetSolution) const
{
    float fBestLength = FLT_MAX;
    uint32_t uiBestGoal = 0xffffffff;
    BSPathingSolution bestPath;
    PathingRequest tempRequest;
    aspRequest->BSPathingRequest::CopyTo(&tempRequest);
    uint32_t uiNumGoals = aspRequest->Goals.size;
    Unknown_SolutionArray solutions;
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        solutions.size = 0;
        functor.allocator = &solutions;
        bool reserved = BSTArrayBase_InitialReserve(&solutions, functor, uiNumGoals, sizeof(BSPathingSolution));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (reserved && uiNumGoals) {
            BSPathingSolution* item = static_cast<BSPathingSolution*>(solutions.pBuffer);
            for (uint32_t i = 0; i < uiNumGoals; ++i) {
                if (item) {
                    new (item) BSPathingSolution();
                }
                ++item;
            }
            solutions.size = uiNumGoals;
        }
    }
    for (uint32_t i = 0; i < uiNumGoals; ++i) {
        tempRequest.Goal.SetLocation(static_cast<BSPathingLocation*>(aspRequest->Goals.data)[i]);
        if (BuildPathToGoal(tempRequest, solutions[i])) {
            float fLength = solutions[i].ComputeDetailedPathLength();
            if (!(fLength >= fBestLength)) {
                fBestLength = fLength;
                uiBestGoal = i;
            }
        }
    }
    bool bFound = uiBestGoal != 0xffffffff;
    if (bFound) {
        solutions[uiBestGoal].CopyTo(aspRetSolution.get());
        aspRequest->uiClosestGoal = uiBestGoal;
    }
    return bFound;
}
}   // namespace ns_PathingRequestClosestGoal_PathBuilder_BuildPath

// @f4 0x14078f380  shared/pathfinding/searches/PathingRequestClosestGoal.cpp:171
namespace ns_PathingRequestClosestGoal_PathBuilder_BuildPathToGoal {
// src: PC_PDB_2019 0x14078f380

// Builds a path between the request's start and goal: finds both navmesh
// triangles, searches the triangle path under the loaded navmeshes, smooths it
// and stores both end points as virtual nodes of the solution.

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();

    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pobj = pObject;
        if (pobj && _InterlockedDecrement(&pobj->refCount) == 0)
            delete pobj;
    }

    T* pObject;
};

struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool IsValidTri();
};

struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
    FindTriangleForLocationTraversableFilter(uint8_t aucTraversalType, float afMinZ, float afMaxZ);
    virtual bool IsValidTri();

    uint64_t unk08[2];
};

class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& arLocation);

    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);
    bool GetNavMeshAndTriangle(BSTSmartPointer<BSNavmesh>& arspNavmesh, uint16_t& arusTriangle) const;

    NiPoint3 Location;
    uint8_t unk0c[0x24];
};

class BSPathingRequest
{
public:
    uint64_t unk00[2];
    BSPathingLocation Start;      // +0x10
    uint8_t unk40[0x18];
    BSPathingLocation Goal;       // +0x58
    uint8_t unk88[0x54];
    uint8_t ucTraversalType;      // +0xdc
};

class PathingRequest : public BSPathingRequest
{
};

class ScrapHeap;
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
bool BSTArrayBase_InitialReserve(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiCapacity, uint32_t auiItemSize);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }
    BSScrapArray(uint32_t auiCapacity)
    {
        BSTArrayBase_ctor(this);
        BSTArrayBase_InitialReserve(this, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiCapacity, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};


struct BSFastNavmeshEdgeHandle
{
    uint64_t unk00[3];
};

struct BSFastNavmeshTriLocation
{
    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 Location;
    uint32_t unk1c;
};

class BSNavmeshSearchFilters : public INavmeshSearchFilterSet
{
public:
    BSNavmeshSearchFilters(const BSPathingRequest& arRequest, const BSScrapArray<const BSNavmeshInfo*>& arNavmeshes, const BSScrapArray<BSFastNavmeshEdgeHandle>& arIgnoreEdges);
    virtual ~BSNavmeshSearchFilters();

    uint8_t unk08[0x1b8];
};

class BSNavmeshSearch
{
public:
    BSNavmeshSearch();
    virtual ~BSNavmeshSearch();

    bool BuildNodePath(const BSFastNavmeshTriLocation& arStart, const BSFastNavmeshTriLocation& arGoal, BSScrapArray<BSFastNavmeshTriLocation>& arTrianglePath, BSScrapArray<BSFastNavmeshEdgeHandle>& arEdgePath, INavmeshSearchFilterSet& arFilters, const BSScrapArray<BSFastNavmeshTriLocation>* apParent);

    uint8_t unk08[0x1b0];
};

class ExpiredNavmeshesAutoReadLock
{
public:
    ExpiredNavmeshesAutoReadLock();
    ~ExpiredNavmeshesAutoReadLock();

    uint8_t unk00;
};

class Pathing
{
public:
    virtual ~Pathing();
    virtual void GetPotentialNavMeshInfoForLocation();
    virtual void Unk10();
    virtual bool GetLoadedNavmeshInfos(BSScrapArray<const BSNavmeshInfo*>& arNavmeshes);
};

class BSPathing
{
public:
    bool PiecewiseSmoothPath(BSPathingRequest& arRequest, class BSPathingSolution& arSolution, const NiPoint3& arStart, const NiPoint3& arGoal, const BSScrapArray<BSFastNavmeshTriLocation>& arTrianglePath, const BSScrapArray<BSFastNavmeshEdgeHandle>& arEdgePath) const;
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;


template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
};

template <class T, class Allocator>
class BSTArray
{
public:
    template <class U>
    uint32_t Add(U aItem);

    uint64_t unk00[0x10];
};


class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    void SetLoadedVirtualNodeIndices(int aiFirst, int aiLast);

    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;
};

namespace PathingRequestClosestGoal
{
    struct PathBuilder
    {
        bool BuildPathToGoal(PathingRequest& arRequest, BSPathingSolution& arSolution) const;
    };
}

bool PathingRequestClosestGoal::PathBuilder::BuildPathToGoal(PathingRequest& arRequest, BSPathingSolution& arSolution) const
{
    bool bresult = false;
    BSTSmartPointer<BSNavmesh> spstartMesh;
    BSTSmartPointer<BSNavmesh> spgoalMesh;
    uint16_t usstartTri = 0xffff;
    uint16_t usgoalTri = 0xffff;

    FindTriangleForLocationTraversableFilter filter(arRequest.ucTraversalType, 0.0f, 64.0f);
    if (arRequest.Start.ResolveNavMeshInfo(filter) && arRequest.Goal.ResolveNavMeshInfo(filter)
        && arRequest.Start.GetNavMeshAndTriangle(spstartMesh, usstartTri) && arRequest.Goal.GetNavMeshAndTriangle(spgoalMesh, usgoalTri)) {
        ExpiredNavmeshesAutoReadLock lockNavmeshes;
        BSScrapArray<const BSNavmeshInfo*> allLoadedMeshes(32);
        bresult = BSTSingletonSDMBase_pinstanceS_Pathing->GetLoadedNavmeshInfos(allLoadedMeshes);
        if (bresult) {
            BSScrapArray<BSFastNavmeshEdgeHandle> ignoreBadNodes;
            BSScrapArray<BSFastNavmeshTriLocation> trianglePath(32);
            BSScrapArray<BSFastNavmeshEdgeHandle> edgePath(32);
            BSFastNavmeshTriLocation startNode;
            startNode.pNavmesh = spstartMesh.pObject;
            startNode.usTriangle = usstartTri;
            startNode.Location = arRequest.Start.Location;
            BSFastNavmeshTriLocation goalNode;
            goalNode.pNavmesh = spgoalMesh.pObject;
            goalNode.usTriangle = usgoalTri;
            goalNode.Location = arRequest.Goal.Location;
            BSNavmeshSearch triangleSearch;
            BSNavmeshSearchFilters filters(arRequest, allLoadedMeshes, ignoreBadNodes);
            bresult = triangleSearch.BuildNodePath(startNode, goalNode, trianglePath, edgePath, filters, 0);
            if (bresult) {
                bresult = BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->PiecewiseSmoothPath(arRequest, arSolution, startNode.Location, goalNode.Location, trianglePath, edgePath);
                if (bresult) {
                    arSolution.VirtualPathingNodes.Add(BSPathingLocation(arRequest.Start));
                    arSolution.VirtualPathingNodes.Add(BSPathingLocation(arRequest.Goal));
                    arSolution.SetLoadedVirtualNodeIndices(0, 1);
                }
            }
        }
    }
    return bresult;
}
}   // namespace ns_PathingRequestClosestGoal_PathBuilder_BuildPathToGoal

// @f4 0x140790460  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSPathingLocation_BSTArrayHeapAllocator_Add {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class BSPathingLocation {
public:
    // src: PC_PDB_2019
    BSPathingLocation(const BSPathingLocation& other);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t pNavMesh;
    uint64_t pNavMeshes;
    uint64_t spCell_pPtr;
    uint64_t unk28;
};

// src: PC_PDB_2019 0x140790460
template <>
uint32_t BSTArray<BSPathingLocation, BSTArrayHeapAllocator>::Add(const BSPathingLocation& aValue)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSPathingLocation));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSPathingLocation*>(data) + index) BSPathingLocation(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSPathingLocation_BSTArrayHeapAllocator_Add

// @f4 0x1407907b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_PathingRequestClosestGoal_BSPathingRequest_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class BSPathingAvoidNodeArray;



struct __declspec(novtable) BSPathingRequest {
    virtual ~BSPathingRequest();
    unsigned refCount;
    unsigned __int64 Start[7];
    BSPathingGoal Goal;
    struct {
        BSPathingAvoidNodeArray* spAvoidNodeArray;
        unsigned __int64 AreaRestrictions[2];
    } Restrictions;
    unsigned __int64 SearchParameters[2];
    struct {
        unsigned __int64 movementAttributes[3];
        unsigned uiFlags;
    } ActorAttributes;
    struct {
        unsigned __int64 Actors[3];
        unsigned uiFlags;
    } ActorAvoidanceParameters;
    IMovementParameters* spDefaultParameters;
    unsigned __int64 MeanderSettings[3];
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

class PathingRequest;
extern void PathingRequest_ctor(PathingRequest*);

class __declspec(novtable) PathingRequest : public BSPathingRequest {
protected:
    PathingRequest() { PathingRequest_ctor(this); }
    ~PathingRequest();
};


extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator&);
extern void BSTArrayBase_ctor(BSTArrayBase&);

template<> class BSTArray<BSPathingLocation, BSTArrayHeapAllocator> {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(allocator);
        BSTArrayBase_ctor(elements);
    }
    ~BSTArray();
};

class PathingRequestClosestGoal : public PathingRequest {
public:
    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    virtual ~PathingRequestClosestGoal();
    PathingRequestClosestGoal()
    {
        uiClosestGoal = ~0u;
    }
private:
    BSTArray<BSPathingLocation, BSTArrayHeapAllocator> Goals;
    unsigned uiClosestGoal;
};

template<class Derived, class Base> class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x1407907b0
BSPathingRequest* BSTDerivedCreator<PathingRequestClosestGoal, BSPathingRequest>::Create() const
{
    return new PathingRequestClosestGoal;
}
}   // namespace ns_BSTDerivedCreator_PathingRequestClosestGoal_BSPathingRequest_Create

// @f4 0x140790930  bscore/BSTArray.inl:1495
namespace ns_BSTArray_BSPathingSolution_BSScrapArrayAllocator_InitialSetup {
// src: PC_PDB_2019 0x140790930
// bool BSTArray<BSPathingSolution,BSScrapArrayAllocator>::InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)


// BSTArrayBase::InitialReserve, 0x141b10d50: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int reserveSize, unsigned int itemSize);

class BSPathingSolution
{
public:
	BSPathingSolution();

private:
	unsigned char m_storage[176];
};


template <class T, class A = BSScrapArrayAllocator>
class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
	bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)
	{
		BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this) + sizeof(A));
		base->size = 0;
		unsigned int requested = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
		BSTArrayAllocatorFunctor<A> functor(this);
		bool reserved;
		reserved = BSTArrayBase_InitialReserve(base, functor, requested, sizeof(T));
		if (reserved && aiInitialSize != 0)
		{
			T* items = reinterpret_cast<T*>(data);
			for (unsigned int i = 0; i < aiInitialSize; ++i)
			{
				new (items + i) T();
			}
			base->size = aiInitialSize;
		}
		return reserved;
	}
};

template bool BSTArray<BSPathingSolution, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
}   // namespace ns_BSTArray_BSPathingSolution_BSScrapArrayAllocator_InitialSetup
