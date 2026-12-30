// Functions of shared/pathfinding/searches/NavMeshSearchHide in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include <math.h>
#include <new>
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/NavmeshSearchEdgeLengthFilter.h"
#include "BSPathingLocation.h"
#include "shared/AStarSearchBase.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BSNavmeshVertex.h"
#include "types/BSPathingAvoidNode.h"
#include "types/BSPathingStart.h"
#include "types/BSPathingGoal.h"
#include "types/BSPathingSearchAreaRestrictions.h"
#include "types/NavmeshSearchDistFromCenterFilter.h"
#include "types/NavmeshSearchTraversalData.h"
#include "shared/NavmeshSearchLedgeFilter.h"

// @f4 0x14078a0b0  shared/pathfinding/searches/NavMeshSearchHide.cpp:158
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NavMeshSearchHide_BuildNodePath {
// src: PC_PDB_2019 0x14078a0b0 (NavMeshSearchHide::BuildNodePath) and 0x140783ea0 (AStarSearch::AddNode)
// NavMeshSearchHide::BuildNodePath
// src: PC_PDB_2019 NavMeshSearchHide/BSNavmeshSearch/AStarSearch layouts and signatures
// src: fnv_decomp src/fallout_shared/pathfinding/navmeshsearchhide.cpp:217 (twin structure)
// src: PC_PDB_2019 BSNavmesh::GetKey 0x140784e90; CommonLibF4 RE/Bethesda/NavMesh.h:131 (QNavmeshID slot 1)

#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern const float real_3eaaaa9f;   // 0x3eaaaa9f (0.333333f)

class BSNavmesh;


// src: PC_PDB_2019 (BSNavmeshTriangle, 24 bytes)
struct BSNavmeshTriangle {
    uint16_t GetVert(uint32_t aiIndex) const { return Vertices[aiIndex]; }

    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint8_t ucTraversalFlags;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore, 16 bytes: bitfields then the buffer union)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();   // 0x141b11be0

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<64> 72 bytes, <256> 264 bytes)
template <int BufSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.internal : Buffer.pPtr; }

    union BufferUnion {
        void* pPtr;
        char internal[BufSize];
    } Buffer;
};

// src: bscore/bstarray.h (BSTArray<T, Allocator>: allocator then BSTArrayBase, size at the base)
template <typename T, typename Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    ~BSTArray() {
        T* buffer = static_cast<T*>(this->QBuffer());
        if (buffer) {
            for (uint32_t i = 0; i < this->size; ++i) {
                buffer[i].~T();
            }
            this->Deallocate();
            this->size = 0;
        }
    }

    T& operator[](uint32_t index) { return this->QBuffer()[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->QBuffer())[index]; }
};

// src: PC_PDB_2019 (BSScrapArray<T> = BSTArray<T, BSScrapArrayAllocator>, 32 bytes)
template <typename T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

// src: PC_PDB_2019 (BSFastNavmeshTriHandle, 16 bytes)
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other)
        : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
};

// src: PC_PDB_2019 (BSFastNavmeshTriLocation, 32 bytes)
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& other)
        : BSFastNavmeshTriHandle(other), Location(other.Location) {}
    BSFastNavmeshTriLocation& operator=(const BSFastNavmeshTriLocation& src)
    {
        pNavMesh = src.pNavMesh;
        usTriangle = src.usTriangle;
        Location = src.Location;
        return *this;
    }

    NiPoint3 Location;
};

// src: PC_PDB_2019 (BSFastNavmeshEdgeHandle, 24 bytes)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};


// src: PC_PDB_2019 (BSTArrayRefCounted<T, Allocator>: BSTArray then m_uiRefCount)
template <typename T, typename Alloc>
class BSTArrayRefCounted : public BSTArray<T, Alloc> {
public:
    void DecRefCount();

    uint32_t m_uiRefCount;
};

// src: PC_PDB_2019 (BSPathingAvoidNodeArray, 32 bytes)
class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator> {
public:
    float ComputeCenter(const NiPoint3& arPoint, NiPoint3& arOutCenter) const;   // src: PC_PDB_2019
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount policy)
struct BSTSmartPointerIntrusiveRefCount {};

// src: bscore/bstsmartpointer.h (BSTSmartPointer<T, Policy>: release on destruction)
template <typename T, typename Policy>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        T* ptr = pPtr;
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->uiRefCount)) == 0) {
            ptr->DeleteThis(1);
        }
    }

    T* pPtr;
};

// src: PC_PDB_2019 (BSPathingLockData, 16 bytes: vtable, then BSIntrusiveRefCounted at +8)
class BSPathingLockData {
public:
    virtual void DeleteThis(uint32_t flags);

    uint32_t uiRefCount;
    char pad_000c[4];
};

// src: PC_PDB_2019 (BSNavmesh, 520 bytes: Vertices at +16, Triangles at +40)
class BSNavmesh {
public:
    virtual void DeleteThis(uint32_t flags);               // slot 0 (the game's deleting destructor)
    virtual uint32_t QNavmeshID() const = 0;               // slot 1
    const BSNavmeshTriangle* GetTriangle(uint16_t ausTriangle) const
    {
        return &Triangles[ausTriangle];
    }
    static uint32_t GetKey(const BSFastNavmeshTriHandle& handle)
    {
        return (handle.pNavMesh->QNavmeshID() << 16) | handle.usTriangle;   // src: PC_PDB_2019 0x140784e90
    }

    uint32_t uiRefCount;                                   // +8 (BSIntrusiveRefCounted)
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;    // +16
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles; // +40
    char padRest[520 - 64];
};





// src: PC_PDB_2019 (BSPathingRestrictions, 24 bytes)
class BSPathingRestrictions {
public:
    NiPointer<BSPathingAvoidNodeArray> spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};

// src: PC_PDB_2019 (BSPathingRequest, 320 bytes)
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;                   // +16
    BSPathingGoal Goal;                     // +72
    BSPathingRestrictions Restrictions;     // +152
    char padRest[320 - 176];
};

// src: PC_PDB_2019 (PathingRequest, 320 bytes)
class PathingRequest : public BSPathingRequest {};

// src: PC_PDB_2019 (PathingRequestHide, 376 bytes)
class PathingRequestHide : public PathingRequest {
public:
    BSPathingLocation ThreatLocation;   // +320
    float fMinHideDistance;             // +368
};

template<class T, class E>
class AStarNode {
public:
    float fCost, fHeuristic;
    T NodeData;
    E ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;

    AStarNode(const T& data) : fCost(0), fHeuristic(0), NodeData(data),
        iKey(0), pParentAStarNode(nullptr), ppPrevNode(nullptr), pNextNode(nullptr) {}
};

template<class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;
    void* Reserve();
public:
    template<class U> T* Allocate(const U& data) {
        return new (Reserve()) T(data);
    }
};

template<class T, class E, int N>
class AStarNodeHeap {
public:
    BSTObjectArena<AStarNode<T,E>,BSTObjectArenaHeapAlloc,N> Arena;
    AStarNode<T,E>* AllocateNode(const T& data) { return Arena.Allocate(data); }
};

template<class K, class V, class Entry, class Alloc, int PageSize, int Mode>
class BSTBTreePolicy : public Alloc {
public:
    struct Node {
        Entry Entries[84];
        Node* pNodes[85];
        unsigned uiUsedEntries;
        Node* QLeftEntryNode(unsigned index) const { return pNodes[index]; }
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
    struct ExtractValueFunctor {
        V& rValueStore;
        explicit ExtractValueFunctor(V& store) : rValueStore(store) {}
        void operator()(const V& value) { rValueStore = value; }
    };

    template<class F>
    static bool Search(const Node* root, const K& aiKey, F& functor) {
        do {
            const unsigned count = root->uiUsedEntries;
            unsigned first = 0;
            unsigned last = count;
            while (first < last) {
                unsigned middle = (last + first) >> 1;
                if (aiKey <= root->Entries[middle].QKey())
                    last = middle;
                else
                    first = middle + 1;
            }
            if (last < count && root->Entries[last].QKey() == aiKey) {
                functor(root->Entries[last].QValue());
                return true;
            }
            root = root->QLeftEntryNode(last);
        } while (root);
        return false;
    }
    template<class F>
    bool SearchAtRoot(const K& key, F& functor) const {
        return pRoot && Search(pRoot, key, functor);
    }
    bool GetAtImpl(const K& key, V& value) const {
        ExtractValueFunctor extract(value);
        return SearchAtRoot(key, extract);
    }
    bool SetAtImpl(const K& key, const V& value);
};

template<class K, class V, class P> class BSTHashMapTraits {
public:
    typedef K Key;
    typedef V Value;
    typedef P Policy;
};
template<class Traits> class BSTHashMapBase : public Traits, public Traits::Policy {
public:
    bool GetAt(const typename Traits::Key& key, typename Traits::Value& value) const {
        return this->GetAtImpl(key, value);
    }
    bool SetAt(const typename Traits::Key& key, const typename Traits::Value& value) {
        return this->SetAtImpl(key, value);
    }
};
template<class K, class V, class Entry, class Alloc, int PageSize, int Mode>
class BSTBTree : public BSTHashMapBase<BSTHashMapTraits<K,V,BSTBTreePolicy<K,V,Entry,Alloc,PageSize,Mode> > > {};

template<class T, class E> class AStarQueue {
public:
    void RemoveNode(AStarNode<T,E>* apNode) {
        if (apNode->ppPrevNode)
            *apNode->ppPrevNode = apNode->pNextNode;
        if (apNode->pNextNode)
            apNode->pNextNode->ppPrevNode = apNode->ppPrevNode;
        apNode->ppPrevNode = nullptr;
        apNode->pNextNode = nullptr;
    }
    void AddNode(AStarNode<T,E>* node);
};

enum CREATE_ASTARNODE_RESULT {
    ASTAR_CREATED_NEW_NODE, ASTAR_MUST_SET_LINKDATA, ASTAR_OLD_COST_IS_BETTER
};

template<class T, class E> struct CopyConstructNodeHelper {
    AStarNodeHeap<T,E,512>& rHeap;
    const T& rNodeData;
    CopyConstructNodeHelper(AStarNodeHeap<T,E,512>& heap, const T& data) : rHeap(heap), rNodeData(data) {}
    AStarNode<T,E>* Create() const { return rHeap.AllocateNode(rNodeData); }
};

template<class FirstType, class SecondType> struct BSTTuple {
    FirstType First;
    SecondType Second;
};

// src: PC_PDB_2019 (AStarSearch<NodeData, LinkData, 3>, 360 bytes; pStartAStarNode at +288)
template <typename T, typename E, int N>
class AStarSearch : public AStarSearchBase {
public:
    typedef AStarNode<T, E> SearchNode;
    struct MapEntry : BSTTuple<unsigned __int64, SearchNode*> {
        unsigned __int64 QKey() const { return First; }
        SearchNode* QValue() const { return Second; }
    };
    typedef BSTBTree<unsigned __int64, SearchNode*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> NodeMap;

    virtual ~AStarSearch();
    AStarNodeHeap<T, E, 512> NodeHeap;
    NodeMap AStarNodeMap;
    AStarQueue<T, E> SearchQueue;
    template<class Helper>
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost,
        const Helper& arHelper, SearchNode*& pastarNode) {
        if (AStarNodeMap.GetAt(aiKey, pastarNode)) {
            if (afCost >= pastarNode->fCost)
                return ASTAR_OLD_COST_IS_BETTER;
            SearchQueue.RemoveNode(pastarNode);
            pastarNode->fCost = afCost;
            return ASTAR_MUST_SET_LINKDATA;
        }
        pastarNode = arHelper.Create();
        pastarNode->iKey = aiKey;
        pastarNode->fCost = afCost;
        AStarNodeMap.SetAt(aiKey, pastarNode);
        return ASTAR_CREATED_NEW_NODE;
    }
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost,
        const T& arNodeData, SearchNode*& arpRetNode) {
        CopyConstructNodeHelper<T, E> helper(NodeHeap, arNodeData);
        return GetOrCreateAStarNode(aiKey, afCost, helper, arpRetNode);
    }
    SearchNode* AddNode(unsigned __int64 aiKey, const T& aNodeData, float afCost, float afHeuristic);
    template <typename Alloc>
    bool Search(BSTArray<T, Alloc>& nodes, BSTArray<E, Alloc>& links, bool flag);

    char pad_to_start[183];
    AStarNode<T, E>* pStartAStarNode;   // +288
    char padRest[360 - 296];
};
// @f4-second-body 0x140783ea0
// src: PC_PDB_2019 0x140783ea0
template<> AStarNode<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle>*
AStarSearch<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle,3>::AddNode(
    unsigned __int64 aiKey, const BSFastNavmeshTriLocation& aNodeData, float afCost, float afHeuristic)
{
    SearchNode* pastarNode = nullptr;
    switch (GetOrCreateAStarNode(aiKey, afCost, aNodeData, pastarNode)) {
    case ASTAR_CREATED_NEW_NODE:
        pastarNode->fHeuristic = afHeuristic;
        SearchQueue.AddNode(pastarNode);
        break;
    case ASTAR_MUST_SET_LINKDATA:
        break;
    default:
        pastarNode = nullptr;
        break;
    }
    return pastarNode;
}

typedef AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3> AStarSearch3;
static_assert(offsetof(AStarSearch3, pStartAStarNode) == 288, "pStartAStarNode");
static_assert(sizeof(AStarSearch3) == 360, "AStarSearch size");

struct INavmeshSearchFilterSet;

// src: PC_PDB_2019 (BSNavmeshSearch, 440 bytes)
class BSNavmeshSearch : public AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3> {
public:
    BSFastNavmeshTriLocation StartNode;     // +360
    BSFastNavmeshTriLocation GoalNode;      // +392
    INavmeshSearchFilterSet* pFilters;      // +424
    float fPreferredTriangleMultiplier;     // +432
    char padRest[4];
};

// src: PC_PDB_2019 (NavMeshSearchHide, 528 bytes)
class NavMeshSearchHide : public BSNavmeshSearch {
public:
    bool BuildNodePath(const BSFastNavmeshTriLocation& arStartNode, BSScrapArray<BSFastNavmeshTriLocation>& arReturnNodeArray, BSScrapArray<BSFastNavmeshEdgeHandle>& arReturnLinkArray);

    PathingRequestHide& rCurrentHideRequest;                                // +440
    BSFastNavmeshTriLocation StartNode;                                     // +448
    const BSScrapArray<BSFastNavmeshEdgeHandle>& rBadNodes;                 // +480
    const BSScrapArray<const BSNavmeshInfo*>& rHighLevelSolution;           // +488
    NiPoint3 AvoidNodeCenter;                                               // +496
    float fDistanceUpperBound;                                              // +508
    NiPoint3 ThreatLocation;                                                // +512
    char padRest[4];
};

// src: PC_PDB_2019 (INavmeshSearchFilterSet, 8 bytes)
struct INavmeshSearchFilterSet {
    virtual ~INavmeshSearchFilterSet();
    virtual bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) = 0;
};

// src: PC_PDB_2019 (BSNavmeshArrayLock, 272 bytes)
struct BSNavmeshArrayLock {
    BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256>> Navmeshes;
};

// src: PC_PDB_2019 (NavmeshSearchHighLevelSolutionFilter, 280 bytes)
struct NavmeshSearchHighLevelSolutionFilter {
    const BSScrapArray<const BSNavmeshInfo*>& rHighLevelSolution;
    BSNavmeshArrayLock LockMeshes;
};



// src: PC_PDB_2019 (NavmeshSearchDoorFilter, 16 bytes)
struct NavmeshSearchDoorFilter {
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spActorLockData;
    bool bCanOpenDoors;
    bool IgnoreLocks;
};

// src: PC_PDB_2019 (NavmeshSearchBadNodeFilter, 16 bytes)
struct NavmeshSearchBadNodeFilter {
    const BSScrapArray<BSFastNavmeshEdgeHandle>& rBadNodes;
    float fBadNodeCostMultiplier;
};

// src: PC_PDB_2019 (BSNavmeshFlagFilters::FlagCosts, 16 bytes)
struct BSNavmeshFlagCosts {
    uint32_t uiFlag;
    float fHasFlagCost;
    float fDoesntHaveFlagCost;
    float fChangedFlagCost;
};

// src: PC_PDB_2019 (BSNavmeshFlagFilters, 88 bytes; FlagCostsA is BSTSmallArray<FlagCosts, 4>)
struct BSNavmeshFlagFilters {
    BSTArray<BSNavmeshFlagCosts, BSTSmallArrayHeapAllocator<64>> FlagCostsA;
    uint32_t uiMustHaveFlags;
    uint32_t uiCantHaveFlags;
};

// src: PC_PDB_2019 (NavmeshSearchTriangleFlagFilter, 88 bytes)
struct NavmeshSearchTriangleFlagFilter {
    BSNavmeshFlagFilters FlagFilters;
};

// src: PC_PDB_2019 (NavmeshSearchAvoidNodeFilter, 8 bytes)
struct NavmeshSearchAvoidNodeFilter {
    NiPointer<BSPathingAvoidNodeArray> spAvoidNodes;
};

// src: PC_PDB_2019 (BSNavmeshSearchFilters, 448 bytes)
struct BSNavmeshSearchFilters : INavmeshSearchFilterSet {
    BSNavmeshSearchFilters(const BSPathingRequest& arRequest, const BSScrapArray<const BSNavmeshInfo*>& arHighLevelSolution, const BSScrapArray<BSFastNavmeshEdgeHandle>& arBadNodes);
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) override;

    NavmeshSearchHighLevelSolutionFilter HighLevelSolutionFilter;   // +8
    NavmeshSearchLedgeFilter LedgeFilter;                           // +288
    NavmeshSearchDistFromCenterFilter DistFromCenterFilter;         // +296
    NavmeshSearchDoorFilter DoorFilter;                             // +312
    NavmeshSearchBadNodeFilter BadNodeFilter;                       // +328
    NavmeshSearchTriangleFlagFilter TriangleFlagsFilter;            // +344
    NavmeshSearchAvoidNodeFilter AvoidNodeFilter;                   // +432
    NavmeshSearchEdgeLengthFilter EdgeLengthFilter;                 // +440
};

// src: PC_PDB_2019 (NavmeshSearchHideFilter, 8 bytes)
struct NavmeshSearchHideFilter {
    NavmeshSearchHideFilter(const NiPoint3& arThreatLocation) : rThreatLocation(arThreatLocation) {}

    const NiPoint3& rThreatLocation;
};

// src: PC_PDB_2019 (BSNavmeshSearchHideFilter, 456 bytes)
struct BSNavmeshSearchHideFilter : BSNavmeshSearchFilters {
    BSNavmeshSearchHideFilter(const BSPathingRequest& arRequest, const BSScrapArray<const BSNavmeshInfo*>& arHighLevelSolution, const BSScrapArray<BSFastNavmeshEdgeHandle>& arBadNodes, const NiPoint3& arThreatLocation)
        : BSNavmeshSearchFilters(arRequest, arHighLevelSolution, arBadNodes), HideFilter(arThreatLocation)
    {
    }

    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) override;

    NavmeshSearchHideFilter HideFilter;   // +448
};

bool NavMeshSearchHide::BuildNodePath(const BSFastNavmeshTriLocation& arStartNode, BSScrapArray<BSFastNavmeshTriLocation>& arReturnNodeArray, BSScrapArray<BSFastNavmeshEdgeHandle>& arReturnLinkArray)
{
    StartNode = arStartNode;
    AvoidNodeCenter = NiPoint3::ZERO;
    fDistanceUpperBound = 0.0f;
    if (rCurrentHideRequest.Restrictions.spAvoidNodeArray) {
        fDistanceUpperBound = rCurrentHideRequest.Restrictions.spAvoidNodeArray->ComputeCenter(rCurrentHideRequest.Start.Location.Location, AvoidNodeCenter);
    }

    BSNavmesh* pNavMesh = arStartNode.pNavMesh;
    uint16_t usTriangle = arStartNode.usTriangle;
    const BSNavmeshTriangle* pTriangle = pNavMesh->GetTriangle(usTriangle);
    const BSNavmeshVertex* pVertices = static_cast<const BSNavmeshVertex*>(pNavMesh->Vertices.QBuffer());
    BSFastNavmeshTriLocation startNode;
    startNode.pNavMesh = pNavMesh;
    startNode.usTriangle = usTriangle;
    NiPoint3 center = pVertices[pTriangle->GetVert(0)].Location;
    center += pVertices[pTriangle->GetVert(1)].Location;
    center += pVertices[pTriangle->GetVert(2)].Location;
    startNode.Location = center * real_3eaaaa9f;
    float fDistanceToCenter = (startNode.Location - AvoidNodeCenter).Length();
    float fClampedDistance = fDistanceUpperBound - fDistanceToCenter;
    if (fClampedDistance > fDistanceUpperBound) {
        fClampedDistance = fDistanceUpperBound;
    } else if (fClampedDistance < 0.0f) {
        fClampedDistance = 0.0f;
    }

    uint32_t uiKey = (pNavMesh->QNavmeshID() << 16) | usTriangle;
    AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* pNode = AddNode(uiKey, startNode, 0.0f, fClampedDistance);
    if (!pStartAStarNode) {
        pStartAStarNode = pNode;
    }

    ThreatLocation = rCurrentHideRequest.ThreatLocation.Location;
    BSNavmeshSearchHideFilter filters(rCurrentHideRequest, rHighLevelSolution, rBadNodes, ThreatLocation);
    pFilters = &filters;
    Search<BSScrapArrayAllocator>(arReturnNodeArray, arReturnLinkArray, true);
    pFilters = nullptr;
    return arReturnNodeArray.size != 0;
}
}   // namespace ns_NavMeshSearchHide_BuildNodePath
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
