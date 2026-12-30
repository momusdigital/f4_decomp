// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14194d900  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1530
namespace ns_hkgpMesh_setPartIdAsConvexQuads {
struct hkgpMeshBase {
    struct Vertex;
    struct Triangle;
    struct Edge;
};

struct hkgpMeshBase::Vertex {
    Vertex *m_next, *m_prev;
    hkVector4f m_source, m_position;
};

struct hkgpMeshBase::Triangle {
    Triangle *m_next, *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
    hkVector4f m_plane;
    int m_partId;
};

struct hkgpMeshBase::Edge {
    Triangle *m_triangle;
    int m_index;
    Triangle *opposite() const {
        return reinterpret_cast<Triangle *>(m_triangle->m_links[m_index] & ~hkUlong(3));
    }
    Vertex *start() const { return m_triangle->m_vertices[m_index]; }
    // Two bits per edge encode the next and previous vertex indices.
    Vertex *end() const { return m_triangle->m_vertices[(hkLong(9) >> (m_index * 2)) & 3]; }
    Vertex *apex() const { return m_triangle->m_vertices[(hkLong(18) >> (m_index * 2)) & 3]; }
    Edge nextEdge() const {
        Edge e = {m_triangle, (9 >> (m_index * 2)) & 3};
        return e;
    }
    // The two low bits of the link identify the edge on the other triangle.
    Edge twin() const {
        const hkUlong link = m_triangle->m_links[m_index];
        Edge other;
        other.m_index = int(link & 3);
        other.m_triangle = reinterpret_cast<Triangle *>(link & ~hkUlong(3));
        return other;
    }
};

template <class E, class V, class T, class A> class hkgpAbstractMesh : public hkReferencedObject {
  public:
    template <class Item> struct List {
        void *m_allocator;
        Item *m_first;
        int m_size;
    };
    List<V> m_vertices;
    List<T> m_triangles;
    class TriangleIterator {
        T *m_current;

      public:
        TriangleIterator(T *t) : m_current(t) {}
        operator const void *() const { return m_current ? this : 0; }
        T *operator->() const { return m_current; }
        void operator++() { m_current = m_current->m_next; }
    };
    struct EdgeIterator {
        E m_edge;

        static int compare(const V *a, const V *b) {
            for (int i = 0; i < 3; ++i) {
                if (a->m_position(i) < b->m_position(i))
                    return -1;
                if (a->m_position(i) > b->m_position(i))
                    return 1;
            }
            return 0;
        }
        EdgeIterator(E first) : m_edge(first) {
            if (m_edge.m_triangle && compare(m_edge.start(), m_edge.end()) > 0 && m_edge.opposite())
                hkgpAbstractMesh_EdgeIterator_next_hkgpMeshBase(this);
        }
        operator const void *() const { return m_edge.m_triangle ? this : 0; }
        EdgeIterator &operator++() {
            if (m_edge.m_triangle)
                hkgpAbstractMesh_EdgeIterator_next_hkgpMeshBase(this);
            return *this;
        }
    };
    EdgeIterator getEdgeIterator() const {
        E first = {m_triangles.m_first, 0};
        return EdgeIterator(first);
    }
};

typedef hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle,
                         hkContainerHeapAllocator>::EdgeIterator Iterator;
typedef hkgpMeshBase::Edge Edge;

// The edge iterator is the sole argument of the advancement method.
// @f4-second-body 0x141973900
void hkgpAbstractMesh_EdgeIterator_next_hkgpMeshBase(Iterator *self) {
    Edge &edge = self->m_edge;
    if (!self->m_edge.m_triangle)
        return;
    for (;;) {
        do {
            self->m_edge = self->m_edge.nextEdge();
        } while (edge.m_index && Iterator::compare(edge.start(), edge.end()) > 0 &&
                 edge.opposite());
        if (edge.m_index && !(Iterator::compare(edge.start(), edge.end()) > 0 && edge.opposite()))
            return;
        // Wrapping to index zero exhausts this triangle.
        Edge first = {edge.m_triangle->m_next, 0};
        edge = first;
        if (!edge.m_triangle ||
            !(Iterator::compare(edge.start(), edge.end()) > 0 && edge.opposite()))
            return;
    }
}
class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex,
                                         hkgpMeshBase::Triangle, hkContainerHeapAllocator> {
  public:
    int setPartIdAsConvexQuads(float minCosAngle);
};

// src: PC_PDB_2019 0x14194d900
int hkgpMesh::setPartIdAsConvexQuads(float minCosAngle) {
    for (TriangleIterator t(m_triangles.m_first); t; ++t)
        t->m_partId = -1;
    int i = 0;
    for (EdgeIterator it = getEdgeIterator(); it; ++it) {
        const hkgpMeshBase::Edge &edge = it.m_edge;
        hkgpMeshBase::Triangle *triangle = edge.m_triangle;
        hkgpMeshBase::Triangle *other = edge.opposite();
        const hkVector4f &normal = triangle->m_plane;
        if (other && triangle->m_partId == -1 && other->m_partId == -1 &&
            other->m_plane.dot<3>(normal).isGreaterEqual(hkSimdFloat32::fromFloat(minCosAngle))) {
            // Test the two new corners across the other diagonal.
            const hkgpMeshBase::Vertex *quad[4] = {edge.start(), edge.end(), edge.apex(),
                                                   edge.twin().apex()};
            hkVector4f first, second;
            {
                const hkVector4f &q = quad[1]->m_position, &p = quad[3]->m_position,
                                 &origin = quad[2]->m_position;
                hkVector4f u, v;
                u.setSub(p, origin);
                v.setSub(q, origin);
                first.setCross(u, v);
            }
            {
                const hkVector4f &q = quad[0]->m_position, &p = quad[2]->m_position,
                                 &origin = quad[3]->m_position;
                hkVector4f u, v;
                u.setSub(p, origin);
                v.setSub(q, origin);
                second.setCross(u, v);
            }
            if (first.dot<3>(normal).isGreaterZero() && second.dot<3>(normal).isGreaterZero())
                triangle->m_partId = other->m_partId = i++;
        }
    }
    for (TriangleIterator t(m_triangles.m_first); t; ++t)
        if (t->m_partId == -1)
            t->m_partId = i++;
    return i;
}
}   // namespace ns_hkgpMesh_setPartIdAsConvexQuads

// @f4 0x1419565e0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:3281
namespace ns_hkgpMesh_initializeQEM {
struct hkContainerHeapAllocator;

struct hkgpMeshBase
{
    struct Triangle;
    struct Vertex;

    struct VertexRecord
    {
        VertexRecord* m_next;
        VertexRecord* m_prev;
        void* m_data;
        void* m_userData;
        float m_position[4];
    };

    struct Edge
    {
        Edge() {}
        Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}
        Triangle* m_triangle;
        int m_index;
    };

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        VertexRecord* m_vertices[3];
        uintptr_t m_links[3];
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR>
class hkgpAbstractMesh
{
public:
    struct EdgeIterator
    {
        EdgeIterator(const EDGE& first) : m_edge(first)
        {
            if (m_edge.m_triangle && !isMaster()) next();
        }

        bool isMaster() const
        {
            const TRIANGLE* triangle = m_edge.m_triangle;
            const hkgpMeshBase::VertexRecord* start = triangle->m_vertices[m_edge.m_index];
            const hkgpMeshBase::VertexRecord* end = triangle->m_vertices[(m_edge.m_index + 1) % 3];
            for (int i = 0; i < 3; ++i)
            {
                if (start->m_position[i] < end->m_position[i]) return true;
                if (start->m_position[i] > end->m_position[i]) { if (triangle->m_links[m_edge.m_index] & ~uintptr_t(3)) return false; return true; }
            }
            return true;
        }

        void next();
        operator const EdgeIterator*() const { return m_edge.m_triangle ? this : 0; }
        EDGE operator()() const { return m_edge; }

        EDGE m_edge;
    };

    EdgeIterator getEdgeIterator() const { return EdgeIterator(EDGE(m_usedTriangles, 0)); }

    void* m_vertexList0;
    void* m_vertexList8;
    void* m_vertexList10;
    void* m_vertexList18;
    void* m_vertexList20;
    void* m_vertexList28;
    TRIANGLE* m_usedTriangles;
    void* m_triangleList38;
};

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>
{
public:
    void initializeQEM();
    void computeQEM(hkgpMeshBase::Edge edge);
};

// src: PC_PDB_2019 0x1419565e0
void hkgpMesh::initializeQEM()
{
    EdgeIterator i = getEdgeIterator();
    hkgpMeshBase::Edge e = i();
    hkgpMeshBase::Triangle* t = e.m_triangle;
    while (t ? &i : 0)
    {
        computeQEM(e);
        if (t) { i.next(); t = i.m_edge.m_triangle; e = i(); }
    }
}
}   // namespace ns_hkgpMesh_initializeQEM

// @f4 0x141960620  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h:192
namespace ns_hkgpAbstractMesh_EdgeIterator_ctor_hkgpMeshBase {
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h and hkgpAbstractMesh.inl (EdgeIterator), Topology/hkgpTopology.h, Mesh/hkgpMesh.h (hkgpMeshBase)

class hkgpTopology
{
public:
    static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = *(T**)&uid;
    }

    typedef hkUlong Uid;

    static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
    template <typename T>
    static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        __forceinline EDGE next() const { return (EDGE(m_triangle, ip1mod3(m_index))); }
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline bool isNaked() const { return (!link().isValid()); }
        __forceinline bool isMaster() const { return (tVertex::isOrdered(start(), end()) || isNaked()); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkGeometryProcessing
{
    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

    private:
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE, typename ListAlloc = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };

        __forceinline T* getFirst() const { return (m_used); }

    private:
        ListAlloc m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
        static __forceinline bool isOrdered(const VERTEX* a, const VERTEX* b)
        {
            const int c((*a).compare(*b));
            if (c < 0) return (true);
            if (c > 0) return (false);
            return (true);
        }
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;

    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    /// Edge iterator
    /// \note Only iterate over master edges
    struct EdgeIterator
    {
    private:
        friend class hkgpAbstractMesh;
        EdgeIterator() {}
        EdgeIterator(Edge first);
        Edge m_edge;

    private:
        void next();
    };

    __forceinline EdgeIterator getEdgeIterator() const { return (EdgeIterator(EDGE(m_triangles.getFirst(), 0))); }

    VertexList m_vertices;
    TriangleList m_triangles;
};

struct hkgpMeshBase
{
    struct BaseVertex
    {
    };

    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, BaseVertex>
    {
        __forceinline int compare(const Vertex& v) const
        {
            for (int i = 0; i < 3; ++i)
            {
                if (m_position(i) < v.m_position(i)) return (-1);
                if (m_position(i) > v.m_position(i)) return (+1);
            }
            return (0);
        }

        hkVector4 m_source;
        hkVector4 m_position;
        hkVector4 m_normal;
        hkVector4 m_data;
        int m_refs;
        int m_tag;
    };

    struct BaseTriangle
    {
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
    {
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle> tBase;
        Edge() : tBase() {}
        Edge(Triangle* t, unsigned e) : tBase(t, e) {}
        Edge(hkgpTopology::Uid id) : tBase(id) {}
    };
};

typedef hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle> IndexedMeshBase;

template <>
IndexedMeshBase::EdgeIterator::EdgeIterator(Edge first) : m_edge(first)
{
    if (m_edge.isValid() && !m_edge.isMaster()) next();
}
}   // namespace ns_hkgpAbstractMesh_EdgeIterator_ctor_hkgpMeshBase

// @f4 0x141967bb0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.h:48
struct Vector
{
    uint8_t unknown000[0x20];
    float components[3];
};

int hkgpMeshBase_Vertex_compare(const Vector* object, const Vector* source)
{
    for (int i = 0; i < 3; ++i)
    {
        if (object->components[i] < source->components[i])
            return -1;
        if (object->components[i] > source->components[i])
            return 1;
    }
    return 0;
}

// @f4 0x141973900  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:100
namespace ns_hkgpAbstractMesh_EdgeIterator_next_hkgpMeshBase {
// src: PC_PDB_2019 0x141973900

struct hkgpMeshBase
{
    struct Vertex;
    struct Triangle;
    struct Edge;
};

struct hkgpMeshBase::Vertex
{
    char m_pad[0x20];
    float m_position[4];

    static bool isOrdered(const Vertex* a, const Vertex* b)
    {
        for (int i = 0; i < 3; ++i)
        {
            if (a->m_position[i] < b->m_position[i]) return true;
            if (a->m_position[i] > b->m_position[i]) return false;
        }
        return true;
    }
};

struct hkgpMeshBase::Triangle
{
    Triangle* m_next;
    Triangle* m_prev;
    Vertex* m_vertices[3];
    unsigned long long m_links[3];
};

struct hkgpMeshBase::Edge
{
    Triangle* m_triangle;
    int m_index;

    Edge() {}
    Edge(Triangle* t, int i) : m_triangle(t), m_index(i) {}

    static int ip1mod3(unsigned int i) { return (9 >> (i << 1)) & 3; }

    Edge next() const { return Edge(m_triangle, ip1mod3(m_index)); }
    Triangle* triangle() const { return m_triangle; }
    int index() const { return m_index; }
    bool isValid() const { return m_triangle != 0; }
    bool isNaked() const { return (m_triangle->m_links[m_index] & ~3ull) == 0; }

    bool isMaster() const
    {
        return Vertex::isOrdered(m_triangle->m_vertices[m_index],
                                 m_triangle->m_vertices[ip1mod3(m_index)]) || isNaked();
    }
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR>
class hkgpAbstractMesh
{
public:
    struct EdgeIterator;
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR>
struct hkgpAbstractMesh<EDGE, VERTEX, TRIANGLE, ALLOCATOR>::EdgeIterator
{
    EDGE m_edge;
    void next();
};

template <>
void hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex,
                      hkgpMeshBase::Triangle, hkContainerHeapAllocator>::EdgeIterator::next()
{
    for (; m_edge.isValid(); )
    {
        do
        {
            m_edge = m_edge.next();
        } while (m_edge.index() && !m_edge.isMaster());
        if (m_edge.index() == 0 || !m_edge.isMaster())
        {
            m_edge = hkgpMeshBase::Edge(m_edge.triangle()->m_next, 0);
            if (m_edge.isValid() && m_edge.isMaster()) break;
        }
        else break;
    }
}
}   // namespace ns_hkgpAbstractMesh_EdgeIterator_next_hkgpMeshBase
