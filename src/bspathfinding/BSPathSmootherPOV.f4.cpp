// Functions of bspathfinding/BSPathSmootherPOV in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "shared/BSPathingSearchParameters.h"
#include "shared/BSPathingLockData.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/BSPrecisionTimer.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSNavmesh.h"
#include "types/BSNavmeshInfo.h"

// @f4 0x1424cc940  bspathfinding/BSPathSmootherPOV.cpp:92
namespace ns_BSPathSmootherPOVSearch_dtor {
class ScrapHeap;

extern "C" void BSTArrayBase_dtor(BSTArrayBase* array); // BSTArrayBase destructor.

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

struct BSPathSmootherPOVNode;
struct BSPathSmootherPOVLink;
struct BSPathSmootherPOV;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshVertHandle;

template <class Node, class Link> class AStarNode;
template <class T, unsigned int Count> class BSTSmallArray;

template <class Node, class Link, unsigned int Count>
class AStarSearch {
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<Node, Link>* node,
                                    BSTSmallArray<AStarNode<Node, Link>*, Count>& connections) = 0;

protected:
    uint64_t searchState[0x210 / sizeof(uint64_t)];
};

class BSPathSmootherPOVSearch : public AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12> {
public:
    virtual ~BSPathSmootherPOVSearch();
    virtual bool GetNodeConnections(
        const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* node,
        BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*, 12>& connections);

private:
    uint64_t smootherState[2];
    BSScrapArray<BSPathSmootherPOV> pointsOfView;
    BSScrapArray<BSPathSmootherPOV*> pointLinks;
    BSScrapArray<BSFastNavmeshEdgeHandle> crossedEdges;
    BSScrapArray<BSFastNavmeshVertHandle> edgeVertices;
    BSScrapArray<BSPathSmootherPOV*> avoidPoints;
    BSScrapArray<BSPathSmootherPOV*> goalPoints;
};

// src: PC_PDB_2019 0x1424cc940
BSPathSmootherPOVSearch::~BSPathSmootherPOVSearch()
{
}
}   // namespace ns_BSPathSmootherPOVSearch_dtor

// @f4 0x1424ce180  bspathfinding/BSPathSmootherPOV.cpp:516
namespace ns_BSPathSmootherPOVSearch_AddPOVsFromStaticAvoidNodes {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A thread's scrap heap.  src: f4decomp_symbols.json
class ScrapHeap {
public:
    void* Allocate(size_t auiSize, size_t auiAlignment);
};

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

// BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// The engine's memory manager.  src: f4decomp_symbols.json
class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void* ScrapAlloc(size_t auiSize, size_t auiAlignment);
};

// The memory manager and its init state.  src: f4decomp_symbols.json
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline void* MemoryManager::ScrapAlloc(size_t auiSize, size_t auiAlignment)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.GetThreadScrapHeap()->Allocate(auiSize, auiAlignment);
}

// A point.  src: PC_PDB_2019 NiPoint3
struct NiPoint3 {
    NiPoint3(const NiPoint3& aPt) : x(aPt.x), y(aPt.y), z(aPt.z) {}
    NiPoint3& operator=(const NiPoint3& aPt)
    {
        x = aPt.x;
        y = aPt.y;
        z = aPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// NiPoint3::ZERO.
extern const NiPoint3 NiPoint3_ZERO;

// A sphere.  src: PC_PDB_2019 Sphere
struct Sphere {
    Sphere() : Center(NiPoint3_ZERO), fRadius(0.0f) {}

    NiPoint3 Center;
    float fRadius;
};


// A triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriHandle
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};


// A point on a navmesh triangle.  src: PC_PDB_2019 BSFastNavmeshTriLocation
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

// A point of view the path smoother may pass.  src: PC_PDB_2019 BSPathSmootherPOV
struct BSPathSmootherPOV {
    enum POV_TYPE {
        POV_NONE = -1,
        POV_STATIC_AVOID_NODE = 4
    };

    BSPathSmootherPOV() : eType(POV_NONE), fCostFactor(1.0f), pAvoidNode(nullptr) {}

    POV_TYPE eType;
    Sphere SphereData;
    BSFastNavmeshEdgeHandle EdgeHandle;
    float fCostFactor;
    BSPathSmootherPOV* pAvoidNode;
};

// A static avoid node of a navmesh: a sphere and its data.
struct Unknown_AvoidNode {
    Sphere SphereData;
    uint32_t uiData;
};

// A BSScrapArray<T>.  src: PC_PDB_2019 (BSScrapArray layout)
template <class T>
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit Unknown_Array(uint32_t auiReserve)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor&>(functor), auiReserve, sizeof(T));
    }
    ~Unknown_Array()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T& operator[](uint32_t index) const { return static_cast<T*>(pBuffer)[index]; }

    void Clear()
    {
        if (pBuffer) {
            size = 0;
        }
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (int32_t i = 0; static_cast<uint32_t>(i) < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(pBuffer)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(pBuffer) + index;
            if (slot) {
                new (slot) T(item);
            }
        }
    }
};


// The source of the static avoid nodes of navmeshes.
class IStaticAvoidNodeManager {
public:
    virtual void Unk000();
    virtual void AddAvoidNode();
    virtual void RemoveAvoidNode();
    virtual void GetStaticAvoidNodes(const BSNavmeshInfo* apInfo, Unknown_Array<Unknown_AvoidNode>& arNodes);
};

extern IStaticAvoidNodeManager* BSTSingletonExplicit_IStaticAvoidNodeManager_QinstancePtr_pInstanceS;




// Where a path starts.  src: PC_PDB_2019 BSPathingStart
struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};

// Where a path goes.  src: PC_PDB_2019 BSPathingGoal
struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// The area a search may cover.  src: PC_PDB_2019 BSPathingSearchAreaRestrictions
struct BSPathingSearchAreaRestrictions {
    NiPoint3 Center;
    float fRadius;
};

class BSPathingAvoidNodeArray;

// What a path must avoid.  src: PC_PDB_2019 BSPathingRestrictions
struct BSPathingRestrictions {
    BSPathingAvoidNodeArray* spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};

// A request for a path, up to the actor's size.  src: PC_PDB_2019 BSPathingRequest (layout)
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();

    uint32_t uiRefCount;
    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
};

static_assert(offsetof(BSPathingRequest, ActorAttributes) == 0xc0, "ActorAttributes");

// The heap of the nodes of an A* search; this function does not reach into it.  src: PC_PDB_2019 (AStarNodeHeap, 56 bytes)
struct Unknown_NodeHeap {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

// The map of the nodes of an A* search; this function does not reach into it.  src: PC_PDB_2019 (BSTBTree, 32 bytes)
struct Unknown_NodeMap {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// The open queue of an A* search; this function does not reach into it.  src: PC_PDB_2019 (AStarQueue, 168 bytes)
struct Unknown_SearchQueue {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
};


// A BSTSmallArray of up to 12 node pointers kept in place.  src: PC_PDB_2019 (BSTSmallArray<AStarNode*,12>)
struct Unknown_NodeArray {
    uint32_t capacity;
    union {
        void* heap;
        void* local[12];
    };
    BSTArrayBase base;
};

// An A* search over points of view.  src: PC_PDB_2019 AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>
class Unknown_AStarSearch {
public:
    virtual ~Unknown_AStarSearch();

    uint32_t uiRefCount;
    Unknown_NodeHeap NodeHeap;
    Unknown_NodeMap AStarNodeMap;
    Unknown_SearchQueue SearchQueue;
    void* pBestNodeSoFar;
    void* pLastSearchedNode;
    void* pStartAStarNode;
    BSPrecisionTimer SearchTimer;
    Unknown_NodeArray ConnectedNodes;
    bool bIsRunningInTasklet;
};

// The search for the points of view a smoothed path passes.  src: PC_PDB_2019 BSPathSmootherPOVSearch (layout)
class BSPathSmootherPOVSearch : public Unknown_AStarSearch {
public:
    void AddPOVsFromStaticAvoidNodes();

    BSPathingRequest& rRequest;
    BSFastNavmeshTriLocation StartTriLocation;
    BSFastNavmeshTriLocation GoalTriLocation;
    void* rPreferredRayCast;
    void* rRayValidator;
    void* rNodeGenerator;
    const Unknown_Array<BSFastNavmeshTriLocation>& rTriangles;
    const void* rEdges;
    void* rBadNodes;
    Unknown_Array<BSPathSmootherPOV*> LeftPOVs;
    Unknown_Array<BSPathSmootherPOV*> RightPOVs;
    Unknown_Array<BSPathSmootherPOV*> AvoidNodePOVs;
};

static_assert(offsetof(BSPathSmootherPOVSearch, AvoidNodePOVs) == 0x268, "AvoidNodePOVs");

// Adds a point of view for every static avoid node of the navmeshes the path crosses, each navmesh once.
// src: PC_PDB_2019 0x1424ce180
void BSPathSmootherPOVSearch::AddPOVsFromStaticAvoidNodes()
{
    if (BSTSingletonExplicit_IStaticAvoidNodeManager_QinstancePtr_pInstanceS) {
        Unknown_Array<Unknown_AvoidNode> tempAvoidNodeArray(32);
        Unknown_Array<const BSNavmesh*> pathMeshes(32);
        for (uint32_t i = 0; i < rTriangles.size; ++i) {
            const BSNavmesh* mesh = rTriangles[i].pNavMesh;
            if (i == 0 || mesh != pathMeshes[pathMeshes.size - 1]) {
                if (pathMeshes.GetItemIndex(mesh) == (uint32_t)-1) {
                    tempAvoidNodeArray.Clear();
                    const BSNavmeshInfo* info = mesh->QNavmeshInfo();
                    if (info) {
                        BSTSingletonExplicit_IStaticAvoidNodeManager_QinstancePtr_pInstanceS->GetStaticAvoidNodes(info, tempAvoidNodeArray);
                        for (uint32_t j = 0; j < tempAvoidNodeArray.size; ++j) {
                            const Unknown_AvoidNode& node = tempAvoidNodeArray[j];
                            BSPathSmootherPOV* pov = new (MemoryManager::ScrapAlloc(sizeof(BSPathSmootherPOV), 8)) BSPathSmootherPOV;
                            pov->eType = BSPathSmootherPOV::POV_STATIC_AVOID_NODE;
                            pov->SphereData.Center = node.SphereData.Center;
                            pov->SphereData.fRadius = rRequest.ActorAttributes.fRadius + node.SphereData.fRadius;
                            AvoidNodePOVs.Add(pov);
                        }
                    }
                }
                pathMeshes.Add(mesh);
            }
        }
    }
}
}   // namespace ns_BSPathSmootherPOVSearch_AddPOVsFromStaticAvoidNodes
