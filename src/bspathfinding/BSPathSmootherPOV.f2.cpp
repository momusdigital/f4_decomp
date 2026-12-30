// Functions of bspathfinding/BSPathSmootherPOV in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <math.h>
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "NiPoint2.h"
#include "shared/AngleSinCos.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/AStarSearchBase.h"
#include "shared/BSPathingRequest.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/Sphere.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/IPathSmootherRayCast.h"
#include "types/ISmoothingRayValidator.h"
#include "types/IPathingNodeGenerator.h"
#include "types/IPathSmootherTracker.h"
#include "types/BSFastNavmeshEdgeLocation.h"

// @f4 0x1424cca70  bspathfinding/BSPathSmootherPOV.cpp:114
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BSPathSmootherPOVSearch_SmoothPath {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
  BSTArray(unsigned count) {
    InitialReserve(BSTArrayAllocatorFunctor<Alloc>(this), count, sizeof(T));
  }
  ~BSTArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  void Reserve(unsigned count) {
    SetAllocSize(BSTArrayAllocatorFunctor<Alloc>(this), capacity, count,
                 sizeof(T));
  }
};
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  BSScrapArray(unsigned count) : BSTArray<T, BSScrapArrayAllocator>(count) {}
};
class BSNavmesh;
struct BSFastNavmeshTriHandle {
  BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  BSFastNavmeshTriHandle &operator=(const BSFastNavmeshTriHandle &h) {
    pNavMesh = h.pNavMesh;
    usTriangle = h.usTriangle;
    return *this;
  }
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
};
struct BSPathSmootherPOV;
struct BSPathSmootherPOVNode {
  const BSPathSmootherPOV *pPOV;
  int eSide;
};
struct BSPathSmootherPOVLink {
  AngleSinCos ExitAngle, EntryAngle;
  BSFastNavmeshEdgeLocation ExitLocation, EntryLocation;
};
class BSPathingAvoidNodeArray {
public:
  char referenceState[0x10];
  unsigned uiSize;
};
class BSPathingRequest {
public:
  char requestData[0x98];
  BSPathingAvoidNodeArray *spAvoidNodeArray;
};
enum CREATE_ASTARNODE_RESULT { created, found, failed };
template <class N, class L> class AStarNode {
public:
  float fCost, fHeuristic;
};
template <class N, class L> struct CopyConstructNodeHelper {
  void *pPool;
  const N *pNode;
};
template <class N, class L> class AStarQueue {
public:
  void AddNode(AStarNode<N, L> *);
};
namespace BSPathManagerUtils {
bool QIsTaskletThread();
}
template <class N, class L, int K> class AStarSearch {
public:
  char searchState[16], NodePool[0x58];
  AStarQueue<N, L> Queue;
  char queueState[0x110 - 0x69];
  AStarNode<N, L> *pBestNode, *pCurrentNode, *pStartNode;
  char nodeState[0x1a8 - 0x128];
  bool bIsTaskletThread;

private:
  template <class H>
  CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64, float,
                                               const H &, AStarNode<N, L> *&);

public:
  AStarNode<N, L> *BuildNodePath();
  template <class A>
  void GetPathToNode(const AStarNode<N, L> *, BSTArray<N, A> &,
                     BSTArray<L, A> &);
  AStarNode<N, L> *MakeStartNode(const N &node, float heuristic) {
    CopyConstructNodeHelper<N, L> helper = {NodePool, &node};
    AStarNode<N, L> *stored = 0;

    switch (GetOrCreateAStarNode(reinterpret_cast<unsigned __int64>(node.pPOV),
                                 0.0f, helper, stored)) {
    case created:
      stored->fHeuristic = heuristic;
      Queue.AddNode(stored);
    case found:
      return stored;
    case failed:
      return 0;
    }
    return 0;
  }
  void AddStartNode(const N &node, float heuristic) {
    AStarNode<N, L> *start = MakeStartNode(node, heuristic);
    if (!pStartNode)
      pStartNode = start;
  }
};
class BSPathSmootherPOVSearch
    : public AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12> {
public:
  bool SmoothPath(const BSFastNavmeshTriLocation &,
                  const BSFastNavmeshTriLocation &) throw();

private:
  BSPathingRequest &rRequest;
  BSFastNavmeshTriLocation StartTriLocation, GoalTriLocation;
  void *rPreferredRayCast, *rRayValidator, *rNodeGenerator;
  const BSScrapArray<BSFastNavmeshTriLocation> &rTriangles;
  const BSScrapArray<BSFastNavmeshEdgeHandle> &rEdges;
  BSScrapArray<BSFastNavmeshEdgeHandle> &rBadNodes;
  BSScrapArray<BSPathSmootherPOV *> LeftPOVs, RightPOVs, AvoidNodePOVs,
      StartEdgeHelperPOVs, GoalEdgeHelperPOVs, AvoidNodeHelpers;
  BSPathSmootherPOV *pStartPov;
  void AddStartPOV();
  void AddPOVsFromTrianglePath();
  void AddGoalPOV();
  void AddPOVsFromAvoidNodes();
  void AddPOVsFromStaticAvoidNodes();
  void AddGoalPOVsForGoalsOnNavMeshEdge();
  bool AddIntersectingPOVsAsBadNodes();
  void ClearPOVList();
  void CreatePathingNodes(const BSScrapArray<BSPathSmootherPOVNode> &,
                          const BSScrapArray<BSPathSmootherPOVLink> &);
};
// src: PC_PDB_2019 0x1424cca70
bool BSPathSmootherPOVSearch::SmoothPath(
    const BSFastNavmeshTriLocation &arStartTriLocation,
    const BSFastNavmeshTriLocation &arGoalTriLocation) throw() {
  StartTriLocation = arStartTriLocation;
  GoalTriLocation = arGoalTriLocation;
  LeftPOVs.Reserve(rEdges.size);
  RightPOVs.Reserve(rEdges.size);
  AvoidNodePOVs.Reserve(
      rRequest.spAvoidNodeArray ? 2 * rRequest.spAvoidNodeArray->uiSize : 0);
  StartEdgeHelperPOVs.Reserve(2);
  GoalEdgeHelperPOVs.Reserve(2);
  AddStartPOV();
  AddPOVsFromTrianglePath();
  AddGoalPOV();
  AddPOVsFromAvoidNodes();
  AddPOVsFromStaticAvoidNodes();
  AddGoalPOVsForGoalsOnNavMeshEdge();
  BSPathSmootherPOVNode startNode = {pStartPov, 0};
  NiPoint3 delta = GoalTriLocation.Location - StartTriLocation.Location;
  AddStartNode(startNode, sqrtf(delta.x * delta.x + delta.y * delta.y +
                                delta.z * delta.z));
  BSScrapArray<BSPathSmootherPOVNode> Nodes(rEdges.size);
  BSScrapArray<BSPathSmootherPOVLink> Links(rEdges.size);
  bIsTaskletThread = BSPathManagerUtils::QIsTaskletThread();
  AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *end =
      BuildNodePath();
  bool success;
  if (end)
    success = true;
  else {
    end = pBestNode;
    success = false;
  }
  if (end && !pCurrentNode)
    GetPathToNode(end, Nodes, Links);
  if (!success)
    AddIntersectingPOVsAsBadNodes();
  if (Nodes.size >= 2)
    CreatePathingNodes(Nodes, Links);
  ClearPOVList();
  return success;
}
}   // namespace ns_BSPathSmootherPOVSearch_SmoothPath
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1424cffd0  bspathfinding/BSPathSmootherPOV.cpp:1311
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPathSmootherPOVSearch_CheckSegmentAgainstAvoidNodes {
// src: PC_PDB_2019 0x1424cffd0
// The PDB gives the types, members, parameters and the local names seg, delta,
// result, point1Angle and point2Angle. The PDB's sphere is a temporary here.
// Other local names, enum labels, SetDirection and the distance helper names are ours.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern const float TWOPI_BSPathSmootherPOV;  // Two pi
extern const float real_3f800000;
extern const float real_41200000;  // Q14: read the shared 10.0f arc threshold.
extern const float fSmallVectorSqrLengthS_BSPathSmootherPOV;  // Squared direction tolerance

struct AngleSinCos
{
    // Q14: copy the angle members individually.
    AngleSinCos() {}
    AngleSinCos(const AngleSinCos& arSinCos) : fCos(arSinCos.fCos), fSin(arSinCos.fSin) {}
    AngleSinCos& operator=(const AngleSinCos& arSinCos)
    {
        fCos = arSinCos.fCos;
        fSin = arSinCos.fSin;
        return *this;
    }

    // Q14: form the cosine and sine of this minus the other angle directly.
    AngleSinCos operator-(const AngleSinCos& arOther) const
    {
        AngleSinCos kDiff;
        kDiff.fCos = arOther.fCos * fCos + arOther.fSin * fSin;
        kDiff.fSin = arOther.fCos * fSin - arOther.fSin * fCos;
        return kDiff;
    }

    // Q14: take a temporary by value for each single crossing.
    void SetDirection(NiPoint3 dir, float fUnit)
    {
        if (dir.SqrXYLength() > fSmallVectorSqrLengthS_BSPathSmootherPOV)
        {
            dir.Unitize();
            fCos = dir.x;
            fSin = dir.y;
        }
        else
        {
            fCos = fUnit;
            fSin = 0.0f;
        }
    }

    float fCos;
    float fSin;
};


struct Segment
{
    NiPoint3 Start;
    NiPoint3 End;
    Segment(const NiPoint3& a, const NiPoint3& b) : Start(a), End(b) {}
};




struct BSPathSmootherPOV
{
    enum POV_TYPE
    {
        POV_TYPE_0,
        POV_TYPE_1,
        POV_TYPE_2,
        POV_TYPE_3,
        POV_TYPE_4,
        POV_TYPE_5,
        POV_TYPE_6,
        POV_TYPE_7,
        POV_TYPE_8,
        POV_TYPE_9
    };

    POV_TYPE eType;
    Sphere SphereData;
    BSFastNavmeshEdgeHandle EdgeHandle;
    float fCostFactor;
    BSPathSmootherPOV* pAvoidNode;
};

class BSNavmeshMath
{
public:
    // Enum values named here by the cases that consume them.
    enum CIRCLE_SEGMENT_INTERSECTION { NoContact, StartInside, EndInside, Tangent, TwoHits, BothInside };
    enum CIRCLE_SEGMENT_INTERSECTION_TYPE { Unclassified, Interior, Endpoint };

    struct CSIResult
    {
        CIRCLE_SEGMENT_INTERSECTION_TYPE eType;
        AngleSinCos CircleParam;
        float fSegmentParam;
    };

    struct CSIResults
    {
        CIRCLE_SEGMENT_INTERSECTION eType;
        CSIResult Results[2];
    };

    static bool DoCircleAndSegmentIntersect(const NiPoint3& arCenter, float afRadius,
                                            const NiPoint3& arStart, const NiPoint3& arEnd);
    static bool CircleSegmentIntersection(const Sphere& arSphere, const Segment& arSegment, CSIResults& arResults);
};

// Q14: square the coordinate differences separately for the containment tests.
inline float SqrDistance(const NiPoint3& arA, const NiPoint3& arB)
{
    float fX = arA.x - arB.x;
    float fY = arA.y - arB.y;
    float fZ = arA.z - arB.z;
    return fX * fX + fY * fY + fZ * fZ;
}

// Q14: take the length of the vector difference for the path lengths.
inline float Distance(const NiPoint3& arA, const NiPoint3& arB)
{
    return (arA - arB).Length();
}

// Direction names inferred from the two angle calculations.
enum ANGLE_DIRECTION { Counterclockwise, Clockwise };

struct AngleSinCosArc
{
    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;

    AngleSinCosArc(const AngleSinCos& arStart, const AngleSinCos& arEnd, ANGLE_DIRECTION aeDir)
        : Start(arStart), End(arEnd), Dir(aeDir) {}

    // Q14: compute the signed angle inside each arc before applying its direction.
    float GetAngleLength() const
    {
        AngleSinCos diff = End - Start;
        float fAngle = atan2f(diff.fSin, diff.fCos);
        if (Dir == Counterclockwise)
        {
            if (fAngle < 0.0f)
                fAngle += TWOPI_BSPathSmootherPOV;
        }
        else if (fAngle < 0.0f)
            fAngle = -fAngle;
        else
            fAngle = TWOPI_BSPathSmootherPOV - fAngle;
        return fAngle;
    }

    float GetLength(float afRadius) const
    {
        return GetAngleLength() * afRadius;
    }
};


struct POVSearchState : AStarSearchBase
{
    virtual ~POVSearchState();  // src: PC_PDB_2019 0x1424d3bb0
    struct Node;
    struct NodeHeapLayout
    {
        struct ArenaLayout
        {
            struct Page;
            Page* pHead;
            Page** ppTail;
            Page* pCurr;
            Page* pAvail;
            char* pCurrAddPos;
            char* pCurrHeadPos;
            uint32_t Size;
        } Arena;
    } NodeHeap;

    struct NodeMapLayout
    {
        // The empty traits base precedes the tree policy at offset 8.
        struct TraitsLayout {} Traits;
        struct PolicyLayout
        {
            struct TreeNode;
            uint32_t uiActiveEntry;
            uint32_t uiAllocatedSize;
            TreeNode* pRoot;
            TreeNode* pAvailNodes;
        } Policy;
    } AStarNodeMap;

    struct QueueLayout
    {
        float fMaxFitness;
        Node* Buckets[20];
    } SearchQueue;

    Node* pBestNodeSoFar;
    Node* pLastSearchedNode;
    Node* pStartAStarNode;
    struct TimerLayout
    {
        int64_t iStartTime;
        int64_t iTargetTime;
    } SearchTimer;

    // Local models the twelve inline node pointers of the small array.
    struct NodeArrayLayout
    {
        struct
        {
            unsigned uiAllocSize : 31;
            unsigned uiUsingInternalBuffer : 1;
            union
            {
                Node** pHeap;
                Node* Local[12];
            } Buffer;
        } ExtendedBuffer;
        unsigned size;
    } ConnectedNodes;
    bool bIsRunningInTasklet;
};


class BSPathSmootherPOVSearch : public POVSearchState
{
private:
    bool CheckSegmentAgainstAvoidNodes(const BSPathSmootherPOV& arPrevPOV, const BSPathSmootherPOV& arNextPOV,
                                       const NiPoint3& arStart, const NiPoint3& arGoal, float& arfRetCost);

    BSPathingRequest& rRequest;
    BSFastNavmeshTriLocation StartTriLocation;
    BSFastNavmeshTriLocation GoalTriLocation;
    IPathSmootherRayCast& rPreferredRayCast;
    ISmoothingRayValidator& rRayValidator;
    IPathingNodeGenerator& rNodeGenerator;
    const BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>& rTriangles;
    const BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>& rEdges;
    BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>& rBadNodes;
    BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator> LeftPOVs;
    BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator> RightPOVs;
    BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator> AvoidNodePOVs;
    BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator> StartEdgeHelperPOVs;
    BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator> GoalEdgeHelperPOVs;
    BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator> AvoidNodeHelpers;
    BSPathSmootherPOV* pStartPov;
    BSPathSmootherPOV* pGoalPov;
    IPathSmootherTracker* pTracker;
};

static_assert(sizeof(POVSearchState) == 432, "POV search base layout");
static_assert(sizeof(BSPathSmootherPOVSearch) == 768, "POV search layout");
static_assert(sizeof(BSPathSmootherPOV) == 64, "POV layout");
static_assert(sizeof(BSNavmeshMath::CSIResults) == 36, "Intersection results layout");

// src: PC_PDB_2019 0x1424cffd0
bool BSPathSmootherPOVSearch::CheckSegmentAgainstAvoidNodes(const BSPathSmootherPOV& arPrevPOV,
                                                            const BSPathSmootherPOV& arNextPOV, const NiPoint3& arStart,
                                                            const NiPoint3& arGoal, float& arfRetCost)
{
    bool bValid = true;
    // Q14: construct the delta from the vector difference before clearing the cost.
    NiPoint3 delta = arGoal - arStart;
    arfRetCost = 0.0f;

    Segment seg(arStart, arGoal);

    // Q14: keep the angle pair in the outer scope across node visits.
    AngleSinCos point1Angle;
    AngleSinCos point2Angle;

    // Q14: group the squared terms and sum Y before X.
    if ((delta.y * delta.y + delta.x * delta.x) >= 0.1f)
    {
        for (uint32_t i = 0; i < AvoidNodePOVs.size && bValid; ++i)
        {
            BSPathSmootherPOV* pAvoidNode = static_cast<BSPathSmootherPOV**>(AvoidNodePOVs.QBuffer())[i];
            if (!pAvoidNode || pAvoidNode == &arPrevPOV || pAvoidNode == &arNextPOV)
                continue;
            if (!BSNavmeshMath::DoCircleAndSegmentIntersect(
                    pAvoidNode->SphereData.Center, pAvoidNode->SphereData.fRadius, arStart, arGoal))
                continue;
            bValid = pAvoidNode->eType != BSPathSmootherPOV::POV_TYPE_5 ||
                     (arPrevPOV.eType == BSPathSmootherPOV::POV_TYPE_2 && arNextPOV.eType == BSPathSmootherPOV::POV_TYPE_8) ||
                     (arNextPOV.eType == BSPathSmootherPOV::POV_TYPE_3 && arPrevPOV.eType == BSPathSmootherPOV::POV_TYPE_9) ||
                     (arPrevPOV.eType == BSPathSmootherPOV::POV_TYPE_8 && arPrevPOV.pAvoidNode == &arNextPOV) ||
                     (arNextPOV.eType == BSPathSmootherPOV::POV_TYPE_9 && arNextPOV.pAvoidNode == &arPrevPOV);
            if (!bValid)
                continue;

            BSNavmeshMath::CSIResults result;
            // Q14: pass a temporary sphere so the center loads can overlap the copy.
            BSNavmeshMath::CircleSegmentIntersection(Sphere(pAvoidNode->SphereData), seg, result);

            // Q14: initialize the two arc points before the segment points.
            NiPoint3 arcPoint1 = NiPoint3::ZERO;
            NiPoint3 arcPoint2 = NiPoint3::ZERO;
            NiPoint3 segPoint1 = NiPoint3::ZERO;
            NiPoint3 segPoint2 = NiPoint3::ZERO;

            // Q14: share the unit constant across the direction fallbacks and arc floor.
            const float fUnit = real_3f800000;
            switch (result.eType)
            {
            case BSNavmeshMath::NoContact:
            case BSNavmeshMath::Tangent:
                continue;
            case BSNavmeshMath::BothInside:
            {
                // Q14: bind one temporary for both directions. Subtract the first center in place.
                NiPoint3&& dir = NiPoint3(arStart.x, arStart.y, 0.0f);
                dir.x -= pAvoidNode->SphereData.Center.x;
                dir.y -= pAvoidNode->SphereData.Center.y;
                if (dir.SqrXYLength() > fSmallVectorSqrLengthS_BSPathSmootherPOV)
                {
                    dir.Unitize();
                    point1Angle.fCos = dir.x;
                    point1Angle.fSin = dir.y;
                }
                else
                {
                    point1Angle.fCos = fUnit;
                    point1Angle.fSin = 0.0f;
                }

                // Q14: cache the radius for the first projection.
                const float radius = pAvoidNode->SphereData.fRadius;
                arcPoint1 = NiPoint3(pAvoidNode->SphereData.Center.x + radius * point1Angle.fCos,
                                     pAvoidNode->SphereData.Center.y + radius * point1Angle.fSin,
                                     pAvoidNode->SphereData.Center.z);

                // Q14: form the goal direction before copying the start endpoint.
                dir = NiPoint3(arGoal.x - pAvoidNode->SphereData.Center.x, arGoal.y - pAvoidNode->SphereData.Center.y, 0.0f);
                segPoint1 = arStart;
                if (dir.SqrXYLength() > fSmallVectorSqrLengthS_BSPathSmootherPOV)
                {
                    dir.Unitize();
                    point2Angle.fCos = dir.x;
                    point2Angle.fSin = dir.y;
                }
                else
                {
                    point2Angle.fCos = fUnit;
                    point2Angle.fSin = 0.0f;
                }
                arcPoint2 = NiPoint3(pAvoidNode->SphereData.Center.x + pAvoidNode->SphereData.fRadius * point2Angle.fCos,
                                     pAvoidNode->SphereData.Center.y + pAvoidNode->SphereData.fRadius * point2Angle.fSin,
                                     pAvoidNode->SphereData.Center.z);
                segPoint2 = arGoal;
                break;
            }
            case BSNavmeshMath::TwoHits:
                // Q14: scale both hits in place, adding the start after each scale.
                // Q14: copy the angles and segment points after both interpolations.
                arcPoint1 = delta;
                arcPoint1 *= result.Results[0].fSegmentParam;
                arcPoint1 += arStart;
                arcPoint2 = delta;
                arcPoint2 *= result.Results[1].fSegmentParam;
                arcPoint2 += arStart;
                point1Angle = result.Results[0].CircleParam;
                point2Angle = result.Results[1].CircleParam;
                segPoint1 = arcPoint1;
                segPoint2 = arcPoint2;
                break;
            case BSNavmeshMath::StartInside:
            {
                point1Angle.SetDirection(
                    NiPoint3(arStart.x - pAvoidNode->SphereData.Center.x,
                             arStart.y - pAvoidNode->SphereData.Center.y, 0.0f), fUnit);
                point2Angle = result.Results[0].CircleParam;
                arcPoint1 = NiPoint3(pAvoidNode->SphereData.Center.x + pAvoidNode->SphereData.fRadius * point1Angle.fCos,
                                     pAvoidNode->SphereData.Center.y + pAvoidNode->SphereData.fRadius * point1Angle.fSin,
                                     pAvoidNode->SphereData.Center.z);
                segPoint1 = arStart;
                // Q14: scale and translate the exit after the start projection.
                arcPoint2 = delta;
                arcPoint2 *= result.Results[0].fSegmentParam;
                arcPoint2 += arStart;
                segPoint2 = arcPoint2;
                break;
            }
            case BSNavmeshMath::EndInside:
            {
                point1Angle = result.Results[0].CircleParam;
                point2Angle.SetDirection(
                    NiPoint3(arGoal.x - pAvoidNode->SphereData.Center.x,
                             arGoal.y - pAvoidNode->SphereData.Center.y, 0.0f), fUnit);
                // Q14: interpolate by component and copy endpoints after both projections.
                arcPoint1.x = arStart.x + delta.x * result.Results[0].fSegmentParam;
                arcPoint1.y = arStart.y + delta.y * result.Results[0].fSegmentParam;
                arcPoint1.z = arStart.z + delta.z * result.Results[0].fSegmentParam;
                arcPoint2 = NiPoint3(pAvoidNode->SphereData.Center.x + pAvoidNode->SphereData.fRadius * point2Angle.fCos,
                                     pAvoidNode->SphereData.Center.y + pAvoidNode->SphereData.fRadius * point2Angle.fSin,
                                     pAvoidNode->SphereData.Center.z);
                segPoint1 = arcPoint1;
                segPoint2 = arGoal;
                break;
            }
            }

            float fRadius = pAvoidNode->SphereData.fRadius;
            float fCCWArc = AngleSinCosArc(point1Angle, point2Angle, Counterclockwise).GetLength(fRadius);
            float fCWArc = AngleSinCosArc(point1Angle, point2Angle, Clockwise).GetLength(fRadius);

            float fArc = fCCWArc < fCWArc ? fCCWArc : fCWArc;
            if (fCCWArc > real_41200000 && fCWArc > real_41200000 &&
                !(arPrevPOV.eType == BSPathSmootherPOV::POV_TYPE_2 && arNextPOV.eType == BSPathSmootherPOV::POV_TYPE_5))
                fArc = fCCWArc > fCWArc ? fCCWArc : fCWArc;
            if (fArc < fUnit)
                fArc = fUnit;

            float fRadiusSqr = fRadius * fRadius;
            bool bPrevInside = arPrevPOV.eType == BSPathSmootherPOV::POV_TYPE_5 &&
                               SqrDistance(arPrevPOV.SphereData.Center, pAvoidNode->SphereData.Center) < fRadiusSqr;
            bool bNextInside = arNextPOV.eType == BSPathSmootherPOV::POV_TYPE_5 &&
                               SqrDistance(arNextPOV.SphereData.Center, pAvoidNode->SphereData.Center) < fRadiusSqr;
            // Q14: measure the chord from the first segment point to the second.
            float fSegmentLength = Distance(segPoint2, segPoint1);
            float fPrevLength = bPrevInside ? 0.0f : Distance(segPoint1, arcPoint1);
            float fNextLength = bNextInside ? 0.0f : Distance(segPoint2, arcPoint2);

            if (bPrevInside != bNextInside)
                fArc *= 0.5f;
            else if (bPrevInside && bNextInside)
                fArc = 0.0f;

            float fCost = (fPrevLength + fArc + fNextLength) * pAvoidNode->fCostFactor - fSegmentLength;
            if (fCost > 0.0f)
                arfRetCost += fCost;
        }
    }
    return bValid;
}
}   // namespace ns_BSPathSmootherPOVSearch_CheckSegmentAgainstAvoidNodes
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424d0a60  bspathfinding/BSPathSmootherPOV.cpp:576
// The quadrant a direction points into, counted counter-clockwise from the positive x axis.
inline int GetQuadrant(const NiPoint2& direction)
{
    int quadrant = 0;
    if (direction.y < 0.0f)
        quadrant = 3;
    if (direction.x < 0.0f)
        quadrant ^= 1;
    return quadrant;
}

// Within a quadrant y alone orders unit directions: it rises with the angle on the right side and falls on the left.
inline bool HasSmallerAngle(const NiPoint2& left, const NiPoint2& right)
{
    int leftQuadrant = GetQuadrant(left);
    int rightQuadrant = GetQuadrant(right);
    if (leftQuadrant < rightQuadrant)
        return true;
    if (leftQuadrant == rightQuadrant)
    {
        if ((leftQuadrant == 0 || leftQuadrant == 3) && left.y < right.y)
            return true;
        if ((leftQuadrant == 1 || leftQuadrant == 2) && left.y > right.y)
            return true;
    }
    return false;
}

inline bool HasLargerAngle(const NiPoint2& left, const NiPoint2& right)
{
    int leftQuadrant = GetQuadrant(left);
    int rightQuadrant = GetQuadrant(right);
    if (leftQuadrant > rightQuadrant)
        return true;
    if (leftQuadrant == rightQuadrant)
    {
        if ((leftQuadrant == 0 || leftQuadrant == 3) && left.y > right.y)
            return true;
        if ((leftQuadrant == 1 || leftQuadrant == 2) && left.y < right.y)
            return true;
    }
    return false;
}

// Sort order for unit directions: the largest angle first.
// src: reasoned name (a comparison by angle that returns 1, -1 or 0, next to FindBestExitAngle)
int CompareDirectionsByAngle(const NiPoint2& left, const NiPoint2& right)
{
    int result = 0;
    if (HasSmallerAngle(left, right))
        result = 1;
    else if (HasLargerAngle(left, right))
        result = -1;
    return result;
}

// @f4 0x1424d4c30  bspathfinding/astarsearch.h:521
namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_BuildPathStep {
struct Node {
    float f00;
    float f04;
    uint8_t pad08[0x78];
    Node* parent;
    Node** prev;
    Node* next;
};

struct SmallArray {
    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        Node** heapData;
        Node* inlineData[12];
    };
    uint32_t size;

    Node** Data() {
        return (capacityFlags & 0x80000000u) ? inlineData : heapData;
    }
    void Clear() {
        if (Data()) {
            size = 0;
        }
    }
};

struct SearchCtx {
    virtual void V0() = 0;
    virtual void GetNeighbors(Node* n, SmallArray* out) = 0;
    virtual bool IsGoal(Node* n) = 0;

    uint8_t pad08[0x60];
    uint8_t bucketState68[8];
    Node* buckets[20];
    Node* bestNode;
    Node* curNode;
    uint8_t pad120[0x18];
    SmallArray arr;

    bool AdvanceSearch();
};

extern "C" void AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_AddNode(void* ctx, Node* n);

// Advances one search step over neighbors and selects the next open node.
// src: reasoned name
bool SearchCtx::AdvanceSearch() {
    if (IsGoal(curNode)) {
        bestNode = curNode;
        curNode = 0;
        return true;
    }
    arr.Clear();
    GetNeighbors(curNode, &arr);
    for (uint32_t i = 0; i < arr.size; ++i) {
        Node* n = arr.Data()[i];
        float f0 = n->f00;
        float f1 = n->f04;
        if (n->prev) {
            *n->prev = n->next;
        }
        if (n->next) {
            n->next->prev = n->prev;
        }
        n->prev = 0;
        n->next = 0;
        Node* cur = curNode;
        if (cur->f00 > f0) {
            n->f00 = cur->f00;
        }
        cur = curNode;
        if (cur->parent == n) {
            curNode = 0;
            break;
        }
        n->parent = cur;
        AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_AddNode(bucketState68, n);
        if (f1 < bestNode->f04) {
            bestNode = n;
        }
    }
    Node* next = 0;
    uint32_t i = 0;
    Node** b = buckets;
    for (; i < 20; ++i, ++b) {
        if (*b) {
            next = *b;
            if (next->next) {
                next->next->prev = b;
                *b = (*b)->next;
            } else {
                *b = 0;
            }
            next->prev = 0;
            next->next = 0;
            break;
        }
    }
    curNode = next;
    return false;
}
}   // namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_BuildPathStep

// @f4 0x1424d5350  bspathfinding/AngleSinCos.h:454
namespace ns_AngleSinCosArc_GetAngleLength {
// AngleSinCosArc::GetAngleLength: the angle swept from Start to End going in Dir, in radians (0 to 2 pi).

// src: PC_PDB_2019 (layout)
struct AngleSinCos
{
    float fCos;     // 00
    float fSin;     // 04

    float GetAngle() const { return atan2f(fSin, fCos); }
    AngleSinCos operator-(const AngleSinCos& arOther) const
    {
        AngleSinCos kResult;
        kResult.fCos = fCos * arOther.fCos + fSin * arOther.fSin;
        kResult.fSin = fSin * arOther.fCos - fCos * arOther.fSin;
        return kResult;
    }
};

// src: PC_PDB_2019 (layout)
enum ANGLE_DIRECTION
{
    ANGLE_DIRECTION_INCREASING = 0,
    ANGLE_DIRECTION_DECREASING = 1
};

// src: PC_PDB_2019 (layout)
struct AngleSinCosArc
{
    AngleSinCos Start;          // 00
    AngleSinCos End;            // 08
    ANGLE_DIRECTION Dir;        // 10

    float GetAngleLength() const;
};

extern float TWOPI_BSPathSmootherPOV;     // 2 pi, a writable global

// src: PC_PDB_2019 0x1424d5350
float AngleSinCosArc::GetAngleLength() const
{
    const float fAngle = (End - Start).GetAngle();
    float fResult;
    if (Dir == ANGLE_DIRECTION_INCREASING)
        fResult = fAngle >= 0.0f ? fAngle : TWOPI_BSPathSmootherPOV + fAngle;
    else
        fResult = fAngle < 0.0f ? -fAngle : TWOPI_BSPathSmootherPOV - fAngle;
    return fResult;
}
}   // namespace ns_AngleSinCosArc_GetAngleLength

// @f4 0x1424d5590  bspathfinding/AngleSinCos.h:487
namespace ns_AngleSinCosArc_GetMidAngle {
enum ANGLE_DIRECTION
{
    AD_NONE = -1,
    AD_CCW = 0,
    AD_CW = 1,
    AD_COUNT = 2
};


struct AngleSinCosArc
{
    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;

    void GetMidAngle(AngleSinCos& arOutMidAngle) const;
};

extern float AngleSinCos_AngleSinCosPI;
extern float AngleSinCos_AngleSinCosPI_fSin;

void AngleSinCosArc::GetMidAngle(AngleSinCos& arOutMidAngle) const
{
    arOutMidAngle.fCos = End.fCos;
    arOutMidAngle.fSin = End.fSin;
    float fCos = arOutMidAngle.fCos;
    float fSin = arOutMidAngle.fSin;
    arOutMidAngle.fCos = fCos * Start.fCos + fSin * Start.fSin;
    arOutMidAngle.fSin = fSin * Start.fCos - fCos * Start.fSin;

    int iQuadrant = 0;
    if (arOutMidAngle.fSin < 0.0f)
    {
        iQuadrant = 3;
    }
    if (arOutMidAngle.fCos < 0.0f)
    {
        iQuadrant ^= 1;
    }

    bool bFlip = (iQuadrant >= 2) == (Dir == AD_CCW);
    arOutMidAngle.DivideBy2();
    if (bFlip)
    {
        float fOldCos = arOutMidAngle.fCos;
        float fOldSin = arOutMidAngle.fSin;
        arOutMidAngle.fCos = AngleSinCos_AngleSinCosPI * fOldCos - AngleSinCos_AngleSinCosPI_fSin * fOldSin;
        arOutMidAngle.fSin = AngleSinCos_AngleSinCosPI * fOldSin + AngleSinCos_AngleSinCosPI_fSin * fOldCos;
    }

    float fMidCos = arOutMidAngle.fCos;
    float fMidSin = arOutMidAngle.fSin;
    arOutMidAngle.fCos = fMidCos * Start.fCos - fMidSin * Start.fSin;
    arOutMidAngle.fSin = fMidCos * Start.fSin + fMidSin * Start.fCos;
}
}   // namespace ns_AngleSinCosArc_GetMidAngle
