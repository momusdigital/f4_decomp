// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull in the original source (src: PDB 1.10.155).
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <float.h>
#include <emmintrin.h>
#include <intrin.h>
#include <new>
#include "shared/hkStridedVertices.h"
#include "types/hkgpConvexHull.h"

// @f4 0x141811d50  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:171
namespace ns_hkgpConvexHull_buildPlanar_hkStridedVertices {
class hkgpConvexHull {
public:
    struct BuildConfig;
    int buildPlanar(const hkVector4f*, int, const hkVector4f&, const BuildConfig&);
    int buildPlanar(const hkStridedVertices&, const hkVector4f&, const BuildConfig&);
};

// src: PC_PDB_2019 0x141811d50
int hkgpConvexHull::buildPlanar(const hkStridedVertices& points, const hkVector4f& plane, const BuildConfig& config) {
    if (points.m_striding == sizeof(hkVector4f)) {
        return buildPlanar(reinterpret_cast<const hkVector4f*>(points.m_vertices), points.m_numVertices, plane, config);
    }

    const char* vertex = reinterpret_cast<const char*>(points.m_vertices);
    hkArray<hkVector4f> set;
    set.setSize(points.m_numVertices);
    for (int i = 0; i < points.m_numVertices; ++i) {
        set[i].load<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const float*>(vertex));
        set[i].zeroComponent<3>();
        vertex += points.m_striding;
    }
    return buildPlanar(set.getSize() ? set.begin() : 0, set.getSize(), plane, config);
}
}   // namespace ns_hkgpConvexHull_buildPlanar_hkStridedVertices

// @f4 0x141811ec0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:375
#pragma push_macro("g_vectorfConstants")
namespace ns_hkgpConvexHull_buildFromPlanes {
#define g_vectorfConstants g_vectorfConstants_2


class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig;

    int buildFromPlanes(const hkVector4f* planes, int numPlanes, const BuildConfig& config);
    int build(const hkVector4f* vertices, int numVertices, const BuildConfig& config);

private:
    hkgpConvexHullImpl* m_impl;
};

// src: Havok symbol map
int hkgpConvexHull::buildFromPlanes(const hkVector4f* planes, int numPlanes, const BuildConfig& config)
{
    const hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(1.0e-5f);
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    hkArray<hkVector4f> points;
    points.reserve(3 * numPlanes);

    for (int i = 0; i < numPlanes; ++i)
    {
        const hkSimdFloat32 firstOffset = -planes[i].getComponent<3>();
        for (int j = i + 1; j < numPlanes; ++j)
        {
            const hkSimdFloat32 secondOffset = -planes[j].getComponent<3>();
            for (int k = j + 1; k < numPlanes; ++k)
            {
                const hkSimdFloat32 thirdOffset = -planes[k].getComponent<3>();
                hkVector4f offsets;
                offsets.set(firstOffset, secondOffset, thirdOffset, one);

                hkMatrix3f A;
                A.setCols(planes[i], planes[j], planes[k]);
                A.transpose();
                if (A.invert(FLT_EPSILON) != HK_SUCCESS)
                    continue;

                hkVector4f intersection;
                intersection.setMul3(A, offsets);
                bool inside = true;
                // The defining planes need not be tested against their own intersection.
                int p = 0;
                for (; p < i && inside; ++p)
                {
                    if (planes[p].dot4xyz1(intersection).isGreater(tolerance))
                        inside = false;
                }
                for (++p; p < j && inside; ++p)
                {
                    if (planes[p].dot4xyz1(intersection).isGreater(tolerance))
                        inside = false;
                }
                for (++p; p < k && inside; ++p)
                {
                    if (planes[p].dot4xyz1(intersection).isGreater(tolerance))
                        inside = false;
                }
                for (++p; p < numPlanes && inside; ++p)
                {
                    if (planes[p].dot4xyz1(intersection).isGreater(tolerance))
                        inside = false;
                }
                if (inside)
                    points.pushBack(intersection);
            }
        }
    }

    return points.getSize() > 3 ? build(points.begin(), points.getSize(), config) : -1;
}
}   // namespace ns_hkgpConvexHull_buildFromPlanes
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141812380  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:310
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHull_buildFromDiscs {
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS

static __forceinline bool chord(const hkVector4f &sphere, const hkVector4f &origin,
                                const hkVector4f &direction, hkSimdFloat32 &low, hkSimdFloat32 &high) {
    hkVector4f offset;
    offset.setSub(origin, sphere);
    const hkSimdFloat32 t = -offset.dot<3>(direction);
    hkVector4f radial;
    radial.setAddMul(offset, direction, t);
    const hkSimdFloat32 radius = sphere.getComponent<3>();
    hkSimdFloat32 disc;
    disc.setSub(radius * radius, radial.lengthSquared<3>());
    if (disc.isLess(hkSimdFloat32::convert(_mm_setzero_ps())))
        return false;
    const hkSimdFloat32 half = disc.sqrt();
    low = t - half;
    high = t + half;
    return true;
}

class hkSphere {
  public:
    hkVector4f m_pos;
};

// @f4-second-body 0x14181b900
static bool intersectDiscDisc(const hkSphere &sphereA, const hkVector4f &normalA, const hkSphere &sphereB,
                          const hkVector4f &normalB) {
    const hkSimdFloat32 zero = hkSimdFloat32::convert(_mm_setzero_ps());
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    const hkSimdFloat32 cosAngle = zero - normalA.dot<3>(normalB);
    const hkSimdFloat32 det = one - cosAngle * cosAngle;
    if (!det.isGreater(zero))
        return false;

    hkSimdFloat32 invDet;
    invDet.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(det);
    const hkSimdFloat32 planeA = sphereA.m_pos.dot<3>(normalA);
    const hkSimdFloat32 planeB = sphereB.m_pos.dot<3>(normalB);
    hkVector4f origin;
    origin.setMul(normalA, planeA + cosAngle * planeB);
    origin.addMul(normalB, planeB + cosAngle * planeA);

    hkVector4f direction;
    direction.setCross(normalA, normalB);
    direction.mul(invDet.sqrt());
    origin.mul(invDet);

    hkSimdFloat32 loA, hiA, loB, hiB;
    if (chord(sphereA.m_pos, origin, direction, loA, hiA) &&
        chord(sphereB.m_pos, origin, direction, loB, hiB))
        return !(loA > hiB || loB > hiA);
    return false;
}

class hkgpConvexHull : public hkReferencedObject {
  public:
    struct BuildConfig;
    int build(const hkVector4f *points, int numPoints, const BuildConfig &config);
    int buildFromDiscs(const hkVector4f *planes, hkSphere *boundingSpheres, int numPlanes,
                       const BuildConfig &config);
};

static __forceinline bool insideHull(const hkVector4f *planes, int numPlanes, int i, int j, int k,
                                     const hkVector4f &point, hkSimdFloat32 tolerance) {
    int p = 0;
    for (; p < i; ++p)
        if (planes[p].dot4xyz1(point).isGreater(tolerance))
            return false;
    for (++p; p < j; ++p)
        if (planes[p].dot4xyz1(point).isGreater(tolerance))
            return false;
    for (++p; p < k; ++p)
        if (planes[p].dot4xyz1(point).isGreater(tolerance))
            return false;
    for (++p; p < numPlanes; ++p)
        if (planes[p].dot4xyz1(point).isGreater(tolerance))
            return false;
    return true;
}

static __forceinline bool intersect(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c,
                                    const hkVector4f &bc, const hkVector4f &ca, const hkVector4f &ab,
                                    hkVector4f &point) {
    const hkSimdFloat32 det = ab.dot<3>(c);
    hkSimdFloat32 magnitude;
    magnitude.setAbs(det);
    if (magnitude.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
        const hkSimdFloat32 inv = -det.reciprocal();
        point.setMul(a.getComponent<3>(), bc);
        point.addMul(b.getComponent<3>(), ca);
        point.addMul(c.getComponent<3>(), ab);
        point.mul(inv);

        return true;
    }
    return false;
}

// src: PC_PDB_2019 0x141812380
int hkgpConvexHull::buildFromDiscs(const hkVector4f *planes, hkSphere *boundingSpheres, int numPlanes,
                                   const BuildConfig &config) {
    const int numPairs = numPlanes * (numPlanes - 1) / 2;
    hkArray<int, hkContainerTempAllocator> indices(numPairs);
    hkArray<hkVector4f, hkContainerTempAllocator> crossProducts;
    crossProducts.reserve(numPairs);
    int pair = 0;
    for (int i = 0; i < numPlanes; ++i) {
        for (int j = i + 1; j < numPlanes; ++pair, ++j) {
            if (intersectDiscDisc(boundingSpheres[i], planes[i], boundingSpheres[j], planes[j])) {
                indices[pair] = crossProducts.getSize();
                crossProducts.expandOne().setCross(planes[i], planes[j]);
            } else {
                indices[pair] = -1;
            }
        }
    }

    hkArray<hkVector4f, hkContainerTempAllocator> points;
    points.reserve(3 * crossProducts.getSize());
    const hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(1e-5f);
    // Store one entry per unordered pair in the upper triangle.
    const int width = 2 * numPlanes - 3;
    for (int i = 0; i < numPlanes; ++i) {
        const int rowI = i * (width - i) / 2 - 1;
        for (int j = i + 1; j < numPlanes; ++j) {
            const int ij = indices[rowI + j];
            if (ij < 0)
                continue;
            const int rowJ = j * (width - j) / 2 - 1;
            for (int k = j + 1; k < numPlanes; ++k) {
                const int jk = indices[rowJ + k];
                const int ik = indices[rowI + k];
                if (jk < 0 || ik < 0)
                    continue;

                hkVector4f ki;
                ki.setNeg<3>(crossProducts[ik]);
                hkVector4f point;
                if (intersect(planes[i], planes[j], planes[k], crossProducts[jk], ki, crossProducts[ij],
                              point)) {
                    if (insideHull(planes, numPlanes, i, j, k, point, tolerance))
                        points.pushBack(point);
                }
            }
        }
    }
    return points.getSize() > 3 ? build(points.begin(), points.getSize(), config) : -1;
}
}   // namespace ns_hkgpConvexHull_buildFromDiscs
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141812af0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:426
namespace ns_hkgpConvexHull_buildFromPlanes_2 {

class hkgpConvexHull
{
public:
    struct BuildConfig;

    int buildPlanar(const hkStridedVertices& vertices, const hkVector4f& plane, const BuildConfig& config);
    int buildFromPlanes(const hkVector4f* planes, int numPlanes, const hkVector4f& plane, const BuildConfig& config);
};

extern const hkQuadFloat32 g_vectorfConstants_35_m128_f32_0; // Replicated float epsilon for plane tests.

// src: PC_PDB_2019 0x141812af0
int hkgpConvexHull::buildFromPlanes(const hkVector4f* planes, int numPlanes, const hkVector4f& projectionPlane,
                                   const BuildConfig& config)
{
    hkSimdFloat32 zero;
    zero.setZero();
    hkVector4f offsets;
    offsets.setZero();
    hkArray<hkVector4f> points;
    points.reserve(3 * numPlanes);

    for (int first = 0; first < numPlanes; ++first) {
        offsets.setComponent<0>(zero - planes[first].getComponent<3>());
        for (int second = first + 1; second < numPlanes; ++second) {
            offsets.setComponent<1>(zero - planes[second].getComponent<3>());
            hkMatrix3f A;
            A.setRows(planes[first], planes[second], projectionPlane);
            offsets.setComponent<2>(zero - projectionPlane.getComponent<3>());
            if (A.invert(FLT_EPSILON) != HK_SUCCESS)
                continue;

            const hkSimdFloat32 tolerance = hkSimdFloat32::convert(g_vectorfConstants_35_m128_f32_0);
            hkVector4f intersection;
            intersection.setMul3(A, offsets);
            bool inside = true;
            for (int test = 0; test < numPlanes; ++test) {
                if (test == first || test == second)
                    continue;
                if (planes[test].dot4xyz1(intersection).isGreater(tolerance)) {
                    inside = false;
                    break;
                }
            }
            if (inside)
                points.pushBack(intersection);
        }
    }

    int dimension;
    if (points.getSize() >= 3) {
        hkStridedVertices strided;
        strided.m_vertices = reinterpret_cast<const hkReal*>(points.begin());
        strided.m_numVertices = points.getSize();
        strided.m_striding = sizeof(hkVector4f);
        dimension = buildPlanar(strided, projectionPlane, config);
    } else {
        dimension = -1;
    }
    return dimension;
}
}   // namespace ns_hkgpConvexHull_buildFromPlanes_2

// @f4 0x141819bb0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2197
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHull_getSupportingVertex {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkFourTransposedPointsf;

struct hkGeometryProcessing {
    static void buildTransposedArray(const hkArray<hkVector4f, hkContainerHeapAllocator>& verts, hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>& out);
    static void getSupportingVertex(const hkArrayBase<hkFourTransposedPointsf>& arr, const hkVector4f& dir, hkVector4f& out);
};

struct Vertex {
    Vertex* m_next;
    char pad[8];
    hkVector4f m_pos;
};

struct hkgpConvexHullImpl {
    char pad[0x30];
    Vertex* m_head;
    int m_numVerts;
    char pad2[0x78 - 0x3c];
    hkArray<hkFourTransposedPointsf> m_transposed;
};

struct hkgpConvexHull {
    char pad[0x10];
    hkgpConvexHullImpl* m_data;

    void hkgpConvexHull_getSupportingVertex(const hkVector4f& dir, hkVector4f& out);
};

void hkgpConvexHull::hkgpConvexHull_getSupportingVertex(const hkVector4f& direction, hkVector4f& vertexOut) {
    hkgpConvexHullImpl* inner = m_data;
    if (inner->m_transposed.isEmpty()) {
        hkArray<hkVector4f> verts;
        hkVector4f* dst = verts.expandBy(inner->m_numVerts);
        for (Vertex* n = inner->m_head; n; n = n->m_next) {
            *dst++ = n->m_pos;
        }
        hkGeometryProcessing::buildTransposedArray(verts, inner->m_transposed);
    }
    hkGeometryProcessing::getSupportingVertex(inner->m_transposed, direction, vertexOut);
}
}   // namespace ns_hkgpConvexHull_getSupportingVertex
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14181a170  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2250
namespace ns_hkgpConvexHull_getLocalInertia {



extern const char str_hkgpConvexHull_buildMassProperties_need[];
extern const char str_Y_NightlyJobs_06_23_Mon_05_Source_Common[];




class hkgpConvexHullImpl
{
public:
    char pad000[0x140];
    hkTransformf m_inertiaSpace;        // 0x140
    hkVector4f m_inertiaDiagonal;       // 0x180
    char pad190[0x1e8 - 0x190];
    unsigned int m_numVertices;         // 0x1e8
    bool m_hasMassProperties;           // 0x1ec
};


class hkgpConvexHull : public hkReferencedObject
{
public:
    void getLocalInertia(hkTransformf& inertiaSpace, hkVector4f& inertiaDiagonal) const;

    hkgpConvexHullImpl* m_data;     // 0x10
};

// src: PC_PDB_2019 0x14181a170
void hkgpConvexHull::getLocalInertia(hkTransformf& inertiaSpace, hkVector4f& inertiaDiagonal) const
{
    hkgpConvexHullImpl* impl = m_data;
    if (!impl->m_hasMassProperties)
    {
        char assertBuf[0x200];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "No mass properties available (" << impl->m_numVertices << str_hkgpConvexHull_buildMassProperties_need;
        if (hkError::messageError(0x79f9d887, assertBuf, str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 0x16e))
            __debugbreak();
    }
    inertiaSpace = m_data->m_inertiaSpace;
    inertiaDiagonal.m_quad = m_data->m_inertiaDiagonal.m_quad;
}
}   // namespace ns_hkgpConvexHull_getLocalInertia

// @f4 0x14181a530  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2314
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkgpConvexHull_getMajorPlanes {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree


class hkFourTransposedPointsf;

class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct HullTriangle {
    HullTriangle *m_next;
    HullTriangle *m_prev;
    HullVertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct PositionAsTransform {};
  template <class Transform>
  void buildBevelPlanes(float maxCosAngle,
                        hkArray<hkVector4f> &bevelPlanes) const;
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  void *m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      HullTriangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  hkTransformf m_localTransform;
  hkVector4f m_inertia;
  hkMatrix3f m_inertiaMatrix;
  hkSimdFloat32 m_volume, m_surface;
  int m_dimensions, m_pid;
  unsigned m_uid;
  bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
};
extern const char str_hkgpConvexHull_buildMassProperties_need[];
extern const char str_Y_NightlyJobs_06_23_Mon_05_Source_Common[];
class hkgpConvexHull : public hkReferencedObject {
  hkgpConvexHullImpl *m_data;

public:
  void getLocalInertia(hkTransformf &, hkVector4f &) const;
  hkSimdFloat32 getWidth(const hkVector4f &) const;
  void getMajorPlanes(hkVector4f planes[]) const;
};
// src: PC_PDB_2019 0x14181a530
void hkgpConvexHull::getMajorPlanes(hkVector4f planes[]) const {
  const hkgpConvexHullImpl *impl = m_data;
  if (!impl->m_hasMassProperties) {
    char text[512];
    hkErrStream stream(text, sizeof(text));
    stream << "No mass properties available (" << impl->m_uid << str_hkgpConvexHull_buildMassProperties_need;
    if (hkError::messageError(0x79f9d887, text, str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 366))
      __debugbreak();
  }
  hkTransformf local;
  {
    hkVector4f inertia;
    getLocalInertia(local, inertia);
  }
  int indices[3] = {0, 1, 2};
  hkSimdFloat32 widths[3];
  widths[0] = getWidth(local.getColumn<0>());
  widths[1] = getWidth(local.getColumn<1>());
  widths[2] = getWidth(local.getColumn<2>());
  for (int i = 0; i < 2; ++i) {
    int j = i + 1;
    if (widths[i].isLess(widths[j])) {
      hkMath::swap(widths[i], widths[j]);
      hkMath::swap(indices[i], indices[j]);
      i = -1;
    }
  }
  for (int i = 0; i < 3; ++i) {
    planes[i] = local.getColumn(indices[i]);
    planes[i].normalizeIfNotZero<3>();
    planes[i].setPlaneConstant(local.getTranslation());
  }
}
}   // namespace ns_hkgpConvexHull_getMajorPlanes
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14181b350  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2515
namespace ns_hkgpConvexHull_generateGeometry {
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4> m_vertices;
    hkArray<Triangle> m_triangles;
};

struct hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    enum Inputs
    {
        SOURCE,
        INTERNAL
    };

    struct HullVertex
    {
        HullVertex* m_next;
        HullVertex* m_previous;
        hkVector4 m_source;
        int m_position[3];
    };

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_previous;
        HullVertex* m_vertices[3];
    };

    void generateGeometry(Inputs inputs, hkGeometry& geometry, int material, bool planarTwoSided) const;

private:
    __forceinline hkVector4 getPosition(const HullVertex* vertex) const;

    hkgpConvexHullImpl* m_impl;
};

struct hkgpConvexHullImpl
{
    char m_beforeVertices[0x30];
    hkgpConvexHull::HullVertex* m_firstVertex;
    int m_numVertices;
    char m_beforeTriangles[0x0c];
    hkgpConvexHull::Triangle* m_firstTriangle;
    int m_numTriangles;
    char m_beforeDomain[0xbc];
    hkVector4 m_domainOrigin;
    hkVector4 m_domainScale;
    hkVector4 m_inverseDomainScale;
    char m_beforeDimension[0xa0];
    int m_dimension;
};

__forceinline hkVector4 hkgpConvexHull::getPosition(const HullVertex* vertex) const
{
    hkIntVector quantized;
    quantized.set(vertex->m_position[0], vertex->m_position[1], vertex->m_position[2], 0);
    hkVector4 position;
    quantized.convertS32ToF32(position);
    position.zeroComponent<3>();
    position.setAddMul(m_impl->m_domainOrigin, position, m_impl->m_inverseDomainScale);
    return position;
}

// src: PC_PDB_2019 0x14181b350
void hkgpConvexHull::generateGeometry(Inputs inputs, hkGeometry& geometry, int material, bool planarTwoSided) const
{
    const bool useSource = inputs == SOURCE;
    switch (m_impl->m_dimension) {
    case 3: {
        const int firstVertex = geometry.m_vertices.getSize();
        hkPointerMap<const HullVertex*, int> indices;
        hkVector4* positions = geometry.m_vertices.expandBy(m_impl->m_numVertices);
        hkGeometry::Triangle* triangles = geometry.m_triangles.expandBy(m_impl->m_numTriangles);
        indices.reserve(m_impl->m_numVertices);

        for (const HullVertex* vertex = m_impl->m_firstVertex; vertex; vertex = vertex->m_next) {
            indices.insert(vertex, firstVertex + indices.getSize());
            if (useSource) {
                *positions++ = vertex->m_source;
            } else {
                *positions++ = getPosition(vertex);
            }
        }

        for (const Triangle* face = m_impl->m_firstTriangle; face; face = face->m_next) {
            triangles->m_a = indices.getWithDefault(face->m_vertices[0], -1);
            triangles->m_b = indices.getWithDefault(face->m_vertices[1], -1);
            triangles->m_c = indices.getWithDefault(face->m_vertices[2], -1);
            triangles->m_material = material;
            ++triangles;
        }
        break;
    }
    case 2: {
        const int firstVertex = geometry.m_vertices.getSize();
        hkArray<int> indices;
        const int sides = planarTwoSided ? 2 : 1;
        hkVector4* positions = geometry.m_vertices.expandBy(m_impl->m_numVertices);
        hkGeometry::Triangle* triangles = geometry.m_triangles.expandBy((m_impl->m_numVertices - 2) * sides);
        indices.reserve(m_impl->m_numVertices);

        for (const HullVertex* vertex = m_impl->m_firstVertex; vertex; vertex = vertex->m_next) {
            indices.pushBackUnchecked(firstVertex + indices.getSize());
            if (useSource) {
                *positions++ = vertex->m_source;
            } else {
                *positions++ = getPosition(vertex);
            }
        }

        const int triangleCount = indices.getSize() - 1;
        for (int i = 1; i < triangleCount; ++i) {
            triangles->m_a = indices[0];
            triangles->m_b = indices[i];
            triangles->m_c = indices[i + 1];
            triangles->m_material = material;
            ++triangles;

            if (planarTwoSided) {
                triangles->m_a = indices[0];
                triangles->m_b = indices[i + 1];
                triangles->m_c = indices[i];
                triangles->m_material = material;
                ++triangles;
            }
        }
        break;
    }
    }
}
}   // namespace ns_hkgpConvexHull_generateGeometry

// @f4 0x14181dbd0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:1160
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHullImpl_buildBevelPlanes {
#define HK_DISABLE_MATH_CONSTRUCTORS


class hkFourTransposedPointsf;

class hkgpConvexHull;
class hkgpConvexHullImpl {
public:
    struct Vertex {
        Vertex *m_next;
        Vertex *m_prev;
        hkVector4f m_source;
        int m_x[3];
    };
    struct Triangle {
        Triangle *m_next;
        Triangle *m_prev;
        Vertex *m_vertices[3];
        hkUlong m_links[3];
        struct {
            int m_c[3];
            hkInt64 m_d;
            int m_index;
        } m_plane;
        // Each pair of bits encodes the next vertex around the triangle.
        const Vertex *end(unsigned i) const { return m_vertices[(hkLong(9) >> (i << 1)) & 3]; }
        const Triangle *neighbor(int edge) const {
            return reinterpret_cast<const Triangle *>(m_links[edge] & ~hkUlong(3));
        }
    };
    struct PositionAsTransform {};
    template <class Transform> void buildBevelPlanes(float maxCosAngle, hkArray<hkVector4f> &bevelPlanes) const;
    struct {
        hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs, m_internalInputs,
            m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
    } m_config;
    hkgpConvexHull* m_hull;
    struct Mesh {
        void *vtable;
        int referenceInfo[2];
        struct VertexList {
            void *allocator;
            Vertex *first;
            int count;
        } vertices;
        struct TriangleList {
            void *allocator;
            Triangle *first;
            int count;
        } triangles;
    } m_mesh;
    hkArray<Vertex> m_pendings;
    hkArray<hkVector4f> m_planes;
    hkArray<hkFourTransposedPointsf> m_supportCache;
    hkVector4f m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    hkMatrix3f m_inertiaMatrix;
    hkSimdFloat32 m_volume, m_surface;
    int m_dimensions, m_pid;
    unsigned m_uid;
    bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
    hkVector4f worldPosition(const Vertex &v) const {
        hkIntVector i;
        i.load<3>(reinterpret_cast<const unsigned *>(v.m_x));
        hkVector4f point;
        i.convertS32ToF32(point);
        point.zeroComponent<3>();
        hkVector4f pos;
        pos.setAddMul(m_origin, point, m_scaleInv);
        return pos;
    }
};

extern const char str_Y_NightlyJobs_06_23_Mon_05_Source_Common[];
// src: PC_PDB_2019 0x14181dbd0
template <>
void hkgpConvexHullImpl::buildBevelPlanes<hkgpConvexHullImpl::PositionAsTransform>(
    float maxCosAngle, hkArray<hkVector4f> &bevelPlanes) const {
    if (!m_hasIndexing) {
        char text[512];
        hkErrStream message(text, sizeof(text));
        message << "No index available (" << m_uid
                << ") hkgpConvexHull::buildIndices need to be called before this "
                   "operation.";
        if (hkError::messageError(0x79f9d886, text, str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 358))
            __debugbreak();
    }
    if (m_dimensions != 3)
        return;
    hkSimdFloat32 limit;
    limit.setFromFloat(maxCosAngle);
    for (const Triangle *tri = m_mesh.triangles.first; tri; tri = tri->m_next) {
        for (int i = 0; i < 3; ++i) {
            const Vertex *start = tri->m_vertices[i], *end = tri->end(i);
            const Triangle *other = tri->neighbor(i);
            bool reverse = false;
            for (int axis = 0; axis < 3; ++axis) {
                const int x = start->m_x[axis];
                if (x < end->m_x[axis])
                    break;
                if (x > end->m_x[axis]) {
                    reverse = true;
                    break;
                }
            }
            // A closed three-dimensional hull has a neighbor across every edge.
            if (reverse && other)
                continue;
            const int index = tri->m_plane.m_index;

            if (index == other->m_plane.m_index)
                continue;
            const hkVector4f &a = m_planes[index];
            const hkVector4f &b = m_planes[tri->neighbor(i)->m_plane.m_index];
            if (a.dot<3>(b).isLess(limit)) {
                hkVector4f plane;
                plane.setAdd(a, b);
                if (plane.normalizeIfNotZero<3>()) {
                    plane.setW(plane.dot<3>(worldPosition(*start)));
                    if (m_config.m_ensurePlaneEnclosing) {
                        for (Vertex *v = m_mesh.vertices.first; v; v = v->m_next) {
                            hkSimdFloat32 d;
                            d.setMax(plane.getW(), plane.dot<3>(worldPosition(*v)));
                            plane.setW(d);
                        }
                    }
                    plane.setW(-plane.getW());
                    bevelPlanes.pushBack(plane);
                }
            }
        }
    }
}
}   // namespace ns_hkgpConvexHullImpl_buildBevelPlanes
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14181df70  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:1036
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkgpConvexHullImpl_buildIndices_hkgpConvexHullImpl_PositionAsTransform {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2
#define HKVOLATILE_SPECIAL_MEMBERS

namespace hkAlgorithm {
    template<class T> class less {};
    template<class T, class Compare> void quickSortRecursive(T*, int, int, Compare);
    template<class T, class Compare> inline void quickSort(T *data, int count, Compare compare) {
        if (count > 1)
            quickSortRecursive(data, 0, count - 1, compare);
    }
}

class hkFourTransposedPointsf;

class hkgpConvexHull {
public:
    struct BuildConfig {
        hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs;
        hkBool m_internalInputs, m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
    };
};

class hkgpConvexHullImpl {
public:
    struct PositionAsTransform;
    struct Vertex {
        Vertex *m_next, *m_prev;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs, m_index;
    };
    struct Triangle {
        Triangle *m_next, *m_prev;
        Vertex *m_vertices[3];
        hkUlong m_links[3];
        struct Plane {
            int m_c[3];
            hkInt64 m_d;
            int m_index;
        } m_plane;
        int m_id, m_index;
    };
    struct SortedTriangle {
        Triangle *m_triangle;
        float m_area;
    };
    struct Edge {
        Triangle *m_triangle;
        int m_index;
        static Edge unpack(hkUlong link) {
            Edge e;
            e.m_index = int(link) & 3;
            e.m_triangle = reinterpret_cast<Triangle*>(link & ~hkUlong(3));
            return e;
        }
        Edge next() const {
            Edge e = { m_triangle, (9 >> (m_index * 2)) & 3 };
            return e;
        }
        Edge prev() const {
            Edge e = { m_triangle, (18 >> (m_index * 2)) & 3 };
            return e;
        }
        Edge across() const { return unpack(m_triangle->m_links[m_index]); }
    };
    template<class T> struct MeshList {
        void *m_allocator;
        T *m_first;
        int m_count;
        T *last() const {
            T *p = m_first;
            if (p)
                while (p->m_next) p = p->m_next;
            return p;
        }
    };
    struct Mesh : hkReferencedObject {
        MeshList<Vertex> m_vertices;
        MeshList<Triangle> m_triangles;
    };
    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull *m_hull;
    Mesh m_mesh;
    hkArray<Vertex> m_pendings;
    hkArray<hkVector4f> m_planes;
    hkArray<hkFourTransposedPointsf> m_supportCache;
    hkVector4f m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    hkMatrix3f m_inertiaMatrix;
    hkSimdFloat32 m_volume, m_surface;
    int m_dimensions, m_pid;
    unsigned m_uid;
    bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;

    static hkIntVector coordinates(const Vertex& v) {
        hkIntVector i;
        i.load<3>(reinterpret_cast<const unsigned*>(v.m_x));
        return i;
    }
    hkVector4f worldPosition(const Vertex& v) const { return worldPosition(coordinates(v)); }
    hkVector4f worldPosition(const hkIntVector& i) const {
        hkVector4f point;
        i.convertS32ToF32(point);
        point.zeroComponent<3>();
        hkVector4f pos;
        pos.setAddMul(m_origin, point, m_scaleInv);
        return pos;
      }
    template<class Transform> const hkVector4f& getCentroid() const;
    template<class Transform> void buildIndices();
};

// src: PC_PDB_2019 0x14181df70
template<> void hkgpConvexHullImpl::buildIndices<hkgpConvexHullImpl::PositionAsTransform>() {
    if (m_hasIndexing)
        return;

    hkArray<SortedTriangle> sorted;
    hkPointerMap<Triangle*, int> indices;
    hkArray<hkVector4f> planes;
    if (m_mesh.m_triangles.m_count) {
        sorted.reserveExactly(m_mesh.m_triangles.m_count);
        for (Triangle *t = m_mesh.m_triangles.m_first; t; t = t->m_next) {
            SortedTriangle& entry = *sorted.expandByUnchecked(1);
            entry.m_triangle = t;
            hkIntVector ic = coordinates(*t->m_vertices[2]);
            hkIntVector ib = coordinates(*t->m_vertices[1]);
            hkIntVector ia = coordinates(*t->m_vertices[0]);
            hkVector4f c = worldPosition(ic);
            hkVector4f b = worldPosition(ib);
            hkVector4f a = worldPosition(ia);
            hkVector4f ab, ac, normal;
            ab.setSub(b, a);
            ac.setSub(c, a);
            normal.setCross(ab, ac);
            entry.m_area = normal.length<3>().getReal();
        }
        hkAlgorithm::quickSort(sorted.begin(), sorted.getSize(), hkAlgorithm::less<SortedTriangle>());
        int index = 0;
        indices.reserve(m_mesh.m_triangles.m_count);
        planes.setSize(m_mesh.m_triangles.m_count);
        for (Triangle *t = m_mesh.m_triangles.m_first; t; t = t->m_next, ++index) {
            indices.insert(t, index);
            hkIntVector ic = coordinates(*t->m_vertices[2]);
            hkIntVector ib = coordinates(*t->m_vertices[1]);
            hkIntVector ia = coordinates(*t->m_vertices[0]);
            hkVector4f c = worldPosition(ic);
            hkVector4f b = worldPosition(ib);
            hkVector4f a = worldPosition(ia);
            hkVector4f ab, ac, plane;
            ab.setSub(b, a);
            ac.setSub(c, a);
            plane.setCross(ab, ac);
            plane.normalizeIfNotZero<3>();
            plane.setPlaneConstant(a);
            planes[index] = plane;
            t->m_index = index;
            t->m_plane.m_index = -1;
        }
    }
    int vertexIndex = 0;
    for (Vertex *v = m_mesh.m_vertices.m_first; v; v = v->m_next)
        v->m_index = vertexIndex++;

    m_planes.clear();
    if (m_dimensions == 3) {
        hkArray<Edge> stack;
        for (int i = 0; i < sorted.getSize(); ++i) {
            Triangle *t = sorted[i].m_triangle;
            if (t->m_plane.m_index != -1)
                continue;
            const hkVector4f& plane = planes[indices.getWithDefault(t, -1)];
            t->m_plane.m_index = m_planes.getSize();
            m_planes.pushBack(plane);
            stack.clear();
            stack.pushBack(Edge::unpack(t->m_links[0]));
            stack.pushBack(Edge::unpack(t->m_links[1]));
            stack.pushBack(Edge::unpack(t->m_links[2]));
            while (stack.getSize()) {
                Edge edge = stack.back();
                stack.popBack();
                Triangle *neighbor = edge.m_triangle;
                if (neighbor->m_plane.m_index != -1)
                    continue;
                const hkVector4f& other = planes[indices.getWithDefault(neighbor, -1)];
                if (other.isNormalized<3>() &&
                    !(plane.dot<3>(other).getReal() >= m_config.m_minCosAngle))
                    continue;
                neighbor->m_plane.m_index = t->m_plane.m_index;
                stack.pushBack(edge.next().across());
                stack.pushBack(edge.prev().across());
            }
        }
    } else if (m_dimensions == 2) {
        hkVector4f center = getCentroid<PositionAsTransform>();
        Vertex *prev = m_mesh.m_vertices.last();
        for (Vertex *v = m_mesh.m_vertices.m_first; v; prev = v, v = v->m_next) {
            hkVector4f a = worldPosition(*prev);
            hkVector4f b = worldPosition(*v);
            hkVector4f edge;
            edge.setSub(b, a);
            hkVector4f& plane = m_planes.expandOne();
            plane.setCross(m_projectionPlane, edge);
            plane.normalizeIfNotZero<3>();
            plane.setW(-a.dot<3>(plane));
            plane.setFlipSign(plane, plane.dot4xyz1(center).signBitClear());
        }
    } else if (m_dimensions == 1) {
        hkVector4f a = worldPosition(*m_mesh.m_vertices.m_first);
        hkVector4f b = worldPosition(*m_mesh.m_vertices.last());
        hkVector4f plane;
        plane.setSub(b, a);
        plane.normalize<3>();
        plane.setPlaneConstant(b);
        m_planes.pushBack(plane);
        plane.setNeg<4>(plane);
        plane.setPlaneConstant(a);
        m_planes.pushBack(plane);
    }
    if (m_config.m_ensurePlaneEnclosing) {
        for (Vertex *v = m_mesh.m_vertices.m_first; v; v = v->m_next) {
            for (int i = 0; i < m_planes.getSize(); ++i) {
                hkSimdFloat32 distance = m_planes[i].dot<3>(v->m_source) + m_planes[i].getComponent<3>();
                if (distance.isGreaterZero())
                    m_planes[i].setW(m_planes[i].getComponent<3>() - distance);
            }
        }
    }
    if (m_planes.getSize())
        m_planes.optimizeCapacity(0, true);
    m_hasIndexing = true;
}
}   // namespace ns_hkgpConvexHullImpl_buildIndices_hkgpConvexHullImpl_PositionAsTransform
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141824240  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:233
namespace ns_hkgpConvexHullImpl_ctor {
// Havok's global counter of convex hull ids.
extern volatile long hkgpConvexHullImpl_g_uidGenerator;




// src: Havok (hkgpAbstractMesh item list: used and free chains plus the used count)
template <class T>
struct hkgpAbstractMeshList
{
    hkgpAbstractMeshList() : m_used(0), m_free(0), m_numUsed(0) {}

    T* m_used;       // 00
    T* m_free;       // 08
    int m_numUsed;   // 10
};

// src: symbol map (??_7?$hkgpAbstractMesh@UEdge@hkgpConvexHullImpl@@UVertex@2@UTriangle@2@UhkContainerHeapAllocator@@@@6B@)
template <class EDGE, class VERTEX, class TRIANGLE, class ALLOCATOR>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    hkgpAbstractMesh() {}
    virtual ~hkgpAbstractMesh() {}

    hkgpAbstractMeshList<VERTEX> m_vertices;     // 10
    hkgpAbstractMeshList<TRIANGLE> m_triangles;  // 28
    hkArray<void*> m_vertexPages;                // 40
    hkArray<void*> m_trianglePages;              // 50
    hkArray<void*> m_freeEdges;                  // 60
};

class hkgpConvexHull
{
public:
    struct BuildConfig
    {
        BuildConfig();

        char m_data[0x10];
    };
};

class hkgpConvexHullImpl
{
public:
    struct Edge;
    struct Vertex;
    struct Triangle;

    hkgpConvexHullImpl();
    void reset(bool keepConfig);

    hkgpConvexHull::BuildConfig m_config;                                              // 000
    hkgpConvexHull* m_hull;                                                                      // 010
    hkgpAbstractMesh<Edge, Vertex, Triangle, hkContainerHeapAllocator> m_mesh;         // 018
    char unk88[0x1e8 - 0x88];
    int m_uid;                                                                         // 1e8
};

// src: symbol map (hkgpConvexHullImpl, ctor reasoned from its callees BuildConfig::BuildConfig and reset)
hkgpConvexHullImpl::hkgpConvexHullImpl()
{
    m_uid = _InterlockedExchangeAdd(&hkgpConvexHullImpl_g_uidGenerator, 1);
    reset(false);
}
}   // namespace ns_hkgpConvexHullImpl_ctor

// @f4 0x141827b00  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:952
#pragma push_macro("g_vectorfConstants")
namespace ns_hkgpConvexHullImpl_clipLine {
#define g_vectorfConstants g_vectorfConstants_2


class hkFourTransposedPointsf;

class hkgpConvexHull;
class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct HullTriangle {
    HullTriangle *m_next;
    HullTriangle *m_prev;
    HullVertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  hkgpConvexHull* m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      HullTriangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  hkTransformf m_localTransform;
  hkVector4f m_inertia;
  hkMatrix3f m_inertiaMatrix;
  hkSimdFloat32 m_volume, m_surface;
  int m_dimensions, m_pid;
  unsigned m_uid;
  bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
  bool clipLine(const hkVector4f &, const hkVector4f &, float &, float &,
                float) const;
};
extern const char str_Y_NightlyJobs_06_23_Mon_05_Source_Common[];
// src: PC_PDB_2019 0x141827b00
bool hkgpConvexHullImpl::clipLine(const hkVector4f &aIn, const hkVector4f &bIn,
                                  float &t0, float &t1, float epsilon) const {
  if (!m_hasIndexing) {
    char text[512];
    hkErrStream message(text, sizeof(text));
    message << "No index available (" << m_uid
            << ") hkgpConvexHull::buildIndices need to be called before this "
               "operation.";
    if (hkError::messageError(0x79f9d886, text, str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 358))
      __debugbreak();
  }

  hkVector4f start = aIn;
  hkVector4f delta;
  delta.setSub(bIn, start);
  hkVector4f enter, leave, eps, negativeEps;
  enter.setZero();
  leave = hkVector4f::getConstant<HK_QUADREAL_1>();
  eps.setAll(hkSimdFloat32::fromFloat(epsilon));
  hkVector4f zero;
  zero.setZero();
  negativeEps.setSub(zero, eps);
  const int n = m_planes.getSize();
  for (int i = 0; i < n; i += 4) {
    hkVector4f x = m_planes[i], y = m_planes[(i + 1) % n],
               z = m_planes[(i + 2) % n], w = m_planes[(i + 3) % n];
    _MM_TRANSPOSE4_PS(x.m_quad, y.m_quad, z.m_quad, w.m_quad);
    hkVector4f num, den, t;
    num.setAddMul(w, x, start.getComponent<0>());
    num.addMul(y, start.getComponent<1>());
    num.addMul(z, start.getComponent<2>());
    num.setNeg<4>(num);
    den.setMul(x, delta.getComponent<0>());
    den.addMul(y, delta.getComponent<1>());
    den.addMul(z, delta.getComponent<2>());
    hkVector4fComparison in = den.less(negativeEps), out = eps.less(den);
    t.setDiv<HK_ACC_FULL, HK_DIV_SET_MAX>(num, den);

    in.setAnd(in, enter.less(t));
    out.setAnd(out, t.less(leave));
    enter.setSelect(in, t, enter);
    leave.setSelect(out, t, leave);
  }
  hkSimdFloat32 low = enter.horizontalMax<4>(), high = leave.horizontalMin<4>();
  t0 = low.getReal();
  t1 = high.getReal();
  return low.isLess(high) != 0;
}
}   // namespace ns_hkgpConvexHullImpl_clipLine
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141827e60  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:280
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHullImpl_clone {
// src: PC_PDB_2019 0x141827e60 (hkgpConvexHullImpl::clone, hkgpConvexHullInternals.h:280-344 per the PDB line map)
// callees bind by their real decorated names (List<Triangle,Vertex::tBase,...>::allocate(const Triangle&), PoolAllocator<Vertex,32>::allocateNewPool).
// ref: Havok 2014.1 SDK Common/Internal/GeometryProcessing/hkGeometryProcessing.h:157-187 (PoolAllocator; allocate(const T&) HKGP_FORCE_INLINE at :175),
//      Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h/.inl (List, Triangle vertex()/link()),
//      Common/Internal/GeometryProcessing/Topology/hkgpTopology.h:21-23 (uid2ulong/ulong2uid HKGP_FORCE_INLINE), :66-104 (Edge ctor/link/uid/isValid),
//      Topology/hkgpTopology.inl:27-47 (Edge::bind). HKGP_FORCE_INLINE == HK_FORCE_INLINE (hkGeometryProcessing.h:25-31).
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkgpConvexHullImpl;
class hkgpConvexHull
{
public:
    struct Vertex {};
    struct Triangle {};
};

struct hkGeometryProcessing
{
    template<class T, int N, class A = hkContainerHeapAllocator> struct PoolAllocator
    {
        struct Item
        {
            hkUint8 m_data[sizeof(T)];
            __declspec(align(16)) void* m_pool;
        };
        struct Pool
        {
            Item m_items[N];
            Item* m_free;
            Pool* m_links[2];
            int m_used;
        };
        PoolAllocator() : m_firstPool(0) {}
        inline Item* allocateItem()   // hkGeometryProcessing.inl:107 (plain inline)
        {
            Pool* pool = (m_firstPool && m_firstPool->m_free) ? m_firstPool : allocateNewPool();
            if (pool)
            {
                Item* item = pool->m_free;
                pool->m_free = *(Item**)item;
                item->m_pool = pool;
                ++pool->m_used;
                return item;
            }
            return 0;
        }
        __forceinline T* allocate(const T& value) { return new(allocateItem()) T(value); }
    private:
        Pool* allocateNewPool();
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkUint64 Uid;
    template<typename T, typename BASE, typename ALLOCATOR = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return m_next; }
            __forceinline T*& next() { return m_next; }
            __forceinline T* prev() const { return m_prev; }
            __forceinline T*& prev() { return m_prev; }
            Item() : BASE() {}
            Item& operator=(const Item&) { return *this; }
        protected:
            Item(const Item& other) : BASE(other) {}
        private:
            T* m_next;
            T* m_prev;
        };
        List() : m_used(0), m_numUsed(0) {}
        inline T* allocate(const T& value)
        {
            T* item = m_allocator.allocate(value);
            if (item)
            {
                item->prev() = 0;
                item->next() = m_used;
                if (m_used) m_used->prev() = item;
                m_used = item;
                m_numUsed++;
            }
            return item;
        }
        __forceinline T* getFirst() const { return m_used; }
        __forceinline T* getLast() const { T* t = getFirst(); if (t) { while (t->next()) t = t->next(); } return t; }
        __forceinline int getSize() const { return m_numUsed; }
    private:
        ALLOCATOR m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };
    template<typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };
    template<typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE, hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, hkContainerHeapAllocator> >::Item
    {
        __forceinline VERTEX vertex(int i) const { return m_vertices[i]; }
        __forceinline VERTEX& vertex(int i) { return m_vertices[i]; }
        __forceinline Uid link(int i) const { return m_links[i]; }
        __forceinline Uid& link(int i) { return m_links[i]; }
    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

class hkgpConvexHullImpl
{
public:
    struct Plane { int m_c[3]; __int64 m_d; int m_index; };
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex>
    {
        Vertex() : m_scratch(0.0f), m_index(-1) {}
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
    };
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, hkgpConvexHull::Triangle, Vertex*>
    {
        Plane m_plane;
        int m_pid;
        int m_index;
    };
    // hkgpAbstractMesh.h:270-271: both lists take VERTEX::tBase as BASE
    typedef hkgpAbstractMeshDefinitions::List<Vertex, Vertex::tBase, hkGeometryProcessing::PoolAllocator<Vertex, 32> > VertexList;
    typedef hkgpAbstractMeshDefinitions::List<Triangle, Vertex::tBase, hkGeometryProcessing::PoolAllocator<Triangle, 32> > TriangleList;

    struct BuildConfig
    {
        hkBool m_allowLowerDimensions;
        hkBool m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices;
        hkBool m_buildIndices;
        hkBool m_buildMassProperties;
        hkBool m_sortInputs;
        hkBool m_internalInputs;
        hkBool m_checkForDegeneratedMassProperties;
        hkBool m_ensurePlaneEnclosing;
    };

    __forceinline void* __cdecl operator new(hk_size_t nbytes) { void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkgpConvexHullImpl)); return obj; }
    __forceinline void* __cdecl operator new(hk_size_t n, void* p) { return p; }
    __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkgpConvexHullImpl)); } }
    __forceinline void __cdecl operator delete(void*, void*) { }
    hkgpConvexHullImpl();
    hkgpConvexHullImpl* clone() const;

    BuildConfig m_config;
    hkgpConvexHull* m_hull;
    char m_meshHeader[0x10];
    VertexList m_vertices;
    TriangleList m_triangles;
    hkArray<Vertex, hkContainerHeapAllocator> m_pendings;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    char m_supportCache[0x10];
    hkVector4f m_centroids[2];
    char m_boundingBoxes[0x40];
    hkVector4f m_projectionAxis;
    hkVector4f m_projectionPlane;
    hkVector4f m_origin;
    hkVector4f m_scale;
    hkVector4f m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    char m_inertiaMatrix[0x30];
    hkVector4f m_volume;
    hkVector4f m_surface;
    int m_dimensions;
    int m_pid;
    unsigned int m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};


// hkgpTopology.h:21-23 (uid2ulong/ulong2uid), :66-104 (Edge), hkgpTopology.inl:27-47 (bind)
struct hkgpTopology
{
    static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i) { i = (hkUint32)(uid & 3); uid = hkClearBits(uid, 3); t = *(T**)&uid; }
};
struct Edge
{
    typedef hkgpConvexHullImpl::Triangle Triangle;
    __forceinline Edge(Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
    __forceinline Edge(const hkUlong& id) { hkgpTopology::ulong2uid(id, m_triangle, m_index); }
    __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }
    __forceinline hkUlong uid() const { return hkgpTopology::uid2ulong(m_triangle, m_index); }
    __forceinline bool isValid() const { return m_triangle != 0; }
    __forceinline void bind(const Edge& edge) const
    {
        m_triangle->link(m_index) = edge.uid();
        if (edge.isValid()) edge.m_triangle->link(edge.m_index) = uid();
    }
    Triangle* m_triangle;
    hkUint32 m_index;
};

hkgpConvexHullImpl* hkgpConvexHullImpl::clone() const
{
    hkgpConvexHullImpl* c = new hkgpConvexHullImpl();
    c->m_config = m_config;
    c->m_projectionAxis = m_projectionAxis;
    c->m_projectionPlane = m_projectionPlane;
    c->m_origin = m_origin;
    c->m_scale = m_scale;
    c->m_scaleInv = m_scaleInv;
    c->m_localTransform = m_localTransform;
    c->m_inertia = m_inertia;
    c->m_volume = m_volume;
    c->m_surface = m_surface;
    c->m_dimensions = m_dimensions;
    c->m_pid = m_pid;
    c->m_hasMassProperties = m_hasMassProperties;
    c->m_hasIndexing = m_hasIndexing;
    c->m_hull = 0;

    c->m_pendings.setSize(m_pendings.getSize());
    for (int i = 0; i < m_pendings.getSize(); ++i)
        c->m_pendings[i] = m_pendings[i];

    c->m_planes.setSize(m_planes.getSize());
    for (int i = 0; i < m_planes.getSize(); ++i)
        c->m_planes[i] = m_planes[i];

    hkPointerMap<Vertex*, Vertex*> vmap;
    if (m_vertices.getSize())
    {
        vmap.reserve(m_vertices.getSize());
        for (Vertex* v = m_vertices.getLast(); v; v = v->prev())
        {
            vmap.insert(v, c->m_vertices.allocate(*v));
        }
    }

    if (m_triangles.getSize())
    {
        hkPointerMap<hkUlong, hkUlong> emap;
        emap.reserve(m_triangles.getSize());
        for (Triangle* t = m_triangles.getLast(); t; t = t->prev())
        {
            Triangle* nt = c->m_triangles.allocate(*t);
            for (int j = 0; j < 3; ++j)
                nt->vertex(j) = vmap.getWithDefault(nt->vertex(j), 0);
            for (int i = 0; i < 3; ++i)
            {
                Edge e(nt, i);
                Edge o(emap.getWithDefault(e.link().uid(), 0));
                if (o.isValid())
                {
                    emap.remove(e.link().uid());
                    e.bind(o);
                }
                else
                {
                    emap.insert(Edge(t, i).uid(), e.uid());
                }
            }
        }
    }
    return c;
}
}   // namespace ns_hkgpConvexHullImpl_clone
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14182a170  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:2184
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHullImpl_generateVertexAdjacencyGraph {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x14182a170, hkgpConvexHullImpl::generateVertexAdjacencyGraph, hkgpConvexHullInternals.h:2184-2210);
// declaration: Havok 2014.1 SDK Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h:454 (hkArray<int>& edgesOut, hkArray<int>& vertexOffsetsOut, const).
// Error text/ids/line from the game's own strings (the hkErrStream expansion is the one the prelude uses for HK_ERROR).
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hkgpConvexHullImpl
{
    struct Item
    {
        Item* m_next;
        Item* m_prev;
    };
    struct Vertex : public Item
    {
        hkVector4f m_source;   // 0x10
        int m_x[3];            // 0x20
        float m_scratch;       // 0x2c
        int m_refs;            // 0x30
        int m_index;           // 0x34
    };
    struct Triangle : public Item
    {
        Vertex* m_vertices[3];            // 0x10
        unsigned __int64 m_links[3];      // 0x28
        __int64 m_planeBytes[4];          // 0x40
        int m_pid;                        // 0x60
        int m_index;                      // 0x64
    };
    struct List
    {
        void* m_allocator;   // 0x0
        Item* m_used;        // 0x8
        int m_numUsed;       // 0x10
        unsigned m_uid;      // 0x14
    };

    char m_pad0[0x28];       // config, hull, mesh header
    List m_vertices;         // 0x28
    List m_triangles;        // 0x40
    char m_pad1[0x1e8 - 0x58];
    unsigned int m_uid;      // 0x1e8
    bool m_hasMassProperties;           // 0x1ec
    bool m_degeneratedMassProperties;   // 0x1ed
    bool m_hasIndexing;      // 0x1ee

    void generateVertexAdjacencyGraph(hkArray<int>& edgesOut, hkArray<int>& vertexOffsetsOut) const;
};

void hkgpConvexHullImpl::generateVertexAdjacencyGraph(hkArray<int>& edges, hkArray<int>& vertexOffsets) const
{
    if (!m_hasIndexing)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "No index available (" << m_uid << ") hkgpConvexHull::buildIndices need to be called before this operation.";
        if (hkError::messageError(0x79f9d886, assertBuf, "Y:\\NightlyJobs\\06-23-Mon-05\\Source\\Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHullInternals.h", 358))
        {
            __debugbreak();
        }
    }

    hkArray<hkArray<int> > links;
    links.setSize(m_vertices.m_numUsed);
    for (const Triangle* t = static_cast<const Triangle*>(m_triangles.m_used); t; t = static_cast<const Triangle*>(t->m_next))
    {
        for (int i = 0; i < 3; ++i)
        {
            hkArray<int>& l = links[t->m_vertices[i]->m_index];
            const int next = (9 >> (i << 1)) & 3;
            l.pushBack(t->m_vertices[next]->m_index);
        }
    }

    edges.clear();
    edges.reserve(m_triangles.m_numUsed * 3 + m_vertices.m_numUsed);
    const int n = m_vertices.m_numUsed;
    vertexOffsets.reserve(n);
    vertexOffsets.setSizeUnchecked(n);

    for (int i = 0, offset = 0; i < links.getSize(); ++i)
    {
        edges.pushBack(links[i].getSize());
        for (int j = 0; j < links[i].getSize(); ++j)
        {
            edges.pushBack(links[i][j]);
        }
        vertexOffsets[i] = offset;
        offset = offset + 1 + links[i].getSize();
    }
}
}   // namespace ns_hkgpConvexHullImpl_generateVertexAdjacencyGraph
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14182a7b0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:1757
namespace ns_hkgpConvexHullImpl_getEdgeLengths {
class hkFourTransposedPointsf;

class hkgpConvexHull;
class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct HullTriangle {
    HullTriangle *m_next;
    HullTriangle *m_prev;
    HullVertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  hkgpConvexHull* m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      HullTriangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  hkTransformf m_localTransform;
  hkVector4f m_inertia;
  hkMatrix3f m_inertiaMatrix;
  hkSimdFloat32 m_volume, m_surface;
  int m_dimensions, m_pid;
  unsigned m_uid;
  bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
  hkSimdFloat32 getEdgeLengths() const;
};
// src: PC_PDB_2019 0x14182a7b0
hkSimdFloat32 hkgpConvexHullImpl::getEdgeLengths() const {
  hkSimdFloat32 length;
  length.setZero();
  switch (m_dimensions) {
  case 1: {
    const HullVertex *v = m_mesh.vertices.first;
    hkVector4f delta;
    delta.setSub(v->m_source, v->m_next->m_source);
    length = delta.length<3>();
    break;
  }
  case 2: {
    hkArray<hkVector4f> vertices;
    hkVector4f *out = vertices.expandBy(m_mesh.vertices.count);
    for (const HullVertex *v = m_mesh.vertices.first; v; v = v->m_next)
      *out++ = v->m_source;
    for (int j = vertices.getSize() - 1, i = 0; i < vertices.getSize();
         j = i++) {
      const hkVector4f &current = vertices[i];
      hkVector4f delta;
      delta.setSub(vertices[j], current);
      length.add(delta.length<3>());
    }
    break;
  }
  case 3:
    for (const HullTriangle *tri = m_mesh.triangles.first; tri;
         tri = tri->m_next) {
      for (int i = 0; i < 3; ++i) {
        const hkUlong &link = tri->m_links[i];
        const HullVertex *start = tri->m_vertices[i];
        // The two-bit fields of 9 give the next vertex in cyclic order.
        const HullVertex *end = tri->m_vertices[(hkLong(9) >> ((i & 255) * 2)) & 3];

        bool reverse = false;
        for (int axis = 0; axis < 3; ++axis) {
          if (start->m_x[axis] < end->m_x[axis])
            break;
          if (start->m_x[axis] > end->m_x[axis]) {
            reverse = true;
            break;
          }
        }
        // Count a shared edge once and omit edges internal to a plane.
        if (reverse && (link & ~hkUlong(3)))
          continue;
        if (tri->m_plane.m_index != -1 &&
            tri->m_plane.m_index ==
                reinterpret_cast<const HullTriangle *>(link & ~hkUlong(3))
                    ->m_plane.m_index)
          continue;

        length.add(start->m_source.distanceTo(end->m_source));
      }
    }
  }
  return length;
}
}   // namespace ns_hkgpConvexHullImpl_getEdgeLengths

// @f4 0x14182ab70  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:2453
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree


class hkFourTransposedPointsf;
class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct HullTriangle {
    HullTriangle *m_next;
    HullTriangle *m_prev;
    HullVertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  hkgpConvexHull* m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      HullTriangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  mutable hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  hkTransformf m_localTransform;
  hkVector4f m_inertia;
  hkMatrix3f m_inertiaMatrix;
  hkSimdFloat32 m_volume, m_surface;
  int m_dimensions, m_pid;
  unsigned m_uid;
  bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
  void getOrientedBoundingBox(hkVector4f &, hkTransformf &) const;
  hkSimdFloat32 getOrientedRectangle(const hkVector4f &, hkVector4f &,
                                     hkTransformf &) const;
  hkSimdFloat32 getSpan(const hkVector4f &axis, hkSimdFloat32 &minBound,
                        hkSimdFloat32 &maxBound) const;
};

extern const char str_hkgpConvexHull_buildIndices_need_to_be_c[], str_Y_NightlyJobs_06_23_Mon_05_Source_Common[];
// src: PC_PDB_2019 0x14182ab70
void hkgpConvexHullImpl::getOrientedBoundingBox(
    hkVector4f &halfExtents, hkTransformf &worldTransform) const {
  if (m_dimensions < 3) {
    getOrientedRectangle(m_projectionPlane, halfExtents, worldTransform);
    return;
  }
  if (!m_hasIndexing) {
    char text[512];
    hkErrStream stream(text, sizeof(text));
    stream << "No index available (" << m_uid << str_hkgpConvexHull_buildIndices_need_to_be_c;
    if (hkError::messageError(0x79f9d886, text, str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 358))
      __debugbreak();
  }
  hkSimdFloat32 bestDepth = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
  hkSimdFloat32 bestVolume = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
  for (int i = 0; i < m_planes.getSize(); ++i) {
    hkSimdFloat32 dBounds[2];
    const hkSimdFloat32 depth = getSpan(m_planes[i], dBounds[0], dBounds[1]);
    if (depth < bestDepth) {
      const hkSimdFloat32 newDepth = depth;
      hkVector4f extents;
      hkTransformf xform;
      hkSimdFloat32 area = getOrientedRectangle(m_planes[i], extents, xform);
      hkSimdFloat32 volume = area * (dBounds[1] - dBounds[0]);
      if (volume < bestVolume) {
        bestVolume = volume;
        bestDepth = newDepth;
        halfExtents = extents;
        halfExtents.setComponent<2>(newDepth);
        worldTransform = xform;
      }
    }
  }
  hkSimdFloat32 halfDepth = halfExtents.getComponent<2>() *
                            hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
  halfExtents.setComponent<2>(halfDepth);
  worldTransform.getTranslation().addMul(
      -halfDepth, worldTransform.getRotation().getColumn<2>());
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14182b5b0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:2441
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkgpConvexHullImpl_getSpan {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree


class hkFourTransposedPointsf;
class hkGeometryProcessing {
public:
  static void buildTransposedArray(const hkArray<hkVector4f>&, hkArray<hkFourTransposedPointsf>&);
  static void getSupportingVertex(const hkArrayBase<hkFourTransposedPointsf>&, const hkVector4f&, hkVector4f&);
};

class hkgpConvexHull;
class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct HullTriangle {
    HullTriangle *m_next;
    HullTriangle *m_prev;
    HullVertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  hkgpConvexHull* m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      HullTriangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  mutable hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  hkTransformf m_localTransform;
  hkVector4f m_inertia;
  hkMatrix3f m_inertiaMatrix;
  hkSimdFloat32 m_volume, m_surface;
  int m_dimensions, m_pid;
  unsigned m_uid;
  bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
  hkSimdFloat32 getSpan(const hkVector4f& axis, hkSimdFloat32& minBound, hkSimdFloat32& maxBound) const;
};

// src: PC_PDB_2019 0x14182b5b0
hkSimdFloat32 hkgpConvexHullImpl::getSpan(const hkVector4f& axis, hkSimdFloat32& minBound, hkSimdFloat32& maxBound) const {
  hkVector4f negAxis, maxSv, minSv;
  negAxis.setNeg<4>(axis);
    if (!m_supportCache.getSize()) {
      hkArray<hkVector4f> vertices;
      hkVector4f *out = vertices.expandBy(m_mesh.vertices.count);
      for (const HullVertex *v = m_mesh.vertices.first; v; v = v->m_next)
        *out++ = v->m_source;
      hkGeometryProcessing::buildTransposedArray(vertices, m_supportCache);
    }
  hkGeometryProcessing::getSupportingVertex(m_supportCache, axis, maxSv);
    if (!m_supportCache.getSize()) {
      hkArray<hkVector4f> vertices;
      hkVector4f *out = vertices.expandBy(m_mesh.vertices.count);
      for (const HullVertex *v = m_mesh.vertices.first; v; v = v->m_next)
        *out++ = v->m_source;
      hkGeometryProcessing::buildTransposedArray(vertices, m_supportCache);
    }
  hkGeometryProcessing::getSupportingVertex(m_supportCache, negAxis, minSv);
  maxBound = axis.dot<3>(maxSv);
  minBound = axis.dot<3>(minSv);
  return maxBound - minBound;
}
}   // namespace ns_hkgpConvexHullImpl_getSpan
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14182b800  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:807
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHullImpl_getSupportingVertex {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkFourTransposedPointsf;

struct hkGeometryProcessing {
    static void buildTransposedArray(const hkArray<hkVector4f, hkContainerHeapAllocator>& verts, hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>& out);
    static void getSupportingVertex(const hkArrayBase<hkFourTransposedPointsf>& arr, const hkVector4f& dir, hkVector4f& out);
};

struct Vertex {
    Vertex* m_next;
    char pad[8];
    hkVector4f m_pos;
};

struct hkgpConvexHullImpl {
    char pad[0x30];
    Vertex* m_mesh_m_vertices_m_used;
    int m_mesh_m_vertices_m_numUsed;
    char pad2[0x78 - 0x3c];
    hkArray<hkFourTransposedPointsf> m_transposed;

    void hkgpConvexHullImpl_getSupportingVertex(const hkVector4f& dir, hkVector4f& out);
};

void hkgpConvexHullImpl::hkgpConvexHullImpl_getSupportingVertex(const hkVector4f& direction, hkVector4f& vertexOut) {
    if (m_transposed.isEmpty()) {
        hkArray<hkVector4f> vertices;
        hkVector4f* dst = vertices.expandBy(m_mesh_m_vertices_m_numUsed);
        for (Vertex* n = m_mesh_m_vertices_m_used; n; n = n->m_next) {
            *dst++ = n->m_pos;
        }
        hkGeometryProcessing::buildTransposedArray(vertices, m_transposed);
    }
    hkGeometryProcessing::getSupportingVertex(m_transposed, direction, vertexOut);
}
}   // namespace ns_hkgpConvexHullImpl_getSupportingVertex
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14182bb30  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:927
namespace ns_hkgpConvexHullImpl_isPointInside {
class hkFourTransposedPointsf;

class hkgpConvexHull;
class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
    float m_scratch;
    int m_refs;
    int m_index;
  };
  struct Triangle {
    Triangle *m_next;
    Triangle *m_prev;
    HullVertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      hkInt64 side(const HullVertex &x) const {
        return (hkInt64)m_c[0] * x.m_x[0] + (hkInt64)m_c[1] * x.m_x[1] +
               (hkInt64)m_c[2] * x.m_x[2] + m_d;
      }
      int m_index;
    } m_plane;
    int m_pid, m_index;
  };
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  hkgpConvexHull* m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      Triangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  hkTransformf m_localTransform;
  hkVector4f m_inertia;
  hkMatrix3f m_inertiaMatrix;
  hkSimdFloat32 m_volume, m_surface;
  int m_dimensions, m_pid;
  unsigned m_uid;
  bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
  bool isPointInside(const hkVector4f &point, bool usePlanes,
                     float epsilon) const;
};

extern const hkVector4f xmm_45fff80045fff80045fff80045fff800;
extern const char str_hkgpConvexHull_buildIndices_need_to_be_c[], str_Y_NightlyJobs_06_23_Mon_05_Source_Common[];

// src: PC_PDB_2019 0x14182bb30
bool hkgpConvexHullImpl::isPointInside(const hkVector4f &point, bool usePlanes,
                                       float epsilon) const {
  if (!usePlanes) {
    HullVertex x;
    hkVector4f local;
    local.setSub(point, m_origin);
    local.mul(m_scale);
    hkVector4f lower;
    lower.setAll(-8192.0f);
    const bool outside =
        ((local.less(lower).getMask() |
          _mm_movemask_ps(_mm_cmplt_ps(xmm_45fff80045fff80045fff80045fff800.m_quad, local.m_quad))) &
         hkVector4ComparisonMask::MASK_XYZ) != 0;
    hkVector4f clipped;
    clipped.setClamped(local, lower, xmm_45fff80045fff80045fff80045fff800);
    const hkVector4f &half = hkVector4f::getConstant<HK_QUADREAL_INV_2>();
    hkVector4f below, above, rounded;
    below.setSub(clipped, half);
    above.setAdd(clipped, half);
    rounded.setSelect(clipped.lessZero(), below, above);
    hkIntVector xi;
    xi.setConvertF32toS32(rounded);
    xi.store<3>(x.m_x);
    if (outside)
      return false;
    for (const Triangle *t = m_mesh.triangles.first; t; t = t->m_next) {
      if (t->m_plane.side(x) > 0)
        return false;
    }
  } else {
    if (!m_hasIndexing) {
      char message[512];
      hkErrStream out(message, sizeof(message));
      out << "No index available (" << m_uid << str_hkgpConvexHull_buildIndices_need_to_be_c;
      if (hkError::messageError(0x79f9d886, message, str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 358))
        __debugbreak();
    }
    hkSimdFloat32 tolerance;
    tolerance.setFromFloat(epsilon);
    for (int i = 0; i < m_planes.getSize(); ++i) {
      if ((m_planes[i].dot<3>(point) + m_planes[i].getComponent<3>())
              .isGreater(tolerance))
        return false;
    }
  }
  return true;
}
}   // namespace ns_hkgpConvexHullImpl_isPointInside

// @f4 0x14182c9e0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:553
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkgpConvexHullImpl_rebuildDomainParameters {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2


class hkFourTransposedPointsf;
class hkgpConvexHull;
class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct HullTriangle {
    HullTriangle *m_next;
    HullTriangle *m_prev;
    HullVertex *m_points[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  hkgpConvexHull* m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      HullTriangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  mutable hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  void rebuildDomainParameters(const hkVector4f *points, int numPoints);
};

extern const char str_Y_NightlyJobs_06_23_Mon_05_Source_Common[], str_Input_domain_out_of_range[];
extern const hkVector4f xmm_37a7c5ac37a7c5ac37a7c5ac37a7c5ac;

// src: PC_PDB_2019 0x14182c9e0
void hkgpConvexHullImpl::rebuildDomainParameters(const hkVector4f *points, int numPoints) {
    if (!numPoints)
        return;
    hkVector4f minimum = points[0], maximum = minimum;
    for (int i = 1; i < numPoints; ++i) {
        minimum.setMin(minimum, points[i]);
        maximum.setMax(maximum, points[i]);
    }
    const hkVector4f &limit = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f negativeLimit;
    negativeLimit.setNeg<4>(limit);
    if ((minimum.less(negativeLimit).getMask() | maximum.greater(limit).getMask()) & 7) {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << str_Input_domain_out_of_range;
        if (hkError::messageError(0x405a2174, assertBuf, str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 572))
            __debugbreak();
    }
    hkVector4f halfExtent;
    halfExtent.setSub(maximum, minimum);
    halfExtent.setMax(halfExtent, xmm_37a7c5ac37a7c5ac37a7c5ac37a7c5ac);
    halfExtent.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f origin, scale;
    origin.setAdd(minimum, halfExtent);
    scale.setReciprocal3(halfExtent);
    m_origin = origin;
    m_scale = scale;
    m_origin.zeroComponent<3>();
    m_scale.zeroComponent<3>();
    m_scale.mul(hkSimdFloat32::fromFloat(8191.0f));
    m_scaleInv.setReciprocal3(m_scale);
}
}   // namespace ns_hkgpConvexHullImpl_rebuildDomainParameters
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14182cbc0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:1468
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHullImpl_refitDomainFromSources {
// permuter: matched under flags: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x14182cbc0, hkgpConvexHullImpl::refitDomainFromSources;
// locals points, v, tv; unit hkgpConvexHull.obj). VertexIterator: Havok 2013.2
// Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h:156-168.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkgpConvexHullImpl
{
public:
    struct Vertex
    {
        Vertex* m_next;        // 0x0
        Vertex* m_prev;        // 0x8
        hkVector4f m_source;   // 0x10
        uint32_t m_x[3];            // 0x20
        float m_scratch;       // 0x2c
        int m_refs;            // 0x30
        int m_index;           // 0x34
        Vertex* next() const { return m_next; }
    };
    // src: Havok 2013.2 hkgpAbstractMesh.h:156-168
    struct VertexIterator
    {
        VertexIterator(Vertex* first) : m_vertex(first) {}
        VertexIterator& operator++() { if (m_vertex) m_vertex = m_vertex->next(); return *this; }
        Vertex* operator()() const { return m_vertex; }
        operator const VertexIterator*() const { return m_vertex ? this : 0; }
        Vertex* m_vertex;
    };

    char m_pad0[0x30];
    Vertex* m_firstVertex;   // 0x30 m_mesh.m_vertices.m_used
    int m_numVertices;       // 0x38 m_mesh.m_vertices.m_numUsed
    uint8_t m_pad1[0x110 - 0x3c];
    hkVector4f m_origin;     // 0x110
    hkVector4f m_scale;      // 0x120
    int8_t m_pad2[0x1f0 - 0x130];

    VertexIterator getVertexIterator() const { return VertexIterator(m_firstVertex); }
    Vertex transform(const hkVector4f& x) const;
    void rebuildDomainParameters(const hkVector4f* points, const int numPoints);
    void refitDomainFromSources();
};

inline hkgpConvexHullImpl::Vertex hkgpConvexHullImpl::transform(const hkVector4f& x) const
{
    Vertex v;
    hkVector4f minV; minV.setAll(-8192.0f);
    hkVector4f d;
    d.setSub(x, m_origin);
    hkVector4f maxV; maxV.setAll(8191.0f);
    d.mul(m_scale);
    hkVector4f p;
    p.setClamped(d, minV, maxV);
    hkVector4f lo; lo.setSub(p, hkVector4f::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f hi; hi.setAdd(p, hkVector4f::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f r; r.setSelect(p.lessZero(), lo, hi);
    hkIntVector i;
    i.setConvertF32toS32(r);
    i.store<3>(v.m_x);
    return v;
}

void hkgpConvexHullImpl::refitDomainFromSources()
{
    hkArray<hkVector4f> points;
    hkVector4f* p = points.expandBy(m_numVertices);
    for (Vertex* v = m_firstVertex; v; v = v->next())
    {
        *p++ = v->m_source;
    }
    rebuildDomainParameters(points.begin(), points.getSize());
    for (VertexIterator v = getVertexIterator(); v; ++v)
    {
        const Vertex tv = transform(v()->m_source);
        v()->m_x[0] = tv.m_x[0];
        v()->m_x[1u] = tv.m_x[1];
        v()->m_x[2u] = tv.m_x[2];
    }
}
}   // namespace ns_hkgpConvexHullImpl_refitDomainFromSources
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
