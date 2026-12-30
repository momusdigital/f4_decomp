// Functions of game/ai/combat/CombatBehaviorCloseMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "NiPointer.h"

// @f4 0x141100d80  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyRetreat_CombatPathingSearchPolicyTunnel {
// CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat,
//                      CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNode
// Game/AI/Combat/CombatBehaviorCloseMovement.cpp (CombatBehaviorCloseMovement.obj)
//
// The start node is built in `node` (flags first) and copied; the copy is what goes to the key, the
// out-of-line heuristic and AddNode, so the copy's stores follow the member order and the key reloads
// the triangle index from the copy after the virtual QNavmeshID call.

template <class T>
class NiPointer
{
public:
    T* m_pObject;  // +0x00

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // +0x00

    T* operator->() const { return pPtr; }
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;  // slot 1
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;        // +0x00
    unsigned short iTriangle;   // +0x08

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavmesh(arHandle.pNavmesh), iTriangle(arHandle.iTriangle) {}

    unsigned int QKey() const { return (pNavmesh->QNavmeshID() << 16) | iTriangle; }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    NiPoint3 Location;  // +0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdge;  // +0x10
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum { FLAG_PREFERRED = 4 };

    float fDistance;            // +0x20
    unsigned short usUserData;  // +0x24
    unsigned char ucGoalIndex;  // +0x26
    unsigned char ucFlags;      // +0x27

    CombatNavmeshSearchNode() {}
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, bool abPreferred)
    {
        ucFlags = abPreferred ? FLAG_PREFERRED : 0;
        pNavmesh = arLocation.pNavmesh;
        iTriangle = arLocation.iTriangle;
        Location = arLocation.Location;
        fDistance = 0.0f;
        usUserData = 0;
        ucGoalIndex = 0;
    }
};

template <class NODE, class LINK>
class AStarNode;

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class CombatPathingRequest
{
public:
    unsigned int uiRefCount;                           // +0x00
    unsigned int uiRequestID;                          // +0x04
    NiPoint3 kStartLocations[15];                      // +0x08
    float fActorHeight;                                // +0xBC
    float fRadius;                                     // +0xC0 (ActorAttributes.fRadius)
    NiPoint3 kGoalLocations[12];                       // +0xC4
    unsigned int uiFlags;                              // +0x154
    NiPointer<CombatPathingSearchArea> spSearchArea;   // +0x158
};

template <class NODE, class LINK, int SIZE>
class AStarSearch
{
public:
    virtual ~AStarSearch();

    AStarNode<NODE, LINK>* AddNode(unsigned __int64 auiKey, const NODE& arNode, float afCost, float afHeuristic);

    AStarNode<NODE, LINK>* AddStartNode(unsigned __int64 auiKey, const NODE& arNode, float afCost, float afHeuristic)
    {
        AStarNode<NODE, LINK>* pNode = AddNode(auiKey, arNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    void* apOpenList[35];                       // +0x008
    AStarNode<NODE, LINK>* pStartAStarNode;     // +0x120
    AStarNode<NODE, LINK>* pGoalAStarNode;      // +0x128
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    bool IsPreferredLocation(const NiPoint3& arLocation) const
    {
        CombatPathingSearchArea* pSearchArea = spRequest->spSearchArea;
        return pSearchArea && pSearchArea->CheckPreferredLocation(arLocation, spRequest->fRadius);
    }

    void* apSearchData[8];                                // +0x130
    BSTSmartPointer<CombatPathingRequest> spRequest;      // +0x170
    void* apSearchState[11];                              // +0x178
};

// 24 bytes in PC_PDB_2019 (base at +464 of the search); GetHeuristic is out of line (0x1411fabc0).
class CombatPathingGoalPolicyRetreat
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;  // +0x00
};

class CombatPathingSearchPolicyStandard
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode) const { return arNode.QKey(); }

    CombatNavmeshSearch* pSearch;    // +0x00
    float fCostMult;  // +0x08
};

template <class POLICY>
class CombatPathingSearchPolicyTunnel : public POLICY
{
public:
    float fTunnelCost;  // +0x0C
    bool bTunneled;     // +0x10
};

template <class GOAL_POLICY, class SEARCH_POLICY>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL_POLICY, public SEARCH_POLICY
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x141100d80
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat,
                     CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNode(
    const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node(arStartNode, IsPreferredLocation(arStartNode.Location));
    CombatNavmeshSearchNode kStartNode(node);
    return AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddStartNode(
        GetNodeKey(kStartNode), kStartNode, afCost, GetHeuristic(kStartNode));
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyRetreat_CombatPathingSearchPolicyTunnel

// @f4 0x141100e80  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyRetreat_CombatPathingSearchPolicyStandard {
// CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::AddStartNode
// Game/AI/Combat/CombatBehaviorCloseMovement.cpp (CombatBehaviorCloseMovement.obj)
//
// The start node is built in `node` (flags first) and copied; the copy is what goes to the key, the
// out-of-line heuristic and AddNode, so the copy's stores follow the member order and the key reloads
// the triangle index from the copy after the virtual QNavmeshID call.


template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // +0x00

    T* operator->() const { return pPtr; }
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;  // slot 1
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;        // +0x00
    unsigned short iTriangle;   // +0x08

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavmesh(arHandle.pNavmesh), iTriangle(arHandle.iTriangle) {}

    unsigned int QKey() const { return (pNavmesh->QNavmeshID() << 16) | iTriangle; }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    NiPoint3 Location;  // +0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdge;  // +0x10
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum { FLAG_PREFERRED = 4 };

    float fDistance;            // +0x20
    unsigned short usUserData;  // +0x24
    unsigned char ucGoalIndex;  // +0x26
    unsigned char ucFlags;      // +0x27

    CombatNavmeshSearchNode() {}
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, bool abPreferred)
    {
        ucFlags = abPreferred ? FLAG_PREFERRED : 0;
        pNavmesh = arLocation.pNavmesh;
        iTriangle = arLocation.iTriangle;
        Location = arLocation.Location;
        fDistance = 0.0f;
        usUserData = 0;
        ucGoalIndex = 0;
    }
};

template <class NODE, class LINK>
class AStarNode;

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class CombatPathingRequest
{
public:
    unsigned int uiRefCount;                           // +0x00
    unsigned int uiRequestID;                          // +0x04
    NiPoint3 kStartLocations[15];                      // +0x08
    float fActorHeight;                                // +0xBC
    float fRadius;                                     // +0xC0 (ActorAttributes.fRadius)
    NiPoint3 kGoalLocations[12];                       // +0xC4
    unsigned int uiFlags;                              // +0x154
    NiPointer<CombatPathingSearchArea> spSearchArea;   // +0x158
};

template <class NODE, class LINK, int SIZE>
class AStarSearch
{
public:
    virtual ~AStarSearch();

    AStarNode<NODE, LINK>* AddNode(unsigned __int64 auiKey, const NODE& arNode, float afCost, float afHeuristic);

    AStarNode<NODE, LINK>* AddStartNode(unsigned __int64 auiKey, const NODE& arNode, float afCost, float afHeuristic)
    {
        AStarNode<NODE, LINK>* pNode = AddNode(auiKey, arNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    void* apOpenList[35];                       // +0x008
    AStarNode<NODE, LINK>* pStartAStarNode;     // +0x120
    AStarNode<NODE, LINK>* pGoalAStarNode;      // +0x128
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    bool IsPreferredLocation(const NiPoint3& arLocation) const
    {
        CombatPathingSearchArea* pSearchArea = spRequest->spSearchArea;
        return pSearchArea && pSearchArea->CheckPreferredLocation(arLocation, spRequest->fRadius);
    }

    void* apSearchData[8];                                // +0x130
    BSTSmartPointer<CombatPathingRequest> spRequest;      // +0x170
    void* apSearchState[11];                              // +0x178
};

// 24 bytes in PC_PDB_2019 (base at +464 of the search); GetHeuristic is out of line (0x1411fabc0).
class CombatPathingGoalPolicyRetreat
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;  // +0x00
};

class CombatPathingSearchPolicyStandard
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode) const { return arNode.QKey(); }

    CombatNavmeshSearch* pSearch;    // +0x00
    float fCostMult;  // +0x08
};

template <class GOAL_POLICY, class SEARCH_POLICY>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL_POLICY, public SEARCH_POLICY
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x141100e80
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::AddStartNode(
    const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node(arStartNode, IsPreferredLocation(arStartNode.Location));
    CombatNavmeshSearchNode kStartNode(node);
    return AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddStartNode(
        GetNodeKey(kStartNode), kStartNode, afCost, GetHeuristic(kStartNode));
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyRetreat_CombatPathingSearchPolicyStandard
