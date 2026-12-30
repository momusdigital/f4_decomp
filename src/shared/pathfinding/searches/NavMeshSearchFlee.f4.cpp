// Functions of shared/pathfinding/searches/NavMeshSearchFlee in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/AStarSearchBase.h"

// @f4 0x140789ce0  shared/pathfinding/searches/NavMeshSearchFlee.cpp:276
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_NavMeshSearchFlee_IsGoalNode {
// src: PC_PDB_2019 0x140789ce0 (the function name and its locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, TSecond, I2) are ours; bytes no
// member names are gaps named by their offset)

#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PDB 1.10.155 (the reference count at offset 0, the size, 0x4)
struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (the class template, from its instances BSTSmartPointer<BSNavmesh,...> and
// BSTSmartPointer<PathingRequestFlee,...> (the parameter names are ours), the constructor, the
// destructor and the smart pointer member, the size, 0x8)
template <class T0, class TSecond = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T0* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    T0* operator->() const { return pPtr; }

    T0* pPtr;
};

// src: PDB 1.10.155 (base, virtual slot 0, the size, 0x208)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
};

class BSPathingCell;
class BSNavmeshInfo;
template <class T0, class TSecond> class BSTArray;
class BSTArrayHeapAllocator;

// src: PDB 1.10.155 (members pNavMesh and usTriangle at their offsets, the constructors and the copy
// assignment, the size, 0x10)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& aTriHandle);
    BSFastNavmeshTriHandle(BSNavmesh* apNavMesh, unsigned short ausTriangle);
    BSFastNavmeshTriHandle();
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& aTriHandle);

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

// src: PDB 1.10.155 (base, member Location, the constructors and the copy assignment, the size, 0x20)
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& aLocation);
    BSFastNavmeshTriLocation(const BSFastNavmeshTriHandle& aHandle, const NiPoint3& aLocation);
    BSFastNavmeshTriLocation(BSNavmesh* apNavMesh, unsigned short asTriangle, const NiPoint3& aLocation);
    BSFastNavmeshTriLocation();
    BSFastNavmeshTriLocation& operator=(const BSFastNavmeshTriLocation& aLocation);

    NiPoint3 Location;
};


// src: PDB 1.10.155 (the class template, from its instance AStarNode<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle>
// (the parameter names are ours), members at their offsets, the destructor, the constructors and the copy
// assignment, the size, 0x60)
template <class T0, class TSecond>
class AStarNode
{
public:
    AStarNode(const AStarNode<T0, TSecond>&);
    AStarNode(const T0& arNodeData);
    AStarNode();
    ~AStarNode();
    const AStarNode<T0, TSecond>& operator=(const AStarNode<T0, TSecond>&);

    float fCost;
    float fHeuristic;
    T0 NodeData;
    TSecond ParentLink;
    unsigned __int64 iKey;
    AStarNode<T0, TSecond>* pParentAStarNode;
    AStarNode<T0, TSecond>** ppPrevNode;
    AStarNode<T0, TSecond>* pNextNode;
};

// src: PDB 1.10.155 (class, members at their offsets, GetNavMeshAndTriangle with its parameters, the size, 0x30)
class BSPathingLocation
{
public:
    bool GetNavMeshAndTriangle(BSTSmartPointer<BSNavmesh>& arRetNavMesh, unsigned short& arRetTriangle) const;

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<BSPathingAvoidNodeArray> (the parameter
// names are ours), the constructors, the destructor, the conversion and the dereference, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T0* apObject) : m_pObject(apObject) {}
    ~NiPointer() {}

    operator T0*() const { return m_pObject; }
    T0* operator->() const { return m_pObject; }

    T0* m_pObject;
};

// src: PDB 1.10.155 (class, GetCostForPoint with its parameter, the size, 0x20, gaps named by their offset)
class BSPathingAvoidNodeArray
{
public:
    float GetCostForPoint(const NiPoint3& arPoint) const;

    unsigned char unknown000[0x20];
};

// src: PDB 1.10.155 (class, members at their offsets, the size, 0x38)
class BSPathingStart
{
public:
    BSPathingLocation Location;
    float Tangent;
};

// src: PDB 1.10.155 (class, members at their offsets, the size, 0x50)
class BSPathingGoal
{
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// src: PDB 1.10.155 (class, member spAvoidNodeArray, the size, 0x18, gaps named by their offset)
class BSPathingRestrictions
{
public:
    NiPointer<BSPathingAvoidNodeArray> spAvoidNodeArray;
    unsigned char unknown008[0x10];
};

// src: PDB 1.10.155 (base, virtual slot 0 (the destructor), members Start, Goal and Restrictions at their
// offsets, the size, 0x140, gaps named by their offset)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    unsigned char unknown0b0[0x90];
};

// src: PDB 1.10.155 (base, the destructor, member fMinFleeDistance at offset 0x140, the size, 0x148)
class PathingRequestFlee : public BSPathingRequest
{
public:
    float fMinFleeDistance;
};


template <class T0, class TSecond> class AStarNode;
template <class T0, class TSecond, int I2> class AStarSearch;
template <class T0, int I1> class BSTSmallArray;

// src: PDB 1.10.155 (the class template, from its instance AStarSearch<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle,3>,
// base, the destructor, virtual slots 1 to 2 (overload groups in descending slot order), member pStartAStarNode
// at offset 0x120, the size, 0x168, gaps named by their offset)
template <class T0, class TSecond, int I2>
class AStarSearch : public AStarSearchBase
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<T0, TSecond>* apNode, BSTSmallArray<AStarNode<T0, TSecond>*, I2>& arConnections) = 0;
    virtual bool IsGoalNode(const AStarNode<T0, TSecond>* apNode) = 0;

    unsigned char unknown00c[0x114];
    AStarNode<T0, TSecond>* pStartAStarNode;
    unsigned char unknown128[0x40];
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 1 to 2 (overload groups in descending slot order),
// parameter names, members at their offsets, the size, 0x1b0)
class NavMeshSearchFlee : public AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>
{
public:
    virtual ~NavMeshSearchFlee();
    virtual bool GetNodeConnections(const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* apNode,
                                    BSTSmallArray<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>*, 3>& aRetNodes);
    virtual bool IsGoalNode(const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* apNode);

    BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount> spCurrentRequest;
    BSFastNavmeshTriLocation StartNode;
    NiPoint3 AvoidNodeCenter;
    float fDistanceUpperBound;
    bool bFavorGoingTowardsGoal;
    NiPoint3 GoalLocation;
};

// src: PC_PDB_2019 0x140789ce0
bool NavMeshSearchFlee::IsGoalNode(const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* apNode)
{
    NiPoint3 nodeCenter;
    const BSPathingLocation& goalLocation = spCurrentRequest->Goal.Location; // Q14: the goal location reference, kept for the bytes (509 B with it, 476 B without; the PDB lists no such local)
    if (bFavorGoingTowardsGoal)
    {
        BSTSmartPointer<BSNavmesh> spmeshPtr;
        unsigned short sgoalTri;
        if (goalLocation.GetNavMeshAndTriangle(spmeshPtr, sgoalTri) &&
            spmeshPtr.pPtr == apNode->NodeData.pNavMesh &&
            apNode->NodeData.usTriangle == sgoalTri)
            return true;
    }
    if (apNode == pStartAStarNode)
        return false;

    nodeCenter = apNode->NodeData.Location;
    if (!((spCurrentRequest->Start.Location.Location - nodeCenter).SqrXYLength() >= spCurrentRequest->fMinFleeDistance * spCurrentRequest->fMinFleeDistance))
        return false;

    if (bFavorGoingTowardsGoal)
    {
        NiPoint3 toGoal = GoalLocation - nodeCenter; // Q14: the goal-to-node direction, kept for the bytes (509 B with it, 477 B without; the PDB lists no such local)
        NiPoint3 startToGoal = spCurrentRequest->Start.Location.Location - GoalLocation; // Q14: the origin-to-goal direction, kept for the bytes (509 B with it, 465 B without; the PDB lists no such local)
        if (!(startToGoal.x * startToGoal.x + startToGoal.y * startToGoal.y + startToGoal.z * startToGoal.z >=
              toGoal.x * toGoal.x + toGoal.y * toGoal.y + toGoal.z * toGoal.z))
            return false;
    }

    float fCost = 0.0f; // the avoid-node cost, carried through the optional branch to the final test (the PDB lists no such local)
    if (spCurrentRequest->Restrictions.spAvoidNodeArray)
        fCost = spCurrentRequest->Restrictions.spAvoidNodeArray->GetCostForPoint(nodeCenter);
    return !(fCost > 0.0f);
}
}   // namespace ns_NavMeshSearchFlee_IsGoalNode
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
