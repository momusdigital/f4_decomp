#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "Setting.h"
#include "shared/BSPrecisionTimer.h"
#include "shared/CombatPathBuilder.h"
#include "types/CombatPathingRequest.h"
#include "shared/CombatPathingSearchPolicy.h"
#include "types/BSNavmeshVertex.h"
#include "types/AStarSearchBase.h"

// src: PC_PDB_2019 0x14116ffb0 (the function name, its parameter and the shape below)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; the template parameter names used for the stand-ins are ours;
// untouched ranges are gaps named by their offset)

class BSNavmesh;
class CombatNavmeshSearch;
class CombatPathingGoalPolicy;
struct BSFastNavmeshTriHandle;
struct BSFastNavmeshTriLocation;
struct BSNavmeshTriangle;
template <class TNodeData, class TNodeLink> class AStarNode;
template <class TSearchNode, class TSearchLink, int TSearchSize> class AStarSearch;
template <class TScrapItem> class BSScrapArray;
template <class TSmallItem, int TSmallSize> class BSTSmallArray;
template <class TSmartItem, template <class> class TSmartAllocator> class BSTSmartPointer;
template <class TSmartItem> struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (the global fCombatFindValidLocationMinDistance in the shared map)
extern SettingT<GameSettingCollection> fCombatFindValidLocationMinDistance;

// src: PDB 1.10.155 (the free function the goal tests call; declared only, the game calls its own copy)
// Q14: The implementation at 0x140789170 tests only its two byte arguments and accesses no memory.
__declspec(noalias) bool TraversalFlagsAreCompatible(const unsigned char, const unsigned char);

// The shared BSTArray does not yet expose operator[].
template <class T>
static const T* NavmeshItems(const BSTArray<T, BSTArrayHeapAllocator>& items)
{
    return static_cast<const T*>(items.QBuffer());
}

// src: PDB 1.10.155 (the base, the destructor, virtual slot 1, parameter names, the members used at their offsets,
// untouched ranges are gaps named by their offset, the size, 0x208)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    BSNavmesh();

    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    unsigned char unknown040[0x1c8];
};

// src: PDB 1.10.155 (members at their offsets, static members, the size, 0x18; GetTraversalFlags is below)
struct BSNavmeshTriangle
{
    static float fMinHeightS;

    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;

    unsigned char GetTraversalFlags() const { return ucTraversalFlags; }
};


// src: PDB 1.10.155 (the constructors, the copy assignment, parameter names, members at their offsets, the size, 0x10)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& aTriHandle);
    BSFastNavmeshTriHandle(BSNavmesh* apNavMesh, unsigned short ausTriangle);
    BSFastNavmeshTriHandle();
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& aTriHandle);

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

// src: PDB 1.10.155 (base, the constructors, the copy assignment, parameter names, members at their offsets, the size, 0x20)
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& aLocation);
    BSFastNavmeshTriLocation(const BSFastNavmeshTriHandle& aHandle, const NiPoint3& aLocation);
    BSFastNavmeshTriLocation(BSNavmesh* apNavMesh, unsigned short asTriangle, const NiPoint3& aLocation);
    BSFastNavmeshTriLocation();
    BSFastNavmeshTriLocation& operator=(const BSFastNavmeshTriLocation& aLocation);

    NiPoint3 Location;
};

// src: PDB 1.10.155 (base, the constructors, the copy assignment, parameter names, members at their offsets, the size, 0x18)
struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& aEdgeHandle);
    BSFastNavmeshEdgeHandle(const BSFastNavmeshTriHandle& aHandle, int aiEdgeIndex);
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavMesh, unsigned short ausTriangle, int aiEdgeIndex);
    BSFastNavmeshEdgeHandle();
    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& aEdgeHandle);

    int iEdgeIndex;
};

// src: PDB 1.10.155 (the class template, from its instance CombatFlagsT<char> (the parameter names are ours), the
// constructor, parameter names, members at their offsets, the size, 0x1)
template <class TFlagValue>
class CombatFlagsT
{
public:
    CombatFlagsT(TFlagValue aFlags);

    TFlagValue Flags;
};

// src: PDB 1.10.155 (base, the constructors, parameter names, members at their offsets, the size, 0x28)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance, unsigned short ausUserData, unsigned char aucGoalIndex, CombatFlagsT<char> aFlags);
    CombatNavmeshSearchNode();

    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;
};


// src: PDB 1.10.155 (the class template, from its instance AStarQueue<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>
// (the parameter names are ours), the destructor, the constructor, members at their offsets, the size, 0xa8)
template <class TQueueNodeData, class TQueueNodeLink>
class AStarQueue
{
public:
    AStarQueue();
    ~AStarQueue();

    float fMaxFitness;
    AStarNode<TQueueNodeData, TQueueNodeLink>* Buckets[20];
};


// src: PDB 1.10.155 (class template, base, the destructor, the constructor, virtual slots 1 to 2, members at their
// offsets, untouched ranges are gaps named by their offset, the size (for the instance with 3), 0x168; the last-search
// accessor is the PDB's, written here as the header accessor it is)
template <class TSearchNode, class TSearchLink, int TSearchSize>
class AStarSearch : public AStarSearchBase
{
public:
    AStarSearch();

    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<TSearchNode, TSearchLink>*, BSTSmallArray<AStarNode<TSearchNode, TSearchLink>*, TSearchSize>&) = 0;
    virtual bool IsGoalNode(const AStarNode<TSearchNode, TSearchLink>*) = 0;

    AStarNode<TSearchNode, TSearchLink>* QLastAStarNodeSearched() const { return pLastSearchedNode; }

    unsigned char unknown00c[0x5c];
    AStarQueue<TSearchNode, TSearchLink> SearchQueue;
    AStarNode<TSearchNode, TSearchLink>* pBestNodeSoFar;
    AStarNode<TSearchNode, TSearchLink>* pLastSearchedNode;
    AStarNode<TSearchNode, TSearchLink>* pStartAStarNode;
    BSPrecisionTimer SearchTimer;
    unsigned char unknown138[0x28];
    bool bIsRunningInTasklet;
};

// src: PDB 1.10.155 (class template, the constructors, parameter names, members at their offsets, the size, 0x68;
// the parent-node and node-data accessors are the PDB's, written here as the header accessors they are)
template <class TSearchNode, class TSearchLink>
class AStarNode
{
public:
    AStarNode(const AStarNode& aAStarNode);
    AStarNode(const TSearchNode& arNodeData);
    AStarNode();

    AStarNode* QParentNode() const { return pParentAStarNode; }
    const TSearchNode& QNodeData() const { return NodeData; }
    TSearchNode& QNodeData() { return NodeData; }

    float fCost;
    float fHeuristic;
    TSearchNode NodeData;
    TSearchLink ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

// src: PDB 1.10.155 (base, the constructor, virtual slots 3 to 9, parameter names, the members used at their offsets,
// untouched ranges are gaps named by their offset, the size, 0x1d0)
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    enum STATE;

    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation&, float) = 0;
    virtual void AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>&) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*, float) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>&, const NiPoint3&, unsigned short) = 0;
    virtual CombatNavmeshSearch::STATE Search() = 0;
    virtual CombatPathingGoalPolicy* GetGoalPolicy(unsigned int) = 0;
    virtual CombatPathingSearchPolicy* GetSearchPolicy(unsigned int) = 0;

    CombatPathBuilder* pBuilder;
    unsigned char unknown170[0x60];
};

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x8)
class CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicy();

    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (base, the constructor, parameter names, members at their offsets, the size, 0x18)
class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicyFindValidLocation(unsigned char aucTraversalFlags);

    NiPoint3 GoalLocation;
    unsigned char ucTraversalFlags;

    bool IsGoal(const CombatNavmeshSearchNode& arNode);
};

// src: PC_PDB_2019 0x14116ffb0
bool CombatPathingGoalPolicyFindValidLocation::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    // Q14: Both accessors read the same parent. On x64, p & p is p, so this is a null check.
    // Keeping the two views separate preserves the register allocation and the shorter TEST instruction.
    const CombatPathingGoalPolicy* __restrict policy = this;
    const auto* pParentNode = pSearch->QLastAStarNodeSearched()->QParentNode();
    const auto* sameParent = policy->pSearch->QLastAStarNodeSearched()->QParentNode();
    if ((reinterpret_cast<uintptr_t>(pParentNode) & reinterpret_cast<uintptr_t>(sameParent)) == 0 ||
        arNode.fDistance <= fCombatFindValidLocationMinDistance.uValue.f)
        return false;

    // Q14: Keep the mesh for the centroid, but query the node directly for the first test.
    const unsigned short usTriangle = arNode.usTriangle;
    const BSNavmesh* pNavMesh = arNode.pNavMesh;
    if (TraversalFlagsAreCompatible(ucTraversalFlags, NavmeshItems(arNode.pNavMesh->Triangles)[usTriangle].GetTraversalFlags()))
    {
        const CombatNavmeshSearchNode& parent = pParentNode->QNodeData();
        const unsigned char flags = ucTraversalFlags;
        if (TraversalFlagsAreCompatible(flags, NavmeshItems(parent.pNavMesh->Triangles)[parent.usTriangle].GetTraversalFlags()))
        {
            const BSNavmeshTriangle& triangle = NavmeshItems(pNavMesh->Triangles)[usTriangle];
            const BSNavmeshVertex* vertices = NavmeshItems(pNavMesh->Vertices);
            NiPoint3 kCenter = vertices[triangle.Vertices[0]].Location;
            kCenter += vertices[triangle.Vertices[1]].Location;
            kCenter += vertices[triangle.Vertices[2]].Location;
            GoalLocation = kCenter * 0.333333f;
            return true;
        }
    }
    return false;
}
