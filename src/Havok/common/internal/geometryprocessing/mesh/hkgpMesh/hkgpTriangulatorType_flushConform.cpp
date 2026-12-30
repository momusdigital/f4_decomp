#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#include "hkPlanarPrelude.h"

class hkgpTopology
{
public:
    typedef unsigned __int64 Uid;
    static Uid packUid(void* t, hkUint32 i) { return (*(const unsigned __int64*)&t) + (unsigned __int64)i; }
    template <typename T>
    static void unpackUid(Uid uid, T*& t, hkUint32& i) { i = (hkUint32)(uid & 3); uid = uid & ~(unsigned __int64)3; t = *(T**)&uid; }

    template <typename EDGE, typename hkgpTriangulatorType_Vertex, typename TRIANGLE, typename VERTEX_MEMBER>
    struct Edge
    {
    protected:
        static unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }
    public:
        static const EDGE& null() { static const EDGE e(0, 0); return e; }
        Edge() {}
        Edge(TRIANGLE* t, unsigned i) : m_triangle(t), m_index(i) {}
        Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }
        EDGE link() const { return EDGE(m_triangle->link(m_index)); }
        void setNext(const EDGE& edge) { m_triangle = edge.m_triangle; m_index = ip1mod3(edge.m_index); }
        void setPrev(const EDGE& edge) { m_triangle = edge.m_triangle; m_index = ip2mod3(edge.m_index); }
        void nextInPlace() { m_index = ip1mod3(m_index); }
        EDGE next() const { return EDGE(m_triangle, ip1mod3(m_index)); }
        EDGE prev() const { return EDGE(m_triangle, ip2mod3(m_index)); }
        VERTEX_MEMBER& apex() const { return m_triangle->hkgpTriangulatorType_Vertex(ip2mod3(m_index)); }
        Uid uid() const { return packUid(m_triangle, m_index); }
        int index() const { return (int)m_index; }
        TRIANGLE* triangle() const { return m_triangle; }
        bool isMaster() const { return (hkgpTriangulatorType_Vertex::isOrdered(start(), end()) || isNaked()); }
        EDGE master() const { if (isMaster()) return EDGE(m_triangle, m_index); else return link(); }
        void bind(const EDGE& edge) const
        {
            m_triangle->link(m_index) = edge.uid();
            if (edge.isValid()) edge.m_triangle->link(edge.m_index) = uid();
        }
        __forceinline EDGE flip() const   // HKGP_FORCE_INLINE: hkgpTopology.inl:74 (= HK_FORCE_INLINE, hkGeometryProcessing.h:25-31)
        {
            const EDGE lk = link();
            const EDGE ep = prev();
            const EDGE lp = lk.prev();
            start() = lp.start();
            lk.start() = ep.start();
            lk.bind(ep.link());
            bind(lp.link());
            ep.bind(lp);
            return prev();
        }
        void linkInPlace() { unpackUid(m_triangle->link(m_index), m_triangle, m_index); }
        void turnCcwInPlace() { linkInPlace(); nextInPlace(); }
        void setNextCw(const EDGE& edge)
        {
            hkUint32 linkIndex;
            unpackUid(edge.m_triangle->link(edge.m_index), m_triangle, linkIndex);
            m_index = ip2mod3(linkIndex);
        }
        void setNextCcw(const EDGE& edge)
        {
            hkUint32 linkIndex;
            unpackUid(edge.m_triangle->link(edge.m_index), m_triangle, linkIndex);
            m_index = ip1mod3(linkIndex);
        }
        VERTEX_MEMBER& start() const { return m_triangle->hkgpTriangulatorType_Vertex(m_index); }
        VERTEX_MEMBER& end() const { return m_triangle->hkgpTriangulatorType_Vertex(ip1mod3(m_index)); }
        bool isValid() const { return m_triangle != 0; }
        bool isNaked() const { return !link().isValid(); }
    protected:
        TRIANGLE* m_triangle;
        hkUint32 m_index;
    };
};

class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct TriangleBase { };
    struct VertexBase { };
    template<class T0> struct DefaultEdgeData
    {
        hkInplaceArray<unsigned __int64,2,T0> m_tags;
    };
    template<class T0, class T1> struct SparseEdgeDataPolicy
    {
        struct TriangleExtras { };
        void* m_edgeData;
        void* m_edgeDataAllocator;
    };
};

template<class T0, class T1, class T2, class T3, class T4, int V5, int V6, int V7, int V8> class hkgpTriangulatorType;

template<> class hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>,-1,4,15,0> : public hkgpTriangulatorBase
{
public:
    typedef hkInt32 tExtInt;
    enum { cfgOrientation = -1, cfgRoots = 4, cfgBits = 15, cfgRootShift = cfgBits - cfgRoots, cfgBoundary = (1 << cfgBits) - 1 };
    struct Edge;
    struct Triangle;
    struct hkgpTriangulatorType_Vertex;
    enum Status { STATUS_OK = 0, STATUS_OUT_OF_MEMORY = 1 };
    struct hkgpTriangulatorType_Vertex
    {
        void* m_next;
        void* m_prev;
        int m_x;
        int m_y;
        unsigned __int64 m_constraint : 1;
        unsigned __int64 m_marker : 1;
        unsigned __int64 m_data : 62;
        int compare(const hkgpTriangulatorType_Vertex& o) const
        {
            if (m_x < o.m_x) return -1;
            if (m_x > o.m_x) return 1;
            if (m_y < o.m_y) return -1;
            if (m_y > o.m_y) return 1;
            return 0;
        }
        static bool isOrdered(const hkgpTriangulatorType_Vertex* a, const hkgpTriangulatorType_Vertex* b)
        {
            const int c((*a).compare(*b));
            if (c < 0) return true;
            if (c > 0) return false;
            return true;
        }
    };
    struct TriBase : public hkgpTriangulatorBase::TriangleBase   // hkgpAbstractMesh.h:31 List::Item : public BASE
    {
        TriBase* m_next;
        TriBase* m_prev;
        hkgpTriangulatorType_Vertex* m_vertices[3];
        hkgpTopology::Uid m_links[3];
        hkgpTriangulatorType_Vertex*& hkgpTriangulatorType_Vertex(int i) { return m_vertices[i]; }
        hkgpTopology::Uid& link(int i) { return m_links[i]; }
    };
    struct Triangle : public TriBase, public hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::TriangleExtras
    {
        unsigned short m_constraints : 3;   // 0x42: MSVC gives the empty TriangleExtras base one byte at 0x40 because TriBase starts with the empty TriangleBase (PDB layout)
        unsigned short m_root : 1;
        unsigned short m_marker : 1;
        unsigned short m_region : 11;
        unsigned short m_sets;
        Triangle* next() const { return (Triangle*)m_next; }
    };
    struct Edge : public hkgpTopology::Edge<Edge, hkgpTriangulatorType_Vertex, Triangle, hkgpTriangulatorType_Vertex*>
    {
        typedef hkgpTopology::Edge<Edge, hkgpTriangulatorType_Vertex, Triangle, hkgpTriangulatorType_Vertex*> tBase;
        Edge() {}
        Edge(Triangle* t, unsigned i) : tBase(t, i) {}
        Edge(const hkgpTopology::Uid& id) : tBase(id) {}
        hkBool32 isConstrained() const   // hkgpTriangulator.h is not in the SDK drop; mask form from getAndClearConstraint (hkgpTriangulator.inl:32-39)
        {
            const Edge e(tBase::master());
            const hkUint32 m(1 << e.index()); const hkUint32 v(e.triangle()->m_constraints & m); return v;
        }
        __forceinline hkBool32 getAndClearConstraint() const   // HKGP_FORCE_INLINE: hkgpTriangulator.inl:32
        {
            const Edge e(tBase::master());
            const hkUint32 m(1 << e.index());
            const hkUint32 v(e.triangle()->m_constraints & m);
            e.triangle()->m_constraints &= ~v;
            return v;
        }
        __forceinline hkBool32 canFlip() const   // HKGP_FORCE_INLINE: hkgpTriangulator.inl:44
        {
            if (!tBase::isNaked() && !isConstrained())
            {
                const Edge lk = tBase::link();
                const Edge ep = tBase::prev();
                const Edge lp = lk.prev();
                return (orientation(ep.start(), tBase::start(), lp.start()) > 0) &&
                       (orientation(lp.start(), lk.start(), ep.start()) > 0);
            }
            return false;
        }
        __forceinline Edge flip() const   // HKGP_FORCE_INLINE: hkgpTriangulator.inl:58
        {
            const hkBool32 c0 = tBase::prev().getAndClearConstraint();
            const hkBool32 c1 = tBase::link().prev().getAndClearConstraint();
            Edge edge = tBase::flip();
            if (c0) edge.link().next().setConstrained();
            if (c1) edge.next().setConstrained();
            return edge;
        }
        void setConstrained() const   // hkgpTriangulator.h is not in the SDK drop
        {
            const Edge e(tBase::master());
            e.triangle()->m_constraints |= (hkUint16)(1 << e.index());
        }
    };
    struct Location
    {
        enum eType { IN_TRIANGLE, ON_EDGE, ON_VERTEX, NOT_FOUND, CYCLE };
        Location() {}
        Location(eType t, const Edge& e) : m_type(t), m_edge(e) {}
        hkEnum<eType,int> m_type;
        Edge m_edge;
    };
    struct TriList
    {
        void* m_allocator;
        Triangle* m_used;
        int m_numUsed;
        int m_uid;
        Triangle* getFirst() const { return m_used; }
        int getSize() const { return m_numUsed; }
    };
    struct VertList
    {
        void* m_allocator;
        void* m_used;
        int m_numUsed;
        int m_uid;
    };
    struct MeshStub
    {
        hkReferencedObject m_base;
        VertList m_vertices;
        TriList m_triangles;
    };

    static tExtInt orientation(hkInt32 ax, hkInt32 ay, hkInt32 bx, hkInt32 by, hkInt32 cx, hkInt32 cy)
    {
        tExtInt bbx = bx - ax;
        tExtInt bby = by - ay;
        tExtInt ccx = cx - ax;
        tExtInt ccy = cy - ay;
        return (tExtInt(cfgOrientation) * (bby * ccx - bbx * ccy));
    }
    static tExtInt orientation(const hkgpTriangulatorType_Vertex* a, const hkgpTriangulatorType_Vertex* b, hkInt32 x, hkInt32 y)
    {
        return orientation(a->m_x, a->m_y, b->m_x, b->m_y, x, y);
    }
    static tExtInt orientation(const Edge& e, hkInt32 x, hkInt32 y)
    {
        return orientation(e.start(), e.end(), x, y);
    }
    static tExtInt orientation(const hkgpTriangulatorType_Vertex* a, const hkgpTriangulatorType_Vertex* b, const hkgpTriangulatorType_Vertex* c)
    {
        return orientation(a->m_x, a->m_y, b->m_x, b->m_y, c->m_x, c->m_y);
    }
    // HKGP_FORCE_INLINE: hkgpTriangulator.inl:169
    __forceinline static hkBool32 notInCircle(hkInt32 ax, hkInt32 ay, hkInt32 bx, hkInt32 by, hkInt32 cx, hkInt32 cy, hkInt32 dx, hkInt32 dy)
    {
        ax -= dx; ay -= dy;
        bx -= dx; by -= dy;
        cx -= dx; cy -= dy;
        const hkInt64 d0 = (hkInt64)(ax * by - bx * ay);
        const hkInt64 d1 = (hkInt64)(bx * cy - cx * by);
        const hkInt64 d2 = (hkInt64)(cx * ay - ax * cy);
        const hkInt64 l0 = (hkInt64)(ax * ax + ay * ay);
        const hkInt64 l1 = (hkInt64)(bx * bx + by * by);
        const hkInt64 l2 = (hkInt64)(cx * cx + cy * cy);
        return (hkBool32)(((l0 * d1 + l1 * d2 + l2 * d0) * (hkInt64)cfgOrientation) >= 0);
    }
    // HKGP_FORCE_INLINE: hkgpTriangulator.inl:230
    __forceinline static hkBool32 isConform(const hkgpTriangulatorType_Vertex* a, const hkgpTriangulatorType_Vertex* b, const hkgpTriangulatorType_Vertex* c, const hkgpTriangulatorType_Vertex* p)
    {
        return notInCircle(a->m_x, a->m_y, b->m_x, b->m_y, c->m_x, c->m_y, p->m_x, p->m_y);
    }
    // HKGP_FORCE_INLINE: hkgpTriangulator.inl:335
    __forceinline static hkBool32 isConform(const Edge& edge)
    {
        return (edge.isNaked() || edge.isConstrained() || isConform(edge.apex(), edge.start(), edge.end(), edge.link().apex()));
    }
    static int rootIndex(int x, int y)
    {
        x >>= cfgRootShift;
        y >>= cfgRootShift;
        return ((y << cfgRoots) + x);
    }
    Triangle* getRoot(int x, int y) const
    {
        Triangle* root = m_roots[rootIndex(x, y)];
        if (!root) root = m_mesh.m_triangles.getFirst();
        return root;
    }

    void flushConform();
    inline Location locateVertex(const Edge& rootArg, int x, int y) const;
    Location locateVertex(int x, int y) const;
    Edge locateExistingVertex(const Edge& rootArg, const hkgpTriangulatorType_Vertex* v) const;
    Edge locateExistingEdge(const Edge& rootArg, const hkgpTriangulatorType_Vertex* v0, const hkgpTriangulatorType_Vertex* v1) const;

    MeshStub m_mesh;
    hkInplaceArray<Edge,64,hkContainerHeapAllocator> m_stack;
    hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator> m_edgeDataPolicy;
    Triangle* m_roots[256];
    int m_margin;
    hkEnum<Status,unsigned char> m_status;
    hkMatrix4f m_localToWorld;
    hkMatrix4f m_worldToLocal;
};
typedef hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>,-1,4,15,0> hkgpTri;
typedef char hkl_size[sizeof(hkgpTri) == 3328 ? 1 : -1];
typedef char hkl_off_stack[offsetof(hkgpTri, m_stack) == 80 ? 1 : -1];
typedef char hkl_off_roots[offsetof(hkgpTri, m_roots) == 1136 ? 1 : -1];
typedef char hkl_off_status[offsetof(hkgpTri, m_status) == 3188 ? 1 : -1];
typedef char hkl_size_loc[sizeof(hkgpTri::Location) == 24 ? 1 : -1];

extern "C" int hkError_messageWarning(int id, char const * description, char const * file, int line);   // hkError::messageAssert (bound by address)

// src: Havok 2014 SDK Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl:2206-2250 (flushConform), with isConform(Edge) :335-338, Edge::canFlip :45-56, Edge::flip :59-68, hkgpTopology::flip hkgpTopology.inl:74-85 inlined
void hkgpTri::flushConform()
{
    int stackSize = m_stack.getSize();
    unsigned maxPasses = 1 + m_mesh.m_triangles.getSize() * 3;
    do
    {
        hkBool32 lastEdgeIsConform = isConform(m_stack.back());
        if (!lastEdgeIsConform)
        {
            Edge edge = m_stack.back();
            m_stack.popBack();
            stackSize--;

            if (edge.canFlip())
            {
                edge = edge.flip();

                hkResult expandRes = m_stack.reserve(m_stack.getSize() + 2);
                if (expandRes == HK_FAILURE)
                {
                    m_status = STATUS_OUT_OF_MEMORY;
                    return;
                }

                Edge* stackEnd = m_stack.expandByUnchecked(2);
                stackSize += 2;

                stackEnd[0].setNext(edge);
                stackEnd[1].setNextCw(edge);
            }
        }
        else
        {
            m_stack.popBack();
            stackSize--;
        }
    } while (stackSize > 0 && (--maxPasses) > 0);
    if (maxPasses == 0)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Infinite cycle detected during triangulation";
        hkError_messageWarning(0x0D26E67E, assertBuf, "Y:\\NightlyJobs\\06-23-Mon-05\\Source\\Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl", 2284);   // HK_WARN_ALWAYS; the HK_ASSERT at :2244 is compiled out
    }
}