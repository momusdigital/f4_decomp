// Functions of bspathfinding/BSDynamicNavmesh in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <math.h>
#include <float.h>
#include "NiPoint3A.h"
#include "shared/BSTArrayIterator.h"
#include "types/bhkWorld.h"
#include "types/TESObjectCELL.h"
#include "types/BSNavmeshTriangle.h"

// @f4 0x1424d8b40  bspathfinding/BSDynamicNavmesh.cpp:2558
namespace ns_DynamicNavmesh_UpdateNavmeshZBoundsForXYRange {
template <class T> inline T NiMin(T a, T b) { return a < b ? a : b; }
template <class T> inline T NiMax(T a, T b) { return a > b ? a : b; }

struct NavMeshVertex
{
    NiPoint3 Location;
};

class NavMesh
{
public:
    NavMeshVertex* VerticesBegin() { return uiNumVertices == 0 ? 0 : pVertices; }
    NavMeshVertex* VerticesEnd() { return uiNumVertices == 0 ? 0 : pVertices + uiNumVertices; }

    char pad00[0x38];
    NavMeshVertex* pVertices;           // 0x38 (BSTArray<NavMeshVertex> data)
    char pad40[0x48 - 0x40];
    uint32_t uiNumVertices;             // 0x48 (BSTArray<NavMeshVertex> size)
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RC>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class DynamicNavmesh
{
private:
    bool UpdateNavmeshZBoundsForXYRange(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh,
                                        NiPoint3& arINOUTMinBounds, NiPoint3& arINOUTMaxBounds);
};

// src: PC_PDB_2019 0x1424d8b40
bool DynamicNavmesh::UpdateNavmeshZBoundsForXYRange(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh,
                                                    NiPoint3& arINOUTMinBounds, NiPoint3& arINOUTMaxBounds)
{
    bool bFound = false;
    NavMesh* pNavmesh = arspNavmesh.pPtr;
    arINOUTMinBounds.z = 3.402823466e+38f;
    arINOUTMaxBounds.z = -3.402823466e+38f;
    NavMeshVertex* pIter = pNavmesh->VerticesBegin();
    NavMeshVertex* pEnd = pNavmesh->VerticesEnd();
    for (; pIter != pEnd; ++pIter)
    {
        if (!(pIter->Location.x >= arINOUTMinBounds.x) || pIter->Location.x > arINOUTMaxBounds.x
            || !(pIter->Location.y >= arINOUTMinBounds.y) || pIter->Location.y > arINOUTMaxBounds.y)
            continue;
        arINOUTMinBounds.z = NiMin(arINOUTMinBounds.z, pIter->Location.z);
        arINOUTMaxBounds.z = NiMax(arINOUTMinBounds.z, pIter->Location.z);
        bFound = true;
    }
    return bFound;
}
}   // namespace ns_DynamicNavmesh_UpdateNavmeshZBoundsForXYRange

// @f4 0x1424e0880  bspathfinding/BSDynamicNavmesh.cpp:1234
namespace ns_DynamicNavmesh_BuildThread_InjectNewNavmeshes_NavmeshInjection_GetMinHeight {

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

extern const float real_7f7fffff;  // the starting value (the largest float)

// Reasoned layout: an element with its distance at +0xE8.
struct NavmeshEntry {
    uint8_t pad00[0xe8];
    float fDistance;  // E8
};

// Reasoned layout: the dynamic navmesh owner with its entry array at +0xA8.
struct OperationRecord {
    uint8_t pad00[0xa8];
    BSTArray<NavmeshEntry*, BSTArrayHeapAllocator> Entries;  // A8
};

// Reasoned layout: the closure (captures the owner).
struct NavmeshInjection {
    OperationRecord* pParentRecord;
    float GetMinHeight() const;
};

// src: inferred 0x1424e0880 (BSDynamicNavmesh.cpp, no symbol): the smallest entry distance.
float NavmeshInjection::GetMinHeight() const
{
    float fMin = real_7f7fffff;
    BSTArray<NavmeshEntry*, BSTArrayHeapAllocator>& rEntries = pParentRecord->Entries;
    auto current = rEntries.begin();
    const auto last = rEntries.end();
    for (; current != last; ++current) {
        const float fDistance = (*current)->fDistance;
        if (fDistance < fMin)
            fMin = fDistance;
    }
    return fMin;
}
}   // namespace ns_DynamicNavmesh_BuildThread_InjectNewNavmeshes_NavmeshInjection_GetMinHeight

// @f4 0x1424e08e0  bspathfinding/BSDynamicNavmesh.cpp:1443
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_AreEdgesConnectable {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

struct BSNavmeshVertex { NiPoint3 location; };

struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short triangles[3];
    float height;
    unsigned triangleFlags;
    signed char traversalFlags;
};

class BSNavmesh {
public:
    char meshHeader[0x10];
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> triangles;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* navmesh;
    unsigned short triangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
    void GetVertices(const BSNavmesh* mesh, NiPoint3& first, NiPoint3& second) const {
        const BSNavmeshTriangle& tri =
            static_cast<const BSNavmeshTriangle*>(mesh->triangles.QBuffer())[triangle];
        unsigned i = static_cast<unsigned>(edge), j = (edge + 1) % 3;
        unsigned a = tri.vertices[i], b = tri.vertices[j];
        const BSNavmeshVertex* verts =
            static_cast<const BSNavmeshVertex*>(mesh->vertices.QBuffer());
        first = verts[a].location;
        second = verts[b].location;
    }
};


class TES { public: TESObjectCELL* GetCurrentCell(); };
extern TES* tes_2;
class BSNavmeshMath {
public:
    static void ClosestPointBetweenSegments(
        const NiPoint3&, const NiPoint3&, const NiPoint3&, const NiPoint3&,
        float&, NiPoint3&, float&, NiPoint3&);
};
extern bool DoPhysicsTrace(bhkWorld*, const NiPoint3&, const NiPoint3&, const NiPoint3&, const NiPoint3&);

extern const float real_42800000;
static inline float Length(const NiPoint3& delta) { return sqrtf(delta.Dot(delta)); }
static inline float MinHeight(float a, float b) { return a < b ? a : b; }
static inline float MaxHeight(float a, float b) { return a > b ? a : b; }

// src: PC_PDB_2019 0x1424e08e0
bool AreEdgesConnectable(const BSFastNavmeshEdgeHandle& arEdgeA, const BSFastNavmeshEdgeHandle& arEdgeB) {
    bool result = false;
    const BSNavmesh* meshA = arEdgeA.navmesh;
    if (meshA) {
        const BSNavmesh* meshB = arEdgeB.navmesh;
        if (meshB && meshA != meshB) {
            NiPoint3 vertPosA0, vertPosA1, vertPosB0, vertPosB1;
            arEdgeA.GetVertices(meshA, vertPosA0, vertPosA1);
            arEdgeB.GetVertices(meshB, vertPosB0, vertPosB1);

            float minA = MinHeight(vertPosA0.z, vertPosA1.z);
            float maxA = MaxHeight(vertPosA0.z, vertPosA1.z);
            float minB = MinHeight(vertPosB0.z, vertPosB1.z);
            float maxB = MaxHeight(vertPosB0.z, vertPosB1.z);
            float zGap = MaxHeight(fabsf(maxA - minB), fabsf(maxB - minA));

            if (zGap <= real_42800000 &&
                fabsf(Length(vertPosB1 - vertPosB0) - Length(vertPosA1 - vertPosA0)) <= 256.0f) {
                float e0t = FLT_MAX, e1t = FLT_MAX;
                NiPoint3 point0(FLT_MAX, FLT_MAX, FLT_MAX), point1(FLT_MAX, FLT_MAX, FLT_MAX);
                BSNavmeshMath::ClosestPointBetweenSegments(
                    vertPosA0, vertPosA1, vertPosB0, vertPosB1, e0t, point0, e1t, point1);
                NiPoint3 delta = point0 - point1;
                if (sqrtf(delta.SqrXYLength()) <= real_42800000) {
                    NiPoint3 dirB;
                    dirB = vertPosB1 - vertPosB0;
                    dirB.Unitize();
                    NiPoint3 dirA;
                    dirA = vertPosA1 - vertPosA0;
                    dirA.Unitize();
                    if ((-dirA).Dot(dirB) >= 0.70710677f && tes_2) {
                        TESObjectCELL* cell = tes_2->GetCurrentCell();
                        if (cell) {
                            bhkWorld* world = cell->GetbhkWorld();
                            if (DoPhysicsTrace(world, vertPosA0, vertPosA1, vertPosB0, vertPosB1))
                                result = true;
                        }
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace ns_AreEdgesConnectable
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424e0ea0  bspathfinding/BSDynamicNavmesh.cpp:1721
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_DynamicNavmesh_BuildThread_ConnectExternalPortals_ValidPortalLink_CalculateScore {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS


// One of the navmesh's element arrays: the element block first, then its capacity and count.
// src: reasoned
template <class T>
struct BSNavmeshArray
{
    T* pBlock;
    unsigned int uiCapacity;
    unsigned int uiCount;
    void* pAllocator;
};

// src: reasoned
struct BSNavmesh
{
    void* pVtbl;
    void* pRefCounted;
    BSNavmeshArray<NiPoint3> Vertices;
    BSNavmeshArray<BSNavmeshTriangle> Triangles;
};

// src: reasoned (type name in the PDB scope list; fields reasoned from use)
struct __declspec(align(8)) BSFastNavmeshVertHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

// src: reasoned (name from the symbol map binding 0x1424c7ba0)
class BSNavmeshMath
{
public:
    static void ClosestPointBetweenSegments(const NiPoint3& arEdgeAPoint0, const NiPoint3& arEdgeAPoint1,
                                            const NiPoint3& arEdgeBPoint0, const NiPoint3& arEdgeBPoint1,
                                            float& arE0t, NiPoint3& arPoint0, float& arE1t, NiPoint3& arPoint1);
};

// src: PC_PDB_2019 0x1424e0ea0
struct ValidPortalLink
{
    struct Edge
    {
        BSFastNavmeshVertHandle Tri;
        unsigned int uiEdge;
    };

    Edge EdgeA;
    Edge EdgeB;
    float fScore;

    float CalculateScore();
};

// src: PC_PDB_2019 0x1424e0ea0
float ValidPortalLink::CalculateScore()
{
    BSNavmesh* pMeshA = EdgeA.Tri.pNavMesh;
    BSNavmesh* pMeshB = EdgeB.Tri.pNavMesh;
    fScore = -FLT_MAX;
    if (pMeshA && pMeshB)
    {
        const BSNavmeshTriangle* pTriA = &pMeshA->Triangles.pBlock[EdgeA.Tri.usTriangle];
        const BSNavmeshTriangle* pTriB = &pMeshB->Triangles.pBlock[EdgeB.Tri.usTriangle];
        if (pTriA && pTriB)
        {
            unsigned int uiNextEdgeA = (int)(EdgeA.uiEdge + 1) % 3;
            const NiPoint3* pA0 = &pMeshA->Vertices.pBlock[pTriA->Vertices[EdgeA.uiEdge]];
            const NiPoint3* pA1 = &pMeshA->Vertices.pBlock[pTriA->Vertices[uiNextEdgeA]];
            unsigned int uiNextEdgeB = (int)(EdgeB.uiEdge + 1) % 3;
            const NiPoint3* pB0 = &pMeshB->Vertices.pBlock[pTriB->Vertices[EdgeB.uiEdge]];
            const NiPoint3* pB1 = &pMeshB->Vertices.pBlock[pTriB->Vertices[uiNextEdgeB]];
            if (pA0 && pA1 && pB0 && pB1)
            {
                NiPoint3 edgeAPoint0 = *pA0;
                NiPoint3 edgeAPoint1 = *pA1;
                NiPoint3 edgeADir;
                edgeADir = edgeAPoint1 - edgeAPoint0;
                float fLengthA = edgeADir.UnitizeGetLength();

                NiPoint3 edgeBPoint0 = *pB0;
                NiPoint3 edgeBPoint1 = *pB1;
                NiPoint3 edgeBDir;
                edgeBDir = edgeBPoint1 - edgeBPoint0;
                float fLengthB = edgeBDir.UnitizeGetLength();

                float fAlignment = fabsf(edgeADir.x * edgeBDir.x + edgeADir.y * edgeBDir.y + edgeADir.z * edgeBDir.z);

                float e0t = FLT_MAX;
                float e1t = FLT_MAX;
                NiPoint3 point0(FLT_MAX, FLT_MAX, FLT_MAX);
                NiPoint3 point1(FLT_MAX, FLT_MAX, FLT_MAX);
                BSNavmeshMath::ClosestPointBetweenSegments(edgeAPoint0, edgeAPoint1, edgeBPoint0, edgeBPoint1,
                                                           e0t, point0, e1t, point1);

                float fDeltaX = point0.x - point1.x;
                float fDeltaY = point0.y - point1.y;
                float fDistance = sqrtf(fDeltaX * fDeltaX + fDeltaY * fDeltaY);
                float fLengthDelta = fabsf(fLengthB - fLengthA);

                if (fLengthDelta > 256.0f || fDistance > 64.0f)
                {
                    fScore = -FLT_MAX;
                }
                else
                {
                    float fLengthScore = 256.0f - fLengthDelta;
                    if (fLengthScore < 0.0f)
                        fLengthScore = 0.0f;
                    float fDistanceScore = 64.0f - fDistance;
                    fScore = fAlignment * 512.0f + fLengthScore + (fDistanceScore < 0.0f ? 0.0f : fDistanceScore);
                }
            }
        }
    }
    return fScore;
}
}   // namespace ns_DynamicNavmesh_BuildThread_ConnectExternalPortals_ValidPortalLink_CalculateScore
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424e4db0  bspathfinding/BSDynamicNavmesh.cpp:567
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#define NIPOINT3A_SPECIAL_MEMBERS

namespace {
static inline float Dot3(__m128 a, __m128 b)
{
    __m128 m = _mm_mul_ps(a, b);
    __m128 s = _mm_shuffle_ps(m, m, 0x99);
    m = _mm_add_ss(m, s);
    s = _mm_shuffle_ps(s, s, 0x55);
    m = _mm_add_ss(m, s);
    return _mm_cvtss_f32(_mm_shuffle_ps(m, m, 0));
}

static inline float SqrLen3(__m128 a)
{
    __m128 m = _mm_mul_ps(a, a);
    __m128 s = _mm_shuffle_ps(m, m, 0x99);
    m = _mm_add_ss(m, s);
    s = _mm_shuffle_ps(s, s, 0x55);
    m = _mm_add_ss(m, s);
    return _mm_cvtss_f32(m);
}

// src: PC_PDB_2019 0x1424e4db0
bool CanBreakEdgeNearPoint(const NiPoint3A& arPoint, const NiPoint3A& arSegmentStart,
    const NiPoint3A& arSegmentEnd, NiPoint3A& arOUTNewVertLoc)
{
    const __m128 toPoint = arPoint - arSegmentStart;
    const NiPoint3A segment = arSegmentEnd - arSegmentStart;
    const float t = Dot3(toPoint, segment) / SqrLen3(segment);
    if (!(t > 0.0f) || t >= 1.0f)
        return false;

    const __m128 closest = _mm_add_ps(_mm_mul_ps(_mm_loadu_ps(&segment.x), _mm_set1_ps(t)), arSegmentStart);
    const __m128 closestPointOnSegment = closest;
    if (!(SqrLen3(_mm_sub_ps(closest, arSegmentStart)) > 25.0f)
        || !(SqrLen3(_mm_sub_ps(closest, arSegmentEnd)) > 25.0f)
        || fabsf(closestPointOnSegment.m128_f32[2] - arPoint.z) >= 32.0f)
        return false;

    const __m128 delta = _mm_sub_ps(closest, arPoint);
    const float dx = _mm_cvtss_f32(delta);
    const float dy = _mm_cvtss_f32(_mm_shuffle_ps(delta, delta, _MM_SHUFFLE(1, 1, 1, 1)));
    if (dy * dy + dx * dx >= 1024.0f)
        return false;

    _mm_store_ps(&arOUTNewVertLoc.x, closest);
    return true;
}
}
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
