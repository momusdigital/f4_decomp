// Functions of shared/pathfinding/searches/NavMeshSearchHide in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "NiPoint3.h"
#include "types/BSFastNavmeshEdgeHandle.h"

// @f4 0x14078a3d0  shared/pathfinding/searches/NavMeshSearchHide.cpp:200
namespace ns_NavMeshSearchHide_IsGoalNode {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &other) : x(other.x), y(other.y), z(other.z) {}
  NiPoint3 operator-(const NiPoint3 &other) const {
    NiPoint3 result;
    result.x = x - other.x;
    result.y = y - other.y;
    result.z = z - other.z;
    return result;
  }
  float XYLength() const { return sqrtf(x * x + y * y); }
};
class BSNavmesh {
public:
  struct Triangle {
    unsigned short vertices[3];
    char edgeData[10];
    unsigned flags;
    unsigned otherData;
  };
  char navmeshState[16];
  NiPoint3 *vertices;
  char vertexState[16];
  Triangle *triangles;
};
struct BSFastNavmeshTriHandle {
  BSNavmesh *mesh;
  unsigned short triangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 location;
};
template <class Location, class Edge> class AStarNode {
public:
  void *searchState;
  Location location;
};
typedef AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> SearchNode;
class BSPathingAvoidNodeArray;
class PathingRequestHide {
public:
  char pathState[0x98];
  BSPathingAvoidNodeArray *avoidNodes;
  char hideState[0xd0];
  float minDistance;
};
class NavMeshSearchHide {
  char searchData[0x1b0];
  PathingRequestHide &rCurrentHideRequest;
  char nodeState[0x40];
  NiPoint3 ThreatLocation;

public:
  virtual bool IsGoalNode(const SearchNode *apNode);
};
extern unsigned NAVMESH_COVER_HAS_COVER_MASK_NavMeshSearchHide;
extern bool BSNavmeshMath_Get2DBaryCentricCoord(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                          const NiPoint3 &, NiPoint3 &);
extern float BSPathingAvoidNodeArray_GetCostForPoint(const BSPathingAvoidNodeArray *, const NiPoint3 &);

// src: PC_PDB_2019 0x14078a3d0
bool NavMeshSearchHide::IsGoalNode(const SearchNode *apNode) {
  const BSNavmesh *mesh = apNode->location.mesh;
  const BSNavmesh::Triangle &tri = mesh->triangles[apNode->location.triangle];
  if (!((tri.flags & NAVMESH_COVER_HAS_COVER_MASK_NavMeshSearchHide) > 0))
    return false;
  NiPoint3 nodeCenter = apNode->location.location;
  if ((ThreatLocation - nodeCenter).XYLength() <
      rCurrentHideRequest.minDistance)
    return false;
  NiPoint3 barycentricCoords;
  BSNavmeshMath_Get2DBaryCentricCoord(
      mesh->vertices[tri.vertices[0]], mesh->vertices[tri.vertices[1]],
      mesh->vertices[tri.vertices[2]], ThreatLocation, barycentricCoords);
  if ((barycentricCoords.x < 0 && (tri.flags & 0x20000) > 0) ||
      (barycentricCoords.z < 0 && (tri.flags & 0x10000) > 0)) {
    float cost = 0;
    if (rCurrentHideRequest.avoidNodes)
      cost = BSPathingAvoidNodeArray_GetCostForPoint(rCurrentHideRequest.avoidNodes, nodeCenter);
    return cost <= 0.0f;
  }
  return false;
}
}   // namespace ns_NavMeshSearchHide_IsGoalNode

// @f4 0x14078a730  shared/pathfinding/searches/NavMeshSearchHide.cpp:48
namespace ns_NavmeshSearchHideFilter_CanCrossEdge {
// src: PC_PDB_2019 0x14078a730

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3 operator-(const NiPoint3& arPoint) const { NiPoint3 result; result.x = x - arPoint.x; result.y = y - arPoint.y; result.z = z - arPoint.z; return result; }
    float operator*(const NiPoint3& arPoint) const { return x * arPoint.x + y * arPoint.y + z * arPoint.z; }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};

struct NavmeshSearchTraversalData
{
    NiPoint3 FromNodeCenter;
    NiPoint3 ToNodeCenter;
    // later fields (edge and triangle handles, triangles, cost) are not used here
};

struct NavmeshSearchHideFilter
{
    const NiPoint3& rThreatLocation;

    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost);
};

bool NavmeshSearchHideFilter::CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost)
{
    // Cost for staying close to the threat (flat distance, falls off over 512 units).
    float fDeltaX = arTraversalData.ToNodeCenter.x - rThreatLocation.x;
    float fDeltaY = arTraversalData.ToNodeCenter.y - rThreatLocation.y;
    float fNearCost = 1.0f - sqrtf(fDeltaX * fDeltaX + fDeltaY * fDeltaY) * (1.0f / 512.0f);
    if (fNearCost <= 0.0f)
    {
        fNearCost = 0.0f;
    }
    arfInOutCost += fNearCost;

    // Cost for moving toward the threat.
    NiPoint3 edgeVector = arTraversalData.ToNodeCenter - arTraversalData.FromNodeCenter;
    NiPoint3 threatVector = rThreatLocation - arTraversalData.FromNodeCenter;
    float fThreatLength = threatVector.Length();
    float fEdgeLength = edgeVector.Length();
    float fTowardCost;
    if (fThreatLength != 0.0f && fEdgeLength != 0.0f)
    {
        fTowardCost = (threatVector * edgeVector) / (fEdgeLength * fThreatLength);
    }
    else
    {
        fTowardCost = 0.0f;
    }
    if (fTowardCost <= 0.0f)
    {
        fTowardCost = 0.0f;
    }
    arfInOutCost += fTowardCost;
    return true;
}
}   // namespace ns_NavmeshSearchHideFilter_CanCrossEdge
