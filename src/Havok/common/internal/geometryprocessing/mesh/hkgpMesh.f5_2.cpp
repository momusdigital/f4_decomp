// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkgpMesh
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkStridedVertices.h"
#include "types/hkgpConvexHull.h"

// @f4 0x14194ff60  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1989
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkgpMesh_generateSurfaceSamples {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkgpMesh

extern int hkError_messageWarning(int, const char *, const char *, int);
struct hkgpMeshBase {
  struct Vertex {
    Vertex *m_next, *m_prev;
    hkVector4f m_source;
    hkVector4f m_position, m_normal;
  };
  struct Triangle {
    Triangle *m_next, *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
    hkVector4f m_plane;
    // Each link stores the opposite edge index in the low two bits.
    Triangle *neighbor(int index, unsigned &opposite) const {
      const hkUlong link = m_links[index];
      opposite = unsigned(link) & 3;
      return reinterpret_cast<Triangle *>(link & ~hkUlong(3));
    }
  };
  struct Edge {
    Triangle *m_triangle;
    unsigned int m_index;
    Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
    // Each pair of bits selects a vertex in cyclic order.
    int nextIndex() const { return int((hkLong(9) >> (hkLong(m_index << 1))) & 3); }
    Vertex *end() const { return m_triangle->m_vertices[nextIndex()]; }
    Vertex *apex() const {
      return m_triangle->m_vertices[(hkLong(18) >> (hkLong(m_index << 1))) & 3];
    }
    const hkVector4f &plane() const { return m_triangle->m_plane; }
    bool isMaster() const {
      const Vertex *a = start(), *b = end();
      for (int i = 0; i < 3; ++i) {
        if (a->m_position(i) < b->m_position(i))
          return true;
        if (a->m_position(i) > b->m_position(i)) {
          if (linked().m_triangle)
            return false;
          break;
        }
      }
      return true;
    }
    Edge linked() const {
      Edge other = {0, 0};
      other.m_triangle = m_triangle->neighbor(int(m_index), other.m_index);
      return other;
    }
  };
};
class hkgpMesh : public hkReferencedObject, public hkgpMeshBase {
  template <typename T> struct List {
    void *m_allocator;
    T *m_used;
    int m_numUsed;
    unsigned m_uid;
  };
  List<Vertex> m_vertices;
  List<Triangle> m_triangles;

public:
  struct SurfaceSamplingConfig {
    hkSimdFloat32 m_offset, m_edgeSamplesSpacing, m_maxCosAngle;
    unsigned int m_discardConvex, m_doVertices, m_doEdges, m_edgeCenterOnly;
  };
  static __forceinline hkSimdFloat32 sixTimesSignedVolume(
      const hkVector4f &start, const hkVector4f &end,
      const hkVector4f &apex, const hkVector4f &opposite) {
    hkMatrix3f matrix;
    matrix.getColumn<0>().setSub(end, start);
    matrix.getColumn<1>().setSub(apex, start);
    matrix.getColumn<2>().setSub(opposite, start);
    return matrix.getDeterminant();
  }
  hkgpConvexHull *getConvexHull() const;
  bool computeOffsetPoint(const hkSimdFloat32 &, const hkVector4f &,
                          hkVector4f &, int, bool) const;
  void generateSurfaceSamples(const SurfaceSamplingConfig &,
                              hkArray<hkVector4f> &, bool) const;
};
// src: PC_PDB_2019 0x14194ff60
void hkgpMesh::generateSurfaceSamples(const SurfaceSamplingConfig &config,
                                      hkArray<hkVector4f> &samplesOut,
                                      bool useWeight) const {
  if (useWeight) {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Weighted surface sampling not implemented";
    hkError_messageWarning(0xfac164f0, assertBuf, "GeometryProcessing\\Mesh\\hkgpMesh.cpp",
                  1992);
  }
  hkgpConvexHull *hull = getConvexHull();
  if (config.m_doVertices) {
    for (Vertex *v = m_vertices.m_used; v; v = v->m_next) {
      hkVector4f x = v->m_position;
      if (computeOffsetPoint(config.m_offset, v->m_normal, x, 8, true) &&
          (!hull || hull->isPointInside(x, false, 0.0f)))
        samplesOut.pushBack(x);
    }
  }
  if (!config.m_doEdges)
    return;
  hkVector4fComparison midpoint;
  midpoint.set(config.m_edgeCenterOnly ? hkVector4ComparisonMask::MASK_XYZW
                                      : hkVector4ComparisonMask::MASK_NONE);
  for (Triangle *face = m_triangles.m_used; face; face = face->m_next) {
    if (!face->m_plane.isNormalized<3>())
      continue;
    for (int index = 0; index < 3; ++index) {
      Edge edge = {face, unsigned(index)};
      if (!edge.isMaster())
        continue;
      const bool hasNeighbor = edge.linked().m_triangle != 0;
      hkVector4f sum = face->m_plane;
      if (hasNeighbor) {
        if (!edge.linked().plane().isNormalized<3>())
          continue;
        const hkVector4f adjacent = edge.linked().plane();
        if (adjacent.dot<3>(sum) > config.m_maxCosAngle)
          continue;
        sum.add(adjacent);
        if (config.m_discardConvex) {
          const hkVector4f start = edge.start()->m_position;
          const hkVector4f end = edge.end()->m_position;
          const hkVector4f apex = edge.apex()->m_position;
          const hkVector4f opposite = edge.linked().apex()->m_position;
          if (sixTimesSignedVolume(start, end, apex, opposite) <
              hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())
            continue;
        }
      }
      hkVector4f normal = sum;
      if (!normal.normalizeIfNotZero<3>())
        continue;
      hkSimdFloat32 length =
          edge.start()->m_position.distanceTo(edge.end()->m_position);
      hkSimdFloat32 scaled = length / config.m_edgeSamplesSpacing +
                             hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
      int count;
      scaled.storeSaturateInt32(&count);
      count += 3;
      if (count > 64)
        count = 64;
      hkSimdFloat32 step;
      step.setReciprocal(hkSimdFloat32::fromInt32(count));
      hkSimdFloat32 along;
      along.setZero();
      for (int i = 0; i <= count; ++i) {
        hkSimdFloat32 t;
        t.setSelect(midpoint, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>(),
                    along * step);
        hkVector4f x;
        x.setInterpolate(edge.start()->m_position, edge.end()->m_position, t);
        if (computeOffsetPoint(config.m_offset, normal, x, 8, true) &&
            (!hull || hull->isPointInside(x, false, 0.0f)))
          samplesOut.pushBack(x);
        if (config.m_edgeCenterOnly)
          break;
        along = along + hkSimdFloat32::getConstant<HK_QUADREAL_1>();
      }
    }
  }
}
}   // namespace ns_hkgpMesh_generateSurfaceSamples
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141950600  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:2071
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkgpMesh_generateConcaveEdges {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkgpMesh
#define g_vectorfConstants g_vectorfConstants_2

struct hkgpMeshBase {
    struct Vertex {
        Vertex *m_next, *m_prev;
        hkVector4f m_source, m_position, m_normal;
    };
    struct Triangle {
        Triangle *m_next, *m_prev;
        Vertex *m_vertices[3];
        hkUlong m_links[3];
        hkVector4f m_plane;

        // The low two bits of each link identify the edge on the neighboring triangle.
        Triangle* neighbor(int edgeIndex, unsigned& index) const {
            hkUlong link = m_links[edgeIndex];
            index = unsigned(link) & 3;
            return reinterpret_cast<Triangle*>(link & ~hkUlong(3));
        }
    };
    struct Edge {
        Triangle* m_triangle;
        unsigned m_index;
        Edge(Triangle* tri, unsigned index) : m_triangle(tri), m_index(index) {}
        Vertex* start() const { return m_triangle->m_vertices[int(m_index)]; }
        // Each pair of bits selects the next or previous vertex in cyclic order.
        Vertex* end() const { return m_triangle->m_vertices[(hkLong(9) >> hkLong(m_index << 1)) & 3]; }
        Vertex* apex() const { return m_triangle->m_vertices[(hkLong(18) >> hkLong(m_index << 1)) & 3]; }
        Edge link() const {
            Edge other(0, 0);
            other.m_triangle = m_triangle->neighbor(int(m_index), other.m_index);
            return other;
        }
        bool isMaster() const {
            const Vertex *a = start(), *b = end();
            for (int i = 0; i < 3; ++i) {
                if (a->m_position(i) < b->m_position(i)) return true;
                if (a->m_position(i) > b->m_position(i)) {
                    if (link().m_triangle) return false;
                    break;
                }
            }
            return true;
        }
    };
};

struct hkgpJobQueue;
template<class Item> struct MeshList {
    void* m_allocator;
    Item* m_first;
    int m_size;
};
class hkgpMesh : public hkReferencedObject {
    typedef hkgpMeshBase::Triangle Triangle;
    typedef hkgpMeshBase::Edge Edge;
    MeshList<hkgpMeshBase::Vertex> m_vertices;
    MeshList<Triangle> m_triangles;
public:
    void generateConcaveEdges(float offset, hkArray<hkVector4f>& edgesOut,
                              unsigned useWeight, hkgpJobQueue* jq) const;
};

namespace hkgpMeshInternals {
struct Segment {
    hkVector4f m_vertices[2], m_normals[2], m_offsets[2];
    hkSimdFloat32 m_offsetsValues[2];
    bool m_valid[2], m_planar;
    int m_depth;
};
struct ConcaveEdgeJob {
    struct Handle { ConcaveEdgeJob* m_job; };
    const hkgpMesh* m_mesh;
    hkArray<Segment> m_segments;
    hkArray<hkVector4f> m_edges;
    ConcaveEdgeJob(const hkgpMesh* mesh) : m_mesh(mesh) {}
    void run();
    static void* operator new(hk_size_t size) {
        return hkMemoryRouter::getInstance().heap().blockAlloc(int(size));
    }
    static void operator delete(void* p, hk_size_t size) {
        if (p) hkMemoryRouter::getInstance().heap().blockFree(p, int(size));
    }
};
}

struct hkgpJobQueue {
    struct IJob {
        virtual ~IJob();
        virtual void run() = 0;
        int m_id, m_multiplicity;
        hkInplaceArray<int, 8> m_dependencies;
        IJob(int count) : m_id(-1), m_multiplicity(count) {}
        static void* operator new(hk_size_t size) {
            return hkMemoryRouter::getInstance().heap().blockAlloc(int(size));
        }
    };
    template<class T> struct Box : IJob {
        T m_job;
        Box(const T& job, int count) : IJob(count), m_job(job) {}
        virtual ~Box();
        virtual void run();
    };
    template<class T> void appendJob(const T& job, int multiplicity);
private:
    friend class hkgpMesh;
    void push(IJob* job);
public:
    void waitForCompletion();
};

static __forceinline hkSimdFloat32 signedVolume6(const hkVector4f& a, const hkVector4f& b,
                                               const hkVector4f& c, const hkVector4f& d) {
    hkMatrix3f basis;
    basis.getColumn<0>().setSub(b, a);
    basis.getColumn<1>().setSub(c, a);
    basis.getColumn<2>().setSub(d, a);
    return basis.getDeterminant();
}

// src: PC_PDB_2019 0x141950600
void hkgpMesh::generateConcaveEdges(float offset, hkArray<hkVector4f>& edgesOut,
                                    unsigned useWeight, hkgpJobQueue* jq) const {
    using namespace hkgpMeshInternals;
    hkVector4fComparison weighted;
    weighted.set(useWeight ? hkVector4ComparisonMask::MASK_XYZW : hkVector4ComparisonMask::MASK_NONE);
    hkArray<ConcaveEdgeJob*> jobs;
    ConcaveEdgeJob* job = 0;
    for (Triangle* tri = m_triangles.m_first; tri; tri = tri->m_next) {
        if (!tri->m_plane.isNormalized<3>()) continue;
        for (int i = 0; i < 3; ++i) {
            Edge e(tri, i);
            if (!e.isMaster()) continue;
            Triangle* other = e.link().m_triangle;
            hkVector4f normal = tri->m_plane;
            if (!other || !other->m_plane.isNormalized<3>()) continue;
            const hkVector4f adjacent = other->m_plane;
            if (adjacent.dot<3>(normal) > hkSimdFloat32::fromFloat(0.9999f)) continue;
            normal.add(adjacent);

            const hkVector4f a = e.start()->m_position;
            const hkVector4f b = e.end()->m_position;
            const hkVector4f c = e.apex()->m_position;
            const hkVector4f d = e.link().apex()->m_position;
            const hkSimdFloat32 epsilon = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
            const hkSimdFloat32 determinant = signedVolume6(a, b, c, d);
            if (determinant < epsilon) continue;
            if (!normal.normalizeIfNotZero<3>()) continue;

            hkVector4f direction;
            direction.setSub(e.end()->m_position, e.start()->m_position);
            if (!job) {
                job = new ConcaveEdgeJob(this);
                jobs.pushBack(job);
            }

            // The job computes the offset vectors and validates the endpoints.
            Segment segment;
            segment.m_vertices[0] = e.start()->m_position;
            segment.m_vertices[1] = e.end()->m_position;
            segment.m_normals[0] = normal;
            segment.m_normals[1] = normal;
            hkSimdFloat32 startWeight, endWeight;
            startWeight.setSelect(weighted, e.start()->m_source.getComponent<3>(),
                                  hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            endWeight.setSelect(weighted, e.end()->m_source.getComponent<3>(),
                                  hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            hkSimdFloat32 distance = hkSimdFloat32::fromFloat(offset);
            segment.m_offsetsValues[0].setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), startWeight * distance);
            segment.m_offsetsValues[1].setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), endWeight * distance);
            segment.m_depth = 0;
            job->m_segments.pushBack(segment);

            const hkVector4f startNormal = e.start()->m_normal;
            if (direction.dot<3>(startNormal).isLessZero()) {
                Segment corner;
                corner.m_offsetsValues[0] = segment.m_offsetsValues[0];
                corner.m_offsetsValues[1] = segment.m_offsetsValues[1];
                corner.m_vertices[0] = e.start()->m_position;
                corner.m_vertices[1] = e.start()->m_position;
                corner.m_normals[0] = startNormal;
                corner.m_normals[1] = normal;
                corner.m_depth = 0;
                job->m_segments.pushBack(corner);
            }

            const hkVector4f endNormal = e.end()->m_normal;
            if (direction.dot<3>(endNormal).isGreaterZero()) {
                Segment corner;
                corner.m_offsetsValues[0] = segment.m_offsetsValues[0];
                corner.m_offsetsValues[1] = segment.m_offsetsValues[1];
                corner.m_vertices[0] = e.end()->m_position;
                corner.m_vertices[1] = e.end()->m_position;
                corner.m_normals[0] = endNormal;
                corner.m_normals[1] = normal;
                corner.m_depth = 0;
                job->m_segments.pushBack(corner);
            }

            if (job->m_segments.getSize() >= 64) {
                if (jq) {
                    ConcaveEdgeJob::Handle handle = {job};
                    jq->appendJob(handle, 1);
                } else job->run();
                job = 0;
            }
        }
    }

    if (job) {
        if (jq) {
            ConcaveEdgeJob::Handle handle = {job};
            jq->push(new hkgpJobQueue::Box<ConcaveEdgeJob::Handle>(handle, 1));
        } else job->run();
    }
    if (jq) jq->waitForCompletion();
    for (int i = 0; i < jobs.getSize(); ++i) {
        edgesOut.append(jobs[i]->m_edges);
        delete jobs[i];
    }
}
}   // namespace ns_hkgpMesh_generateConcaveEdges
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141950ed0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:2290
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkgpMesh_generateEmptySpaceSamples {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkgpMesh
#define HKMASKALIGN_SPECIAL_MEMBERS

class hkgpConvexHullImpl;
class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig
    {
        BuildConfig();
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

    hkgpConvexHull();
    virtual ~hkgpConvexHull();

    int build(const hkStridedVertices& vertices, const BuildConfig& config);
    hkBool isPointInside(const hkVector4f& point, hkBool test, float tolerance) const;

    hkgpConvexHullImpl* m_data;
    void* m_userData;
    void* m_userObject;
};

struct hkGeometryProcessing
{
    static void __cdecl normalizeAspectRatio(hkAabb& aabb);
};

class hkgpMesh
{
public:
    struct Vertex
    {
        Vertex* m_next;
        void* m_pad08;
        void* m_pad10;
        void* m_pad18;
        hkVector4f m_position;
    };

    int fetchPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& positionsOut) const;
    hkAabb getBoundingBox() const;
    hkSimdFloat32 squaredDistanceToPoint(const hkVector4f& point, hkVector4f& normalOut, hkVector4fComparison& insideOut) const;
    void generateEmptySpaceSamples(int maxOctreeDepth, float scaling, hkArray<hkVector4f, hkContainerHeapAllocator>& samplesOut, bool negate) const;

    void* m_pad00;
    void* m_pad08;
    void* m_pad10;
    Vertex* m_vertices;
    void* m_pad20;
    void* m_pad28;
    void* m_pad30;
    void* m_pad38;
    const void* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_randSamples;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    hkArray<void*, hkContainerHeapAllocator> m_planeRoots;
    hkgpConvexHull* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength;
    float m_epsMinTwiceTriangleArea;
};

// Defined in hkgpMesh.cpp so the compiler knows getBoundingBox does not alias stack locals
hkAabb hkgpMesh::getBoundingBox() const
{
    const Vertex* v = m_vertices;
    hkAabb bb;
    bb.m_min = v->m_position;
    bb.m_max = v->m_position;
    while (v)
    {
        bb.m_min.setMin(bb.m_min, v->m_position);
        bb.m_max.setMax(bb.m_max, v->m_position);
        v = v->m_next;
    }
    return bb;
}

// src: PC_PDB_2019 0x141950ed0
void hkgpMesh::generateEmptySpaceSamples(int maxOctreeDepth, float scaling, hkArray<hkVector4f, hkContainerHeapAllocator>& samplesOut, bool negate) const
{
    hkgpConvexHull ch;

    {
        hkArray<hkVector4f, hkContainerHeapAllocator> vertices;
        fetchPositions(vertices);

        hkStridedVertices sv;
        sv.m_vertices = reinterpret_cast<const float*>(vertices.begin());
        sv.m_numVertices = vertices.getSize();
        sv.m_striding = sizeof(hkVector4f);

        if (ch.build(sv, hkgpConvexHull::BuildConfig()) != 3)
            return;
    }

    hkArray<hkAabb, hkContainerHeapAllocator> stack;
    stack.pushBack(getBoundingBox());
    hkGeometryProcessing::normalizeAspectRatio(stack[0]);
    stack[0].m_min.setInt24W(0);

    do
    {
        hkAabb current = stack.back();
        stack.popBack();

        int depth = current.m_min.getInt24W();
        hkVector4f center;
        current.getCenter(center);

        hkSimdFloat32 radiusSq = center.distanceToSquared(current.m_max);

        hkVector4f normal;
        hkVector4fComparison inside;
        hkSimdFloat32 distanceSquared = squaredDistanceToPoint(center, normal, inside);
        if (negate)
            inside.setNot(inside);

        const hkSimdFloat32 d = distanceSquared;
        if (d > radiusSq)
        {
            if (inside.anyIsSet())
                continue;
            if (ch.isPointInside(center, false, 0.0f))
            {
                hkVector4f pt = center;
                hkSimdFloat32 simdScaling;
                simdScaling.setFromFloat(scaling);
                hkSimdFloat32 dist = d.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                dist.mul(simdScaling);
                pt.setComponent<3>(dist);
                samplesOut.pushBack(pt);
            }
        }
        else
        {
            if (depth >= maxOctreeDepth)
                continue;

            for (int i = 0; i < 8; ++i)
            {
                hkAabb& child = stack.expandOne();
                hkVector4f corner;
                switch (i)
                {
                case 0: corner = current.m_min; break;
                case 1: corner.setSelect<hkVector4ComparisonMask::MASK_X>(current.m_max, current.m_min); break;
                case 2: corner.setSelect<hkVector4ComparisonMask::MASK_XY>(current.m_max, current.m_min); break;
                case 3: corner.setSelect<hkVector4ComparisonMask::MASK_Y>(current.m_max, current.m_min); break;
                case 4: corner.setSelect<hkVector4ComparisonMask::MASK_Z>(current.m_max, current.m_min); break;
                case 5: corner.setSelect<hkVector4ComparisonMask::MASK_XZ>(current.m_max, current.m_min); break;
                case 6: corner = current.m_max; break;
                case 7: corner.setSelect<hkVector4ComparisonMask::MASK_YZ>(current.m_max, current.m_min); break;
                default: current.getCenter(corner); break;
                }
                corner.setXYZ_0(corner);
                child.m_min.setMin(center, corner);
                child.m_max.setMax(center, corner);
                child.m_min.setInt24W(depth + 1);
            }
        }
    }
    while (!stack.isEmpty());
}
}   // namespace ns_hkgpMesh_generateEmptySpaceSamples
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_MASKTOCMP_F")
