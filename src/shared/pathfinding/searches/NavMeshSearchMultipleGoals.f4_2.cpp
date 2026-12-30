// Functions of shared/pathfinding/searches/NavMeshSearchMultipleGoals in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <intrin.h>
#include <new>
#include "shared/INavmeshSearchFilterSet.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmeshTriangle.h"
#include "types/BSFastNavmeshEdgeHandle.h"

// @f4 0x14078ce40  shared/pathfinding/searches/NavMeshSearchMultipleGoals.cpp:43
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_NavMeshSearchMultipleGoals_BuildNodePath {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSNavmesh;

// Q14: the engine's array template; its inline bodies decide the element and add code
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::QBuffer())[aiIndex]; }

    uint32_t Add(const T& aItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T));
        new (&(*this)[uiIndex]) T(aItem);
        return uiIndex;
    }

    // Q14: grows the block for auiCount more items (the new size is read through the array itself)
    void ReserveAdditional(uint32_t auiCount)
    {
        uint32_t uiSize = size + auiCount;
        if (uiSize > Allocator::capacity)
            SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, uiSize, sizeof(T));
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};


class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int GetNavmeshID() const;

    // Q14: the centre of a triangle, the mean of its three vertices
    void GetTriangleCenter(unsigned short ausTriangle, NiPoint3& arCenter) const
    {
        const BSNavmeshTriangle& tri = static_cast<const BSNavmeshTriangle*>(Triangles.data)[ausTriangle];
        arCenter = static_cast<const NiPoint3*>(Vertices.data)[tri.Vertices[0]];
        arCenter += static_cast<const NiPoint3*>(Vertices.data)[tri.Vertices[1]];
        arCenter += static_cast<const NiPoint3*>(Vertices.data)[tri.Vertices[2]];
        arCenter *= 0.333333f;
    }

    unsigned int uiRefCount;
    BSTArrayHeapAllocator Vertices;
    unsigned int uiVertexCount;
    BSTArrayHeapAllocator Triangles;
    unsigned int uiTriangleCount;
};

template<> class BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { Release(pPtr); }
    static void Release(BSNavmesh* apObject)
    {
        if (apObject && _InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
            delete apObject;
    }
    BSNavmesh* operator->() const { return pPtr; }

    BSNavmesh* pPtr;
};

class BSPathingLocation
{
public:
    bool ResolveNavMeshInfo();
    bool HasNavMeshData() const;
    bool GetNavMeshAndTriangle(BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>& arspMesh, unsigned short& arusTriangle) const;

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;

    // Q14: the search-node key of a triangle: the navmesh id above the triangle index
    unsigned __int64 GetKey() const { return (pNavMesh->GetNavmeshID() << 16) | static_cast<unsigned __int64>(usTriangle); }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    NiPoint3 Location;
};


namespace BSPathManagerUtils
{
    bool QIsTaskletThread();
}

class BSPrecisionTimer
{
public:
    static __int64 GetTimer();
};

template <class TNodeData, class TParentLink>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    TNodeData NodeData;
    TParentLink ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class TNodeData, class TParentLink, int N>
class AStarSearch
{
public:
    typedef AStarNode<TNodeData, TParentLink> NodeType;

    virtual ~AStarSearch();

    NodeType* AddNode(unsigned __int64 aiKey, const TNodeData& arData, float afCost, float afHeuristic);
    bool BuildPathStep();
    template <class Allocator>
    void GetPathToNode(const NodeType* apNode, BSTArray<TNodeData, Allocator>& arNodes, BSTArray<TParentLink, Allocator>& arLinks);

    // Q14: unlinks the first node of an open list
    static NodeType* RemoveFront(NodeType*& arpList)
    {
        NodeType* pNode = arpList;
        if (pNode->pNextNode)
        {
            pNode->pNextNode->ppPrevNode = &arpList;
            arpList = arpList->pNextNode;
        }
        else
        {
            arpList = 0;
        }
        pNode->ppPrevNode = 0;
        pNode->pNextNode = 0;
        return pNode;
    }

    // Q14: takes the first node of the lowest non-empty open list
    NodeType* PopOpenNode()
    {
        NodeType* pNode = 0;
        for (unsigned int i = 0; i < 20; ++i)
        {
            NodeType*& rpList = pOpenNodes[i];
            if (rpList)
            {
                pNode = RemoveFront(rpList);
                break;
            }
        }
        return pNode;
    }

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    NodeType* pOpenNodes[20];
    NodeType* pBestNode;
    NodeType* pCurrentNode;
    NodeType* pStartNode;
    __int64 iStartTime;
    __int64 iMaxTime;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    bool bIsRunningInTasklet;
};

class BSNavmeshSearch : public AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>
{
public:
    BSFastNavmeshTriLocation StartLocation;
    BSFastNavmeshTriLocation GoalLocation;
    INavmeshSearchFilterSet* pFilters;
    uint64_t unk1B0;
};

class NavMeshSearchMultipleGoals : public BSNavmeshSearch
{
public:
    unsigned int BuildNodePath(BSFastNavmeshTriLocation const& arStartNode, BSScrapArray<BSPathingLocation>& arGoalLocations, BSScrapArray<BSFastNavmeshTriLocation>& arReturnNodeArray, BSScrapArray<BSFastNavmeshEdgeHandle>& arReturnLinkArray, INavmeshSearchFilterSet& arFilters);

    BSScrapArray<unsigned int> GoalNodeKeys;
    unsigned int iFirstGoalNodeFound;
};

// src: PC_PDB_2019 0x14078ce40
unsigned int NavMeshSearchMultipleGoals::BuildNodePath(BSFastNavmeshTriLocation const& arStartNode, BSScrapArray<BSPathingLocation>& arGoalLocations, BSScrapArray<BSFastNavmeshTriLocation>& arReturnNodeArray, BSScrapArray<BSFastNavmeshEdgeHandle>& arReturnLinkArray, INavmeshSearchFilterSet& arFilters)
{
    StartLocation.pNavMesh = arStartNode.pNavMesh;
    StartLocation.usTriangle = arStartNode.usTriangle;
    // Q14: the centre is built in a local and then stored (no intermediate stores)
    NiPoint3 kStartCenter;
    StartLocation.pNavMesh->GetTriangleCenter(StartLocation.usTriangle, kStartCenter);
    StartLocation.Location = kStartCenter;
    NodeType* pNode = AddNode(StartLocation.GetKey(), StartLocation, 0.0f, 0.0f);
    if (!pStartNode)
        pStartNode = pNode;

    GoalNodeKeys.ReserveAdditional(arGoalLocations.size);
    bool bFoundFirst = false;
    for (unsigned int i = 0; i < arGoalLocations.size; ++i)
    {
        arGoalLocations[i].ResolveNavMeshInfo();
        if (arGoalLocations[i].HasNavMeshData())
        {
            BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> spmesh;
            unsigned short utriangle = 0xFFFF;
            if (arGoalLocations[i].GetNavMeshAndTriangle(spmesh, utriangle))
            {
                BSFastNavmeshTriHandle goal;
                goal.pNavMesh = spmesh.pPtr;
                goal.usTriangle = utriangle;
                GoalNodeKeys.Add(static_cast<unsigned int>(goal.GetKey()));
                if (!bFoundFirst)
                {
                    bFoundFirst = true;
                    GoalLocation.pNavMesh = spmesh.pPtr;
                    GoalLocation.usTriangle = utriangle;
                    NiPoint3 kGoalCenter;
                    GoalLocation.pNavMesh->GetTriangleCenter(GoalLocation.usTriangle, kGoalCenter);
                    GoalLocation.Location = kGoalCenter;
                }
            }
            else
            {
                GoalNodeKeys.Add(0xFFFFFFFF);
            }
        }
        else
        {
            GoalNodeKeys.Add(0xFFFFFFFF);
        }
    }

    pFilters = &arFilters;
    bIsRunningInTasklet = BSPathManagerUtils::QIsTaskletThread();
    if (!pCurrentNode)
    {
        pCurrentNode = PopOpenNode();
        pBestNode = pCurrentNode;
    }
    // Q14: the current-node test written inside the loop keeps it at the top (the loop is not rotated)
    for (;;)
    {
        if (!pCurrentNode)
            break;
        if (iMaxTime && BSPrecisionTimer::GetTimer() - iStartTime > iMaxTime)
            break;
        if (!BuildPathStep())
            continue;
        if (!pBestNode)
            break;
        if (!pCurrentNode)
            GetPathToNode(pBestNode, arReturnNodeArray, arReturnLinkArray);
        pFilters = 0;
        return iFirstGoalNodeFound;
    }
    pFilters = 0;
    return 0xFFFFFFFF;
}
}   // namespace ns_NavMeshSearchMultipleGoals_BuildNodePath
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
