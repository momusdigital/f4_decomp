// Functions of bspathfinding/BSNavmesh in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray_inst.h"
#include <float.h>
#include <math.h>
#include "BSIntrusiveRefCounted.h"
#include <cmath>
#include "NiPoint3A.h"
#include <DirectXMath.h>
#include <intrin.h>
#include "shared/FindTriangleForLocationFilter.h"
#include "shared/BSNavmeshEdgeExtraInfo.h"
#include "NiPointer.h"
#include "types/BSNavmeshTriangle.h"
#include "types/BSNavmeshVertex.h"
#include "types/BSNavmeshMath.h"
#include "types/BSNavmeshGrid.h"
#include "types/BSNavmeshTriangleDoorPortal.h"
#include "types/BSNavmeshClosedDoorInfo.h"
#include "types/BSNavmeshCoverEdge.h"

// @f4 0x1424b06b0  bspathfinding/BSNavmesh.cpp:1189
namespace ns_BSNavmesh_ComputeLogicalBounds {
struct BSNavmeshVertex {
    NiPoint3 location;
};
struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short triangles[3];
    float fCeiling;
    unsigned char pad[8];
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned int i) { return data[i]; }
    const T& operator[](unsigned int i) const { return static_cast<const T*>(data)[i]; }
};


class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    unsigned int GetTriangleCount() const { return Triangles.size; }
    const BSNavmeshTriangle& GetTriangle(unsigned short aTriangle) const { return Triangles[aTriangle]; }
    const NiPoint3& GetVertexLocation(unsigned short aVertex) const { return Vertices[aVertex].location; }
    bool ComputeLogicalBounds(NiPoint3& arRetMin, NiPoint3& arRetMax);
};

// src: PC_PDB_2019 0x1424b06b0
// Q14: member-wise point copies (the game's NiPoint3 copies member by member here; the shared header's is trivial)
bool BSNavmesh::ComputeLogicalBounds(NiPoint3& arRetMin, NiPoint3& arRetMax) {
    if (GetTriangleCount()) {
        const NiPoint3& first = GetVertexLocation(GetTriangle(0).vertices[0]);
        NiPoint3 max; max.x = first.x; max.y = first.y; max.z = first.z;
        NiPoint3 min; min.x = max.x; min.y = max.y; min.z = max.z;
        for (unsigned int i = 0; i < GetTriangleCount(); ++i) {
            const BSNavmeshTriangle& tri = GetTriangle((unsigned short)i);
            for (int j = 0; j < 3; ++j) {
                const NiPoint3& loc = GetVertexLocation(tri.vertices[j]);
                NiPoint3 v; v.x = loc.x; v.y = loc.y; v.z = loc.z;
                float top = (tri.fCeiling == 3.402823466e+38f) ? 3.402823466e+38f : tri.fCeiling + v.z;
                if (!(v.x >= min.x)) min.x = v.x;
                if (!(v.y >= min.y)) min.y = v.y;
                if (!(v.z >= min.z)) min.z = v.z;
                if (v.x > max.x) max.x = v.x;
                if (v.y > max.y) max.y = v.y;
                if (top > max.z) max.z = top;
            }
        }
        arRetMin.x = min.x; arRetMin.y = min.y; arRetMin.z = min.z;
        arRetMax.x = max.x; arRetMax.y = max.y; arRetMax.z = max.z;
        return true;
    }
    return false;
}
}   // namespace ns_BSNavmesh_ComputeLogicalBounds

// @f4 0x1424b1cd0  bspathfinding/BSNavmesh.cpp:1580
namespace ns_BSNavmesh_GetBounds {
extern float real_7f7fffff;


struct BSNavmesh {
    uint8_t unk00[0xd0];
    uint32_t flag;
    uint8_t unkD4[0x08];
    NiPoint3 position;
    NiPoint3 rotation;
    bool GetBounds(NiPoint3& outPos, NiPoint3& outRot);
};

bool BSNavmesh::GetBounds(NiPoint3& aRetMin, NiPoint3& aRetMax)
{
    aRetMin.x = position.x;
    aRetMin.y = position.y;
    aRetMin.z = position.z;
    aRetMax.x = rotation.x;
    aRetMax.y = rotation.y;
    aRetMax.z = rotation.z;

    if (flag == 0 && real_7f7fffff == position.x)
        return false;

    return true;
}
}   // namespace ns_BSNavmesh_GetBounds

// @f4 0x1424b2160  bspathfinding/BSNavmesh.cpp:1901
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_GetClosestVertex {
#define NIPOINT3_SPECIAL_MEMBERS

struct BSNavmeshVertex {
    NiPoint3 location;
};

struct BSNavmeshTriangle {
    unsigned short vertices[3], triangles[3];
    float height;
    unsigned int triangleFlags;
    signed char traversalFlags;
};

struct BSNavmesh {
    virtual ~BSNavmesh();
    NiPoint3 GetClosestVertex(unsigned short apTriangle, unsigned short apGoal) const;
    NiPoint3 GetCircumCenter(unsigned short index) const;
    unsigned int refCount;
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

extern const __m128 DirectX_g_XMInfinity;  // Positive infinity in every lane.
extern const __m128 xmm_3f0000003f0000003f0000003f000000;  // One half in every lane.

static inline __m128 asVector(const NiPoint3& p) {
    // Only the three spatial coordinates participate in length comparisons.
    __m128 v;
    v.m128_f32[0] = p.x;
    v.m128_f32[1] = p.y;
    v.m128_f32[2] = p.z;
    return v;
}

static inline __m128 sumSquared(__m128 v) {
    __m128 square = _mm_mul_ps(v, v);
    __m128 other = _mm_shuffle_ps(square, square, 0x66);
    square = _mm_add_ss(square, other);
    other = _mm_shuffle_ps(other, other, 0x55);
    square = _mm_add_ss(square, other);
    return square;
}

static inline float length3(__m128 v) {
    __m128 square = sumSquared(v);
    __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(square, square, 0));
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(length, DirectX_g_XMInfinity), length));
}

static inline bool outside(float value, float a, float b) {
    return (value > a && value > b) || (value < a && value < b);
}

// src: PC_PDB_2019 0x1424b2160
NiPoint3 BSNavmesh::GetClosestVertex(unsigned short apTriangle, unsigned short apGoal) const {
    __m128 target = asVector(GetCircumCenter(apGoal));
    const BSNavmeshTriangle& triangle = static_cast<const BSNavmeshTriangle*>(Triangles.data)[apTriangle];
    __m128 a = asVector(static_cast<const BSNavmeshVertex*>(Vertices.data)[triangle.vertices[0]].location);
    __m128 b = asVector(static_cast<const BSNavmeshVertex*>(Vertices.data)[triangle.vertices[1]].location);
    __m128 c = asVector(static_cast<const BSNavmeshVertex*>(Vertices.data)[triangle.vertices[2]].location);

    float distA = length3(_mm_sub_ps(a, target));
    float distB = length3(_mm_sub_ps(b, target));
    float distC = length3(_mm_sub_ps(c, target));

    // Express each corner relative to the first vertex before forming the edge offsets.
    __m128 start = _mm_sub_ps(a, a);
    __m128 endB = _mm_sub_ps(b, a);
    __m128 endC = _mm_sub_ps(c, a);
    float zero = 0.0f;
    float lenB = length3(endB);
    float lenC = length3(endC);
    __m128 ab = _mm_mul_ps(_mm_sub_ps(start, endB), xmm_3f0000003f0000003f0000003f000000);
    __m128 bc = _mm_mul_ps(_mm_sub_ps(endB, endC), xmm_3f0000003f0000003f0000003f000000);
    __m128 ca = _mm_mul_ps(_mm_sub_ps(endC, start), xmm_3f0000003f0000003f0000003f000000);
    float lenAB = length3(ab);
    float lenBC = length3(bc);
    float lenCA = length3(ca);

    if (outside(lenAB, zero, lenB))
        ab = _mm_mul_ps(_mm_sub_ps(endB, start), xmm_3f0000003f0000003f0000003f000000);
    ab = _mm_add_ps(ab, a);
    float distAB = length3(_mm_sub_ps(ab, target));

    if (outside(lenBC, lenB, lenC))
        bc = _mm_mul_ps(_mm_sub_ps(endC, endB), xmm_3f0000003f0000003f0000003f000000);
    bc = _mm_add_ps(bc, a);
    float distBC = length3(_mm_sub_ps(bc, target));

    if (outside(lenCA, zero, lenC))
        ca = _mm_mul_ps(_mm_sub_ps(start, endC), xmm_3f0000003f0000003f0000003f000000);
    ca = _mm_add_ps(ca, a);
    float distCA = length3(_mm_sub_ps(ca, target));

    __m128 edge;
    if (distAB < distBC && distAB < distCA)
        edge = ab;
    else if (distBC < distCA)
        edge = bc;
    else
        edge = ca;

    __m128 vertex;
    if (distA < distB && distA < distC)
        vertex = a;
    else if (distB < distC)
        vertex = b;
    else
        vertex = c;

    __m128 edgeSquare = sumSquared(edge);
    edgeSquare = _mm_sqrt_ps(_mm_shuffle_ps(edgeSquare, edgeSquare, 0));
    __m128 vertexSquare = sumSquared(vertex);
    __m128 edgeMask = _mm_cmpneq_ps(edgeSquare, DirectX_g_XMInfinity);
    float edgeLength = _mm_cvtss_f32(_mm_and_ps(edgeMask, edgeSquare));
    target = _mm_sqrt_ps(_mm_shuffle_ps(vertexSquare, vertexSquare, 0));
    __m128 vertexMask = _mm_cmpneq_ps(target, DirectX_g_XMInfinity);
    float vertexLength = _mm_cvtss_f32(_mm_and_ps(vertexMask, target));
    if (edgeLength < vertexLength)
        return NiPoint3(edge.m128_f32[0], edge.m128_f32[1], edge.m128_f32[2]);
    return NiPoint3(vertex.m128_f32[0], vertex.m128_f32[1], vertex.m128_f32[2]);
}
}   // namespace ns_BSNavmesh_GetClosestVertex
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424b2700  bspathfinding/BSNavmesh.cpp:1603
namespace ns_BSNavmesh_FindTriangleForLocation_float {

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(data)[index]; }
};

struct BSNavmeshGrid {
    void GetTriangleData(const NiPoint3& location, const BSTArray<unsigned short>*& triangles) const;
};

struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short neighbors[3];
    enum Flags : unsigned int {
        Disabled = 1
    };

    bool IsDisabled() const
    {
        return (flags & Disabled) != 0;
    }

    float planeData;
    unsigned int edgeFlags : 5;
    Flags flags : 27;
    unsigned char traversalData;
};

class BSNavmesh {
public:
    unsigned short FindTriangleForLocation(const NiPoint3& location, FindTriangleForLocationFilter& filter, float& distance) const;
    bool IsPointInsideTriangle(unsigned short triangle, const NiPoint3& location, FindTriangleForLocationFilter& filter, float& distance) const;

private:
    unsigned char meshData[0x28];
    BSTArray<BSNavmeshTriangle> triangles;
    unsigned char pathingData[0x90];
    BSNavmeshGrid grid;
};

// src: reasoned name, confirmed by the registered symbol
unsigned short BSNavmesh::FindTriangleForLocation(const NiPoint3& arLocation, FindTriangleForLocationFilter& arFilter, float& arfOutZDiff) const
{
    const unsigned short invalidTriangle = 0xffff;
    unsigned short closestTriangle = invalidTriangle;
    float closestDistance = FLT_MAX;
    const BSTArray<unsigned short>* ptriArray = 0;
    grid.GetTriangleData(arLocation, ptriArray);
    if (ptriArray) {
        const unsigned candidateCount = ptriArray->size;
        bool found = false;
        for (unsigned index = 0; index < candidateCount; ++index) {
            if (found) {
                break;
            }
            const unsigned short triangle = (*ptriArray)[index];
            float fzdiff;
            const BSNavmeshTriangle& candidate = triangles[triangle];
            if (candidate.IsDisabled()) {
                continue;
            }
            if (IsPointInsideTriangle(triangle, arLocation, arFilter, fzdiff)) {
                fzdiff = fabsf(fzdiff);
                if (fzdiff < closestDistance) {
                    closestTriangle = triangle;
                    closestDistance = fzdiff;
                    found = fzdiff < 1.0f;
                }
            }
        }
        if (closestTriangle != invalidTriangle) {
            arfOutZDiff = closestDistance;
        }
    }
    return closestTriangle;
}
}   // namespace ns_BSNavmesh_FindTriangleForLocation_float

// @f4 0x1424b28d0  bspathfinding/BSNavmesh.cpp:1683
namespace ns_BSNavmesh_FindClosestTriangleForLocation_FindTriangleForLocationFilter {
class NiPoint3 {
public:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3& operator+=(const NiPoint3& point)
    {
        x += point.x;
        y += point.y;
        z += point.z;
        return *this;
    }

    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& point) const
    {
        return NiPoint3(x - point.x, y - point.y, z - point.z);
    }

    float SqrLength() const { return x * x + y * y + z * z; }

    float x;
    float y;
    float z;
};

class BSNavmesh;

struct FindTriangleForLocationFilter {
    virtual ~FindTriangleForLocationFilter();
    virtual bool operator()(const NiPoint3& location, const BSNavmesh& mesh, unsigned short triangle, const NiPoint3& closestPoint);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(data)[index]; }
};

struct BSNavmeshGrid {
    void GetTriangleData(const NiPoint3& location, const BSTArray<unsigned short>*& triangles) const;
};

class BSNavmeshVertex : public NiPoint3 {};

struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short neighbors[3];

    enum Flags : unsigned int {
        Disabled = 1
    };

    bool IsDisabled() const { return (flags & Disabled) != 0; }

    float planeData;
    unsigned int edgeFlags : 5;
    Flags flags : 27;
    unsigned char traversalData;
};

class BSNavmesh {
public:
    bool FindClosestTriangleForLocation(const NiPoint3& location, FindTriangleForLocationFilter& filter, unsigned short& outTriangle,
                                        bool& outInside, float* outZDiff) const;
    bool IsPointInsideTriangle(unsigned short triangle, const NiPoint3& location, FindTriangleForLocationFilter& filter,
                               float& outZDiff) const;

private:
    unsigned char refCountedBase[0x10];
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    unsigned char extraPathingData[0x90];
    BSNavmeshGrid MeshGrid;
};

// src: reasoned name, confirmed by the registered symbol
bool BSNavmesh::FindClosestTriangleForLocation(const NiPoint3& arLocation, FindTriangleForLocationFilter& arFilter,
                                               unsigned short& arRetTriIndex, bool& arbRetOnTriangle, float* apfClosestZ) const
{
    const unsigned short invalidTriangle = 0xffff;
    unsigned short closestTriangle = invalidTriangle;
    float closestDistance = FLT_MAX;
    float closestZDiff = FLT_MAX;
    const BSTArray<unsigned short>* ptriArray = 0;
    MeshGrid.GetTriangleData(arLocation, ptriArray);
    if (ptriArray && ptriArray->size) {
        bool inside = false;
        const unsigned short candidateCount = static_cast<unsigned short>(ptriArray->size);
        bool closeEnough = false;
        for (unsigned short index = 0; index < candidateCount; ++index) {
            if (closeEnough) {
                break;
            }
            const unsigned short triangleIndex = (*ptriArray)[index];
            if (Triangles[triangleIndex].IsDisabled()) {
                continue;
            }
            float fzdiff;
            if (IsPointInsideTriangle(triangleIndex, arLocation, arFilter, fzdiff)) {
                inside = true;
                fzdiff = fabsf(fzdiff);
                if (fzdiff < closestZDiff) {
                    closestTriangle = triangleIndex;
                    closestZDiff = fzdiff;
                    if (fzdiff < 1.0f) {
                        closeEnough = true;
                    }
                }
                continue;
            }
            if (inside) {
                continue;
            }
            const BSNavmeshTriangle& triangle = Triangles[triangleIndex];
            NiPoint3 center(Vertices[triangle.vertices[0]]);
            center += Vertices[triangle.vertices[1]];
            center += Vertices[triangle.vertices[2]];
            center *= 0.333333f;
            const float distance = (center - arLocation).SqrLength();
            if (distance < closestDistance && arFilter(arLocation, *this, triangleIndex, center)) {
                closestTriangle = triangleIndex;
                closestDistance = distance;
            }
        }
        if (closestTriangle != invalidTriangle) {
            arRetTriIndex = closestTriangle;
            arbRetOnTriangle = inside;
        }
    } else {
        const unsigned short triangleCount = static_cast<unsigned short>(Triangles.size);
        for (unsigned short triangleIndex = 0; triangleIndex < triangleCount; ++triangleIndex) {
            const BSNavmeshTriangle& triangle = Triangles[triangleIndex];
            NiPoint3 center(Vertices[triangle.vertices[0]]);
            center += Vertices[triangle.vertices[1]];
            center += Vertices[triangle.vertices[2]];
            center *= 0.333333f;
            const float distance = (center - arLocation).SqrLength();
            if (distance < closestDistance && arFilter(arLocation, *this, triangleIndex, center)) {
                closestTriangle = triangleIndex;
                closestDistance = distance;
            }
        }
        if (closestTriangle != invalidTriangle) {
            arRetTriIndex = closestTriangle;
            arbRetOnTriangle = false;
        }
    }
    if (apfClosestZ) {
        *apfClosestZ = closestZDiff;
    }
    return closestTriangle != invalidTriangle;
}
}   // namespace ns_BSNavmesh_FindClosestTriangleForLocation_FindTriangleForLocationFilter

// @f4 0x1424b2d30  bspathfinding/BSNavmesh.cpp:1822
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_FindClosestOpenEdgeForLocation {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

struct BSNavmeshVertex {
  NiPoint3 location;
};

struct EdgeEndpoints {
  unsigned short start, end;
};


class BSNavmesh : public BSIntrusiveRefCounted {
public:
  virtual ~BSNavmesh();
  BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
  BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;

  const BSNavmeshTriangle &getTriangle(unsigned short index) const {
    return static_cast<const BSNavmeshTriangle *>(Triangles.data)[index];
  }
  const NiPoint3 &getVertex(unsigned short index) const {
    return static_cast<const BSNavmeshVertex *>(Vertices.data)[index].location;
  }

  EdgeEndpoints endpoints(unsigned short triangle, int edge) const {
    EdgeEndpoints out = {getTriangle(triangle).Vertices[edge],
                         getTriangle(triangle).Vertices[(edge + 1) % 3]};
    return out;
  }
  NiPoint3 edgeMidpoint(unsigned short triangle, int edge) const {
    const EdgeEndpoints endpointsForEdge = endpoints(triangle, edge);
    const NiPoint3 &a = getVertex(endpointsForEdge.start);
    const NiPoint3 &b = getVertex(endpointsForEdge.end);
    NiPoint3 sum(a.x + b.x, a.y, a.z);
    sum.y += b.y;
    sum.z += b.z;
    return sum * 0.5f;
  }
  bool FindClosestOpenEdgeForLocation(const NiPoint3 &aLocation, float afRadius,
                                      unsigned short *apRetTriIndex,
                                      int *apRetEdgeIndex,
                                      bool abFlipForStartNode);
};

// src: PC_PDB_2019 0x1424b2d30
bool BSNavmesh::FindClosestOpenEdgeForLocation(const NiPoint3 &aLocation,
                                               float afRadius,
                                               unsigned short *apRetTriIndex,
                                               int *apRetEdgeIndex,
                                               bool abFlipForStartNode) {
  float radiusSquared = afRadius * afRadius;
  unsigned short triangle = 0;
  int selected = -1;
  float best = FLT_MAX;
  float minZ = aLocation.z - 64.0f;
  float maxZ = aLocation.z + 180.0f;
  if (abFlipForStartNode) {
    minZ = aLocation.z - 180.0f;
    maxZ = aLocation.z + 64.0f;
  }
  for (unsigned i = 0; i < Triangles.size; ++i) {
    unsigned short index = static_cast<unsigned short>(i);
    const BSNavmeshTriangle &t = getTriangle(index);
    for (int edge = 0; edge < 3; ++edge) {
      if (t.Triangles[edge] != 0xffff)
        continue;
      NiPoint3 midpoint = edgeMidpoint(index, edge);
      float dx = midpoint.x - aLocation.x;
      float dy = midpoint.y - aLocation.y;
      float xSquared = dx * dx;
      float planar = xSquared + dy * dy;
      const float dz = midpoint.z - aLocation.z;
      float distance = xSquared + dy * dy + dz * dz;
      if (planar < best && ((midpoint.z < maxZ && midpoint.z > minZ) ||
                            distance <= radiusSquared - dz * dz)) {
        triangle = index;
        selected = edge;
        best = distance;
      }
    }
  }
  if (selected == -1)
    return false;
  *apRetTriIndex = triangle;
  *apRetEdgeIndex = selected;
  return true;
}
}   // namespace ns_BSNavmesh_FindClosestOpenEdgeForLocation
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424b3360  bspathfinding/BSNavmesh.cpp:2328


class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    bool ComputeTriangleZForLocation(unsigned short ausTriangleIndex, const NiPoint3& arLocation, float& arfRetZCoord) const;

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

// src: PC_PDB_2019 0x1424b3360
bool BSNavmesh::ComputeTriangleZForLocation(unsigned short ausTriangleIndex, const NiPoint3& arLocation, float& arfRetZCoord) const
{
    const BSNavmeshTriangle& tri = static_cast<const BSNavmeshTriangle*>(Triangles.data)[ausTriangleIndex];
    const BSNavmeshVertex* vertices = static_cast<const BSNavmeshVertex*>(Vertices.data);
    const NiPoint3& location = vertices[tri.Vertices[0]].Location;
    // Q14: the first vertex's y is read before the other two are bound: the order of these reads decides
    // which values the compiler keeps in callee-saved registers (the result pointer in rbx, the vertex 1 index in r9).
    const float y0 = location.y;
    const NiPoint3& location2 = vertices[tri.Vertices[1]].Location;
    const NiPoint3& location3 = vertices[tri.Vertices[2]].Location;

    // Twice the signed xy area of the triangle.
    float det = (location2.x - location.x) * (location3.y - y0) - (location3.x - location.x) * (location2.y - y0);
    if (fabsf(det) > 0.01f) {
        float invDet = 1.0f / det;
        // Differences from the location, grouped by coordinate.
        float dx1 = location2.x - arLocation.x;
        float dx2 = location3.x - arLocation.x;
        float dy1 = location2.y - arLocation.y;
        float dy2 = location3.y - arLocation.y;
        float dx0 = location.x - arLocation.x;
        float dy0 = y0 - arLocation.y;

        // Barycentric coordinates in the xy plane: the area opposite each vertex over the triangle's area.
        float w0 = (dx1 * dy2 - dx2 * dy1) * invDet;
        float w1 = (dx2 * dy0 - dx0 * dy2) * invDet;
        float w2 = (dx0 * dy1 - dx1 * dy0) * invDet;

        arfRetZCoord = w0 * location.z + w1 * location2.z + w2 * location3.z;
        return true;
    }
    return false;
}

// @f4 0x1424b3720  bspathfinding/BSNavmesh.cpp:2431
namespace ns_BSNavmesh_FindRandomPointAroundRadius {
// src: PDB 1.10.155
class BSNavmesh
{
public:
    void *pVtbl; // 0
    bool FindRandomPointAroundRadius(const NiPoint3 &aStartLocation, float aRadius, NiPoint3 *apRet1);
};


// src: PDB 1.10.155
struct BSPathing
{
    void *pVtbl;                                         // 0
    FindTriangleForLocationFilter DefaultTriangleFilter; // 8
};

extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;  // src: PDB 1.10.155
extern const float NiPoint3_ZERO; // NiPoint3::ZERO.x, src: PDB 1.10.155
extern const float NiPoint3_ZERO_y; // NiPoint3::ZERO.y
extern const float NiPoint3_ZERO_z; // NiPoint3::ZERO.z

unsigned int BSRandom_UnsignedInt();
float BSRandom_Float(float aMin, float aMax);
unsigned short BSNavmesh_FindTriangleForLocation_float(BSNavmesh *pMesh, NiPoint3 &aLocation, FindTriangleForLocationFilter &aFilter, float &arOutZDiff);
NiPoint3 *BSNavmesh_MoveAwayFromEdge(BSNavmesh *pMesh, NiPoint3 &aLocation, NiPoint3 &aTarget, float aRadius);

// src: PC_PDB_2019 0x1424b3720
bool BSNavmesh::FindRandomPointAroundRadius(const NiPoint3 &aStartLocation, float aRadius, NiPoint3 *apRet1)
{
    float arfOutZDiff;
    NiPoint3 testpoint;
    testpoint.x = NiPoint3_ZERO;
    testpoint.y = NiPoint3_ZERO_y;
    testpoint.z = NiPoint3_ZERO_z;
    NiPoint3 arLocation;
    bool result = false;
    unsigned int iAttempt = 0;
    while (!result)
    {
        float fOffsetX = BSRandom_Float(-aRadius, aRadius);
        float fOffsetY = sqrtf(aRadius * aRadius - fOffsetX * fOffsetX);
        if (BSRandom_UnsignedInt() < 0x7FFFFFFF)
            fOffsetY = fOffsetY * -1.0f;
        testpoint.x = fOffsetX;
        testpoint.y = fOffsetY;
        arLocation.x = testpoint.x + aStartLocation.x;
        arLocation.y = testpoint.y + aStartLocation.y;
        arLocation.z = testpoint.z + aStartLocation.z;
        result = BSNavmesh_FindTriangleForLocation_float(this, arLocation, BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->DefaultTriangleFilter, arfOutZDiff) != 0xFFFF;
        if (++iAttempt < 8)
            continue;
        if (!result)
            return result;
        break;
    }
    testpoint.x = testpoint.x + aStartLocation.x;
    testpoint.y = testpoint.y + aStartLocation.y;
    testpoint.z = testpoint.z + aStartLocation.z;
    *apRet1 = *BSNavmesh_MoveAwayFromEdge(this, arLocation, testpoint, 64.0f);
    return true;
}
}   // namespace ns_BSNavmesh_FindRandomPointAroundRadius

// @f4 0x1424b3900  bspathfinding/BSNavmesh.cpp:2470
namespace ns_BSNavmesh_FindRandomPointWithinRadius {


struct FindTriangleForLocationFilterCheckDeltaZ : FindTriangleForLocationFilter {
    float maxDeltaUp;
    float maxDeltaDown;
};

class BSPathing {
public:
    virtual ~BSPathing();
    FindTriangleForLocationFilterCheckDeltaZ defaultFilter;
};

extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern const NiPoint3 NiPoint3_ZERO;

namespace BSRandom {
    float Float(float a_min, float a_max);
}

class BSNavmesh {
public:
    bool FindRandomPointWithinRadius(const NiPoint3& a_center, float a_radius, NiPoint3* a_result);
    unsigned short FindTriangleForLocation(const NiPoint3& a_point, FindTriangleForLocationFilter& a_filter, float& a_height) const;
    NiPoint3 MoveAwayFromEdge(const NiPoint3& a_point, float a_distance);
};

// src: PC_PDB_2019 0x1424b3900
bool BSNavmesh::FindRandomPointWithinRadius(const NiPoint3& aStartLocation, float aRadius, NiPoint3* apRet1)
{
    bool found = false;
    NiPoint3 testpoint = NiPoint3_ZERO;
    for (unsigned int attempt = 0; attempt < 8 && !found; ++attempt) {
        const float x = BSRandom::Float(-aRadius, aRadius);
        const float maxY = sqrtf(aRadius * aRadius - x * x);
        const float y = BSRandom::Float(-maxY, maxY);
        testpoint.x = x;
        testpoint.y = y;
        float height;
        found = FindTriangleForLocation(testpoint + aStartLocation, BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->defaultFilter, height) != 0xffff;
    }
    if (found) {
        testpoint += aStartLocation;
        *apRet1 = MoveAwayFromEdge(testpoint, 64.0f);
        return true;
    }
    return found;
}
}   // namespace ns_BSNavmesh_FindRandomPointWithinRadius

// @f4 0x1424b3ab0  bspathfinding/BSNavmesh.cpp:2502
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_MoveAwayFromEdge {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS


struct FindTriangleForLocationFilterCheckDeltaZ
    : FindTriangleForLocationFilter {
  float fMaxDistAbove, fMaxDistBelow;
};
class BSPathing {
public:
  virtual ~BSPathing();
  FindTriangleForLocationFilterCheckDeltaZ DefaultTriangleFilter;
};
extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned int TriangleFlags;
  unsigned char ucTraversalFlags;
  bool IsEdgeLink(int aiEdge) const {
    return (TriangleFlags & (1 << aiEdge)) != 0;
  }
};

class BSNavmesh;
// The call passes the mesh first and the height output fourth.
unsigned short BSNavmesh_FindTriangleForLocation_float(const BSNavmesh *self, const NiPoint3 &arLocation,
                             FindTriangleForLocationFilter &arFilter,
                             float &arfOutZDiff);

class BSNavmesh : public BSIntrusiveRefCounted {
public:
  virtual ~BSNavmesh();
  BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
  BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;

  BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;
  BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator> DoorPortals;
  BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator> ClosedDoors;
  BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator> CoverArray;
  unsigned char
      CoverMap[48]; // The cover index map occupies the space before MeshGrid.
  BSNavmeshGrid MeshGrid;
  bool IsPointInsideTriangle(unsigned short asTriangleIndex,
                             const NiPoint3 &arLocation,
                             FindTriangleForLocationFilter &arFilter,
                             float &arfRetZDiff) const;

  NiPoint3 GetNormal(unsigned short apTriangle) const;
  NiPoint3 MoveAwayFromEdge(const NiPoint3 &aLocation, float afDistance);

  unsigned short FindTriangleForLocation(const NiPoint3 &arLocation) const {
    float fZDiff;
    return BSNavmesh_FindTriangleForLocation_float(this, arLocation, BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->DefaultTriangleFilter,
                         fZDiff);
  }
  unsigned short GetVertexIndex(unsigned short ausTriangle,
                                unsigned int auiVertex) const {
    return static_cast<const BSNavmeshTriangle *>(Triangles.data)[ausTriangle]
        .Vertices[auiVertex];
  }
  __forceinline void PushFromEdge(NiPoint3 &arResult, const NiPoint3 &aLocation,
                                  float afDistance, unsigned short ausTriangle,
                                  int aiEdge) const {
    unsigned short usStart = GetVertexIndex(ausTriangle, aiEdge);
    unsigned short usEnd = GetVertexIndex(ausTriangle, (aiEdge + 1) % 3);
    const BSNavmeshVertex *vertices =
        static_cast<const BSNavmeshVertex *>(Vertices.data);
    const NiPoint3 &rStart = vertices[usStart].Location;
    // Keep the three line-distance arguments aligned for vector loads.
    __declspec(align(16)) NiPoint3A end(vertices[usEnd].Location);
    __declspec(align(16)) NiPoint3A start(rStart);
    __declspec(align(16)) NiPoint3A point(aLocation);
    float fEdgeDistance = BSNavmeshMath::DistanceFromLine(point, start, end);
    if (fEdgeDistance < afDistance) {
      NiPoint3 triangleNormal = GetNormal(ausTriangle);
      NiPoint3 direction = triangleNormal.UnitCross(vertices[usStart].Location -
                                                    vertices[usEnd].Location);

      arResult += direction * (afDistance - fEdgeDistance);
    }
  }
};

// The mesh is the first argument, followed by the location, filter and height
// output.
// @f4-second-body 0x1424b2700
unsigned short BSNavmesh_FindTriangleForLocation_float(const BSNavmesh *self, const NiPoint3 &arLocation,
                             FindTriangleForLocationFilter &arFilter,
                             float &arfOutZDiff) {
  unsigned short best = 0xffff;
  float bestDistance = FLT_MAX;
  const BSTArray<unsigned short, BSTArrayHeapAllocator> *ptriArray = 0;
  self->MeshGrid.GetTriangleData(arLocation, ptriArray);
  if (ptriArray) {
    unsigned count = ptriArray->size;
    bool found = false;
    for (unsigned i = 0; i < count && !found; ++i) {
      unsigned short index =
          static_cast<const unsigned short *>(ptriArray->data)[i];
      const BSNavmeshTriangle &triangle =
          static_cast<const BSNavmeshTriangle *>(self->Triangles.data)[index];
      float fzdiff;
      if (!((unsigned char)(triangle.TriangleFlags >> 5) & 1) &&
          self->IsPointInsideTriangle(index, arLocation, arFilter, fzdiff)) {
        fzdiff = fabsf(fzdiff);
        if (fzdiff < bestDistance) {
          best = index;
          bestDistance = fzdiff;
          found = fzdiff < 1.0f;
        }
      }
    }
    if (best != 0xffff)
      arfOutZDiff = bestDistance;
  }
  return best;
}

// src: PC_PDB_2019 0x1424b3ab0
NiPoint3 BSNavmesh::MoveAwayFromEdge(const NiPoint3 &aLocation,
                                     float afDistance) {
  NiPoint3 result = aLocation;
  unsigned short usTriangle = FindTriangleForLocation(aLocation);
  if (usTriangle != 0xffff) {
    unsigned short triArray[3];
    unsigned short usTriCount = 0;
    const BSNavmeshTriangle &rTriangle =
        static_cast<const BSNavmeshTriangle *>(Triangles.data)[usTriangle];
    for (int i = 0; i < 3; ++i) {
      if (!rTriangle.IsEdgeLink(i) && rTriangle.Triangles[i] != 0xffff)
        triArray[usTriCount++] = rTriangle.Triangles[i];
      else
        PushFromEdge(result, aLocation, afDistance, usTriangle, i);
    }
    for (unsigned int uiTri = 0; uiTri < usTriCount; ++uiTri) {
      // Each neighbor occupies a full index slot before the normal lookup
      // narrows it.
      unsigned long long uiNeighbor = triArray[uiTri];
      const BSNavmeshTriangle &rNeighbor =
          static_cast<const BSNavmeshTriangle *>(
              Triangles.data)[(unsigned int)uiNeighbor];
      for (int i = 0; i < 3; ++i) {
        if (!rNeighbor.IsEdgeLink(i) && rNeighbor.Triangles[i] == 0xffff)
          PushFromEdge(result, aLocation, afDistance,
                       (unsigned short)uiNeighbor, i);
      }
    }
  }
  return result;
}
}   // namespace ns_BSNavmesh_MoveAwayFromEdge
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424b46f0  bspathfinding/BSNavmesh.cpp:2635
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_FindExitEdge {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS


struct BSNavmeshVertex
{
    NiPoint3 location;
};

struct BSNavmeshTriangle
{
    unsigned short vertices[3];
    unsigned short triangles[3];
    unsigned char otherData[12];  // Only the vertex indices are used here.
};


class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    int FindExitEdge(unsigned short aTriIndex, const NiPoint3& arRayStart, const NiPoint3& arRayEnd, NiPoint3& arOUTIntersectionPoint);

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;     // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;  // 0x28
};

static_assert(sizeof(BSNavmeshVertex) == 12, "vertex stride");
static_assert(sizeof(BSNavmeshTriangle) == 24, "triangle stride");

// src: PC_PDB_2019 0x1424b46f0
int BSNavmesh::FindExitEdge(unsigned short aTriIndex, const NiPoint3& arRayStart, const NiPoint3& arRayEnd, NiPoint3& arOUTIntersectionPoint)
{
    const BSNavmeshTriangle& triangle = static_cast<const BSNavmeshTriangle*>(Triangles.QBuffer())[aTriIndex];
    __declspec(align(16)) NiPoint3A rayEnd(arRayEnd);
    unsigned int uiExitEdge = 0xFFFFFFFF;

    __declspec(align(16)) NiPoint3A verts[3];
    verts[0] = static_cast<const BSNavmeshVertex*>(Vertices.QBuffer())[triangle.vertices[0]].location;
    verts[1] = static_cast<const BSNavmeshVertex*>(Vertices.QBuffer())[triangle.vertices[1]].location;
    verts[2] = static_cast<const BSNavmeshVertex*>(Vertices.QBuffer())[triangle.vertices[2]].location;
    float fMinDistance = FLT_MAX;
    float deltaZ = FLT_MAX;
    if (!BSNavmeshMath::IsPointInsideTriangle(verts[0], verts[1], verts[2], rayEnd, deltaZ, fMinDistance, fMinDistance))
    {
        // Q14: Keep the first intersected edge separate from the nearest-vertex fallback.
        unsigned int hitEdge = 0xFFFFFFFF;
        for (int i = 0; i < 3; ++i)
        {
            // The third vertex and the end of the ray must lie on opposite sides.
            // Q14: Keep the loop index by reference during the side tests.
            const int& edge = i;
            __declspec(align(16)) NiPoint3A up(NiPoint3::UNIT_Z);
            const NiPoint3A& edgeStart = verts[edge];
            const NiPoint3A& edgeEnd = verts[(edge + 1) % 3];
            __m128 normal = DirectX::XMVector3Cross(edgeEnd - edgeStart, up);
            __m128 toOpposite = verts[(edge + 2) % 3] - edgeStart;
            __m128 toEnd = rayEnd - edgeStart;
            float fEndSide = normal.m128_f32[1] * toEnd.m128_f32[1] + normal.m128_f32[0] * toEnd.m128_f32[0];
            float fOppositeSide = toOpposite.m128_f32[1] * normal.m128_f32[1] + toOpposite.m128_f32[0] * normal.m128_f32[0];
            if ((fOppositeSide <= 0.0f) != (fEndSide <= 0.0f)
                && BSNavmeshMath::Find2DIntersection(arRayStart, arRayEnd, edgeStart, edgeEnd, &arOUTIntersectionPoint))
            {
                hitEdge = i;
                break;
            }
        }
        uiExitEdge = hitEdge;
        if ((int)uiExitEdge == -1)
        {
            // When the intersection test misses, use the nearest vertex.
            uiExitEdge = 0xFFFF;
            for (unsigned int j = 0; j < 3; ++j)
            {
                float fDistance = BSNavmeshMath::DistanceFromSegment2D(verts[j], arRayStart, arRayEnd);
                if (fDistance < fMinDistance)
                {
                    uiExitEdge = j;
                    fMinDistance = fDistance;
                }
            }
            arOUTIntersectionPoint = verts[uiExitEdge];
            // Choose the incident edge on the side from which the ray approaches.
            NiPoint3 direction = arRayEnd - arRayStart;
            __declspec(align(16)) NiPoint3A rayStart;
            rayStart = arRayStart;
            NiPoint3A toVertex = verts[uiExitEdge] - rayStart;
            if (toVertex.x * direction.y - toVertex.y * direction.x >= 0.0f)
                uiExitEdge = (uiExitEdge + 2) % 3;
        }
    }
    return uiExitEdge;
}
}   // namespace ns_BSNavmesh_FindExitEdge
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424b4a60  bspathfinding/BSNavmesh.cpp:2701
namespace ns_BSNavmesh_FindInterectingEdge2 {

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t edges[3];
    uint32_t flags;
    uint32_t edgeFlags;
    uint32_t coverFlags;
};

namespace BSNavMeshInternal {
struct FIEResult {
    enum Type { kNone, kIntersection = 3 };
    Type type;
    int edge;
    NiPoint3 point;
};
}

class BSNavmeshMath {
public:
    static bool Find2DIntersectionStable(const NiPoint3& a, const NiPoint3& b, const NiPoint3& start,
                                         const NiPoint3& end, NiPoint3* point);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](size_t index) const { return static_cast<const T*>(data)[index]; }
};

class BSNavmesh {
public:
    void FindInterectingEdge2(BSNavMeshInternal::FIEResult& result, uint16_t triangleIndex, int ignoreEdge,
                               const NiPoint3& start, NiPoint3& end);

private:
    char meshBase[0x10];
    BSTArray<NiPoint3> vertices;
    BSTArray<BSNavmeshTriangle> triangles;
};

// src: PC_PDB_2019 0x1424b4a60
void BSNavmesh::FindInterectingEdge2(BSNavMeshInternal::FIEResult& arResult, uint16_t ausTri,
                                    int aIgnoreEdge, const NiPoint3& aStartPoint, NiPoint3& aEndPoint) {
    using BSNavMeshInternal::FIEResult;
    arResult.edge = -1;
    arResult.type = FIEResult::kNone;

    NiPoint3 edgeVerts[3];
    for (int corner = 0; corner < 3; ++corner)
        edgeVerts[corner] = vertices[triangles[ausTri].vertices[corner]];

    for (int edge = 0; edge < 3 && arResult.type == FIEResult::kNone; ++edge) {
        const int next = (edge + 1) % 3;
        if (edge != aIgnoreEdge && edgeVerts[edge] != edgeVerts[next] &&
            BSNavmeshMath::Find2DIntersectionStable(edgeVerts[edge], edgeVerts[next], aStartPoint, aEndPoint, &arResult.point)) {
            arResult.type = FIEResult::kIntersection;
            arResult.edge = edge;
        }
    }
}
}   // namespace ns_BSNavmesh_FindInterectingEdge2

// @f4 0x1424b4c10  bspathfinding/BSNavmesh.cpp:2737
namespace Edge2994 {
struct NiPoint3 { float x,y,z; NiPoint3(){} NiPoint3& operator=(const NiPoint3& p){x=p.x;y=p.y;z=p.z;return *this;} };
struct NavMeshTriangle {unsigned short indices[3];short neighbors[3];unsigned traversalData[3];unsigned short GetIndex(int i){return indices[i];}};
struct Mesh {unsigned char base[0x10];NiPoint3* vertices;unsigned char arrayState[0x10];NavMeshTriangle* triangles;
NavMeshTriangle* GetTriangle(unsigned short i){return triangles+i;}
const NiPoint3& GetVertex(unsigned short i){return vertices[i];}
int BSNavmesh_FindIntersectingEdgeFast(unsigned short,int,const NiPoint3*,const NiPoint3*);
};

int Mesh::BSNavmesh_FindIntersectingEdgeFast(unsigned short ausTri, int aIgnoreEdge, const NiPoint3* aStartPoint,
                                    const NiPoint3* aEndPoint)
{
    NiPoint3 edgeVerts[3];
    NavMeshTriangle* ptri = GetTriangle(ausTri);
    edgeVerts[0] = GetVertex(ptri->GetIndex(0));
    edgeVerts[1] = GetVertex(ptri->GetIndex(1));
    edgeVerts[2] = GetVertex(ptri->GetIndex(2));
    for (int i = 0; i < 3; i++)
    {
        if (i == aIgnoreEdge)
            continue;
        int j = i + 1;
        if (j == 3)
            j = 0;
        float fa1 = (edgeVerts[i].x - aEndPoint->x) * (edgeVerts[j].y - aEndPoint->y) -
                    (edgeVerts[i].y - aEndPoint->y) * (edgeVerts[j].x - aEndPoint->x);
        float fa2 = (edgeVerts[i].x - aStartPoint->x) * (edgeVerts[j].y - aStartPoint->y) -
                    (edgeVerts[i].y - aStartPoint->y) * (edgeVerts[j].x - aStartPoint->x);
        float fa3 = (aStartPoint->x - edgeVerts[i].x) * (aEndPoint->y - edgeVerts[i].y) -
                    (aStartPoint->y - edgeVerts[i].y) * (aEndPoint->x - edgeVerts[i].x);
        float fa4 = (aStartPoint->x - edgeVerts[j].x) * (aEndPoint->y - edgeVerts[j].y) -
                    (aStartPoint->y - edgeVerts[j].y) * (aEndPoint->x - edgeVerts[j].x);
        if (fa1 * fa2 <= 0.0 && fa3 * fa4 <= 0.0)
        {
            if (fa1 == 0.0)
                continue;
            if (fa4 == 0.0)
                continue;
            return i;
        }
    }
    return -1;
}

}

// @f4 0x1424b5aa0  bspathfinding/BSNavmesh.cpp:3011
namespace ns_BSNavmesh_IsTriangleOverlapped {

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    float w;
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) : NiPoint3(p) {}
    NiPoint3A(float ax, float ay, float az) : NiPoint3(ax, ay, az) {}
    NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator+(const NiPoint3A& p) const { return _mm_add_ps(*this, p); }
    NiPoint3A operator-(const NiPoint3A& p) const { return _mm_sub_ps(*this, p); }
};


class NiMatrix3 {
public:
    float entry[3][4];
    NiPoint3 operator*(const NiPoint3& v) const
    {
        float x = entry[0][0] * v.x + entry[0][1] * v.y + entry[0][2] * v.z;
        float y = entry[1][0] * v.x + entry[1][1] * v.y + entry[1][2] * v.z;
        float z = entry[2][0] * v.x + entry[2][1] * v.y + entry[2][2] * v.z;
        return NiPoint3(x, y, z);
    }
    NiPoint3A Inverse(const NiPoint3& v) const
    {
        return NiPoint3A(v.x * entry[0][0] + v.y * entry[1][0] + v.z * entry[2][0],
                         v.x * entry[0][1] + v.y * entry[1][1] + v.z * entry[2][1],
                         v.x * entry[0][2] + v.y * entry[1][2] + v.z * entry[2][2]);
    }
};

class BSNavmeshObstacleData {
public:
    char pad0[0x20];
    NiPoint3A position;
    char pad1[0x40];
    NiMatrix3 rotation;
    char pad2[0x20];
    NiPoint3A localMin;
    NiPoint3A localMax;
    NiPoint3A worldMin;
    NiPoint3A worldMax;
};

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t triangles[3];
    float height;
    uint32_t triangleFlags;
    char traversalFlags;
    bool IsDeleted() const { return (triangleFlags >> 5) & 1; }
};

struct FindTriangleForLocationFilter {
    const void** methods;
    float epsilon;
    float range;
};

class BSPathing;

class BSNavmesh {
public:
    NiPoint3 GetTriangleCenter(uint16_t ausTriangleIndex) const
    {
        const BSNavmeshTriangle& t = Triangles[ausTriangleIndex];
        NiPoint3 centroid = Vertices[t.vertices[0]];
        centroid += Vertices[t.vertices[1]];
        centroid += Vertices[t.vertices[2]];
        centroid *= 0.333333f;
        return centroid;
    }
    bool IsTriangleOverlapped(uint16_t ausTriangleIndex, const NiPointer<BSNavmeshObstacleData>& arpObstacle, const NiPoint3& afFudge);

    char pad0[0x10];
    NiPoint3* Vertices;
    char pad1[0x10];
    BSNavmeshTriangle* Triangles;
};

extern bool BSPathing_DoAABBsOverlap(BSPathing const *self, class NiPoint3 const & bound1Min, class NiPoint3 const & bound1Max, class NiPoint3 const & bound2Min, class NiPoint3 const & bound2Max);
extern bool IsPointInBox(class NiPoint3 const & aPoint, NiPointer<BSNavmeshObstacleData> const & aBox, float afMaxHeightFromPointToBoxBottom, float afMaxHeightFromBoxTopToPoint);
extern bool BSNavmesh_IsPointInsideTriangle_FindTriangleForLocationFilter(BSNavmesh const *self, unsigned short asTriangleIndex, class NiPoint3 const & arLocation, struct FindTriangleForLocationFilter & arFilter, float & arfRetZDiff);
extern bool BSNavmeshMath_Find2DIntersection_NiPoint3(class NiPoint3 const & arSegmentAStart, class NiPoint3 const & arSegmentAEnd, class NiPoint3 const & arSegmentBStart, class NiPoint3 const & arSegmentBEnd, class NiPoint3 * apOutIntersection);

extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern float real_43000000;
static const float kObstacleTop = 16.0f;
extern const void* FindTriangleForLocationFilterCheckDeltaZ_vftable[];
extern const NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x1424b5aa0
bool BSNavmesh::IsTriangleOverlapped(uint16_t ausTriangleIndex, const NiPointer<BSNavmeshObstacleData>& arpObstacle, const NiPoint3& afFudge)
{
    bool bOverlapped = false;
    NiPoint3 cornersLocalSpace[4];
    cornersLocalSpace[0] = NiPoint3(arpObstacle->localMin.x - afFudge.x, arpObstacle->localMin.y - afFudge.y, arpObstacle->localMin.z);
    cornersLocalSpace[1] = NiPoint3(arpObstacle->localMin.x - afFudge.x, afFudge.y + arpObstacle->localMax.y, arpObstacle->localMin.z);
    cornersLocalSpace[2] = NiPoint3(afFudge.x + arpObstacle->localMax.x, afFudge.y + arpObstacle->localMax.y, arpObstacle->localMin.z);
    cornersLocalSpace[3] = NiPoint3(afFudge.x + arpObstacle->localMax.x, arpObstacle->localMin.y - afFudge.y, arpObstacle->localMin.z);

    for (int k = 0; k < 4; ++k)
        bOverlapped &= (k < ausTriangleIndex);
    const BSNavmeshTriangle* tri = &Triangles[ausTriangleIndex];
    if (!tri || tri->IsDeleted())
        return bOverlapped;
    {
        NiPoint3 wtriMin(FLT_MAX, FLT_MAX, FLT_MAX);
        NiPoint3 wtriMax(-FLT_MAX, -FLT_MAX, -FLT_MAX);
        for (int i = 0; i < 3; ++i) {
            const NiPoint3& v = Vertices[tri->vertices[i]];
            if (wtriMin.x >= v.x) wtriMin.x = v.x;
            if (wtriMin.y >= v.y) wtriMin.y = v.y;
            if (wtriMin.z >= v.z) wtriMin.z = v.z;
            if (wtriMax.x <= v.x) wtriMax.x = v.x;
            if (wtriMax.y <= v.y) wtriMax.y = v.y;
            if (wtriMax.z <= v.z) wtriMax.z = v.z;
        }
        wtriMin.z += -16.0f;
        wtriMax.z += real_43000000;

        bool aabb;
        {
            NiPoint3A fa(afFudge);
            NiPoint3A fb(afFudge);
            aabb = BSPathing_DoAABBsOverlap(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, arpObstacle->worldMin - fa, arpObstacle->worldMax + fb, wtriMin, wtriMax);
        }
        if (aabb) {
            FindTriangleForLocationFilter filter;
            filter.methods = FindTriangleForLocationFilterCheckDeltaZ_vftable;
            filter.epsilon = 128.0f;
            filter.range = 16.0f;
            float fdontCare;
            if (IsPointInBox(GetTriangleCenter(ausTriangleIndex), arpObstacle, 128.0f, 16.0f))
                return true;
            if (BSNavmesh_IsPointInsideTriangle_FindTriangleForLocationFilter(this, ausTriangleIndex, arpObstacle->position, filter, fdontCare))
                return true;

            for (unsigned i = 0; i < 3 && !bOverlapped; ++i) {
                unsigned next = i + 1;
                if (next == 3)
                    next = 0;
                NiPoint3 vert1 = arpObstacle->rotation * (Vertices[tri->vertices[i]] - arpObstacle->position);
                NiPoint3 vert2 = arpObstacle->rotation * (Vertices[tri->vertices[next]] - arpObstacle->position);
                for (unsigned j = 0; j < 4 && !bOverlapped; ++j) {
                    unsigned jn = (j + 1 == 4) ? 0 : j + 1;
                    NiPoint3 intersectionPoint = NiPoint3_ZERO;
                    if (BSNavmeshMath_Find2DIntersection_NiPoint3(vert1, vert2, cornersLocalSpace[j], cornersLocalSpace[jn], &intersectionPoint)) {
                        NiPoint3A w = arpObstacle->position + arpObstacle->rotation.Inverse(intersectionPoint);
                        bOverlapped = !(w.z < arpObstacle->worldMin.z - real_43000000 - afFudge.z)
                                   && !(w.z > arpObstacle->worldMax.z + kObstacleTop + afFudge.z);
                    }
                }
            }
        }
    }
    return bOverlapped;
}
}   // namespace ns_BSNavmesh_IsTriangleOverlapped

// @f4 0x1424b6dd0  bspathfinding/BSNavmesh.cpp:3601
namespace ns_BSNavmesh_GetClosedDoorClosestToPoint {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float f) {
    x *= f;
    y *= f;
    z *= f;
    return *this;
  }
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  float w;
  NiPoint3A() {}
  NiPoint3A(const NiPoint3 &p) : NiPoint3(p) {}
  NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
  operator __m128() const { return _mm_load_ps(&x); }
  NiPoint3A operator-(const NiPoint3A &p) const { return _mm_sub_ps(*this, p); }
  float SqrLengthXY() const {
    __m128 v = *this;
    __m128 sq = _mm_mul_ss(v, v);
    v = _mm_shuffle_ps(v, v, 0x55);
    v = _mm_mul_ss(v, v);
    return _mm_cvtss_f32(_mm_add_ss(sq, v));
  }
};

class BSPathingDoor {
public:
  virtual ~BSPathingDoor();
  volatile long refCount;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer &operator=(const BSTSmartPointer &other) {
    T *pOld = pPtr;
    T *pNew = other.pPtr;
    if (pNew != pOld) {
      if (pNew)
        _InterlockedIncrement(&pNew->refCount);
      pPtr = pNew;
      if (pOld && _InterlockedDecrement(&pOld->refCount) == 0)
        delete pOld;
    }
    return *this;
  }
  T *pPtr;
};

template <class T> class BSTHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](uint32_t i) const { return static_cast<T *>(data)[i]; }
};

struct BSNavmeshVertex {
  NiPoint3 location;
};
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short triangles[3];
  float height;
  unsigned triangleFlags;
  char traversalFlags[4];
};
struct BSNavmeshClosedDoorInfo {
  BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spDoor;
  unsigned short iTriangleIndex;
};

class BSNavmesh {
public:
  bool GetClosedDoorClosestToPoint(const NiPoint3A &aTestPoint, float aMaxDistance,
                                   BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &arOutClosedDoor,
                                   NiPoint3 &arOutDoorLocation);
  void *vtable;
  char refCounted[8];
  BSTHeapArray<BSNavmeshVertex> Vertices;
  BSTHeapArray<BSNavmeshTriangle> Triangles;
  char ExtraEdgeInfo[0x18];
  char DoorPortals[0x18];
  BSTHeapArray<BSNavmeshClosedDoorInfo> ClosedDoors;
};

// src: PC_PDB_2019 0x1424b6dd0
bool BSNavmesh::GetClosedDoorClosestToPoint(
    const NiPoint3A &aTestPoint, float aMaxDistance,
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &arOutClosedDoor,
    NiPoint3 &arOutDoorLocation) {
  float fMaxDistanceSq = aMaxDistance * aMaxDistance;
  bool bFound = false;
  for (unsigned i = 0; i < ClosedDoors.size; ++i) {
    if (ClosedDoors[i].iTriangleIndex < Triangles.size) {
      const BSNavmeshTriangle &tri = Triangles[ClosedDoors[i].iTriangleIndex];
      NiPoint3A doorCenterLoc(Vertices[tri.vertices[0]].location);
      doorCenterLoc += Vertices[tri.vertices[1]].location;
      doorCenterLoc += Vertices[tri.vertices[2]].location;
      doorCenterLoc *= 0.333333f;
      NiPoint3A toDoorVec = aTestPoint - doorCenterLoc;
      float fDistanceSq = toDoorVec.SqrLengthXY();
      if (fDistanceSq < fMaxDistanceSq && toDoorVec.z < tri.height && toDoorVec.z > -64.0f) {
        arOutDoorLocation = doorCenterLoc;
        fMaxDistanceSq = fDistanceSq;
        arOutClosedDoor = ClosedDoors[i].spDoor;
        bFound = true;
      }
    }
  }
  return bFound;
}
}   // namespace ns_BSNavmesh_GetClosedDoorClosestToPoint

// @f4 0x1424bfbe0  bspathfinding/BSNavmeshGrid.h:136

// src: PC_PDB_2019 0x1424bfbe0
unsigned int BSNavmeshGrid::GetGridIndex(const NiPoint3& aLoc) const
{
    const float x = (aLoc.x - GridBoundsMin.x) / fColumnSectionLen;
    const float y = (aLoc.y - GridBoundsMin.y) / fRowSectionLen;
    int column = static_cast<int>(floorf(x));
    const int maximum = iGridSize - 1;
    if (column > maximum)
        column = maximum;
    else if (column < 0)
        column = 0;

    int row = static_cast<int>(floorf(y));
    if (row > maximum)
        row = maximum;
    else if (row < 0)
        row = 0;
    return column + iGridSize * row;
}

// @f4 0x1424bfc90  bspathfinding/BSNavmeshGrid.h:115
struct Grid
{
    int count;
    float cellW;
    float cellH;
    float originX;
    float originY;

    void BSNavmeshGrid_GetGridRowAndColumn(const float* p, int* outY, int* outX) const;
};

void Grid::BSNavmeshGrid_GetGridRowAndColumn(const float* p, int* outY, int* outX) const
{
    float nx = (p[0] - originX) / cellW;
    float ny = (p[1] - originY) / cellH;
    int x = (int)(float)floor(nx);
    int cx = count - 1;
    if (x <= count - 1)
        cx = x < 0 ? 0 : x;
    *outX = cx;
    int y = (int)(float)floor(ny);
    int last = count - 1;
    if (y > last)
        *outY = last;
    else
        *outY = y < 0 ? 0 : y;
}

// @f4 0x1424c0050  bspathfinding/BSNavmeshGrid.h:51
extern const float real_7f7fffff;  // a float constant

// Answers true unless the 32-bit mode in the first field is 0 and the float at +0xC equals real_7f7fffff.
bool BSNavmeshGrid_IsValid(const char* object)
{
    if (*reinterpret_cast<const uint32_t*>(object) == 0 && real_7f7fffff == *reinterpret_cast<const float*>(object + 0xC)) {
        return false;
    }
    return true;
}
