// Functions of shared/pathfinding/searches/NavMeshSearchSLPoint in the original source (src: PDB 1.10.155).
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <intrin.h>
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "shared/NavmeshSearchEdgeLengthFilter.h"
#include "shared/NavmeshSearchLedgeFilter.h"
#include "BSScrapArray.h"
#include "shared/INavmeshSearchFilterSet.h"
#include "shared/BSPathingLockData.h"
#include "shared/BSPathingActorAttributes.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmesh.h"
#include "types/BSPathingGoal.h"
#include "types/PathingRequestSafeStraightLine.h"

// @f4 0x14078d480  shared/pathfinding/searches/NavMeshSearchSLPoint.cpp:54
namespace ns_NavMeshSearchSLPoint_FindStraightLinePath {
class BSPathingAvoidNodeArray;
class BSTSmallArrayHeapAllocatorCore;
struct NiPoint3 {
    float x, y, z;
    void Copy(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
    }
    NiPoint3 operator+(const NiPoint3 &p) const {
        NiPoint3 r = {x + p.x, y + p.y, z + p.z};
        return r;
    }
    NiPoint3 &operator+=(const NiPoint3 &p) {
        x += p.x;
        y += p.y;
        z += p.z;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3 &p) const {
        NiPoint3 r = {x - p.x, y - p.y, z - p.z};
        return r;
    }
    NiPoint3 operator*(float f) const {
        NiPoint3 r = {x * f, y * f, z * f};
        return r;
    }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};
class BSNavmesh {
  public:
    typedef NiPoint3 Vertex;
    struct Triangle {
        unsigned short vertices[3];
        char rest[18];
    };
    virtual ~BSNavmesh();
    virtual unsigned GetID() const;
    char pad08[8];
    const Vertex *pVertices;
    char pad18[16];
    const Triangle *pTriangles;
};
struct BSFastNavmeshTriHandle {
    BSNavmesh *mesh;
    unsigned short triangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 position;
    BSFastNavmeshTriLocation &operator=(const BSFastNavmeshTriLocation &rhs) {
        mesh = rhs.mesh;
        triangle = rhs.triangle;
        position.Copy(rhs.position);
        return *this;
    }
    unsigned __int64 Key() const { return (mesh->GetID() << 16) | triangle; }
};
class BSTSmallArrayHeapAllocatorCore;
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> &arFunctor, unsigned auiReserveSize, unsigned auiElemSize);
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern void BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(void *self);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore *self);
extern void BSTArray_dtor_BSNavmesh_256(void *self);
extern float real_3f800000;
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  public:
    BSScrapArray(unsigned reserve, unsigned elemSize) {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
        size = 0;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, reserve, elemSize);
    }
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class BSPathingLockData {
  public:
    virtual ~BSPathingLockData();
    long refCount;
};

class BSTSmallArrayHeapAllocatorCore {
  public:
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void *heap;
        char stack[64];
    };
    void Deallocate() { BSTSmallArrayHeapAllocatorCore_Deallocate(this); }
};

struct NavmeshSearchHighLevelSolutionFilter {
    const BSScrapArray<const BSNavmeshInfo *> &rHighLevelSolution;
    struct NavmeshArray {
        char storage[272];
        ~NavmeshArray() { BSTArray_dtor_BSNavmesh_256(this); }
    } LockMeshes;
};
struct NavmeshSearchDistFromCenterFilter {
    const NiPoint3 *rCenter;
    float fSqrRadius;
};
struct NavmeshSearchDoorFilter {
    BSPathingLockData *spActorLockData;
    bool bCanOpenDoors;
    bool IgnoreLocks;
    ~NavmeshSearchDoorFilter() {
        BSPathingLockData *p = spActorLockData;
        if (p && !_InterlockedDecrement(&p->refCount))
            delete p;
    }
};
struct NavmeshSearchBadNodeFilter {
    const BSScrapArray<BSFastNavmeshEdgeHandle> *rBadNodes;
    float fBadNodeCostMultiplier;
};
struct NavmeshSearchTriangleFlagFilter {
    BSTSmallArrayHeapAllocatorCore allocator;
    BSTArrayBase base;
    unsigned uiMustHaveFlags;
    unsigned uiCantHaveFlags;
    ~NavmeshSearchTriangleFlagFilter() {
        if (allocator.local || allocator.heap) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};
struct NavmeshSearchAvoidNodeFilter {
    BSPathingAvoidNodeArray *spAvoidNodes;
    ~NavmeshSearchAvoidNodeFilter() {
        if (spAvoidNodes)
            BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(spAvoidNodes);
    }
};

class BSPathingRequest {
  public:
    char pad000[0x178];
};
class PathingRequestSafeStraightLine : public BSPathingRequest {
  public:
    float fMinDistance;
    float fMaxDistance;
};
class BSNavmeshSearchFilters : public INavmeshSearchFilterSet {
  public:
    BSNavmeshSearchFilters(const BSPathingRequest &arRequest, const BSScrapArray<const BSNavmeshInfo *> &arHighLevelSolution,
                           const BSScrapArray<BSFastNavmeshEdgeHandle> &arBadNodes);
    NavmeshSearchHighLevelSolutionFilter HighLevelSolutionFilter;
    NavmeshSearchLedgeFilter LedgeFilter;
    NavmeshSearchDistFromCenterFilter DistFromCenterFilter;
    NavmeshSearchDoorFilter DoorFilter;
    NavmeshSearchBadNodeFilter BadNodeFilter;
    NavmeshSearchTriangleFlagFilter TriangleFlagsFilter;
    NavmeshSearchAvoidNodeFilter AvoidNodeFilter;
    NavmeshSearchEdgeLengthFilter EdgeLengthFilter;
};

class BSNavmeshSearch {
  public:
    char pad000[0x168];
    BSFastNavmeshTriLocation StartNode;
    BSFastNavmeshTriLocation GoalNode;
    char pad1a0[0x1b8 - 0x188 - sizeof(BSFastNavmeshTriLocation)];
};

extern bool BSNavmeshSearch_BuildNodePath(BSNavmeshSearch *self, const BSFastNavmeshTriLocation &arStartNode,
                          const BSFastNavmeshTriLocation &arGoalNode, BSScrapArray<BSFastNavmeshTriLocation> &arReturnNodeArray,
                          BSScrapArray<BSFastNavmeshEdgeHandle> &arReturnLinkArray, INavmeshSearchFilterSet &arFilters,
                          const BSScrapArray<BSFastNavmeshTriLocation> *apOptionalStartsArray);

class NavMeshSearchSLPoint : public BSNavmeshSearch {
  public:
    NiPoint3 GoalLocation;
    NiPoint3 RightUnitVector;
    NiPoint3 TestStartPoint;
    const PathingRequestSafeStraightLine &rCurrentRequest;
    const BSScrapArray<BSFastNavmeshEdgeHandle> &rBadNodes;
    const BSScrapArray<const BSNavmeshInfo *> &rHighLevelSolution;
    float fMinValidRadius;
    float fMaxValidRadius;

    bool FindStraightLinePath(BSFastNavmeshTriLocation &arStartNode, BSFastNavmeshTriLocation &arGoalNode);
};

// src: PC_PDB_2019 0x14078d480
bool NavMeshSearchSLPoint::FindStraightLinePath(BSFastNavmeshTriLocation &arStartNode, BSFastNavmeshTriLocation &arGoalNode) {
    NiPoint3 diff = arGoalNode.position - arStartNode.position;
    float distSq = diff.y * diff.y + diff.x * diff.x + diff.z * diff.z;
    float maxDist = rCurrentRequest.fMaxDistance;
    float minDist = rCurrentRequest.fMinDistance;
    if (distSq > maxDist * maxDist) {
        if (arStartNode.mesh == arGoalNode.mesh && arStartNode.triangle == arGoalNode.triangle) {
            float inv = real_3f800000 / sqrtf(distSq);
            StartNode = arStartNode;
            GoalNode = arGoalNode;
            diff.x *= inv; diff.y *= inv; diff.z *= inv;
            diff.x *= maxDist; diff.y *= maxDist; diff.z *= maxDist;
            GoalLocation = GoalNode.position - diff;
            return true;
        }
    } else if (distSq > minDist * minDist) {
        StartNode = arStartNode;
        GoalNode = arGoalNode;
        GoalLocation.Copy(arStartNode.position);
        return true;
    }
    BSScrapArray<BSFastNavmeshTriLocation> nodes(0x20, 0x20);
    BSScrapArray<BSFastNavmeshEdgeHandle> links(0x20, 0x18);
    BSNavmeshSearchFilters filters(rCurrentRequest, rHighLevelSolution, rBadNodes);
    return BSNavmeshSearch_BuildNodePath(this, arStartNode, arGoalNode, nodes, links, filters, 0);
}
}   // namespace ns_NavMeshSearchSLPoint_FindStraightLinePath

// @f4 0x14078d980  shared/pathfinding/searches/NavMeshSearchSLPoint.cpp:278
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NavMeshSearchSLPoint_CheckPointOnGoalCircle {
// Target: 0x14078d980 (NavMeshSearchSLPoint::CheckPointOnGoalCircle)
// src: PC_PDB_2019 (NavMeshSearchSLPoint, PathingRequestSafeStraightLine, BSPathingGoal, BSPathingActorAttributes, BSNavmesh, BSPathing)
// src: fnv_decomp 0x006ac8b0 (structure and local names)

#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS


template <class T> class BSScrapArray;


// src: PC_PDB_2019
template <>
class BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        BSNavmesh* pObj = pPtr;
        if (pObj && _InterlockedDecrement(reinterpret_cast<long*>(&pObj->uiRefCount)) == 0)
        {
            delete pObj;
        }
    }

    BSNavmesh* pPtr;
};

// src: PC_PDB_2019
class BSPathing
{
public:
    struct CheckLineOfSightFilter;

    bool CheckLineOfSight(BSPathingLocation& arStart, BSPathingLocation& arEnd, BSPathingLocation* apOutHit, CheckLineOfSightFilter* apFilter);
};

extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

const BSNavmeshInfo* BSNavmesh_QNavmeshInfo(const BSNavmesh* apMesh);
BSPathingLocation* BSPathingLocation_ctor_NiPoint3_BSNavmeshInfo(BSPathingLocation* apThis, const NiPoint3& arPoint, const BSNavmeshInfo* apMeshInfo);
BSPathingLocation* BSPathingLocation_ctor_NiPoint3(BSPathingLocation* apThis, const NiPoint3& arPoint, const BSPathingLocation& arOther);
void BSPathingLocation_dtor(BSPathingLocation* apThis);
bool BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(const BSPathingLocation* apThis, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>& arMesh, unsigned short& arTriangle);

struct LocalPathingLocation : public BSPathingLocation
{
    LocalPathingLocation(const NiPoint3& arPoint, const BSNavmeshInfo* apMeshInfo)
    {
        BSPathingLocation_ctor_NiPoint3_BSNavmeshInfo(this, arPoint, apMeshInfo);
    }
    LocalPathingLocation(const NiPoint3& arPoint, const BSPathingLocation& arOther)
    {
        BSPathingLocation_ctor_NiPoint3(this, arPoint, arOther);
    }
    ~LocalPathingLocation()
    {
        BSPathingLocation_dtor(this);
    }
};




// src: PC_PDB_2019
class BSNavmeshSearch
{
public:
    virtual ~BSNavmeshSearch();
    char pad08[0x1b0];
};

// src: PC_PDB_2019
class NavMeshSearchSLPoint : public BSNavmeshSearch
{
public:
    NiPoint3 GoalLocation;
    NiPoint3 RightUnitVector;
    NiPoint3 TestStartPoint;
    const PathingRequestSafeStraightLine& rCurrentRequest;
    const BSScrapArray<BSFastNavmeshEdgeHandle>& rBadNodes;
    const BSScrapArray<const BSNavmeshInfo*>& rHighLevelSolution;
    float fMinValidRadius;
    float fMaxValidRadius;

    bool CheckPointOnGoalCircle(const NiPoint3& aCheck, const NiPoint3& aTarget, BSNavmesh* apMesh, NiPoint3& aOutValidPoint);
};

static inline float UnitizePoint2(NiPoint2& arVec)
{
    float fLength = sqrtf(arVec.SqrLength());
    if (fLength > 1e-6f)
    {
        float fRecip = 1.0f / fLength;
        arVec.x *= fRecip;
        arVec.y *= fRecip;
        return fLength;
    }
    arVec.x = 0.0f;
    arVec.y = 0.0f;
    return 0.0f;
}

bool NavMeshSearchSLPoint::CheckPointOnGoalCircle(const NiPoint3& aCheck, const NiPoint3& aTarget, BSNavmesh* apMesh, NiPoint3& aOutValidPoint)
{
    NiPoint3 targetToCheckVec = aCheck;
    targetToCheckVec -= aTarget;
    targetToCheckVec.z = 0.0f;
    float fVectorLen = targetToCheckVec.Length();
    if (fVectorLen < 1e-4f)
    {
        targetToCheckVec = aCheck;
        targetToCheckVec.x += 10.0f;
        targetToCheckVec -= aTarget;
        fVectorLen = targetToCheckVec.Length();
    }

    float fScale = fMaxValidRadius / fVectorLen;
    float fTestStartDistanceScale = (fMaxValidRadius + rCurrentRequest.ActorAttributes.fRadius) / fVectorLen;

    NiPoint3 validPoint = targetToCheckVec * fScale;
    TestStartPoint = targetToCheckVec * fTestStartDistanceScale;
    NiPoint3 testEndPoint = aTarget;
    validPoint += aTarget;
    TestStartPoint += aTarget;

    RightUnitVector = targetToCheckVec.UnitCross(NiPoint3::UNIT_Z);
    NiPoint3 rightVec = RightUnitVector * rCurrentRequest.ActorAttributes.fRadius;

    LocalPathingLocation startLocation(TestStartPoint, BSNavmesh_QNavmeshInfo(apMesh));
    LocalPathingLocation endLocation(testEndPoint, rCurrentRequest.Goal.Location);
    if (!BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->CheckLineOfSight(startLocation, endLocation, 0, 0))
    {
        return false;
    }

    LocalPathingLocation startLeft(TestStartPoint - rightVec, startLocation);
    LocalPathingLocation goalLeft(testEndPoint - rightVec, endLocation);
    if (!BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->CheckLineOfSight(startLeft, goalLeft, 0, 0))
    {
        return false;
    }

    LocalPathingLocation startRight(TestStartPoint + rightVec, startLocation);
    LocalPathingLocation goalRight(testEndPoint + rightVec, endLocation);
    if (!BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->CheckLineOfSight(startRight, goalRight, 0, 0))
    {
        return false;
    }

    LocalPathingLocation validLocation(validPoint, startLocation);
    BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> spmesh;
    unsigned short ifoundTri;
    if (!BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(&validLocation, spmesh, ifoundTri))
    {
        return false;
    }

    float fzdiff;
    spmesh.pPtr->IsPointInsideTriangle(ifoundTri, validPoint, fzdiff);

    if (fzdiff < 0.0f && (testEndPoint.z - TestStartPoint.z) > 0.0f)
    {
        NiPoint3 diff = aTarget;
        diff -= validPoint;
        float fDiffLen = diff.Length();
        float fDesiredDist = (fDiffLen - rCurrentRequest.Goal.fGoalRadius) - rCurrentRequest.ActorAttributes.fRadius;
        diff *= (fDesiredDist / fDiffLen);
        NiPoint3 adjustedTarget = validPoint + diff;
        NiPoint2 xyTranslate(diff.x, diff.y);
        float fXYLen = UnitizePoint2(xyTranslate);
        float fRSqr = fDesiredDist * fDesiredDist;
        float fZDiffAdj = adjustedTarget.z - (validPoint.z + fzdiff);
        float fZDiffSqr = fZDiffAdj * fZDiffAdj;
        if (fZDiffSqr > fRSqr)
        {
            return false;
        }
        float fNewXY = sqrtf(fRSqr - fZDiffSqr);
        if (fNewXY >= fXYLen)
        {
            return false;
        }
        float fStep = fXYLen - fNewXY;
        validPoint.x += xyTranslate.x * fStep;
        validPoint.y += xyTranslate.y * fStep;
    }

    validPoint.z += fzdiff;
    aOutValidPoint = validPoint;
    return true;
}
}   // namespace ns_NavMeshSearchSLPoint_CheckPointOnGoalCircle
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
