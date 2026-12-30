// Functions of Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419789d0  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:146
namespace ns_hkgpIndexedMesh_collapseEdge {
struct hkgpIndexedMeshDefinitions {
    struct Triangle;
    struct Edge {
        hkUint64 a;
        hkUint64 b;
    };
};

class hkgpIndexedMesh {
public:
    struct IEdgeCollapse;

    void getBothRings(hkgpIndexedMeshDefinitions::Edge edge, hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& rings) const;
    void collapseEdge(const hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& rings, hkgpIndexedMeshDefinitions::Edge edge, hkgpIndexedMeshDefinitions::Edge* outEdge, IEdgeCollapse* cb);

    void collapseEdge(hkgpIndexedMeshDefinitions::Edge edge, hkgpIndexedMeshDefinitions::Edge* outEdge, IEdgeCollapse* cb);
};

void hkgpIndexedMesh::collapseEdge(hkgpIndexedMeshDefinitions::Edge edge, hkgpIndexedMeshDefinitions::Edge* edgeOut, IEdgeCollapse* itrf) {
    hkInplaceArray<hkgpIndexedMeshDefinitions::Triangle*, 64> ring;
    getBothRings(edge, ring);
    collapseEdge(ring, edge, edgeOut, itrf);
}
}   // namespace ns_hkgpIndexedMesh_collapseEdge

// @f4 0x141979d50  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:435
namespace ns_hkgpIndexedMesh_generateStrips {
namespace hkgpTopology {
template <class E, class V, class T, class P> struct Edge {
    T *m_triangle;
    unsigned m_index;
    Edge(T *triangle, unsigned index) : m_triangle(triangle), m_index(index) {}
};
} // namespace hkgpTopology
namespace hkGeometryProcessing {
template <class T, int Capacity, class Allocator> struct PoolAllocator {
    struct Pool;
    Pool *m_firstPool;
};
} // namespace hkGeometryProcessing
namespace hkgpAbstractMeshDefinitions {
template <class T, class Base, class Allocator> struct List {
    struct Item : Base {
        T *m_next, *m_prev;
    };
    Allocator m_allocator;
    T *m_used;
    int m_numUsed;
    unsigned m_uid;
};
template <class T, class Base>
struct Vertex
    : List<T, Base, hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator>>::Item {};
template <class T, class Base, class V>
struct Triangle
    : List<T, Base, hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator>>::Item {
    V m_vertices[3];
    hkUlong m_links[3];
};
} // namespace hkgpAbstractMeshDefinitions
namespace hkgpIndexedMeshDefinitions {
struct VertexBase {};
struct BaseTriangle {};
struct Vertex : hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase> {
    hkUlong m_index;
    int m_lidx, m_numRefs;
};
struct Triangle : hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex *> {
    hkUlong m_index;
    int m_set, m_material, m_flags, m_lidx;
    enum { InStrip = 16 };
};
struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *> {
    Edge(Triangle *triangle = 0, unsigned index = 0)
        : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *>(triangle, index) {}
    Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
    // Each pair of bits selects a corner in the triangle.
    Vertex *end() const { return m_triangle->m_vertices[(hkLong(9) >> (2 * m_index)) & 3]; }
    Vertex *apex() const { return m_triangle->m_vertices[(hkLong(18) >> (2 * m_index)) & 3]; }
    static const Edge &nullEdge();
};
} // namespace hkgpIndexedMeshDefinitions
using namespace hkgpIndexedMeshDefinitions;
extern Edge hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions;
extern unsigned hkgpTopology_Edge_local_static_guard_hkgpIndexedMeshDefinitions;
inline const Edge &Edge::nullEdge() {
    if (!(hkgpTopology_Edge_local_static_guard_hkgpIndexedMeshDefinitions & 1)) {
        hkgpTopology_Edge_local_static_guard_hkgpIndexedMeshDefinitions |= 1;
        hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions.m_triangle = 0;
        hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions.m_index = 0;
    }
    return hkgpTopology_Edge_e_hkgpIndexedMeshDefinitions;
}
template <class E, class V, class T, class A> class hkgpAbstractMesh : public hkReferencedObject {
  protected:
    typedef hkGeometryProcessing::PoolAllocator<V, 32, A> VertexPool;
    typedef hkGeometryProcessing::PoolAllocator<T, 32, A> TrianglePool;
    typedef typename hkgpAbstractMeshDefinitions::List<V, VertexBase, VertexPool>::Item VertexItem;
    typedef typename hkgpAbstractMeshDefinitions::List<T, BaseTriangle, TrianglePool>::Item
        TriangleItem;
    hkgpAbstractMeshDefinitions::List<V, VertexItem, VertexPool> m_vertices;
    hkgpAbstractMeshDefinitions::List<T, TriangleItem, TrianglePool> m_triangles;
};
class hkgpIndexedMesh : public hkgpAbstractMesh<Edge, Vertex, Triangle, hkContainerHeapAllocator> {
  public:
    struct StripConfig {
        int m_minLength, m_maxLength, m_searchPasses;
    };
    struct SortByAscendingReferences {};
    void growStrip(Edge, hkArray<Edge> &, const StripConfig &) const;
    void generateStrips(hkArray<hkArray<int>> &, hkArray<int> &, hkArray<int> &,
                        const StripConfig &) const;
};
namespace hkAlgorithm {
template <class T, class Compare> void quickSortRecursive(T *, int, int, Compare);
template <class T, class Compare> inline void quickSort(T *data, int size, Compare compare) {
    if (size > 1)
        quickSortRecursive(data, 0, size - 1, compare);
}
} // namespace hkAlgorithm

// src: PC_PDB_2019 0x141979d50
void hkgpIndexedMesh::generateStrips(hkArray<hkArray<int>> &strips, hkArray<int> &leftOvers,
                                     hkArray<int> &map, const StripConfig &config) const {
    strips.clearAndDeallocate();
    leftOvers.clearAndDeallocate();
    if (!m_triangles.m_numUsed)
        return;
    hkArray<Triangle *> sortedTriangles;
    sortedTriangles.reserveExactly(m_triangles.m_numUsed);
    for (Triangle *triangle = m_triangles.m_used; triangle; triangle = triangle->m_next) {
        triangle->m_flags &= ~Triangle::InStrip;
        sortedTriangles.pushBackUnchecked(triangle);
    }
    hkAlgorithm::quickSort(sortedTriangles.begin(), sortedTriangles.getSize(),
                           SortByAscendingReferences());
    hkArray<Edge> strip;
    for (;;) {
        int bestLength = config.m_minLength;
        Edge bestEdge = Edge::nullEdge();
        int passes = 0;
        for (int i = 0; i < sortedTriangles.getSize(); ++i) {
            Triangle *triangle = sortedTriangles[i];
            if (!(triangle->m_flags & Triangle::InStrip)) {
                for (int j = 0; j < 3; ++j) {
                    Edge edge(triangle, j);
                    growStrip(edge, strip, config);
                    int length = strip.getSize() + 2;
                    for (int k = 0; k < strip.getSize(); ++k)
                        strip[k].m_triangle->m_flags &= ~Triangle::InStrip;
                    if (length >= bestLength) {
                        bestLength = length;
                        bestEdge = edge;
                    }
                }
                if (bestEdge.m_triangle && ++passes > config.m_searchPasses)
                    break;
            } else {
                sortedTriangles.removeAtAndCopy(i--);
            }
        }
        if (!bestEdge.m_triangle)
            break;
        hkArray<int> &indices = strips.expandOne();
        growStrip(bestEdge, strip, config);
        indices.pushBack(int(strip[0].start()->m_index));
        for (int i = 0; i < strip.getSize(); ++i) {
            if (i & 1)
                indices.pushBack(int(strip[i].start()->m_index));
            else
                indices.pushBack(int(strip[i].end()->m_index));
            map.pushBack(int(strip[i].m_triangle->m_index));
        }
        indices.pushBack(int(strip.back().apex()->m_index));
    }
    for (int i = 0; i < sortedTriangles.getSize(); ++i) {
        leftOvers.pushBack(int(sortedTriangles[i]->m_vertices[0]->m_index));
        leftOvers.pushBack(int(sortedTriangles[i]->m_vertices[1]->m_index));
        leftOvers.pushBack(int(sortedTriangles[i]->m_vertices[2]->m_index));
        map.pushBack(int(sortedTriangles[i]->m_index));
    }
}
}   // namespace ns_hkgpIndexedMesh_generateStrips

// @f4 0x14197a430  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:514
namespace ns_hkgpIndexedMesh_computeSets {
namespace hkgpIndexedMeshDefinitions {
struct Vertex {
    Vertex *m_next, *m_prev;
    hkUlong m_index;
};
struct Triangle {
    Triangle *m_next, *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
    hkUlong m_index;
    int m_set, m_material, m_flags, m_lidx;
    enum { Invalid = 8 };
    static bool isInvalid(int flags) {
        const int masked = flags & Invalid;
        return (masked & hkUint8(masked)) != 0;
    }
    Triangle *linkedTriangle(int edge) const {
        return reinterpret_cast<Triangle *>(m_links[edge] & ~hkUlong(3));
    }
};
struct EdgeBase {
    Triangle *m_triangle;
    unsigned m_index;
    Triangle *neighbor() const { return m_triangle->linkedTriangle(int(m_index)); }
    EdgeBase(Triangle *triangle, int index) : m_triangle(triangle), m_index(index) {}
};
struct Edge : EdgeBase {
    Edge(const EdgeBase &edge) : EdgeBase(edge) {}
};
} // namespace hkgpIndexedMeshDefinitions
using namespace hkgpIndexedMeshDefinitions;
struct EdgeIterator;
// The iterator is the only argument to the out-of-line next method.
extern void hkgpAbstractMesh_EdgeIterator_next_hkgpIndexedMeshDefinitions(EdgeIterator *self);

struct TriangleIterator {
    Triangle *m_current;
    TriangleIterator(Triangle *triangle) : m_current(triangle) {}
    operator const TriangleIterator *() const { return m_current ? this : 0; }
    void operator++() { m_current = m_current->m_next; }
};
struct EdgeIterator : Edge {
    Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
    Vertex *end() const { return m_triangle->m_vertices[(hkLong(9) >> (2 * m_index)) & 3]; }
    bool bound() const { return m_triangle->linkedTriangle(int(m_index)) != 0; }
    static int compare(Vertex *a, Vertex *b) {
        return a->m_index < b->m_index ? -1 : a->m_index > b->m_index ? 1 : 0;
    }
    bool skip() const {
        Vertex *to = end();
        Vertex *from = start();
        int order = compare(from, to);
        if (order < 0)
            return false;
        return order > 0 && bound();
    }
    EdgeIterator(Triangle *first) : Edge(EdgeBase(first, 0)) {
        if (first && skip())
            hkgpAbstractMesh_EdgeIterator_next_hkgpIndexedMeshDefinitions(this);
    }
    const EdgeIterator *valid(Triangle *current) const { return current ? this : 0; }
    void advance(Triangle *&current) {
        if (current) {
            hkgpAbstractMesh_EdgeIterator_next_hkgpIndexedMeshDefinitions(this);
            current = m_triangle;
        }
    }
};
template <typename T> struct MeshList {
    void *m_allocator;
    T *m_first;
    int m_size;
};
class hkgpIndexedMesh : public hkReferencedObject {
  public:
    struct EdgeBarrier {
        virtual ~EdgeBarrier();
        virtual bool isBlocked(Edge edge) const = 0;
    };
    struct SetInfos {
        hkArray<int> m_links;
    };
    MeshList<Vertex> m_vertices;
    MeshList<Triangle> m_triangles;
    char m_vertexAndEdgeMaps[40];
    hkArray<hkUlong> m_invalidTriangles;
    hkUlong m_nakedEdges;
    hkArray<SetInfos> m_sets;
    void computeSets(const EdgeBarrier &barriers);
};

// src: PC_PDB_2019 0x14197a430
void hkgpIndexedMesh::computeSets(const EdgeBarrier &barriers) {
    m_sets.clear();
    Triangle *other;
    for (TriangleIterator it(m_triangles.m_first); it; ++it)
        it.m_current->m_set = -1;
    for (TriangleIterator it(m_triangles.m_first); it; ++it) {
        if (it.m_current->m_set != -1)
            continue;
        hkArray<Triangle *> stack;
        stack.pushBack(it.m_current);
        const int set = m_sets.getSize();
        m_sets.expandOne();
        do {
            Triangle *triangle = stack.back();
            stack.popBack();
            if (triangle->m_set == -1) {
                triangle->m_set = set;
                for (int i = 0; i < 3; ++i) {
                    EdgeBase edge(triangle, i);
                    if (!(triangle->m_flags & (1 << i)) && edge.neighbor() &&
                        !barriers.isBlocked(EdgeBase(triangle, i))) {
                        other = edge.neighbor();
                        stack.pushBack(other);
                    }
                }
            }
        } while (stack.getSize() > 0);
    }
    {
        EdgeIterator it(m_triangles.m_first);
        Triangle *triangle = it.m_triangle;
        while (it.valid(triangle)) {
            other = triangle->linkedTriangle(int(it.m_index));
            if (other) {
                const int otherSet = other->m_set;
                if (triangle->m_set != otherSet && !Triangle::isInvalid(triangle->m_flags | other->m_flags)) {
                    hkArray<int> &links = m_sets[triangle->m_set].m_links;
                    hkArray<int> &otherLinks = m_sets[otherSet].m_links;
                    if (links.indexOf(other->m_set) == -1)
                        links.pushBack(other->m_set);
                    if (otherLinks.indexOf(triangle->m_set) == -1)
                        otherLinks.pushBack(triangle->m_set);
                }
            }
            it.advance(triangle);
        }
    }
}
}   // namespace ns_hkgpIndexedMesh_computeSets

// @f4 0x14197a880  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.cpp:571
namespace ns_hkgpIndexedMesh_getSetVertices {
namespace hkgpIndexedMeshDefinitions {
    struct Vertex;
    struct Edge;
    struct Triangle {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
        hkUint64 m_index;
        int m_set, m_material, m_flags, m_lidx;
    };
}
template<class E, class V, class T, class A> class hkgpAbstractMesh : public hkReferencedObject {
public:
    template<class Item> struct List { void* m_allocator; Item* m_first; int m_size; };
    List<V> m_vertices;
    List<T> m_triangles;
    struct TriangleIterator {
        T* m_current;
        TriangleIterator(T* first) : m_current(first) {}
        operator const void*() const { return m_current ? this : 0; }
        T* operator->() const { return m_current; }
        void next() { m_current = m_current->m_next; }
    };
};
class hkgpIndexedMesh : public hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator> {
public:
    void getSetVertices(int set, hkArray<hkgpIndexedMeshDefinitions::Vertex*>& vertices) const;
};
// src: PC_PDB_2019 0x14197a880
void hkgpIndexedMesh::getSetVertices(int set, hkArray<hkgpIndexedMeshDefinitions::Vertex*>& vertices) const {
    hkPointerMap<hkgpIndexedMeshDefinitions::Vertex*, int> vMap;
    vMap.reserve(1024);
    for (TriangleIterator ti(m_triangles.m_first); ti; ti.next()) {
        if (ti->m_set == set) {
            for (int i = 0; i < 3; ++i) {
                hkgpIndexedMeshDefinitions::Vertex* vertex = ti->m_vertices[i];
                if (!vMap.getWithDefault(vertex, 0)) {
                    vertices.pushBack(vertex);
                    vMap.insert(vertex, 1);
                }
            }
        }
    }
}
}   // namespace ns_hkgpIndexedMesh_getSetVertices
