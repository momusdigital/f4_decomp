// Functions of bspathfinding/BSPathingNodeGenerator in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include "shared/FindMatchingEdgeFunctorUseHandles.h"

// @f4 0x142557be0  bspathfinding/BSPathingNodeGenerator.cpp:544
struct GroundPathRayValidator;

extern const float real_43340000;  // the height tolerance

// src: RTTI (slot 2 of GroundPathRayValidator's vtable); the function's name is not known. Accepts the step when the
// height of the end point (+0x20) differs from the start point's (+0xC) by less than the tolerance real_43340000.
bool GroundPathRayValidator_ValidateCastResult(GroundPathRayValidator* object, const char* start, const char* end)
{
    return !(fabsf(*reinterpret_cast<const float*>(end + 0x20) - *reinterpret_cast<const float*>(start + 0xC)) >= real_43340000);
}

// @f4 0x142557f50  bspathfinding/BSPathingNodeGenerator.cpp:333
namespace ns_PathSmootherAddNodeForWaterPath_operator_call {
struct Position { float x, y, z; };

struct Element
{
    Element(const Element& o)
        : target(o.target), id(o.id), count(o.count)
    {
        pos.x = o.pos.x;
        pos.y = o.pos.y;
        pos.z = o.pos.z;
    }

    void* target;               // 0x00
    uint16_t id;                // 0x08
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t count;             // 0x10
    uint32_t pad14;
    Position pos;     // 0x18
};

bool BSNavmeshMath_SnapPointToPlane(const Position* pos, void* a, void* b, float* out);
bool BSNavmesh_ComputeTriangleZForLocation(void* target, uint16_t id, const Position* pos, float* out);
void BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Add(void* self, const Element* element);

class Owner
{
public:
    char pad[0x40];
    void* first;    // 0x40
    void* second;   // 0x48
    bool PathSmootherAddNodeForWaterPath_operator_call(const Element* request);
};

bool Owner::PathSmootherAddNodeForWaterPath_operator_call(const Element* request)
{
    Element intersectionLoc(*request);
    float fplaneZ = intersectionLoc.pos.z;
    float highZ = intersectionLoc.pos.z;
    if (BSNavmeshMath_SnapPointToPlane(&intersectionLoc.pos, first, second, &fplaneZ)
        && BSNavmesh_ComputeTriangleZForLocation(request->target, request->id, &request->pos, &highZ)
        && fplaneZ < highZ)
        BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Add(this, &intersectionLoc);
    return true;
}
}   // namespace ns_PathSmootherAddNodeForWaterPath_operator_call

// @f4 0x142559400  bspathfinding/BSNavmeshRaycast.h:78
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshRaycast_Cast_PathSmootherAddNodeForWaterPath {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short triangles[3];
    float height;
    unsigned int triangleFlags;
    char traversalFlags;
};

class BSNavmesh {
public:
    char pad0[0x10];
    NiPoint3* vertices;
    char pad1[0x10];
    BSNavmeshTriangle* triangles;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* navmesh;
    unsigned short triangle;
    __declspec(align(8)) int edge;
    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& o) : navmesh(o.navmesh), triangle(o.triangle), edge(o.edge) {}
    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) { navmesh = o.navmesh; triangle = o.triangle; edge = o.edge; return *this; }
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation& o) : BSFastNavmeshEdgeHandle(o), location(o.location) {}
    BSFastNavmeshEdgeLocation& operator=(const BSFastNavmeshEdgeLocation& o) { BSFastNavmeshEdgeHandle::operator=(o); location = o.location; return *this; }
};

struct BSNavmeshRaycast {
    const BSFastNavmeshEdgeLocation& rStartLocation;
    const NiPoint3& rGoalLocation;

    template <class FindMatchingEdgeFunctor, class TraverseFunctor>
    bool Cast(FindMatchingEdgeFunctor& arFindMatchingEdgeFunctor, TraverseFunctor& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation);
};


class PathSmootherAddNodeForWaterPath {
public:
    char nodes[0x40];
    const NiPoint3* pointOnPlane;
    const NiPoint3* planeNormal;
};

extern int BSNavmesh_FindExitEdge(BSNavmesh *self, unsigned short aTriIndex, class NiPoint3 const & arRayStart, class NiPoint3 const & arRayEnd, class NiPoint3 & arOUTIntersectionPoint);
extern int BSNavmesh_GetEdgeType(struct BSFastNavmeshEdgeHandle const & arEdge);
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(struct BSFastNavmeshEdgeHandle const & arThisEdge, struct BSFastNavmeshEdgeHandle & arRetOtherEdge);
extern bool BSNavmeshMath_SnapPointToPlane(class NiPoint3 const & arPoint, class NiPoint3 const & arPointOnPlane, class NiPoint3 const & arPlaneNormal, float & arfOutPlaneZ);
extern bool BSNavmesh_ComputeTriangleZForLocation(BSNavmesh const *self, unsigned short ausTriangleIndex, class NiPoint3 const & arLocation, float & arfRetZCoord);
extern unsigned int BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Add(void *self, struct BSFastNavmeshEdgeLocation const & aValue);
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *self, unsigned short ausTriIndex, int aiEdgeIndex, class NiPoint3 * apRetVert1, class NiPoint3 * apRetVert2);
extern bool BSNavmeshMath_LineSegmentToLine2DIntersection(class NiPoint3 const & arSegment1, class NiPoint3 const & arSegment2, class NiPoint3 const & arLine1, class NiPoint3 const & arLine2, float & arfReturnParameter);

extern float BSNavmeshRaycast_fEpsilonSC;

// src: PC_PDB_2019 0x142559400
template <class FindMatchingEdgeFunctor, class TraverseFunctor>
bool BSNavmeshRaycast::Cast(FindMatchingEdgeFunctor& arFindMatchingEdgeFunctor, TraverseFunctor& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation)
{
    bool result = rStartLocation.navmesh != 0;
    if (result) {
        NiPoint3 rayStart = rStartLocation.location;
        NiPoint3 rayEnd = rGoalLocation;
        BSFastNavmeshEdgeLocation hcurrentEdge = rStartLocation;
        BSFastNavmeshEdgeHandle hmatchingEdge;
        NiPoint3 edgeVert1;
        NiPoint3 edgeVert0;
        float fsegmentParameter;
        float ftriZ;
        unsigned int count = 0;
        do {
            hcurrentEdge.edge = BSNavmesh_FindExitEdge(hcurrentEdge.navmesh, hcurrentEdge.triangle, rayStart, rayEnd, hcurrentEdge.location);
            if (hcurrentEdge.edge == -1)
                break;
            result = ++count < 1000;
            if (!result)
                break;
            int type = BSNavmesh_GetEdgeType(hcurrentEdge);
            if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hcurrentEdge, hmatchingEdge)) {
                result = false;
                break;
            }
            BSFastNavmeshEdgeLocation loc = hcurrentEdge;
            float planeZ = hcurrentEdge.location.z;
            ftriZ = hcurrentEdge.location.z;
            if (BSNavmeshMath_SnapPointToPlane(loc.location, *arTraverseFunctor.pointOnPlane, *arTraverseFunctor.planeNormal, planeZ)
                && BSNavmesh_ComputeTriangleZForLocation(hcurrentEdge.navmesh, hcurrentEdge.triangle, hcurrentEdge.location, ftriZ)
                && planeZ < ftriZ)
                BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Add(&arTraverseFunctor, loc);
            result = true;
            if (type != -1) {
                result = BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.navmesh, hmatchingEdge.triangle, hmatchingEdge.edge, &edgeVert0, &edgeVert1);
                if (!result)
                    break;
                fsegmentParameter = 0.5f;
                BSNavmeshMath_LineSegmentToLine2DIntersection(edgeVert0, edgeVert1, rayStart, rayEnd, fsegmentParameter);
                if (fsegmentParameter > 1.0f)
                    fsegmentParameter = 1.0f;
                else if (fsegmentParameter < 0.0f)
                    fsegmentParameter = 0.0f;
                NiPoint3 d = edgeVert1 - edgeVert0;
                rayStart = edgeVert0 + d * fsegmentParameter;
                const BSNavmeshTriangle& tri = hmatchingEdge.navmesh->triangles[hmatchingEdge.triangle];
                const NiPoint3* verts = hmatchingEdge.navmesh->vertices;
                NiPoint3 c = verts[tri.vertices[0]]; c += verts[tri.vertices[1]]; c += verts[tri.vertices[2]]; c *= 0.333333f;
                rayStart = (c - rayStart) * BSNavmeshRaycast_fEpsilonSC + rayStart;
                NiPoint3 r = rayEnd - rayStart; float cross = r.y * d.x - r.x * d.y;
                if (!(cross > 0.0f))
                    rayEnd = rayStart;
            }
            hcurrentEdge.navmesh = hmatchingEdge.navmesh;
            hcurrentEdge.triangle = hmatchingEdge.triangle;
            hcurrentEdge.edge = hmatchingEdge.edge;
        } while (hcurrentEdge.edge != -1);
        arOutLocation = hcurrentEdge;

        if (result) {
            arOutLocation.edge = -1;
            fsegmentParameter = rayEnd.z;
            BSNavmesh_ComputeTriangleZForLocation(arOutLocation.navmesh, arOutLocation.triangle, rayEnd, fsegmentParameter);
            arOutLocation.location.x = rayEnd.x;
            arOutLocation.location.y = rayEnd.y;
            arOutLocation.location.z = fsegmentParameter;
        }
    }
    return result;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, PathSmootherAddNodeForWaterPath>(FindMatchingEdgeFunctorUseHandles&, PathSmootherAddNodeForWaterPath&, BSFastNavmeshEdgeLocation&);
}   // namespace ns_BSNavmeshRaycast_Cast_PathSmootherAddNodeForWaterPath
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
