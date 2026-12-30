// hkgpTriangulatorType<...>::conformEdges()
// src: PC_PDB_2019 0x141967df0 (function and local names)
// src: PDB 1.10.155 (hkgpTriangulatorConformPredicate<1>; hkgpTriangulatorBase and its VertexBase, TriangleBase,
//      DefaultEdgeData, SparseEdgeDataPolicy with its flipEdge; hkgpTriangulatorType with its nested Vertex, Triangle and
//      Edge and their compare / isConstrained / setConstrained members, its m_mesh, m_stack and m_edgeDataPolicy; their
//      members and layouts)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl (conformEdges, flipEdge,
//      isConform, notInCircle, orientation, Edge::canFlip, Edge::flip, Edge::getAndClearConstraint)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h, hkgpTopology.inl (hkgpTopology,
//      Edge::flip, bind)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions,
//      hkgpAbstractMesh)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (PoolAllocator)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl, Topology/hkgpTopology.h,
//      Topology/hkgpTopology.inl, AbstractMesh/hkgpAbstractMesh.h, hkGeometryProcessing.h (every line used here reads the
//      same in both SDKs)
// src: Havok 2014.1.0 SDK, Common/Base/System/Error/hkError.h (HK_WARN_ALWAYS, HK_CURRENT_FILE)
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// hkError::messageWarning (the shared map has no name at this address).
int hkError_messageWarning(int id, const char* description, const char* file, int line);
// HK_CURRENT_FILE of hkgpTriangulator.inl, the file string the game passes (the shared map has no name for it).
extern const char str_Y_NightlyJobs_06_23_Mon_05_Source_Common_3[];

struct hkGeometryProcessing
{
    template <typename Entry, typename TableAlloc>
    class HashTable;

    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

    private:
        Pool* m_firstPool;
    };
};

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
        __forceinline int getSize() const { return (m_numUsed); }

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
    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    VertexList m_vertices;
    TriangleList m_triangles;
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

        struct EdgeDataBox;

        // Sparse edge data is keyed by the edge's vertices, so a flip only flips the edge.
        template <typename EDGE>
        __forceinline EDGE flipEdge(const EDGE& edge)
        {
            return (edge.flip());
        }

        hkGeometryProcessing::HashTable<EdgeDataBox, Alloc>* m_edgeData;
        hkGeometryProcessing::PoolAllocator<StoredData, 32, Alloc> m_edgeDataAllocator;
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
    // The inplace capacity of the flood stacks for this instance (m_stack's 64 edges), as the game's layout shows it; the
    // class header that defines it is not shipped.
    enum
    {
        cfgStacksize = 64
    };

    typedef hkInt32 tExtInt;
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

        Edge() {}
        Edge(Triangle* t, unsigned i) : tBase(t, i) {}
        Edge(hkgpTopology::Uid uid) : tBase(uid) {}

        // The constraint bit of the edge's master: the master's triangle keeps one constraint bit per edge index.
        hkBool32 isConstrained() const
        {
            const Edge e(tBase::master());
            return (e.triangle()->m_constraints & (1 << e.index()));
        }

        // Sets the constraint bit of the edge's master.
        void setConstrained() const
        {
            const Edge e(tBase::master());
            e.triangle()->m_constraints |= 1 << e.index();
        }

        __forceinline hkBool32 getAndClearConstraint() const;
        __forceinline hkBool32 canFlip() const;
        __forceinline Edge flip() const;
    };

    static __forceinline tExtInt orientation(hkInt32 ax, hkInt32 ay, hkInt32 bx, hkInt32 by, hkInt32 cx, hkInt32 cy)
    {
        tExtInt bbx = bx - ax;
        tExtInt bby = by - ay;
        tExtInt ccx = cx - ax;
        tExtInt ccy = cy - ay;
        return (tExtInt(ORIENTATION) * (bby * ccx - bbx * ccy));
    }

    static __forceinline tExtInt orientation(const Vertex* a, const Vertex* b, const Vertex* c)
    {
        return (orientation(a->m_x, a->m_y, b->m_x, b->m_y, c->m_x, c->m_y));
    }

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

    static __forceinline hkBool32 isConform(const Edge& edge)
    {
        return (edge.isNaked() || edge.isConstrained() || isConform(edge.apex(), edge.start(), edge.end(), edge.link().apex()));
    }

    __forceinline Edge flipEdge(const Edge& edge);

    void conformEdges();

    hkgpAbstractMesh<Edge, Vertex, Triangle, ContainerAlloc> m_mesh;
    hkInplaceArray<Edge, cfgStacksize, ContainerAlloc> m_stack;
    EdgeDataPolicyType m_edgeDataPolicy;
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

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
__forceinline hkBool32 hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType,
                                            ORIENTATION, Param6, BITS, Param8>::Edge::canFlip() const
{
    if (!tBase::isNaked() && !isConstrained())
    {
        const Edge lk = tBase::link();
        const Edge ep = tBase::prev();
        const Edge lp = lk.prev();
        return ((orientation(ep.start(), tBase::start(), lp.start()) > 0) && (orientation(lp.start(), lk.start(), ep.start()) > 0));
    }
    return (false);
}

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
__forceinline typename hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType,
                                            ORIENTATION, Param6, BITS, Param8>::Edge
hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType, ORIENTATION, Param6,
                     BITS, Param8>::Edge::flip() const
{
    const hkBool32 c0 = tBase::prev().getAndClearConstraint();
    const hkBool32 c1 = tBase::link().prev().getAndClearConstraint();
    Edge edge = tBase::flip();
    if (c0) edge.link().next().setConstrained();
    if (c1) edge.next().setConstrained();
    return (edge);
}

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
inline typename hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType,
                                     ORIENTATION, Param6, BITS, Param8>::Edge
hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType, ORIENTATION, Param6,
                     BITS, Param8>::flipEdge(const Edge& edge)
{
    return m_edgeDataPolicy.flipEdge(edge);
}

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                                                                        hkContainerHeapAllocator>,
                             -1, 4, 15, 0>
    TriangulatorType;

// Flips every non-conforming flippable edge, pass after pass, until a pass flips none; warns when the pass budget (three
// passes per triangle) runs out.
template <>
void TriangulatorType::conformEdges()
{
    int found;
    unsigned maxPasses = 1 + m_mesh.m_triangles.getSize() * 3;
    do
    {
        found = 0;
        for (Triangle* t = m_mesh.m_triangles.getFirst(); t; t = t->next())
        {
            for (int i = 0; i < 3; ++i)
            {
                Edge e(t, i);
                if (!isConform(e) && e.canFlip())
                {
                    e = flipEdge(e);
                    ++found;
                }
            }
        }
    } while (found && (--maxPasses) > 0);
    if (maxPasses == 0)
    {
        // HK_WARN_ALWAYS(0x0D26E67D, "Infinite cycle detected during triangulation"), written out (hkError.h).
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Infinite cycle detected during triangulation";
        // hkError::messageWarning(id, assertBuf, HK_CURRENT_FILE, __LINE__); 2034 is the warning's line in hkgpTriangulator.inl.
        hkError_messageWarning(0x0D26E67D, assertBuf, str_Y_NightlyJobs_06_23_Mon_05_Source_Common_3, 2034);
    }
}
