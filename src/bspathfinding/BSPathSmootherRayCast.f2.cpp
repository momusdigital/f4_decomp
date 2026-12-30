// Functions of bspathfinding/BSPathSmootherRayCast in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <math.h>
#include "NiPoint3.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BSFastNavmeshEdgeLocation.h"
#include "types/BSNavmeshTriangle.h"

// @f4 0x14252b0d0  bspathfinding/BSNavmeshRaycast.h:78
namespace ns_BSNavmeshRaycast_Cast_FlaggedPreferredTrianglesArePreferredFunctor {

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    float height;
    uint32_t edgeFlags;
    uint8_t unknownFlag : 1;
    uint8_t preferred : 1;
    uint8_t otherFlags : 6;
    uint8_t extraFlags;
    uint16_t coverFlags;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshTriangle* GetTriangle(uint16_t index) { return &static_cast<BSNavmeshTriangle*>(triangles.data)[index]; }

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::GetMatchingEdge(edge, matchingEdge);
    }
};

// Decides edge by edge whether a path may cross.  src: modding community (Buffout 4 PDB)
struct EdgeFilterFunctor {
    bool operator()(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return EdgeFilterFunctor_operator_call(from, to, edgeType);
    }

    // EdgeFilterFunctor::operator()  // src: modding community (Buffout 4 PDB)
    bool EdgeFilterFunctor_operator_call(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType);
};

namespace {
// A triangle is preferred when its preferred flag is set.  src: modding community (Buffout 4 PDB)
struct FlaggedPreferredTrianglesArePreferredFunctor {
    bool operator()(BSNavmeshTriangle& triangle) { return triangle.preferred; }
};

// Passes each edge to an edge filter and, along the way, sums the length walked, with the stretches through preferred
// triangles weighted.  src: modding community (Buffout 4 PDB)
template <class IsPreferredFunctor, class EdgeFilter>
struct PathSmootherCountPreferredPercentFunctor {
    bool operator()(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        bool canCross = edgeFilter(from, to, edgeType);
        BSNavmeshTriangle* triangle = to.navmesh->GetTriangle(to.triangle);
        if (canCross && triangle) {
            bool preferred = isPreferred(*triangle);
            if (preferred != lastPreferred) {
                NiPoint3 offset = from.location - lastLocation;
                float distance = sqrtf(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
                lastLocation = from.location;
                float weight = lastPreferred ? preferredWeight : 1.0f;
                lastPreferred = preferred;
                weightedLength += weight * distance;
            }
        }
        return canCross;
    }

    EdgeFilter& edgeFilter;
    IsPreferredFunctor& isPreferred;
    NiPoint3 lastLocation;
    float weightedLength;
    float preferredWeight;
    bool lastPreferred;
};
}

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& arFindMatchingEdgeFunctor, TraversalFunctor& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 rayStart = start->location;
        NiPoint3 rayEnd = *end;
        BSFastNavmeshEdgeLocation hcurrentEdge = *start;
        uint32_t steps = 0;
        do {
            hcurrentEdge.edge = hcurrentEdge.navmesh->FindExitEdge(hcurrentEdge.triangle, rayStart, rayEnd, hcurrentEdge.location);
            if (hcurrentEdge.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::GetEdgeType(hcurrentEdge);
            BSFastNavmeshEdgeHandle hmatchingEdge;
            success = arFindMatchingEdgeFunctor(hcurrentEdge, hmatchingEdge) && arTraverseFunctor(hcurrentEdge, hmatchingEdge, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeVert0;
                NiPoint3 edgeVert1;
                success = hmatchingEdge.navmesh->GetEdgeVertices(hmatchingEdge.triangle, hmatchingEdge.edge, &edgeVert0, &edgeVert1);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::LineSegmentToLine2DIntersection(edgeVert0, edgeVert1, rayStart, rayEnd, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                rayStart = edgeVert0 + (edgeVert1 - edgeVert0) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(hmatchingEdge.navmesh->triangles.data)[hmatchingEdge.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(hmatchingEdge.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                rayStart += (centre - rayStart) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeVert1 - edgeVert0;
                NiPoint3 toTarget = rayEnd - rayStart;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    rayEnd = rayStart;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(hcurrentEdge) = hmatchingEdge;
        } while (hcurrentEdge.edge != -1);

        arOutLocation = hcurrentEdge;
        if (success) {
            arOutLocation.edge = -1;
            float z = rayEnd.z;
            hcurrentEdge.navmesh->ComputeTriangleZForLocation(hcurrentEdge.triangle, rayEnd, z);
            arOutLocation.location.x = rayEnd.x;
            arOutLocation.location.y = rayEnd.y;
            arOutLocation.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, PathSmootherCountPreferredPercentFunctor<FlaggedPreferredTrianglesArePreferredFunctor, EdgeFilterFunctor>>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, PathSmootherCountPreferredPercentFunctor<FlaggedPreferredTrianglesArePreferredFunctor, EdgeFilterFunctor>& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace ns_BSNavmeshRaycast_Cast_FlaggedPreferredTrianglesArePreferredFunctor

// @f4 0x14252b5f0  bspathfinding/BSNavmeshRaycast.h:78
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshRaycast_Cast_PathTriangleArePreferredFunctor {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    float height;
    uint32_t edgeFlags;
    uint8_t unknownFlag : 1;
    uint8_t preferred : 1;
    uint8_t otherFlags : 6;
    uint8_t extraFlags;
    uint16_t coverFlags;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshTriangle* GetTriangle(uint16_t index) { return &static_cast<BSNavmeshTriangle*>(triangles.data)[index]; }

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
class FindMatchingEdgeFunctorUseHandles {
public:
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::GetMatchingEdge(edge, matchingEdge);
    }
};

// Decides edge by edge whether a path may cross.  src: modding community (Buffout 4 PDB)
class EdgeFilterFunctor {
public:
    bool operator()(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return EdgeFilterFunctor_operator_call(from, to, edgeType);
    }

    // EdgeFilterFunctor::operator()  // src: modding community (Buffout 4 PDB)
    bool EdgeFilterFunctor_operator_call(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType);
};

namespace {
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 location;
    uint32_t pad1c;
};

struct PathTriangleMap {
    // BSTScatterTable<const BSNavmeshTriangle*, uint32_t>::GetAtImpl
    bool BSTScatterTableBase_GetAtImpl_BSNavmeshTriangle(const BSNavmeshTriangle* const& arKey, uint32_t& arValue) const;
};

struct PathTriangleMapOwner {
    uint64_t unk00;
    PathTriangleMap kMap;
};

struct PathTriangleList {
    uint64_t unk00;
    BSNavmeshTriangleArray kTriangles;
};

// A triangle is preferred when it lies on the current path: the next path triangle, or any triangle of the path map.
class PathTriangleArePreferredFunctor {
public:
    static bool IsSameTriangle(const BSFastNavmeshTriHandle& arA, const BSFastNavmeshTriHandle& arB)
    {
        return arA.navmesh == arB.navmesh && arA.triangle == arB.triangle;
    }
    bool IsPreferred(const BSFastNavmeshTriHandle& arHandle, const BSNavmeshTriangle& arTriangle)
    {
        const BSNavmeshTriangle* pTriangle = &arTriangle;
        if (uiIndex != (uint32_t)-1) {
            bool bResult;
            uint32_t uiNew;
            if (uiIndex < pPath->kTriangles.size - 1) {
                uiNew = uiIndex + 1;
                if (IsSameTriangle(arHandle, static_cast<BSFastNavmeshTriLocation*>(pPath->kTriangles.data)[uiNew])) {
                    bResult = true;
                } else {
                    bResult = false;
                    uiNew = (uint32_t)-1;
                }
            } else {
                bResult = false;
                uiNew = (uint32_t)-1;
            }
            uiIndex = uiNew;
            return bResult;
        }
        return pOwner->kMap.BSTScatterTableBase_GetAtImpl_BSNavmeshTriangle(pTriangle, uiIndex);
    }

    PathTriangleMapOwner* pOwner;
    PathTriangleList* pPath;
    uint32_t uiIndex;
};

// Passes each edge to an edge filter and, along the way, sums the length walked, with the stretches through preferred
// triangles weighted.  src: modding community (Buffout 4 PDB)
template <class IsPreferredFunctor, class EdgeFilter>
class PathSmootherCountPreferredPercentFunctor {
public:
    bool operator()(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        bool canCross = edgeFilter(from, to, edgeType);
        BSNavmeshTriangle* triangle = to.navmesh->GetTriangle(to.triangle);
        if (canCross && triangle) {
            bool preferred = isPreferred.IsPreferred(to, *triangle);
            if (preferred != lastPreferred) {
                NiPoint3 offset = from.location - lastLocation;
                float distance = sqrtf(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
                lastLocation = from.location;
                float weight = lastPreferred ? preferredWeight : 1.0f;
                lastPreferred = preferred;
                weightedLength += weight * distance;
            }
        }
        return canCross;
    }

    EdgeFilter& edgeFilter;
    IsPreferredFunctor& isPreferred;
    NiPoint3 lastLocation;
    float weightedLength;
    float preferredWeight;
    bool lastPreferred;
};
}

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
// src: PC_PDB_2019 0x14252b5f0
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& arFindMatchingEdgeFunctor, TraversalFunctor& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 rayStart = start->location;
        NiPoint3 rayEnd = *end;
        BSFastNavmeshEdgeLocation hcurrentEdge = *start;
        uint32_t steps = 0;
        do {
            hcurrentEdge.edge = hcurrentEdge.navmesh->FindExitEdge(hcurrentEdge.triangle, rayStart, rayEnd, hcurrentEdge.location);
            if (hcurrentEdge.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::GetEdgeType(hcurrentEdge);
            BSFastNavmeshEdgeHandle hmatchingEdge;
            success = arFindMatchingEdgeFunctor(hcurrentEdge, hmatchingEdge) && arTraverseFunctor(hcurrentEdge, hmatchingEdge, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeVert0;
                NiPoint3 edgeVert1;
                success = hmatchingEdge.navmesh->GetEdgeVertices(hmatchingEdge.triangle, hmatchingEdge.edge, &edgeVert0, &edgeVert1);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::LineSegmentToLine2DIntersection(edgeVert0, edgeVert1, rayStart, rayEnd, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                rayStart = edgeVert0 + (edgeVert1 - edgeVert0) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(hmatchingEdge.navmesh->triangles.data)[hmatchingEdge.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(hmatchingEdge.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                rayStart += (centre - rayStart) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeVert1 - edgeVert0;
                NiPoint3 toTarget = rayEnd - rayStart;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    rayEnd = rayStart;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(hcurrentEdge) = hmatchingEdge;
        } while (hcurrentEdge.edge != -1);

        arOutLocation = hcurrentEdge;
        if (success) {
            arOutLocation.edge = -1;
            float z = rayEnd.z;
            hcurrentEdge.navmesh->ComputeTriangleZForLocation(hcurrentEdge.triangle, rayEnd, z);
            arOutLocation.location.x = rayEnd.x;
            arOutLocation.location.y = rayEnd.y;
            arOutLocation.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, PathSmootherCountPreferredPercentFunctor<PathTriangleArePreferredFunctor, EdgeFilterFunctor>>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, PathSmootherCountPreferredPercentFunctor<PathTriangleArePreferredFunctor, EdgeFilterFunctor>& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace ns_BSNavmeshRaycast_Cast_PathTriangleArePreferredFunctor
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14252cac0  bspathfinding/BSPathSmootherRayCast.cpp:305
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CheckSegmentAgainstNavMesh_PathTriangleArePreferredFunctor {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    float height;
    uint32_t edgeFlags;
    uint8_t unknownFlag : 1;
    uint8_t preferred : 1;
    uint8_t otherFlags : 6;
    uint8_t extraFlags;
    uint16_t coverFlags;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;
enum EDGE_EXTRA_INFO_TYPE { EDGE_EXTRA_INFO_NONE = -1 };

class BSNavmeshMath {
public:
    static bool LineSegmentToLine2DIntersection(const NiPoint3& arSegment0, const NiPoint3& arSegment1,
        const NiPoint3& arLine0, const NiPoint3& arLine1, float& arfParameter) throw();
};

extern float BSNavmeshRaycast_fEpsilonSC;

class BSNavmesh : public NiRefObject {
public:
    BSNavmeshTriangle* GetTriangle(uint16_t index) { return &static_cast<BSNavmeshTriangle*>(triangles.data)[index]; }
    const NiPoint3& GetVertex(uint16_t index) const { return static_cast<const NiPoint3*>(vertices.data)[index]; }
    int FindExitEdge(uint16_t ausTriangle, const NiPoint3& arStart, const NiPoint3& arEnd, NiPoint3& arExit) throw();
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(const BSFastNavmeshEdgeHandle& arEdge) throw();
    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle& arEdge, BSFastNavmeshEdgeHandle& arMatching) throw();
    bool GetEdgeVertices(uint16_t ausTriangle, int aiEdge, NiPoint3* apVert0, NiPoint3* apVert1) throw();
    bool ComputeTriangleZForLocation(uint16_t ausTriangle, const NiPoint3& arLocation, float& arfZ) const throw();

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(BSNavmesh* mesh, uint16_t index) : pNavMesh(mesh), usTriangle(index) {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arOther) : pNavMesh(arOther.pNavMesh), usTriangle(arOther.usTriangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& arOther)
    {
        pNavMesh = arOther.pNavMesh;
        usTriangle = arOther.usTriangle;
        return *this;
    }
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& arOther) : BSFastNavmeshTriHandle(arOther), iEdgeIndex(arOther.iEdgeIndex) {}
    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& arOther)
    {
        BSFastNavmeshTriHandle::operator=(arOther);
        iEdgeIndex = arOther.iEdgeIndex;
        return *this;
    }
    int iEdgeIndex;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
};

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
class FindMatchingEdgeFunctorUseHandles {
public:
    bool operator()(const BSFastNavmeshEdgeHandle& arEdge, BSFastNavmeshEdgeHandle& arMatching)
    {
        return BSNavmesh::GetMatchingEdge(arEdge, arMatching);
    }
};

class BSPathingLockData {
public:
    virtual ~BSPathingLockData() throw() {}
    long iRefCount;
};

template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
    BSTSmartPointer(const BSTSmartPointer& arOther) throw() : pPtr(arOther.pPtr)
    {
        if (pPtr) {
            _InterlockedIncrement(&pPtr->iRefCount);
        }
    }
    ~BSTSmartPointer() throw()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->iRefCount) == 0) {
            delete p;
        }
    }
};

struct BSPathSmootherRayCastParams {
    float fPreferredCostMultiplier;
    BSTSmartPointer<BSPathingLockData> spActorLockData;
    uint8_t ucTraversalFlags;
    bool IgnoreLocks;
};

// Decides edge by edge whether a path may cross.  src: modding community (Buffout 4 PDB)
class EdgeFilterFunctor {
public:
    EdgeFilterFunctor(const BSTSmartPointer<BSPathingLockData>& arLockData, uint8_t aucTraversalFlags, bool abIgnoreLocks)
        : spActorLockData(arLockData), ucTraversalFlags(aucTraversalFlags), bIgnoreLocks(abIgnoreLocks) {}

    // src: PC_PDB_2019 0x14252d5c0 calls it (EdgeFilterFunctor::operator())
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType) throw();
    BSTSmartPointer<BSPathingLockData> spActorLockData;
    uint8_t ucTraversalFlags;
    bool bIgnoreLocks;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    BSFastNavmeshTriLocation(const BSFastNavmeshEdgeLocation& arLocation)
        : BSFastNavmeshTriHandle(arLocation.pNavMesh, arLocation.usTriangle), Location(arLocation.Location)
    {}
    NiPoint3 Location;
};

template<class Key> struct BSTScatterTableDefaultHashPolicy;
template<class Key, class Value, class Storage, class Hash, class Allocator, int Alignment>
struct BSTScatterTableTraits;
template<class Traits> class BSTScatterTableBase {
protected:
    bool GetAtImpl(const BSNavmeshTriangle* const& arKey, uint32_t& arValue) const throw();  // Q14: Nonthrowing traversal and map operations.
};

typedef BSTScatterTableTraits<const BSNavmeshTriangle*, uint32_t, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const BSNavmeshTriangle*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BSNavmeshTriangle*, uint32_t,
        BSTScatterTableDefaultKVStorage> >, 8> PathTriangleMapTraits;
struct PathTriangleMap : BSTScatterTableBase<PathTriangleMapTraits> {
    using BSTScatterTableBase<PathTriangleMapTraits>::GetAtImpl;
};

namespace {
struct PathTriangleMapOwner {
    uint64_t ownerData;
    PathTriangleMap kMap;
};

struct PathTriangleList {
    uint64_t ownerData;
    BSNavmeshTriangleArray kTriangles;
};

// A usTriangle is preferred when it lies on the current path: the next path usTriangle, or any usTriangle of the path map.
class PathTriangleArePreferredFunctor {
public:
    static bool IsSameTriangle(const BSFastNavmeshTriHandle& arA, const BSFastNavmeshTriHandle& arB)
    {
        return arA.pNavMesh == arB.pNavMesh && arA.usTriangle == arB.usTriangle;
    }
    bool IsPreferred(const BSFastNavmeshTriHandle& arTriHandle, const BSNavmeshTriangle& arTriangle)
    {
        const BSNavmeshTriangle* pTriangle = &arTriangle;
        if (uiLastTriIndex != (uint32_t)-1) {
            bool bResult;
            uint32_t uiNew;
            if (uiLastTriIndex < rPathTriangles.kTriangles.size - 1) {
                uiNew = uiLastTriIndex + 1;
                if (IsSameTriangle(arTriHandle, static_cast<BSFastNavmeshTriLocation*>(rPathTriangles.kTriangles.data)[uiNew])) {
                    bResult = true;
                } else {
                    bResult = false;
                    uiNew = (uint32_t)-1;
                }
            } else {
                bResult = false;
                uiNew = (uint32_t)-1;
            }
            uiLastTriIndex = uiNew;
            return bResult;
        }
        return rTriangleToPathTriIndexMap.kMap.GetAtImpl(pTriangle, uiLastTriIndex);
    }

    const PathTriangleMapOwner& rTriangleToPathTriIndexMap;
    const PathTriangleList& rPathTriangles;
    uint32_t uiLastTriIndex;
};

// Passes each edge to an edge filter and, along the way, sums the length walked, with the stretches through preferred
// triangles weighted.  src: modding community (Buffout 4 PDB)
template <class IsPreferredFunctor, class EdgeFilter>
class PathSmootherCountPreferredPercentFunctor {
public:
    PathSmootherCountPreferredPercentFunctor(EdgeFilter& arBaseFunctor, const BSFastNavmeshTriLocation& arStartTri, IsPreferredFunctor& arDetectionFunctor, float afPreferredCostFactor)
        : rBaseFunctor(arBaseFunctor), rDetectionFunctor(arDetectionFunctor), LastLocation(arStartTri.Location), fTotalCost(0.0f), fPreferredCostFactor(afPreferredCostFactor), bCurrentIsPreferred(false)
    {
        const BSNavmeshTriangle* pTriangle = arStartTri.pNavMesh->GetTriangle(arStartTri.usTriangle);
        if (pTriangle) {
            bCurrentIsPreferred = rDetectionFunctor.IsPreferred(arStartTri, *pTriangle);
        } else {
            bCurrentIsPreferred = false;
        }
    }

    // src: PC_PDB_2019 0x14252d5c0 (shape read from the kept copy; not checked against it)
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType)
    {
        bool bRet = rBaseFunctor(arSource, arDest, aEdgeType);
        const BSNavmeshTriangle* pTriangle = arDest.pNavMesh->GetTriangle(arDest.usTriangle);
        if (bRet && pTriangle) {
            bool bPreferred = rDetectionFunctor.IsPreferred(arDest, *pTriangle);
            if (bPreferred != bCurrentIsPreferred) {
                NiPoint3 offset = arSource.Location - LastLocation;
                float distance = offset.Length();
                LastLocation = arSource.Location;
                fTotalCost += (bCurrentIsPreferred ? fPreferredCostFactor : 1.0f) * distance;
                bCurrentIsPreferred = bPreferred;
            }
        }
        return bRet;
    }

    // Name not in the symbols: the closing step the caller inlines (the body mirrors operator()'s cost update).
    float GetCost(const BSFastNavmeshEdgeLocation& edge)
    {
        BSFastNavmeshTriLocation arEnd(edge);
        BSNavmeshTriangle* usTriangle = arEnd.pNavMesh->GetTriangle(arEnd.usTriangle);
        if (usTriangle) {
            NiPoint3 offset = arEnd.Location - LastLocation;
            float distance = offset.Length();
            float weight = bCurrentIsPreferred ? fPreferredCostFactor : 1.0f;
            fTotalCost += weight * distance;
        }
        return fTotalCost;
    }

    EdgeFilter& rBaseFunctor;
    IsPreferredFunctor& rDetectionFunctor;
    NiPoint3 LastLocation;
    float fTotalCost;
    float fPreferredCostFactor;
    bool bCurrentIsPreferred;
};
}

// A ray along a pNavMesh, from a Location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // src: PC_PDB_2019 0x14252b5f0
    // Walks from the start edge towards the end point, triangle by triangle, asking the traversal functor at each
    // crossing; the ray is re-aimed through each crossed edge.
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& arFindMatchingEdgeFunctor, TraversalFunctor& arTraverseFunctor,
        BSFastNavmeshEdgeLocation& arOutLocation)
    {
        bool bResult = start->pNavMesh != 0;
        if (bResult) {
            NiPoint3 rayStart = start->Location;
            NiPoint3 rayEnd = *end;
            BSFastNavmeshEdgeLocation hcurrentEdge = *start;
            uint32_t uiCount = 0;
            do {
                hcurrentEdge.iEdgeIndex = hcurrentEdge.pNavMesh->FindExitEdge(hcurrentEdge.usTriangle, rayStart, rayEnd,
                    hcurrentEdge.Location);
                if (hcurrentEdge.iEdgeIndex == -1) {
                    break;
                }
                ++uiCount;
                bResult = uiCount < 1000;
                if (!bResult) {
                    break;
                }
                EDGE_EXTRA_INFO_TYPE eEdgeType = BSNavmesh::GetEdgeType(hcurrentEdge);
                BSFastNavmeshEdgeHandle hmatchingEdge;
                if (!arFindMatchingEdgeFunctor(hcurrentEdge, hmatchingEdge) ||
                    !arTraverseFunctor(hcurrentEdge, hmatchingEdge, eEdgeType)) {
                    bResult = false;
                    break;
                }
                bResult = true;
                if (eEdgeType != EDGE_EXTRA_INFO_NONE) {
                    NiPoint3 edgeVert0;
                    NiPoint3 edgeVert1;
                    bResult = hmatchingEdge.pNavMesh->GetEdgeVertices(hmatchingEdge.usTriangle, hmatchingEdge.iEdgeIndex,
                        &edgeVert0, &edgeVert1);
                    if (!bResult) {
                        break;
                    }
                    float fsegmentParameter = 0.5f;
                    BSNavmeshMath::LineSegmentToLine2DIntersection(edgeVert0, edgeVert1, rayStart, rayEnd,
                        fsegmentParameter);
                    if (fsegmentParameter > 1.0f) {
                        fsegmentParameter = 1.0f;
                    } else if (fsegmentParameter < 0.0f) {
                        fsegmentParameter = 0.0f;
                    }
                    NiPoint3 edgeDelta = edgeVert1 - edgeVert0;
                    rayStart = edgeVert0 + edgeDelta * fsegmentParameter;
                    const BSNavmeshTriangle* pTriangle = hmatchingEdge.pNavMesh->GetTriangle(hmatchingEdge.usTriangle);
                    NiPoint3 center = hmatchingEdge.pNavMesh->GetVertex(pTriangle->vertices[0]);
                    center += hmatchingEdge.pNavMesh->GetVertex(pTriangle->vertices[1]);
                    center += hmatchingEdge.pNavMesh->GetVertex(pTriangle->vertices[2]);
                    center *= 0.333333f;
                    rayStart = rayStart + (center - rayStart) * BSNavmeshRaycast_fEpsilonSC;
                    NiPoint3 toEnd = rayEnd - rayStart;
                    if (!(toEnd.y * edgeDelta.x - toEnd.x * edgeDelta.y > 0.0f)) {
                        rayEnd = rayStart;
                    }
                }
                static_cast<BSFastNavmeshEdgeHandle&>(hcurrentEdge) = hmatchingEdge;
            } while (hcurrentEdge.iEdgeIndex != -1);
            arOutLocation = hcurrentEdge;
            if (bResult) {
                arOutLocation.iEdgeIndex = -1;
                float ftriZ = rayEnd.z;
                hcurrentEdge.pNavMesh->ComputeTriangleZForLocation(hcurrentEdge.usTriangle, rayEnd, ftriZ);
                arOutLocation.Location = NiPoint3(rayEnd.x, rayEnd.y, ftriZ);
            }
        }
        return bResult;
    }

    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& arStart, const NiPoint3& arEnd) : start(&arStart), end(&arEnd) {}

    const BSFastNavmeshEdgeLocation* start;
    const NiPoint3* end;
};

namespace {

template<class TraversalFunctor>
bool CheckSegmentAgainstNavMesh(const BSFastNavmeshEdgeLocation& arStartLocation, const NiPoint3& arEndLocation,
    BSFastNavmeshEdgeLocation& arReturnLocation, const BSPathSmootherRayCastParams& arParams,
    TraversalFunctor& arTraversalFunctor, float& arfRetCost);

// src: PC_PDB_2019 0x14252cac0
template<>
bool CheckSegmentAgainstNavMesh<PathTriangleArePreferredFunctor>(const BSFastNavmeshEdgeLocation& arStartLocation, const NiPoint3& arEndLocation,
    BSFastNavmeshEdgeLocation& arReturnLocation, const BSPathSmootherRayCastParams& arParams,
    PathTriangleArePreferredFunctor& arTraversalFunctor, float& arfRetCost)
{
    FindMatchingEdgeFunctorUseHandles findMatchingEdgeFunctor;
    BSNavmeshRaycast rayCast(arStartLocation, arEndLocation);
    EdgeFilterFunctor edgeFunctor(arParams.spActorLockData, arParams.ucTraversalFlags, arParams.IgnoreLocks);
    PathSmootherCountPreferredPercentFunctor<PathTriangleArePreferredFunctor, EdgeFilterFunctor> traverseEdgeFunctor(
        edgeFunctor, arStartLocation, arTraversalFunctor, arParams.fPreferredCostMultiplier);
    bool bResult = rayCast.Cast(findMatchingEdgeFunctor, traverseEdgeFunctor, arReturnLocation);
    arfRetCost = bResult ? traverseEdgeFunctor.GetCost(arReturnLocation) : 0.0f;
    return bResult;
}
}
}   // namespace ns_CheckSegmentAgainstNavMesh_PathTriangleArePreferredFunctor
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14252d4e0  bspathfinding/BSPathSmootherRayCast.cpp:137
namespace ns_PathSmootherCountPreferredPercentFunctor_operator_call_FlaggedPreferredTrianglesArePreferredFunctor {
// One navmesh triangle (24 bytes); only what this function needs.
struct BSNavmeshTriangle {
    unsigned short ausVertices[3];        // 0x00
    unsigned short ausEdges[3];           // 0x06
    float fCoverValue;                    // 0x0c
    unsigned int uiCoverFlags;            // 0x10
    unsigned char ucFlags;                // 0x14 (bit 1: preferred, reasoned)
};

// src: PC_PDB_2019 (class key); only what this function needs
class BSNavmesh {
public:
    char acUnknown[0x28];
    BSNavmeshTriangle* pTriangles;        // 0x28 (BSTArray data)
};

// src: PC_PDB_2019 (layout)
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;                  // 0x00
    unsigned short usTriangle;            // 0x08
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
    int iEdgeIndex;                       // 0x10
};


enum EDGE_EXTRA_INFO_TYPE { EDGE_EXTRA_INFO_NONE = -1 };

// src: PC_PDB_2019 (class key)
struct EdgeFilterFunctor {
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType);   // 0x14252d6b0
};

namespace {

// Whether a triangle is flagged preferred.  src: PC_PDB_2019 (name)
struct FlaggedPreferredTrianglesArePreferredFunctor {
    bool operator()(const BSNavmeshTriangle& arTriangle) const { return (arTriangle.ucFlags >> 1) & 1; }
};

// Counts how much of a smoothed path runs over preferred triangles.  src: PC_PDB_2019 (name); field names reasoned
template <class PREFERRED, class FILTER>
class PathSmootherCountPreferredPercentFunctor {
public:
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType);

    FILTER* pFilter;                      // 0x00
    void* pUnknown08;                     // 0x08
    NiPoint3 kLastLocation;               // 0x10
    float fPreferredLength;               // 0x1c
    float fPreferredWeight;               // 0x20
    bool bLastPreferred;                  // 0x24
};

// src: PC_PDB_2019 0x14252d4e0
template <>
bool PathSmootherCountPreferredPercentFunctor<FlaggedPreferredTrianglesArePreferredFunctor, EdgeFilterFunctor>::operator()(
    const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType)
{
    bool bResult = (*pFilter)(arSource, arDest, aEdgeType);
    const BSNavmeshTriangle* pTriangle = &arDest.pNavmesh->pTriangles[arDest.usTriangle];
    if (bResult && pTriangle) {
        bool bPreferred = FlaggedPreferredTrianglesArePreferredFunctor()(*pTriangle);
        if (bPreferred != bLastPreferred) {
            float fDX = arSource.Location.x - kLastLocation.x;
            float fDY = arSource.Location.y - kLastLocation.y;
            float fDZ = arSource.Location.z - kLastLocation.z;
            float fDistance = sqrtf(fDX * fDX + fDY * fDY + fDZ * fDZ);
            NiPoint3& rLast = kLastLocation;   // Q14: written through a reference, as the game's reload of bLastPreferred shows
            rLast.x = arSource.Location.x;
            rLast.y = arSource.Location.y;
            rLast.z = arSource.Location.z;
            fPreferredLength += (bLastPreferred ? fPreferredWeight : 1.0f) * fDistance;
            bLastPreferred = bPreferred;
        }
    }
    return bResult;
}

} // namespace
}   // namespace ns_PathSmootherCountPreferredPercentFunctor_operator_call_FlaggedPreferredTrianglesArePreferredFunctor

// @f4 0x14252d5c0  bspathfinding/BSPathSmootherRayCast.cpp:137
namespace ns_PathSmootherCountPreferredPercentFunctor_operator_call_PathTriangleArePreferredFunctor {

// src: PC_PDB_2019 (class key); only what this function needs
class BSNavmesh {
public:
    char acUnknown[0x28];
    BSNavmeshTriangle* pTriangles;        // 0x28 (BSTArray data)
};

// src: PC_PDB_2019 (layout)
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;                  // 0x00
    unsigned short usTriangle;            // 0x08
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
    int iEdgeIndex;                       // 0x10
};


enum EDGE_EXTRA_INFO_TYPE { EDGE_EXTRA_INFO_NONE = -1 };

// src: PC_PDB_2019 (class key)
struct EdgeFilterFunctor {
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType);   // 0x14252d6b0
};

namespace {

// Whether a triangle lies on the given path.  src: PC_PDB_2019 (name)
class PathTriangleArePreferredFunctor {
public:
    bool IsPreferred(const BSFastNavmeshTriHandle& arHandle, const BSNavmeshTriangle& arTriangle);
};

// Counts how much of a smoothed path runs over preferred triangles.  src: PC_PDB_2019 (name); field names reasoned
template <class PREFERRED, class FILTER>
class PathSmootherCountPreferredPercentFunctor {
public:
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType);

    FILTER* pFilter;                      // 0x00
    PREFERRED* pPreferred;                // 0x08
    NiPoint3 kLastLocation;               // 0x10
    float fPreferredLength;               // 0x1c
    float fPreferredWeight;               // 0x20
    bool bLastPreferred;                  // 0x24
};

// src: PC_PDB_2019 0x14252d5c0
template <>
bool PathSmootherCountPreferredPercentFunctor<PathTriangleArePreferredFunctor, EdgeFilterFunctor>::operator()(
    const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType)
{
    bool bResult = (*pFilter)(arSource, arDest, aEdgeType);
    const BSNavmeshTriangle* pTriangle = &arDest.pNavmesh->pTriangles[arDest.usTriangle];
    if (bResult && pTriangle) {
        bool bPreferred = pPreferred->IsPreferred(arDest, *pTriangle);
        if (bPreferred != bLastPreferred) {
            float fDX = arSource.Location.x - kLastLocation.x;
            float fDY = arSource.Location.y - kLastLocation.y;
            float fDZ = arSource.Location.z - kLastLocation.z;
            float fDistance = sqrtf(fDX * fDX + fDY * fDY + fDZ * fDZ);
            NiPoint3& rLast = kLastLocation;   // Q14: written through a reference, as the game's reload of bLastPreferred shows
            rLast.x = arSource.Location.x;
            rLast.y = arSource.Location.y;
            rLast.z = arSource.Location.z;
            fPreferredLength += (bLastPreferred ? fPreferredWeight : 1.0f) * fDistance;
            bLastPreferred = bPreferred;
        }
    }
    return bResult;
}

} // namespace
}   // namespace ns_PathSmootherCountPreferredPercentFunctor_operator_call_PathTriangleArePreferredFunctor
