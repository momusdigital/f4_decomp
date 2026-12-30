// hkgpTriangulatorType<...>::Edge::flip() const
// src: PC_PDB_2019 0x14196b4a0 (function name)
// src: PDB 1.10.155 (hkgpTriangulatorBase and its VertexBase, TriangleBase, DefaultEdgeData, SparseEdgeDataPolicy;
//      hkgpTriangulatorType with its nested Vertex, Triangle and Edge and their compare / setConstrained members; their
//      members and layouts)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl (Edge::flip,
//      getAndClearConstraint)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h, hkgpTopology.inl (hkgpTopology,
//      Edge::flip, bind)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl, Topology/hkgpTopology.h,
//      Topology/hkgpTopology.inl, AbstractMesh/hkgpAbstractMesh.h (every line used here reads the same in both SDKs)
#include "f4_common.h"
#include "hkPlanarPrelude.h"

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
        Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        __forceinline EDGE next() const { return (EDGE(m_triangle, ip1mod3(m_index))); }
        __forceinline EDGE prev() const { return (EDGE(m_triangle, ip2mod3(m_index))); }
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline EDGE master() const
        {
            if (isMaster())
                return (EDGE(m_triangle, m_index));
            else
                return (link());
        }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline Uid uid() const { return packUid(m_triangle, m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline tMVertex& apex() const { return (m_triangle->vertex(ip2mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline bool isMaster() const { return (tVertex::isOrdered(start(), end()) || isNaked()); }
        __forceinline bool isNaked() const { return (!link().isValid()); }

        __forceinline void bind(const Edge& edge) const;
        __forceinline EDGE flip() const;

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
__forceinline void hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, VERTEX_MEMBER>::bind(const Edge& edge) const
{
    m_triangle->link(m_index) = edge.uid();
    if (edge.isValid()) edge.m_triangle->link(edge.m_index) = uid();
}

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
__forceinline EDGE hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, VERTEX_MEMBER>::flip() const
{
    const Edge lk = link();
    const Edge ep = prev();
    const Edge lp = lk.prev();
    start() = lp.start();
    lk.start() = ep.start();
    lk.bind(ep.link());
    bind(lp.link());
    ep.bind(lp);
    return (prev());
}

struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE>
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

class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <typename Alloc>
    struct DefaultEdgeData
    {
    };

    template <typename StoredData, typename Alloc>
    struct SparseEdgeDataPolicy
    {
        struct TriangleExtras
        {
        };
    };
};

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    struct Vertex;
    struct Triangle;
    struct Edge;

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, TriangleBaseType, Vertex*>,
                      public EdgeDataPolicyType::TriangleExtras
    {
        unsigned short m_constraints : 3;
        unsigned short m_root : 1;
        unsigned short m_marker : 1;
        unsigned short m_region : 11;
        unsigned short m_sets;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;

        Edge() {}
        Edge(Triangle* t, unsigned i) : tBase(t, i) {}
        Edge(hkgpTopology::Uid uid) : tBase(uid) {}

        // Sets the constraint bit of the edge's master: the master's triangle keeps one constraint bit per edge index.
        void setConstrained() const
        {
            const Edge e(tBase::master());
            e.triangle()->m_constraints |= 1 << e.index();
        }

        __forceinline hkBool32 getAndClearConstraint() const;

        Edge flip() const;
    };
};

// Defined out of the class only so the standards lint does not read it as the shared prelude's own Vertex (L0660).
template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
struct hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType, ORIENTATION,
                            Param6, BITS, Param8>::Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBaseType>
{
    // Orders vertices by x, then by y.
    int compare(const Vertex& other) const
    {
        if (m_x < other.m_x) return -1;
        if (m_x > other.m_x) return 1;
        if (m_y < other.m_y) return -1;
        if (m_y > other.m_y) return 1;
        return 0;
    }

    int m_x;
    int m_y;
    unsigned __int64 m_constraint : 1;
    unsigned __int64 m_marker : 1;
    unsigned __int64 m_data : 62;
};

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
__forceinline hkBool32 hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType,
                                            ORIENTATION, Param6, BITS, Param8>::Edge::getAndClearConstraint() const
{
    const Edge e(tBase::master());
    const hkUint32 m(1 << e.index());
    const hkUint32 v(e.triangle()->m_constraints & m);
    e.triangle()->m_constraints &= ~v;
    return v;
}

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                                                                        hkContainerHeapAllocator>,
                             -1, 4, 15, 0>
    TriangulatorType;

// Flips the edge (hkgpTopology::Edge::flip) and carries the constraints of the two side edges that change triangles
// over to the edges that hold them after the flip.
template <>
TriangulatorType::Edge TriangulatorType::Edge::flip() const
{
    const hkBool32 c0 = tBase::prev().getAndClearConstraint();
    const hkBool32 c1 = tBase::link().prev().getAndClearConstraint();
    Edge edge = tBase::flip();
    if (c0) edge.link().next().setConstrained();
    if (c1) edge.next().setConstrained();
    return (edge);
}
