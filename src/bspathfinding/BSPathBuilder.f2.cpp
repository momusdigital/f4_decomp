// Functions of bspathfinding/BSPathBuilder in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>
#include "shared/IPathBuilderTracker.h"
#include "BSTSingletonImplicit.h"
#include "shared/BSPathingActorAttributes.h"

// @f4 0x142522500  bspathfinding/BSPathBuilder.cpp:723
namespace ns_BSPathBuilder_BuildDetailedPath {
class BSPathingSolution
{
public:
    void ClearCurrentDetailedPath();
    void SmoothHeights(const class BSPathingRequest* request);
    char m_unused00[0x88];
    uint32_t m_startIndex;
    uint32_t m_endIndex;
    char m_unused90[0x10];
    uint32_t m_nodeCount;
};

class NullPathBuilderTracker {};

class BSPathingRequest
{
public:
    IPathBuilderTracker& GetPathBuilderTracker() const;
    char m_unused00[0x3b];
    uint8_t m_flags3b;
    char m_unused3c[0x54];
    float m_distance;
    char m_unused94[0x2c];
    float m_curvature;
    char m_unusedc4[0x18];
    uint8_t m_flags;
};

extern "C" IPathBuilderTracker* BSTSingletonImplicit_NullPathBuilderTracker_QInstance();
extern "C" void IPathBuilderTracker_Error(IPathBuilderTracker* tracker, const char* text, int start, int end);
extern "C" bool BSPathing_AdjustPathStartTangent(void* pathing, BSPathingRequest* request, BSPathingSolution& solution);
extern "C" bool BSPathing_AdjustPathEndTangent(void* pathing, BSPathingRequest* request, BSPathingSolution& solution);
extern "C" bool BSPathing_ComputePathTangents(void* pathing, BSPathingSolution& solution, bool start, bool end);
extern "C" void BSPathBuilder_ApplyMeanderSettings(void* builder);
extern "C" const char str_Could_not_build_detailed_path_for_loaded[];
extern char bUseTangentSmoothingSC_uValue_str;
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

struct RequestRef
{
    BSPathingRequest* m_ptr;
    __forceinline BSPathingRequest* get() const { return m_ptr; }
};

class BSPathBuilder
{
public:
    char m_unused00[0x38];
    BSPathingRequest* m_request;
    BSPathingSolution* m_solution;

private:
    bool BuildDetailedPath(uint32_t index);
    bool FindLoadedNodeIndices(uint32_t index, int& start, int& end);
    bool BuildDetailedPathForLoadedVirtualNodes();
    bool ValidateCurvatureOrClearTangentAtNode(BSPathingSolution& solution, uint32_t node, float curvature);
};

// src: PC_PDB_2019 0x142522500
bool BSPathBuilder::BuildDetailedPath(uint32_t aiFirstHighLevelNode)
{
    m_solution->ClearCurrentDetailedPath();
    int ifirstLoadedNode = -1;
    int ilastLoadedNode = -1;
    if (!FindLoadedNodeIndices(aiFirstHighLevelNode, ifirstLoadedNode, ilastLoadedNode))
        return true;

    m_solution->m_startIndex = ifirstLoadedNode;
    m_solution->m_endIndex = ilastLoadedNode;
    bool detailed = BuildDetailedPathForLoadedVirtualNodes();
    if (!detailed)
    {
        BSPathingSolution* solution = m_solution;
        IPathBuilderTracker* tracker = m_request ? &m_request->GetPathBuilderTracker() : BSTSingletonImplicit_NullPathBuilderTracker_QInstance();
        IPathBuilderTracker_Error(tracker, str_Could_not_build_detailed_path_for_loaded, solution->m_startIndex, solution->m_endIndex);
        if (m_solution->m_nodeCount < 2)
            return false;
    }

    BSPathBuilder_ApplyMeanderSettings(this);
    if (m_request->m_flags & 8)
        m_solution->SmoothHeights(m_request);
    bool startTangent = BSPathing_AdjustPathStartTangent(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, m_request, *m_solution);
    bool endTangent = false;
    if (detailed)
        endTangent = BSPathing_AdjustPathEndTangent(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, m_request, *m_solution);

    if (bUseTangentSmoothingSC_uValue_str)
    {
        BSPathing_ComputePathTangents(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, *m_solution, startTangent, endTangent);
        if (startTangent)
        {
            RequestRef ref = { m_request };
            if (!(ref.get()->m_flags3b & 8))
                ValidateCurvatureOrClearTangentAtNode(*m_solution, 0, ref.get()->m_curvature);
        }
        if (endTangent)
        {
            if (m_request->m_distance == 0.0f)
                ValidateCurvatureOrClearTangentAtNode(*m_solution, m_solution->m_nodeCount - 1, m_request->m_curvature);
        }
    }
    return detailed;
}
}   // namespace ns_BSPathBuilder_BuildDetailedPath

// @f4 0x142526190  bspathfinding/BSPathBuilder.cpp:2575
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPathBuilder_FindExitPoint {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() {
    size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    InitialReserve(allocator, 0, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T *Begin() { return static_cast<T *>(data); }
};
class BSNavmesh;
class BSNavmeshInfo {
public:
  unsigned NavMeshID;
  NiPoint3 ApproxLocation;
  bool GetNavMesh(BSNavmesh *&) const;
};
class BSPathingCell;
class BSPathingLocation {
public:
  NiPoint3 Location;
  const BSNavmeshInfo *pNavMesh;
  void *pNavMeshes;
  BSPathingCell* spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  BSPathingLocation(const NiPoint3 &, const BSNavmeshInfo *, unsigned short);
  ~BSPathingLocation();
  BSPathingLocation &operator=(const BSPathingLocation &);
  const BSNavmeshInfo *GetBestNavMeshInfo() const;
  bool ResolveNavMeshInfoOnly();
};
class BSVirtualPathingNode {
public:
  BSPathingLocation Location;
};
struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};
struct BSNavmeshVertex {
  NiPoint3 location;
};
template <class T, class Allocator> struct BSTArray : Allocator, BSTArrayBase {
  const T &operator[](unsigned index) const {
    return static_cast<const T *>(data)[index];
  }
};
class BSNavmesh {
public:
  __forceinline void GetCenter(unsigned short index, NiPoint3 &center) const {
    const BSNavmeshTriangle &triangle = Triangles[index];
    const NiPoint3 &first = Vertices[triangle.Vertices[0]].location;
    center.x = first.x;
    center.y = first.y;
    center.z = first.z;
    const NiPoint3 &second = Vertices[triangle.Vertices[1]].location;
    center.x += second.x;
    center.y += second.y;
    center.z += second.z;
    const NiPoint3 &third = Vertices[triangle.Vertices[2]].location;
    center.x += third.x;
    center.y += third.y;
    center.z += third.z;
    center.x *= 0.333333f;
    center.y *= 0.333333f;
    center.z *= 0.333333f;
  }
  virtual ~BSNavmesh();
  virtual unsigned QNavmeshID() const = 0;
  unsigned refCount;
  BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
  BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
  bool FindClosestOpenEdgeForLocation(const NiPoint3 &, float, unsigned short *,
                                      int *, bool);
  bool GetEdgeVertices(unsigned short, int, NiPoint3 *, NiPoint3 *);
  bool FindPortalTriangles(const BSNavmeshInfo *, BSScrapArray<int> &);
};
extern BSNavmeshInfo *BSNavmesh_QNavmeshInfo(const BSNavmesh *);
class IPathBuilderTracker {
public:
  void Message(const char *, ...);
};
class NullPathBuilderTracker : public IPathBuilderTracker {};
class BSPathingGoal {
public:
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
};
class BSPathingRequest {
public:
  char startData[0x48];
  BSPathingGoal Goal;
  char restrictionsAndSearch[0xc0 - 0x88];
  BSPathingActorAttributes ActorAttributes;
  IPathBuilderTracker &GetPathBuilderTracker() const;
};
class BSPathBuilder {
  void *pathBuilderMethods;
  BSPathingLocation StartLocation;
  BSPathingRequest *spRequest;
  IPathBuilderTracker &Tracker() const {
    return spRequest
               ? spRequest->GetPathBuilderTracker()
               : BSTSingletonImplicit<NullPathBuilderTracker>::QInstance();
  }
  bool FindExitPoint(BSVirtualPathingNode *, BSVirtualPathingNode *,
                     BSPathingLocation &) throw();
};
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}
inline NiPoint3 operator*(const NiPoint3 &a, float scale) {
  return NiPoint3(a.x * scale, a.y * scale, a.z * scale);
}
inline float Distance(const NiPoint3 &a, const NiPoint3 &b) {
  float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
  return sqrtf(x * x + y * y + z * z);
}
// src: PC_PDB_2019 0x142526190
bool BSPathBuilder::FindExitPoint(BSVirtualPathingNode *apCurrentNode,
                                  BSVirtualPathingNode *apNextNode,
                                  BSPathingLocation &aRetLocation) throw() {
  apCurrentNode->Location.ResolveNavMeshInfoOnly();
  BSNavmesh *pcurrentMesh = 0;
  if (!apCurrentNode->Location.GetBestNavMeshInfo()->GetNavMesh(pcurrentMesh))
    return false;
  if (apCurrentNode->Location.uiClientData & 2) {
    float radius =
        Distance(apNextNode->Location.Location,
                 apCurrentNode->Location.GetBestNavMeshInfo()->ApproxLocation) *
        2.0f;
    unsigned short usTriIndex = 0xffff;
    int iedge = -1;
    if (pcurrentMesh->FindClosestOpenEdgeForLocation(
            apNextNode->Location.Location, radius, &usTriIndex, &iedge,
            false)) {
      NiPoint3 point1, point2, center;
      pcurrentMesh->GetEdgeVertices(usTriIndex, iedge, &point1, &point2);
      pcurrentMesh->GetCenter(usTriIndex, center);
      NiPoint3 loc = (point1 + point2) * 0.45f + center * 0.1f;
      aRetLocation =
          BSPathingLocation(loc, BSNavmesh_QNavmeshInfo(pcurrentMesh), usTriIndex);
      return true;
    }
  } else {
    unsigned nextID = apNextNode->Location.GetBestNavMeshInfo()->NavMeshID;
    IPathBuilderTracker &tracker = Tracker();
    tracker.Message("Searching through the list of Portals from navmesh %08x "
                    "to navmesh %08x",
                    pcurrentMesh->QNavmeshID(), nextID);
    BSScrapArray<int> portalTriangles;
    pcurrentMesh->FindPortalTriangles(apNextNode->Location.GetBestNavMeshInfo(),
                                      portalTriangles);
    int best = 0xffff;
    int *first = portalTriangles.Begin();
    for (unsigned i = 0; i < portalTriangles.size; ++i) {
      const int &index = first[i];

      if (spRequest->ActorAttributes.fRadius > 150.0f &&
          (pcurrentMesh->Triangles[static_cast<unsigned short>(index)]
               .ucTraversalFlags &
           1))
        continue;
      NiPoint3 center;
      pcurrentMesh->GetCenter(static_cast<unsigned short>(index), center);
      if (Distance(center, spRequest->Goal.Location.Location) < FLT_MAX)
        best = index;
    }
    if (best != 0xffff) {
      Tracker().Message("Found valid portal");
      NiPoint3 loc;
      pcurrentMesh->GetCenter(static_cast<unsigned short>(best), loc);
      aRetLocation =
          BSPathingLocation(loc, apCurrentNode->Location.GetBestNavMeshInfo(),
                            static_cast<unsigned short>(best));
      return true;
    }
  }
  return false;
}
}   // namespace ns_BSPathBuilder_FindExitPoint
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142527cb0  bspathfinding/BSPathBuilder.cpp:1688
namespace ns_CheckEndLocationAgainstHighLevelPath {
// src: PC_PDB_2019 0x142527cb0 (BSPathfinding/BSPathBuilder.cpp, anonymous namespace)
// Classifies a path end location against the last loaded virtual node of the high-level path: off that node, inside
// the goal radius, or only inside the radius widened by the additional radius.

// src: PC_PDB_2019 (BSVirtualPathingNode, 0x38 bytes; the node's location first)
class BSVirtualPathingNode
{
public:
    bool IsVirtualTeleportDoorNode() const;

    NiPoint3 Location;   // 00
    char cNodeData[0x38 - 0x0c];
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>: allocator, then the size)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>
{
public:
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->GetBuffer())[auiIndex]; }

    unsigned int uiSize;
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    unsigned int uiRefCount;                                  // 00 (BSIntrusiveRefCounted)
    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;   // 08
    int iFirstLoadedVirtualNodeIndex;                         // 88
    int iLastLoadedVirtualNodeIndex;                          // 8c
};

// src: PC_PDB_2019 (BSPathingGoal, fields this function needs)
class BSPathingGoal
{
public:
    NiPoint3 Location;      // 00
    char cLocationData[0x44 - 0x0c];
    float fGoalRadius;      // 44
};

// src: PC_PDB_2019 (BSPathingRequest, fields this function needs)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    unsigned int uiRefCount;     // 08 (BSIntrusiveRefCounted)
    char cStart[0x48 - 0x0c];
    BSPathingGoal Goal;          // 48
};

// src: PC_PDB_2019 (anonymous namespace)::CHECK_END_LOCATION_RESULT; enumerator names reasoned
enum CHECK_END_LOCATION_RESULT
{
    CELR_NOT_ON_NODE = 0,
    CELR_WITHIN_ADDITIONAL_RADIUS = 1,
    CELR_WITHIN_GOAL_RADIUS = 2
};

CHECK_END_LOCATION_RESULT CheckEndLocationAgainstHighLevelPath(const BSPathingRequest& arRequest,
                                                               const BSPathingSolution& arPathSoFar,
                                                               unsigned int auiLastLoadedVirtualNode,
                                                               const NiPoint3& arEndLocation, float afAdditionalRadius)
{
    CHECK_END_LOCATION_RESULT eResult = CELR_NOT_ON_NODE;
    if (arPathSoFar.iLastLoadedVirtualNodeIndex == auiLastLoadedVirtualNode) {
        const BSVirtualPathingNode& rNode = arPathSoFar.VirtualPathingNodes[auiLastLoadedVirtualNode];
        float fDeltaX = arEndLocation.x - rNode.Location.x;
        float fDeltaY = arEndLocation.y - rNode.Location.y;
        float fDeltaZ = arEndLocation.z - rNode.Location.z;
        float fRadius = rNode.IsVirtualTeleportDoorNode() ? 10.0f : arRequest.Goal.fGoalRadius;
        float fOuterRadius = fRadius + afAdditionalRadius;
        if (fabsf(fDeltaZ) < 180.0f) {
            float fDistSq = fDeltaY * fDeltaY + fDeltaX * fDeltaX;
            if (fDistSq < fOuterRadius * fOuterRadius) {
                eResult = CELR_WITHIN_ADDITIONAL_RADIUS;
                if (fDistSq < fRadius * fRadius)
                    eResult = CELR_WITHIN_GOAL_RADIUS;
            }
        }
    }
    return eResult;
}
}   // namespace ns_CheckEndLocationAgainstHighLevelPath
