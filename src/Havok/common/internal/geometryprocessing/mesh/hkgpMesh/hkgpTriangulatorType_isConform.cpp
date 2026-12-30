// hkgpTriangulatorType<...>::isConform(const Edge&)
// src: PC_PDB_2019 0x1419722a0 (function and parameter names)
// src: PDB 1.10.155 (hkgpTriangulatorConformPredicate<1>; hkgpTriangulatorBase and its VertexBase, TriangleBase, DefaultEdgeData, SparseEdgeDataPolicy;
//      hkgpTriangulatorType with its nested Vertex, Triangle and Edge and their compare / isConstrained members; their
//      members and layouts)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl (isConform, notInCircle)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h, hkgpTopology.inl (hkgpTopology)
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
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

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
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline tMVertex& apex() const { return (m_triangle->vertex(ip2mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline bool isMaster() const { return (tVertex::isOrdered(start(), end()) || isNaked()); }
        __forceinline bool isNaked() const { return (!link().isValid()); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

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

// The triangulator's in-circle (Delaunay) conformity test of a triangle a, b, c against a point p.
template <int Mode>
struct hkgpTriangulatorConformPredicate
{
    template <typename Triangulator, typename MeshVertex>
    static __forceinline hkBool32 isConform(Triangulator*, const MeshVertex* a, const MeshVertex* b, const MeshVertex* c,
                                            const MeshVertex* p)
    {
        return Triangulator::notInCircle(a->m_x, a->m_y, b->m_x, b->m_y, c->m_x, c->m_y, p->m_x, p->m_y);
    }
};

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    typedef hkInt64 tBigInt;
    // The conformity predicate this instance uses (the game's code inlines the <1> instance's test here).
    typedef hkgpTriangulatorConformPredicate<1> ConformPredicate;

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

        __forceinline Edge() {}
        __forceinline Edge(Triangle* t, unsigned i) : tBase(t, i) {}
        __forceinline Edge(hkgpTopology::Uid uid) : tBase(uid) {}

        // The constraint bit of the edge's master: the master's triangle keeps one constraint bit per edge index.
        hkBool32 isConstrained() const
        {
            const Edge e(tBase::master());
            return (e.triangle()->m_constraints & (1 << e.index()));
        }

    };

    static __forceinline hkBool32 notInCircle(hkInt32 ax, hkInt32 ay, hkInt32 bx, hkInt32 by, hkInt32 cx, hkInt32 cy,
                                              hkInt32 dx, hkInt32 dy)
    {
        ax -= dx;
        ay -= dy;
        bx -= dx;
        by -= dy;
        cx -= dx;
        cy -= dy;
        const tBigInt d0 = (tBigInt)(ax * by - bx * ay);
        const tBigInt d1 = (tBigInt)(bx * cy - cx * by);
        const tBigInt d2 = (tBigInt)(cx * ay - ax * cy);
        const tBigInt l0 = (tBigInt)(ax * ax + ay * ay);
        const tBigInt l1 = (tBigInt)(bx * bx + by * by);
        const tBigInt l2 = (tBigInt)(cx * cx + cy * cy);
        return (hkBool32)(((l0 * d1 + l1 * d2 + l2 * d0) * (tBigInt)ORIENTATION) >= 0);
    }

    static __forceinline hkBool32 isConform(const Vertex* a, const Vertex* b, const Vertex* c, const Vertex* p)
    {
        return ConformPredicate::isConform((hkgpTriangulatorType*)0, a, b, c, p);
    }

    static hkBool32 isConform(const Edge& edge);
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

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                                                                        hkContainerHeapAllocator>,
                             -1, 4, 15, 0>
    TriangulatorType;

// An edge conforms when it has no linked triangle, is constrained, or its two triangles pass the conformity predicate (the apex of the
// edge's triangle, its start and end, against the apex of the linked triangle).
template <>
hkBool32 TriangulatorType::isConform(const Edge& edge)
{
    return (edge.isNaked() || edge.isConstrained() || isConform(edge.apex(), edge.start(), edge.end(), edge.link().apex()));
}
