// Functions of Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include "types/hkgpJobQueue.h"

// @f4 0x1419ef4b0  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:152
namespace ns_hkgpCgoInternal_ICollapse_bind {
namespace hkgpIndexedMeshDefinitions
{
struct Edge;
struct Vertex;
struct Triangle;
}

extern hkgpIndexedMeshDefinitions::Edge hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions;
extern unsigned int hkgpTopology_Edge_local_static_guard_hkgpIndexedMeshDefinitions;

namespace hkgpTopology
{
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
struct Edge
{
    __forceinline TRIANGLE* triangle() const { return m_triangle; }
    __forceinline int index() const { return static_cast<int>(m_index); }
    __forceinline VERTEX_MEMBER start() const { return m_triangle->vertex(index()); }
    __forceinline VERTEX_MEMBER end() const { return m_triangle->vertex((9 >> (m_index * 2)) & 3); }

    TRIANGLE* m_triangle;
    unsigned int m_index;
};
}

namespace hkgpIndexedMeshDefinitions
{
struct Vertex
{
    Vertex* m_next;
    Vertex* m_prev;
    hkUlong m_index;
    int m_lidx;
    int m_numRefs;
};

struct Triangle
{
    __forceinline Vertex* vertex(int i) const { return m_vertices[i]; }
    __forceinline hkUlong link(int i) const { return m_links[i]; }

    Triangle* m_next;
    Triangle* m_prev;
    Vertex* m_vertices[3];
    hkUlong m_links[3];
    hkUlong m_index;
    int m_set;
    int m_material;
    int m_flags;
    int m_lidx;
};

struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
{
    // Q14: hkgpTopology::Edge::null() uses a shared function-local static (0x145b07e90) and guard (0x145b07ea0)
    // not bound in the shared symbol map, so it is expressed via DAT_ placeholders here.
    static __forceinline Edge null()
    {
        if (!(hkgpTopology_Edge_local_static_guard_hkgpIndexedMeshDefinitions & 1))
        {
            hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions.m_index = 0;
            hkgpTopology_Edge_local_static_guard_hkgpIndexedMeshDefinitions |= 1;
            hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions.m_triangle = 0;
        }
        return hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions;
    }
};
}

namespace hkgpIndexedMesh
{
struct IVertexRemoval
{
    virtual ~IVertexRemoval() {}
    virtual void removeVertex(hkgpIndexedMeshDefinitions::Vertex* vertex) = 0;
};

struct ITriangleRemoval : public IVertexRemoval
{
    virtual void removeTriangle(hkgpIndexedMeshDefinitions::Triangle* triangle) = 0;
};

struct IEdgeCollapse : public ITriangleRemoval
{
    virtual bool validTriangleSet(const hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>& triangles, const hkgpIndexedMeshDefinitions::Vertex* from, const hkgpIndexedMeshDefinitions::Vertex* to) = 0;
    virtual void bind(hkgpIndexedMeshDefinitions::Edge e0, hkgpIndexedMeshDefinitions::Edge e1) = 0;
};
}

class hkGeometry;
class hkgpCgoInternal
{
public:
    struct HTriangle;

    struct VertexInfo
    {
        hkArray<int> m_planes;
        hkArray<HTriangle> m_ring;
        hkArray<int> m_cluster;
        float m_error;
        bool m_isFixed;
        bool m_isNaked;
        int m_material;
    };

    struct EdgeInfo
    {
        hkgpIndexedMeshDefinitions::Edge m_edge;
        hkVector4f m_vertex;
        float m_error;
        int m_action;
        int m_nodeIndex;
        int m_invalidIndex;
    };

    struct TriangleInfo
    {
        hkVector4f m_plane;
        EdgeInfo* m_edges[3];
        int m_planes[3];
        int m_cid;
        bool m_removed;
    };

    struct ICollapse : public hkgpIndexedMesh::IEdgeCollapse
    {
        void removeVertex(hkgpIndexedMeshDefinitions::Vertex* vertex);
        void removeTriangle(hkgpIndexedMeshDefinitions::Triangle* triangle);
        bool validTriangleSet(const hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>& triangles, const hkgpIndexedMeshDefinitions::Vertex* from, const hkgpIndexedMeshDefinitions::Vertex* to);
        void bind(hkgpIndexedMeshDefinitions::Edge e0, hkgpIndexedMeshDefinitions::Edge e1);

        hkgpCgoInternal* m_instance;
        VertexInfo* m_vertex;
    };

    int m_configSemantic;
    int m_configCombinator;
    float m_configMaxDistance;
    float m_configMaxShrink;
    float m_configMaxAngle;
    float m_configMinEdgeRatio;
    float m_configMaxAngleDrift;
    float m_configWeldDistance;
    float m_configUpdateThreshold;
    float m_configDegenerateTolerance;
    int m_configMaxVertices;
    hkUint8 m_configInverseOrientation;
    hkUint8 m_configProportionalShrinking;
    hkUint8 m_configMultiPass;
    hkUint8 m_configMultiThreaded;
    hkUint8 m_configProtectNakedBoundaries;
    hkUint8 m_configProtectMaterialBoundaries;
    hkUint8 m_configDecimateComponents;
    hkUint8 m_configPad33;
    int m_configPad34;
    void* m_configTracker;
    int m_configSolverAccuracy;
    float m_configMinDistance;
    float m_configMinConvergence;
    hkUint8 m_configProject;
    hkUint8 m_configBuildClusters;
    hkUint8 m_configUseAccumulatedError;
    hkUint8 m_configUseLegacySolver;
    void* m_cstMetric;
    hkGeometry* m_geometry;
    void* m_meshVtable;
    hkUint32 m_meshMemSizeAndRefCount;
    void* m_meshVertexPools;
    void* m_meshFirstVertex;
    int m_meshNumVertices;
    void* m_meshTrianglePools;
    void* m_meshFirstTriangle;
    int m_meshNumTriangles;
    void* m_meshVertexMapElem;
    int m_meshVertexMapNumElems;
    int m_meshVertexMapHashMod;
    hkArray<int> m_meshEdgeMap;
    int m_meshEdgeMapPad;
    hkArray<int> m_meshInvalidTriangles;
    int m_meshNakedEdges;
    hkArray<int> m_meshSets;
    hkArray<VertexInfo> m_vertices;
    hkArray<TriangleInfo> m_triangles;
    hkArray<EdgeInfo> m_edgesStorage;

    EdgeInfo* getEdgeInfo(hkgpIndexedMeshDefinitions::Edge e) const;
    void setEdgeInfo(hkgpIndexedMeshDefinitions::Edge e, EdgeInfo* apInfo);
    void removeEdgeInfoFromInvalidQueue(EdgeInfo* apInfo);
};

// src: PC_PDB_2019 0x1419ef4b0
void hkgpCgoInternal::ICollapse::bind(hkgpIndexedMeshDefinitions::Edge e0, hkgpIndexedMeshDefinitions::Edge e1)
{
    TriangleInfo& triInfo0 = m_instance->m_triangles[static_cast<int>(e0.triangle()->m_index)];
    TriangleInfo& triInfo1 = m_instance->m_triangles[static_cast<int>(e1.triangle()->m_index)];

    if (triInfo0.m_planes[e0.index()] >= 0 ||
        triInfo1.m_planes[e1.index()] >= 0)
    {
        triInfo0.m_planes[e0.index()] = -1;
        triInfo1.m_planes[e1.index()] = -1;

        m_instance->m_vertices[static_cast<int>(e0.start()->m_index)].m_planes.clear();
        m_instance->m_vertices[static_cast<int>(e0.end()->m_index)].m_planes.clear();
    }

    EdgeInfo* pInfo0 = m_instance->getEdgeInfo(e0);
    EdgeInfo* pInfo1 = m_instance->getEdgeInfo(e1);

    if (pInfo0)
    {
        if (pInfo1)
        {
            m_instance->removeEdgeInfoFromInvalidQueue(pInfo1);
            pInfo1->m_edge = hkgpIndexedMeshDefinitions::Edge::null();
        }
    }
    else if (pInfo1)
    {
        pInfo0 = pInfo1;
        e0 = e1;
    }

    m_instance->setEdgeInfo(e0, pInfo0);
}

// Q14: hkgpCgoInternal::getEdgeInfo is defined in the same translation unit (hkgpCgoInternals.cpp, /Ox /Ob1),
// enabling intra-TU read-only side-effect analysis across getEdgeInfo without inlining it; that produces the
// r13/rbp register assignment and rcx/rdx scheduling in ICollapse::bind.
// @f4-second-body 0x1419f3af0
hkgpCgoInternal::EdgeInfo* hkgpCgoInternal::getEdgeInfo(hkgpIndexedMeshDefinitions::Edge edge) const
{
    const hkgpIndexedMeshDefinitions::Triangle* tri = edge.triangle();
    int idx = edge.index();
    EdgeInfo* info = m_triangles[static_cast<int>(tri->m_index)].m_edges[idx];
    if (!info)
    {
        const hkgpIndexedMeshDefinitions::Triangle* linkedTri = reinterpret_cast<const hkgpIndexedMeshDefinitions::Triangle*>(tri->link(idx) & ~static_cast<hkUlong>(3));
        if (linkedTri)
        {
            info = m_triangles[static_cast<int>(linkedTri->m_index)].m_edges[static_cast<hkUint32>(tri->link(idx)) & 3U];
        }
    }
    return info;
}
}   // namespace ns_hkgpCgoInternal_ICollapse_bind

// @f4 0x1419ef660  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:102
namespace ns_hkgpCgoInternal_ICollapse_validTriangleSet {
namespace hkgpIndexedMeshDefinitions
{
struct Edge;
struct Vertex;
struct Triangle;
}

namespace hkgpTopology
{
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
struct Edge
{
    Edge(TRIANGLE* t, int i) : m_triangle(t), m_index(i) {}

    __forceinline TRIANGLE* triangle() const { return m_triangle; }
    __forceinline int index() const { return m_index; }

    TRIANGLE* m_triangle;
    int m_index;
};
}

namespace hkgpIndexedMeshDefinitions
{
struct Triangle
{
    __forceinline hkUlong link(int i) const { return m_links[i]; }

    Triangle* m_prev;
    Triangle* m_next;
    Vertex* m_vertices[3];
    hkUlong m_links[3];
    int m_id;
};

struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
{
    typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;
    Edge(Triangle* t, int i) : tBase(t, i) {}
};
}

namespace hkgpIndexedMesh
{
struct IVertexRemoval
{
    virtual ~IVertexRemoval() {}
    virtual void removeVertex(hkgpIndexedMeshDefinitions::Vertex* vertex) = 0;
};

struct ITriangleRemoval : public IVertexRemoval
{
    virtual void removeTriangle(hkgpIndexedMeshDefinitions::Triangle* triangle) = 0;
};

struct IEdgeCollapse : public ITriangleRemoval
{
    virtual bool validTriangleSet(const hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>& triangles, const hkgpIndexedMeshDefinitions::Vertex* from, const hkgpIndexedMeshDefinitions::Vertex* to) = 0;
    virtual void bind(hkgpIndexedMeshDefinitions::Edge e0, hkgpIndexedMeshDefinitions::Edge e1) = 0;
};
}

class hkGeometry;
class hkgpCgoInternal
{
public:
    struct EdgeInfo;
    struct VertexInfo;

    struct TriangleInfo
    {
        hkVector4f m_plane;
        EdgeInfo* m_edges[3];
        int m_setIds[3];
        int m_unk34;
        bool m_removed;
        int m_unk3C;
    };

    EdgeInfo* getEdgeInfo(hkgpIndexedMeshDefinitions::Edge edge) const;
    void invalidateEdgeInfo(EdgeInfo* info);

    struct ICollapse : public hkgpIndexedMesh::IEdgeCollapse
    {
        void removeVertex(hkgpIndexedMeshDefinitions::Vertex* vertex);
        void removeTriangle(hkgpIndexedMeshDefinitions::Triangle* triangle);
        bool validTriangleSet(const hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>& triangles, const hkgpIndexedMeshDefinitions::Vertex* from, const hkgpIndexedMeshDefinitions::Vertex* to);
        void bind(hkgpIndexedMeshDefinitions::Edge e0, hkgpIndexedMeshDefinitions::Edge e1);

        hkgpCgoInternal* m_instance;
        VertexInfo* m_vertex;
    };

    void* m_unk00;
    float m_unk08;
    int m_unk0C;
    float m_unk10;
    int m_unk14;
    float m_unk18;
    int m_unk1C;
    int m_unk20;
    float m_unk24;
    int m_unk28;
    hkUint32 m_unk2C;
    hkUint16 m_unk30;
    hkUint8 m_unk32;
    void* m_unk38;
    int m_unk40;
    float m_unk44;
    float m_unk48;
    hkUint8 m_unk4C;
    hkUint8 m_recordHistory;
    hkUint16 m_unk4E;
    void* m_unk50;
    hkGeometry* m_geometry;
    void* m_meshVtable;
    hkUint32 m_meshMemSizeAndRefCount;
    void* m_meshVertexPools;
    void* m_meshFirstVertex;
    int m_meshNumVertices;
    void* m_meshTrianglePools;
    void* m_meshFirstTriangle;
    int m_meshNumTriangles;
    void* m_meshVertexMapElem;
    int m_meshVertexMapNumElems;
    int m_meshVertexMapHashMod;
    hkArray<int> m_meshUnk50;
    int m_meshUnk60;
    hkArray<int> m_meshUnk68;
    int m_meshUnk78;
    hkArray<int> m_meshUnk80;
    hkArray<VertexInfo> m_vertexInfos;
    hkArray<TriangleInfo> m_triangleInfos;
};

// src: PC_PDB_2019 0x1419ef660
bool hkgpCgoInternal::ICollapse::validTriangleSet(const hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>& triangles, const hkgpIndexedMeshDefinitions::Vertex* from, const hkgpIndexedMeshDefinitions::Vertex* to)
{
    for (int i = 0; i < triangles.getSize(); ++i)
    {
        m_instance->invalidateEdgeInfo(m_instance->getEdgeInfo(hkgpIndexedMeshDefinitions::Edge(triangles[i], 0)));
        m_instance->invalidateEdgeInfo(m_instance->getEdgeInfo(hkgpIndexedMeshDefinitions::Edge(triangles[i], 1)));
        m_instance->invalidateEdgeInfo(m_instance->getEdgeInfo(hkgpIndexedMeshDefinitions::Edge(triangles[i], 2)));
    }
    return true;
}

// Q14: hkgpCgoInternal::getEdgeInfo is defined in the same translation unit (hkgpCgoInternals.cpp, /Ox /Ob1),
// allowing intra-TU read-only side-effect analysis across getEdgeInfo without inlining it; that produces the
// shrink-wrapped rbx save and rbp/rdi/r14/r15 register assignment in validTriangleSet.
// @f4-second-body 0x1419f3af0
hkgpCgoInternal::EdgeInfo* hkgpCgoInternal::getEdgeInfo(hkgpIndexedMeshDefinitions::Edge edge) const
{
    const hkgpIndexedMeshDefinitions::Triangle* tri = edge.triangle();
    int idx = edge.index();
    EdgeInfo* info = m_triangleInfos[tri->m_id].m_edges[idx];
    if (!info)
    {
        const hkgpIndexedMeshDefinitions::Triangle* linkedTri = reinterpret_cast<const hkgpIndexedMeshDefinitions::Triangle*>(tri->link(idx) & ~static_cast<hkUlong>(3));
        if (linkedTri)
        {
            info = m_triangleInfos[linkedTri->m_id].m_edges[static_cast<hkUint32>(tri->link(idx)) & 3U];
        }
    }
    return info;
}
}   // namespace ns_hkgpCgoInternal_ICollapse_validTriangleSet

// @f4 0x1419ef790  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:114
namespace ns_hkgpCgoInternal_ICollapse_removeTriangle {
class hkgpTopology {
public:
  template <class EdgeType, class VertexType, class TriangleType,
            class VertexRef>
  struct Edge {
    TriangleType *m_triangle;
    unsigned m_index;
    Edge(TriangleType *triangle, unsigned index)
        : m_triangle(triangle), m_index(index) {}
    hkUlong uid() const { return hkUlong(m_triangle) + m_index; }
    EdgeType link() const {
      hkUlong id = m_triangle->m_links[int(m_index)];
      return EdgeType(id);
    }
    static const EdgeType &null() {
      extern EdgeType hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions;
      extern unsigned hkgpTopology_Edge_local_static_guard_hkgpIndexedMeshDefinitions;
      if (!(hkgpTopology_Edge_local_static_guard_hkgpIndexedMeshDefinitions & 1)) {
        hkgpTopology_Edge_local_static_guard_hkgpIndexedMeshDefinitions |= 1;
        hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions.m_triangle = 0;
        hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions.m_index = 0;
      }
      return hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions;
    }
  };
};
namespace hkgpIndexedMeshDefinitions {
struct Vertex;
}
struct hkgpIndexedMeshDefinitions::Vertex {
  void *m_listLinks[2];
  hkUlong m_index;
  int m_lidx, m_numRefs;
};
namespace hkgpIndexedMeshDefinitions {
struct Triangle {
  void *m_listLinks[2];
  Vertex *m_vertices[3];
  hkUlong m_links[3];
  hkUlong m_index;
};
struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *> {
  explicit Edge(hkUlong id) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *>(0, 0) {
    m_index = unsigned(id) & 3;
    m_triangle = reinterpret_cast<Triangle *>(id & ~hkUlong(3));
  }
  Edge(Triangle *triangle, unsigned index)
      : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *>(triangle, index) {}
};
} // namespace hkgpIndexedMeshDefinitions
using hkgpIndexedMeshDefinitions::Edge;
using hkgpIndexedMeshDefinitions::Triangle;
class hkgpCgoInternal {
public:
  struct HTriangle {
    Triangle *m_triangle;
    HTriangle(Triangle *triangle) : m_triangle(triangle) {}
    bool operator==(const HTriangle &t) const {
      return m_triangle == t.m_triangle;
    }
  };
  struct VertexInfo {
    hkArray<int> m_planes;
    hkArray<HTriangle> m_ring;
    hkArray<int> m_cluster;
    float m_error;
    bool m_isFixed, m_isNaked;
    int m_material;
  };
  struct EdgeInfo;
  struct TriangleInfo {
    hkVector4f m_plane;
    EdgeInfo *m_edges[3];
    int m_planes[3], m_cid;
    bool m_removed;
  };
  struct EdgeInfo {
    Edge m_edge;
  };
  char m_configAndTopology[240];
  hkArray<VertexInfo> m_vertices;
  hkArray<TriangleInfo> m_triangles;
  void invalidateEdgeInfo(EdgeInfo *);
  void setEdgeInfo(Edge, EdgeInfo *);
  void removeEdgeInfoFromInvalidQueue(EdgeInfo *);
  class ICollapse {
    hkgpCgoInternal *m_instance;
    VertexInfo *m_vertex;

  public:
    virtual void removeTriangle(Triangle *);
  };
};
// The edge lookup receives the optimizer as its first argument and the edge by value.
// @f4-second-body 0x1419f3af0
hkgpCgoInternal::EdgeInfo* hkgpCgoInternal_getEdgeInfo(const hkgpCgoInternal* self, Edge edge) {
    hkgpCgoInternal::EdgeInfo* info =
        self->m_triangles[int(edge.m_triangle->m_index)].m_edges[int(edge.m_index)];
    if (!info && edge.link().m_triangle) {
        info = self->m_triangles[int(edge.link().m_triangle->m_index)].m_edges[int(edge.link().m_index)];
    }
    return info;
}

// src: PC_PDB_2019 0x1419ef790
void hkgpCgoInternal::ICollapse::removeTriangle(Triangle *triangle) {
  if (m_vertex) {
    int index = int(triangle->m_index);
    m_vertex->m_cluster.pushBack(index);
  }
  m_instance->m_triangles[int(triangle->m_index)].m_removed = true;
  for (int e = 0; e < 3; ++e) {
    Edge edge(triangle, e);
    EdgeInfo *info = hkgpCgoInternal_getEdgeInfo(m_instance, edge);
    m_instance->invalidateEdgeInfo(info);
    if (info->m_edge.uid() == edge.uid()) {
      if (edge.link().m_triangle)
        m_instance->setEdgeInfo(edge.link(), info);
      else {
        m_instance->setEdgeInfo(edge, 0);
        m_instance->removeEdgeInfoFromInvalidQueue(info);
        info->m_edge = Edge::null();
      }
    }
    VertexInfo &vertex = m_instance->m_vertices[int(triangle->m_vertices[e]->m_index)];
    int index = vertex.m_ring.indexOf(HTriangle(triangle));
    if (index != -1)
      vertex.m_ring.removeAtAndCopy(index);
  }
}
}   // namespace ns_hkgpCgoInternal_ICollapse_removeTriangle

// @f4 0x1419f1750  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:556
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_FLOAT_MAX")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkgpCgoInternal_updateEdge {
#define g_vectorfConstants g_vectorfConstants_2
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
// src: havok_2013_2 Common/Base/Math/Functions/hkMathFuncs.h:21
#define HK_FLOAT_MAX 3.40282e+38f

// src: PC_PDB_2019 0x1419f1750, partial layouts
class hkGeometry : public hkReferencedObject {
public:
    struct Triangle;
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};
namespace hkgpIndexedMeshDefinitions {
    struct Vertex { Vertex* m_prev; Vertex* m_next; hkUint64 m_index; int m_lidx,m_numRefs; };
    struct Triangle {
        Triangle* m_prev;
        Triangle* m_next;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
        hkUint64 m_index;
        int m_set, m_material, m_flags, m_lidx;
        // src: Havok 2013.2 Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h:107
        __forceinline Vertex*& vertex(int i) { return m_vertices[i]; }
    };
    // src: Havok 2013.2 Common/Internal/GeometryProcessing/IndexedMesh/hkgpIndexedMesh.h:55, Topology/hkgpTopology.h:159-162 and hkgpTopology.inl ip1mod3
    struct Edge {
        Triangle* m_triangle;
        hkUint32 m_index;
        static __forceinline unsigned ip1mod3(unsigned i) { return (0x09 >> (i << 1)) & 3; }
        __forceinline Vertex*& start() const { return m_triangle->vertex(m_index); }
        __forceinline Vertex*& end() const { return m_triangle->vertex(ip1mod3(m_index)); }
    };
}
// src: Havok 2014.1.0 Common/Base/Container/Tree/hkSortedTree.h and hkSortedTree.inl insert
template<class T,class Compare,class I,int N> struct hkSortedTree {
    struct Node { T m_value; I m_children[2], m_parent; };
    hkArray<Node> m_nodes;
    I m_size, m_root, m_free;
    struct Prng { hkUint32 m_x, m_y, m_z, m_w, m_c; };
    Prng m_prng;
    void preAllocateNodes(int);
    void insertNode(I);
    I insert(const T& value) {
        if (!m_free) preAllocateNodes(N);
        I idx = m_free;
        m_free = m_nodes[m_free].m_parent;
        m_nodes[idx].m_value = value;
        insertNode(idx);
        ++m_size;
        return idx;
    }
};
// src: Havok 2014.1.0 Common/Base/Thread/CriticalSection/Win32/hkWin32CriticalSection.inl
class hkCriticalSection {
public:
    CRITICAL_SECTION m_section;
    void enter() { EnterCriticalSection(&m_section); }
    void leave() { LeaveCriticalSection(&m_section); }
};
struct hkgpIndexedMesh {
    void* m_vtable;
    hkUint64 m_memSizeAndRefCount;
    hkUint64 unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    hkUint64 unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88;
};
struct hkgpCgo {
    struct Config {
        int m_semantic, m_combinator;
        float m_maxDistance, m_maxShrink, m_maxAngle, m_minEdgeRatio, m_maxAngleDrift;
        float m_weldDistance, m_updateThreshold, m_degenerateTolerance;
        int m_maxVertices;
        hkBool m_inverseOrientation,m_proportionalShrinking,m_multiPass,m_multiThreaded;
        hkBool m_protectNakedBoundaries,m_protectMaterialBoundaries,m_decimateComponents;
        void* m_tracker;
        int m_solverAccuracy;
        float m_minDistance,m_minConvergence;
        hkBool m_project,m_buildClusters,m_useAccumulatedError,m_useLegacySolver;
    };
};
struct hkgpCgoInternal : hkgpCgo {
    template<class T> struct ArrayCollector {
        hkArray<T>& m_output;
        explicit ArrayCollector(hkArray<T>& output) : m_output(output) {}
    };
    struct HTriangle { hkgpIndexedMeshDefinitions::Triangle* m_triangle;
        hkgpIndexedMeshDefinitions::Triangle* operator->() const { return m_triangle; }
    };
    struct Action {
        unsigned m_flip : 1;
        unsigned m_collapse : 1;
        hkBool isLocked() const { return !(m_flip | m_collapse); }
        Action(unsigned flip=0,unsigned collapse=0) : m_flip(flip),m_collapse(collapse) {}
    };
    struct EdgeInfo {
        hkgpIndexedMeshDefinitions::Edge m_edge;
        hkVector4f m_vertex;
        float m_error;
        Action m_action;
        int m_nodeIndex,m_invalidIndex;
    };
    struct ProcessedVertex { hkVector4f m_vertex; hkSimdFloat32 m_error; bool m_valid; };
    struct ProcessConfig {
        hkArray<HTriangle> m_ring;
        hkArray<hkVector4f> m_planes;
        hkSimdFloat32 m_vtxError,m_vertexW;
        int m_edgeIndices[2];
        hkVector4f m_edgeVertices[2];
        Action m_action;
        hkSimdFloat32 m_maxError;
        hkVector4f m_vertex;
        void reset() {
            m_ring.clear();
            m_planes.clear();
            m_action = Action();
        }
        void accept(const ProcessedVertex& pv) {
            m_vertex = pv.m_vertex;
            m_maxError = pv.m_error;
            m_action = Action(0,1);
        }
    };
    struct VertexInfo {
        hkArray<int> m_planes;
        hkArray<HTriangle> m_ring;
        hkArray<int> m_cluster;
        float m_error;
        bool m_isFixed,m_isNaked;
        int m_material;
    };
    struct TriangleInfo {
        hkVector4f m_plane;
        EdgeInfo* m_edges[3];
        int m_planes[3],m_cid;
        bool m_removed;
    };
    struct Set { float m_error; int m_index; };
    struct ICustomMetric {
        virtual ~ICustomMetric();
        virtual void onReset(hkgpCgoInternal* cgo) = 0;
        virtual void onBake() = 0;
        virtual void onLoad(hkGeometry* geometry) = 0;
        virtual void evaluate(EdgeInfo* e, ProcessConfig& cfg) = 0;
    };
    Config m_config;
    ICustomMetric* m_cstMetric;
    hkGeometry* m_geometry;
    hkgpIndexedMesh m_topology;
    hkArray<VertexInfo> m_vertices;
    hkArray<TriangleInfo> m_triangles;
    hkArray<EdgeInfo> m_edgesStorage;
    hkSortedTree<EdgeInfo*,EdgeInfo,int,16> m_edgesTree;
    hkArray<EdgeInfo*> m_invalidEdges;
    hkArray<Set> m_sets;
    hkgpJobQueue m_jobQueue;
    hkCriticalSection m_lock;
    bool checkInside(const hkArray<hkVector4f>&, const hkVector4f&) const;
    void computeError(const hkArray<hkVector4f>&, const hkVector4f&, hkSimdFloat32&) const;
    bool processVertex(const ProcessConfig&,const hkVector4f&,ProcessedVertex&) const;
    bool projectVertex(const hkArray<hkVector4f>&, hkVector4f&) const;
    bool solveVertex(ProcessConfig&,bool,const hkVector4f&) const;
    bool checkTwist(int,int,const hkVector4f&,const hkArrayBase<HTriangle>&) const;
    void updateEdge(ProcessConfig&,EdgeInfo*);
};
static_assert(sizeof(hkgpCgoInternal)==576 && sizeof(hkgpCgoInternal::ProcessConfig)==160, "cgo");
static_assert(sizeof(hkgpCgoInternal::VertexInfo)==64 && sizeof(hkgpCgoInternal::EdgeInfo)==48, "edge");
typedef hkgpCgoInternal::HTriangle HTriangle;
// src: PC_PDB_2019 hkgpCgoInternals.cpp:46-51 computeUnionOfSortedArray<HTriangle>
void computeUnionOfSortedArray_hkgpCgoInternal_HTriangle_ArrayCollector(const hkArray<HTriangle>&, const hkArray<HTriangle>&, hkgpCgoInternal::ArrayCollector<HTriangle>&);
// @f4-second-body 0x1419f4660
static void computeUnionOfSortedArray_hkgpCgoInternal_HTriangle(const hkArray<HTriangle>& a, const hkArray<HTriangle>& b, hkArray<HTriangle>& output)
{
    output.clear();
    output.reserve(a.getSize()+b.getSize());
    {
        hkgpCgoInternal::ArrayCollector<HTriangle> collector(output);
        computeUnionOfSortedArray_hkgpCgoInternal_HTriangle_ArrayCollector(a,b,collector);
    }
}

// src: PC_PDB_2019 hkgpCgoInternals.cpp:46-51 computeUnionOfSortedArray<int>
void computeUnionOfSortedArray_int_hkgpCgoInternal_ArrayCollector_int(const hkArray<int>&, const hkArray<int>&, hkgpCgoInternal::ArrayCollector<int>&);
// @f4-second-body 0x1419f46f0
static void computeUnionOfSortedArray_int(const hkArray<int>& a, const hkArray<int>& b, hkArray<int>& output)
{
    output.clear();
    output.reserve(a.getSize()+b.getSize());
    {
        hkgpCgoInternal::ArrayCollector<int> collector(output);
        computeUnionOfSortedArray_int_hkgpCgoInternal_ArrayCollector_int(a,b,collector);
    }
}

// src: PC_PDB_2019 0x1419f45e0 projectOnPlanes, same object; internal linkage as in the unit
// @f4-second-body 0x1419f45e0
static void projectOnPlanes(const hkArray<hkVector4f>& planes,const hkVector4f& x,hkVector4f& xOut)
{
    hkVector4f point = x;
    for (int j=0; j<planes.getSize(); ++j) {
        const hkVector4f& plane = planes[j];
        hkSimdFloat32 offset;
        offset.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_0>(),plane.dot4xyz1(point));
        point.subMul(plane,offset);
    }
    xOut = point;
}

// src: Havok 2014.1 Geometry/Internal/Algorithms/Distance/hkcdDistancePointLine.inl:36-57
static __forceinline hkSimdFloat32 hkcdPointSegmentDistanceSquared(hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd, hkVector4f* projectionOut)
{
    hkVector4f delta; delta.setSub(lineStart,lineEnd);
    hkVector4f origin; origin.setSub(lineStart,point);
    hkSimdFloat32 fraction = delta.dot<3>(origin) / delta.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);
    hkVector4f projection; projection.setSubMul(origin,delta,fraction);
    hkSimdFloat32 projLengthSqrd = projection.lengthSquared<3>();
    if (projectionOut) {
        hkVector4f projectionOnLine; projectionOnLine.setAdd(point,projection);
        projectionOut->setXYZ_W(projectionOnLine,fraction);
    }
    return projLengthSqrd;
}


// src: PC_PDB_2019 0x1419f2dd0 hkgpCgoInternals.cpp:1012-1029
// @f4-second-body 0x1419f2dd0
bool hkgpCgoInternal::checkInside(const hkArray<hkVector4f>& planes, const hkVector4f& vertex) const
{
    hkVector4f threshold; threshold.setAll(m_config.m_minDistance);
    hkVector4f v;
    v.setXYZ_W(vertex,hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    const int n = planes.getSize();
    int i = 0;
    for (; i<n-3; i+=4) {
        hkVector4f distances;
        hkVector4fUtil::dot4_1vs4(v,planes[i],planes[i+1],planes[i+2],planes[i+3],distances);
        if (distances.less(threshold).anyIsSet()) return false;
    }
    for (; i<n; ++i) {
        if (planes[i].dot<4>(v) < threshold.getComponent<0>()) return false;
    }
    return true;
}

// src: PC_PDB_2019 0x1419f24b0 hkgpCgoInternals.cpp:887-943
// @f4-second-body 0x1419f24b0
bool hkgpCgoInternal::processVertex(const ProcessConfig& pcfg, const hkVector4f& vertexIn, ProcessedVertex& vertexOut) const
{
    const hkSimdFloat32 minDistance = hkSimdFloat32::fromFloat(m_config.m_minDistance);
    const hkSimdFloat32 maxDistance = hkSimdFloat32::fromFloat(m_config.m_maxDistance);
    const hkSimdFloat32 shrink = hkSimdFloat32::fromFloat(m_config.m_maxShrink);
    vertexOut.m_error = pcfg.m_maxError;
    vertexOut.m_vertex = vertexIn;
    vertexOut.m_valid = false;
    hkVector4f& vertex = vertexOut.m_vertex;
    if (m_config.m_project && !checkInside(pcfg.m_planes,vertexIn))
        return false;
    if (!m_config.m_proportionalShrinking && !shrink.isEqualZero()) {
        hkVector4f projected;
        hkcdPointSegmentDistanceSquared(vertex,pcfg.m_edgeVertices[0],pcfg.m_edgeVertices[1],&projected);
        vertex.setInterpolate(vertex,projected,shrink);
    }
    hkSimdFloat32 error;
    computeError(pcfg.m_planes,vertex,error);
    if (m_config.m_useAccumulatedError) error.add(pcfg.m_vtxError);
    hkSimdFloat32 limit = pcfg.m_maxError;
    switch (m_config.m_semantic) {
        case 1: limit = minDistance + (maxDistance-minDistance)*pcfg.m_vertexW; break;
        case 3: error.mul(pcfg.m_vertexW); break;
        case 4: error.add(pcfg.m_vertexW); break;
        case 2: limit = pcfg.m_vertexW; break;
    }
    limit.setMin(limit,pcfg.m_maxError);
    if (error < limit) {
        vertexOut.m_error = error;
        vertexOut.m_valid = true;
        if (m_config.m_proportionalShrinking && !shrink.isEqualZero()) {
            hkSimdFloat32 alpha;
            alpha.setClampedZeroOne((error/limit)*shrink);
            hkVector4f projected;
            hkcdPointSegmentDistanceSquared(vertex,pcfg.m_edgeVertices[0],pcfg.m_edgeVertices[1],&projected);
            vertex.setInterpolate(vertex,projected,alpha);
        }
    }
    return vertexOut.m_valid;
}

// src: PC_PDB_2019 0x1419f2ef0 hkgpCgoInternals.cpp:535
// @f4-second-body 0x1419f2ef0
bool hkgpCgoInternal::solveVertex(ProcessConfig& pcfg, bool project, const hkVector4f& vertex) const
{
    hkVector4f position = vertex;
    if (!project || projectVertex(pcfg.m_planes, position)) {
        ProcessedVertex pv;
        if (processVertex(pcfg, position, pv)) {
            pcfg.accept(pv);
            return true;
        }
    }
    return false;
}

// src: PC_PDB_2019 0x1419f1750
void hkgpCgoInternal::updateEdge(ProcessConfig& pcfg, EdgeInfo* e)
{
    pcfg.reset();
    pcfg.m_maxError = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    pcfg.m_vertex.setZero();
    pcfg.m_edgeIndices[0] = int(e->m_edge.start()->m_index);
    pcfg.m_edgeIndices[1] = int(e->m_edge.end()->m_index);
    pcfg.m_edgeVertices[0] = m_geometry->m_vertices[pcfg.m_edgeIndices[0]];
    pcfg.m_edgeVertices[1] = m_geometry->m_vertices[pcfg.m_edgeIndices[1]];
    const VertexInfo& v0 = m_vertices[pcfg.m_edgeIndices[0]];
    const VertexInfo& v1 = m_vertices[pcfg.m_edgeIndices[1]];
    pcfg.m_vtxError = hkSimdFloat32::fromFloat(hkMath::max2(v0.m_error,v1.m_error));
    switch (m_config.m_combinator) {
    case 0: {
        hkVector4f w0; w0.setAll(pcfg.m_edgeVertices[0].getW());
        hkVector4f w1; w1.setAll(pcfg.m_edgeVertices[1].getW());
        hkVector4f combined;
        combined.setMin(w0,w1);
        pcfg.m_vertexW = hkSimdFloat32::convert(combined.m_quad);
        break;
    }
    case 1: {
        hkVector4f w0; w0.setAll(pcfg.m_edgeVertices[0].getW());
        hkVector4f w1; w1.setAll(pcfg.m_edgeVertices[1].getW());
        hkVector4f combined;
        combined.setMax(w0,w1);
        pcfg.m_vertexW = hkSimdFloat32::convert(combined.m_quad);
        break;
    }
    case 2: {
        hkVector4f w0; w0.setBroadcast<3>(pcfg.m_edgeVertices[0]);
        hkVector4f w1; w1.setBroadcast<3>(pcfg.m_edgeVertices[1]);
        const hkSimdFloat32 first = hkSimdFloat32::convert(w0.m_quad);
        const hkSimdFloat32 second = hkSimdFloat32::convert(w1.m_quad);
        pcfg.m_vertexW = (second + first) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
        break;
    }
    }
    const hkVector4f& x0 = pcfg.m_edgeVertices[0];
    const hkVector4f& x1 = pcfg.m_edgeVertices[1];
    pcfg.m_ring.clear();
    computeUnionOfSortedArray_hkgpCgoInternal_HTriangle(v0.m_ring,v1.m_ring,pcfg.m_ring);
    pcfg.m_planes.clear();
    {
        hkArray<int> planes;
        computeUnionOfSortedArray_int(v0.m_planes,v1.m_planes,planes);
        pcfg.m_planes.reserve(pcfg.m_ring.getSize()+planes.getSize());
        for (int i=0; i<pcfg.m_ring.getSize(); ++i)
            pcfg.m_planes.pushBack(m_triangles[int(pcfg.m_ring[i]->m_index)].m_plane);
        for (int i=0; i<planes.getSize(); ++i)
            pcfg.m_planes.pushBack(m_triangles[planes[i]].m_plane);
    }

    if (!(v0.m_isFixed && v1.m_isFixed)) {
        ProcessedVertex pv;
        if (m_cstMetric) {
            m_cstMetric->evaluate(e,pcfg);
        } else if (v0.m_isFixed || v1.m_isFixed) {
            if (processVertex(pcfg,pcfg.m_edgeVertices[!v0.m_isFixed],pv))
                pcfg.accept(pv);
        } else if (v0.m_isNaked ^ v1.m_isNaked) {
            if (processVertex(pcfg,pcfg.m_edgeVertices[!v0.m_isNaked],pv))
                pcfg.accept(pv);
        } else if (pcfg.m_action.isLocked()) {
            solveVertex(pcfg,m_config.m_project,x0);
            solveVertex(pcfg,m_config.m_project,x1);
            if (!m_config.m_useLegacySolver) {
                const int accuracy = m_config.m_solverAccuracy;
                hkVector4f vertex, direction;
                const hkVector4f origin = x0;
                hkSimdFloat32 length;
                direction.setSub(x1,x0);
                length = direction.normalizeWithLength<3>();
                vertex.setAdd(x0,x1);
                vertex.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
                const int count = pcfg.m_planes.getSize();
                const hkVector4f* planes = pcfg.m_planes.begin();
                for (int i=1; i<=accuracy; ++i) {
                    hkSimdFloat32 maxDist2;
                    maxDist2 = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
                    for (int j=0; j<count; ++j) {
                        const hkVector4f& plane = planes[j];
                        hkSimdFloat32 dist;
                        dist = plane.dot4xyz1(vertex);
                        const hkSimdFloat32 d2 = dist*dist;
                        maxDist2.setSelect(maxDist2.less(d2),d2,maxDist2);
                    }
                    hkVector4f relative;
                    relative.setSub(vertex,origin);
                    hkSimdFloat32 along = relative.dot<3>(direction);
                    along.setSelect(along.less(length),along,length);
                    along.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(),along);
                    hkVector4f closest;
                    closest.setAddMul(origin,direction,along);
                    hkVector4f offset;
                    offset.setSub(vertex,closest);
                    hkSimdFloat32 factor;
                    factor.setDiv<HK_ACC_FULL,HK_DIV_IGNORE>(hkSimdFloat32::getConstant<HK_QUADREAL_1>(),hkSimdFloat32::fromInt32(i));
                    hkVector4f next;
                    next.setSubMul(vertex,offset,factor);
                    projectOnPlanes(pcfg.m_planes,next,next);
                    vertex = next;
                }
                for (int i=0; i<accuracy; ++i)
                    projectOnPlanes(pcfg.m_planes,vertex,vertex);
                if (processVertex(pcfg,vertex,pv)) pcfg.accept(pv);
            } else {
                const int accuracy = m_config.m_solverAccuracy;
                const hkSimdFloat32 convergence = hkSimdFloat32::fromFloat(m_config.m_minConvergence);
                hkInplaceArray<float,128> spans;
                spans.setSize(accuracy+2);
                hkSimdFloat32 lower; lower.setZero(); hkSimdFloat32 upper = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
                for (int pass=0; pass<accuracy; ++pass) {
                    hkSimdFloat32 initial = pcfg.m_maxError;
                    lower.store<1>(&spans[0]);
                    upper.store<1>(&spans[accuracy+1]);
                    int best = 0;
                    hkSimdFloat32 step;
                    step.setDiv<HK_ACC_FULL,HK_DIV_IGNORE>(hkSimdFloat32::getConstant<HK_QUADREAL_1>(),hkSimdFloat32::fromInt32(accuracy+1));
                    for (int i=1; i<accuracy+1; ++i) {
                        hkSimdFloat32 t = lower + hkSimdFloat32::fromInt32(i)*step*(upper-lower);
                        hkVector4f vertex;
                        vertex.setInterpolate(x0,x1,t);
                        t.store<1>(&spans[i]);
                        if (solveVertex(pcfg,m_config.m_project,vertex)) best=i;
                    }
                    if (!best || !(initial-pcfg.m_maxError > convergence)) break;
                    lower.setFromFloat(spans[best-1]);
                    upper.setFromFloat(spans[best+1]);
                }
            }
        }
    }
    e->m_vertex = pcfg.m_vertex;
    pcfg.m_maxError.store<1>(&e->m_error);
    e->m_action = pcfg.m_action;
    e->m_invalidIndex = -1;
    if (m_config.m_decimateComponents) {
        const float error = m_sets[e->m_edge.m_triangle->m_set].m_error;
        if (error < e->m_error) {
            e->m_action.m_collapse = 1;
            e->m_error = error;
            e->m_vertex.setInterpolate(x0,x1,hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        }
    }
    e->m_vertex.setW(pcfg.m_vertexW);
    if (e->m_error < HK_FLOAT_MAX &&
        checkTwist(pcfg.m_edgeIndices[0],pcfg.m_edgeIndices[1],e->m_vertex,pcfg.m_ring)) {
        m_lock.enter();
        e->m_nodeIndex = m_edgesTree.insert(e);
        m_lock.leave();
    }
}
}   // namespace ns_hkgpCgoInternal_updateEdge
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_FLOAT_MAX")
#pragma pop_macro("g_vectorfConstants")
