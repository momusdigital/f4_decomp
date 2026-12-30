// src: Havok 2013.2, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl:1124-1296 (insertVertex),
//      hkgpTriangulator.inl:32-72, 410-473, 886-940, 962-971;
//      Topology/hkgpTopology.h:28-216; Topology/hkgpTopology.inl:5-85; AbstractMesh/hkgpAbstractMesh.h:27-113.
//      hkgpTriangulator.h is absent from the SDK drops; missing type layouts cited from PC_PDB_2019.
//      Nested Vertex is named hkgpTriangulatorType_Vertex to avoid colliding with hkPlanarPrelude.h's struct Vertex;
//      same-unit header template locateExistingVertex uses f4check's FUN_<addr> helper convention.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#include "hkPlanarPrelude.h"

// src: Havok 2013.2, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h:18-216
class hkgpTopology
{
public:
    typedef unsigned __int64 Uid;
    __forceinline static hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    __forceinline static void ulong2uid(hkUlong uid, T*& t, hkUint32& i) { i = (hkUint32)(uid & 3); uid = hkClearBits(uid, 3); t = *(T**)&uid; }
    __forceinline static Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
    template <typename T>
    __forceinline static void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename hkgpTriangulatorType_Vertex, typename TRIANGLE, typename VERTEX_MEMBER>
    struct Edge
    {
    protected:
        __forceinline static unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        __forceinline static unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }
    public:
        __forceinline static const EDGE& null() { static const EDGE e(0, 0); return e; }
        __forceinline Edge() {}
        __forceinline Edge(TRIANGLE* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }
        __forceinline EDGE link() const { return EDGE(m_triangle->link(m_index)); }
        __forceinline void setNext(const EDGE& edge) { m_triangle = edge.m_triangle; m_index = ip1mod3(edge.m_index); }
        __forceinline void setPrev(const EDGE& edge) { m_triangle = edge.m_triangle; m_index = ip2mod3(edge.m_index); }
        __forceinline void nextInPlace() { m_index = ip1mod3(m_index); }
        __forceinline EDGE next() const { return EDGE(m_triangle, ip1mod3(m_index)); }
        __forceinline EDGE prev() const { return EDGE(m_triangle, ip2mod3(m_index)); }
        __forceinline VERTEX_MEMBER& apex() const { return m_triangle->vertex(ip2mod3(m_index)); }
        __forceinline Uid uid() const { return packUid(m_triangle, m_index); }
        __forceinline int index() const { return (int)m_index; }
        __forceinline TRIANGLE* triangle() const { return m_triangle; }
        __forceinline bool isMaster() const { return (hkgpTriangulatorType_Vertex::isOrdered(start(), end()) || isNaked()); }
        __forceinline EDGE master() const { if (isMaster()) return EDGE(m_triangle, m_index); else return link(); }
        __forceinline void bind(const Edge& edge) const
        {
            m_triangle->link(m_index) = edge.uid();
            if (edge.isValid()) edge.m_triangle->link(edge.m_index) = uid();
        }
        __forceinline EDGE flip() const   // HKGP_FORCE_INLINE: hkgpTopology.inl:74 (= HK_FORCE_INLINE, hkGeometryProcessing.h:25-31)
        {
            const Edge lk = link();
            const Edge ep = prev();
            const Edge lp = lk.prev();
            start() = lp.start();
            lk.start() = ep.start();
            lk.bind(ep.link());
            bind(lp.link());
            ep.bind(lp);
            return prev();
        }
        __forceinline void linkInPlace() { unpackUid(m_triangle->link(m_index), m_triangle, m_index); }
        __forceinline void setNextCw(const EDGE& edge)
        {
            hkUint32 linkIndex;
            unpackUid(edge.m_triangle->link(edge.m_index), m_triangle, linkIndex);
            m_index = ip2mod3(linkIndex);
        }
        __forceinline void setNextCcw(const EDGE& edge)
        {
            hkUint32 linkIndex;
            unpackUid(edge.m_triangle->link(edge.m_index), m_triangle, linkIndex);
            m_index = ip1mod3(linkIndex);
        }
        __forceinline VERTEX_MEMBER& start() const { return m_triangle->vertex(m_index); }
        __forceinline VERTEX_MEMBER& end() const { return m_triangle->vertex(ip1mod3(m_index)); }
        __forceinline bool isValid() const { return triangle() != 0; }
        __forceinline bool isNaked() const { return !link().isValid(); }
        __forceinline EDGE nextCw() const { return link().prev(); }
        __forceinline EDGE nextCcw() const { return link().next(); }
        __forceinline EDGE prevCw() const { return prev().link(); }
        __forceinline EDGE prevCcw() const { return next().link(); }
        __forceinline bool isBound() const { return !isNaked(); }
    protected:
        TRIANGLE* m_triangle;
        hkUint32 m_index;
    };
};

// src: PC_PDB_2019 (hkgpTriangulatorBase, DefaultEdgeData, EdgeDataPolicy, SparseEdgeDataPolicy; hkgpTriangulator.h absent from SDK)
class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct TriangleBase { };
    struct VertexBase { };
    template<class T0> struct DefaultEdgeData
    {
        hkInplaceArray<unsigned __int64,2,T0> m_tags;
    };
    template<class T0> struct EdgeDataPolicy
    {
        struct EdgeDataValue
        {
            EdgeDataValue() : m_hasData(false) {}
            bool m_hasData;
            T0 m_data;
        };
        struct EdgeDataState
        {
            EdgeDataValue m_values[2];
        };
        template <typename TRIANGULATOR, typename EDGE> void backupBothEdgeData(TRIANGULATOR& triangulator, EDGE edge, EdgeDataState& state);
        template <typename TRIANGULATOR, typename EDGE> void restoreBothEdgeData(TRIANGULATOR& triangulator, EDGE edge, const EdgeDataState& state);
    };
    template<class T0, class T1> struct SparseEdgeDataPolicy : public EdgeDataPolicy<T0>
    {
        struct TriangleExtras { };
        template <typename E, typename T> __forceinline void propagateDataOnSplitTriangle(const E&, T*, T*) {}
        template <typename E, typename T> __forceinline void propagateDataOnSplitBoundEdge(const E&, const E&, T*, T*) {}
        template <typename E, typename T> __forceinline void propagateDataOnSplitNakedEdge(const E&, T*) {}
        void* m_edgeData;
        void* m_edgeDataAllocator;
    };
};

template<class T0, class T1, class T2, class T3, class T4, int V5, int V6, int V7, int V8> class hkgpTriangulatorType;

// src: PC_PDB_2019 (hkgpTriangulatorType layout, 3328 B)
template<> class hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>,-1,4,15,0> : public hkgpTriangulatorBase
{
public:
    typedef hkInt32 tExtInt;
    enum { cfgOrientation = -1, cfgRoots = 4, cfgBits = 15, cfgRootShift = cfgBits - cfgRoots, cfgBoundary = (1 << cfgBits) - 1 };
    struct Edge;
    struct Triangle;
    struct hkgpTriangulatorType_Vertex;
    enum Status { STATUS_OK = 0, STATUS_OUT_OF_MEMORY = 1 };
    struct VertItem : public hkgpTriangulatorBase::VertexBase
    {
        hkgpTriangulatorType_Vertex* m_next;
        hkgpTriangulatorType_Vertex* m_prev;
        VertItem() : hkgpTriangulatorBase::VertexBase() {}
        __forceinline hkgpTriangulatorType_Vertex* next() const { return m_next; }
        __forceinline hkgpTriangulatorType_Vertex* prev() const { return m_prev; }
    };
    struct hkgpTriangulatorType_Vertex : public VertItem
    {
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
    struct TriItem : public hkgpTriangulatorBase::TriangleBase
    {
        Triangle* m_next;
        Triangle* m_prev;
        TriItem() : hkgpTriangulatorBase::TriangleBase() {}
        __forceinline Triangle* next() const { return m_next; }
        __forceinline Triangle* prev() const { return m_prev; }
    };
    struct TriBase : public TriItem
    {
        hkgpTriangulatorType_Vertex* m_vertices[3];
        hkgpTopology::Uid m_links[3];
        void setVertices(hkgpTriangulatorType_Vertex* const& a, hkgpTriangulatorType_Vertex* const& b, hkgpTriangulatorType_Vertex* const& c) { m_vertices[0] = a; m_vertices[1] = b; m_vertices[2] = c; }   // hkgpAbstractMesh.h:99
        hkgpTriangulatorType_Vertex*& vertex(int i) { return m_vertices[i]; }
        hkgpTopology::Uid& link(int i) { return m_links[i]; }
    };
    struct Triangle : public TriBase, public hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>::TriangleExtras
    {
        unsigned short m_constraints : 3;   // 0x42: MSVC gives the empty TriangleExtras base one byte at 0x40 because TriBase starts with the empty TriangleBase (PDB layout)
        unsigned short m_root : 1;
        unsigned short m_marker : 1;
        unsigned short m_region : 11;
        unsigned short m_sets;
    };
    struct Edge : public hkgpTopology::Edge<Edge, hkgpTriangulatorType_Vertex, Triangle, hkgpTriangulatorType_Vertex*>
    {
        typedef hkgpTopology::Edge<Edge, hkgpTriangulatorType_Vertex, Triangle, hkgpTriangulatorType_Vertex*> tBase;
        __forceinline Edge() {}
        __forceinline Edge(Triangle* t, unsigned i) : tBase(t, i) {}
        __forceinline Edge(const hkgpTopology::Uid& id) : tBase(id) {}
        __forceinline static const Edge& null();   // HKGP_FORCE_INLINE: hkgpTopology.h:79 (function-local static, defined below against the game's data)
        __forceinline void turnCcwInPlace() { tBase::linkInPlace(); tBase::nextInPlace(); }
        __forceinline hkBool32 isConstrained() const { const Edge e(tBase::master()); return e.triangle()->m_constraints & (1 << e.index()); }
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
        __forceinline void setConstrained() const { const Edge e(tBase::master()); e.triangle()->m_constraints |= (1 << e.index()); }
    };
    struct Location
    {
        enum eType { IN_TRIANGLE, ON_EDGE, ON_VERTEX, NOT_FOUND, CYCLE };
        Location() {}
        Location(eType t, const Edge& e) : m_type(t), m_edge(e) {}
        hkEnum<eType,int> m_type;
        Edge m_edge;
    };
    struct Insertion
    {
        enum eType { SUCCESS = 0, ALREADY_PRESENT = 1, ON_CONSTRAINED_EDGE = 2, OUT_OF_MEMORY = 10, FAILED = 11 };   // values from the game's stores
        Insertion() {}
        Insertion(eType t, const Edge& e) : m_type(t), m_edge(e) {}
        hkEnum<eType,int> m_type;
        Edge m_edge;
    };
    typedef hkgpTriangulatorBase::EdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> >::EdgeDataState EdgeDataState;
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

    __forceinline static tExtInt orientation(hkInt32 ax, hkInt32 ay, hkInt32 bx, hkInt32 by, hkInt32 cx, hkInt32 cy)
    {
        tExtInt bbx = bx - ax;
        tExtInt bby = by - ay;
        tExtInt ccx = cx - ax;
        tExtInt ccy = cy - ay;
        return (tExtInt(cfgOrientation) * (bby * ccx - bbx * ccy));
    }
    __forceinline static tExtInt orientation(const hkgpTriangulatorType_Vertex* a, const hkgpTriangulatorType_Vertex* b, hkInt32 x, hkInt32 y)
    {
        return orientation(a->m_x, a->m_y, b->m_x, b->m_y, x, y);
    }
    __forceinline static tExtInt orientation(const Edge& e, hkInt32 x, hkInt32 y)
    {
        return orientation(e.start(), e.end(), x, y);
    }
    __forceinline static tExtInt orientation(const hkgpTriangulatorType_Vertex* a, const hkgpTriangulatorType_Vertex* b, const hkgpTriangulatorType_Vertex* c)
    {
        return orientation(a->m_x, a->m_y, b->m_x, b->m_y, c->m_x, c->m_y);
    }
    __forceinline static int rootIndex(int x, int y)
    {
        x >>= cfgRootShift;
        y >>= cfgRootShift;
        return ((y << cfgRoots) + x);
    }
    __forceinline Triangle* getRoot(int x, int y) const
    {
        Triangle* root = m_roots[rootIndex(x, y)];
        if (!root) root = m_mesh.m_triangles.getFirst();
        return root;
    }

    // HKGP_FORCE_INLINE: hkgpTriangulator.inl:410
    __forceinline static void copyDataset(const Triangle* from, Triangle* to)
    {
        to->m_marker = from->m_marker;
        to->m_region = from->m_region;
        to->m_sets = from->m_sets;
    }
    // HKGP_FORCE_INLINE: hkgpTriangulator.inl:419
    __forceinline void setRoot(Triangle* t)
    {
        const hkgpTriangulatorType_Vertex* const* v = &t->vertex(0);
        const hkInt32 cx = (v[0]->m_x * 2 + v[1]->m_x + v[2]->m_x) >> 2;
        const hkInt32 cy = (v[0]->m_y * 2 + v[1]->m_y + v[2]->m_y) >> 2;
        m_roots[rootIndex(cx, cy)] = t;
        t->m_root = 1;
    }
    // HKGP_FORCE_INLINE: hkgpTriangulator.inl:430
    __forceinline hkgpTriangulatorType_Vertex* newVertex(hkInt32 x, hkInt32 y, hkBool32 constraint);
    // HKGP_FORCE_INLINE: hkgpTriangulator.inl:452
    __forceinline Triangle* newTriangleNoRoot(hkgpTriangulatorType_Vertex* a, hkgpTriangulatorType_Vertex* b, hkgpTriangulatorType_Vertex* c);
    // HKGP_FORCE_INLINE: hkgpTriangulator.inl:468
    __forceinline Triangle* newTriangle(hkgpTriangulatorType_Vertex* a, hkgpTriangulatorType_Vertex* b, hkgpTriangulatorType_Vertex* c)
    {
        Triangle* t = newTriangleNoRoot(a, b, c);
        if (t) setRoot(t);
        return t;
    }

    void flushConform();
    __forceinline Location locateVertex(const Edge& rootArg, int x, int y) const;
    inline Edge locateExistingVertex(const Edge& rootArg, const hkgpTriangulatorType_Vertex* v) const;
    Insertion insertVertex(int x, int y, bool conform, const Location& location, bool edgeSplit);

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

typedef hkgpTri::hkgpTriangulatorType_Vertex hkgpTriVertex;
// Bound by address (their decorated names spell the nested Vertex type, which a private copy cannot define here):
extern "C" hkgpTriVertex* hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh_2(hkgpTri::VertList* list);        // hkgpAbstractMeshDefinitions::List<Vertex,...>::allocate (hkgpAbstractMesh.h:51)
extern "C" hkgpTri::Triangle* hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh(hkgpTri::TriList* list);    // hkgpAbstractMeshDefinitions::List<Triangle,...>::allocate (map name AcquireMeshTriangle)

extern unsigned int hkgpTopology_Edge_local_static_guard_hkgpTriangulatorType;
extern hkgpTri::Edge hkgpTopology_Edge_e_hkgpTriangulatorType;

// Q14: hkgpTopology.h:79 `static const EDGE e(0, 0); return e;` bound to the game's hkgpTopology_Edge_local_static_guard_hkgpTriangulatorType/hkgpTopology_Edge_e_hkgpTriangulatorType
//      (absent from f4decomp_symbols.json; hkgpTriangulatorType_Vertex also changes the local-static mangling).
//      Direct Edge::Edge(0, 0) ctor call reproduces MSVC 2012's exact local-static initialization (and matches
//      verbatim `static const EDGE e(0, 0);` byte-for-byte with 0 diff on all 5,058 B).
__forceinline const hkgpTri::Edge& hkgpTri::Edge::null()
{
    if (!(hkgpTopology_Edge_local_static_guard_hkgpTriangulatorType & 1))
    {
        hkgpTopology_Edge_local_static_guard_hkgpTriangulatorType |= 1;
        hkgpTopology_Edge_e_hkgpTriangulatorType.Edge::Edge(0, 0);
    }
    return hkgpTopology_Edge_e_hkgpTriangulatorType;
}

// hkgpTriangulator.inl:430-443
__forceinline hkgpTriVertex* hkgpTri::newVertex(hkInt32 x, hkInt32 y, hkBool32 constraint)
{
    hkgpTriVertex* v = hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh_2(&m_mesh.m_vertices);
    if (v)
    {
        v->m_x = x;
        v->m_y = y;
        v->m_constraint = constraint;
        v->m_marker = 0;
        v->m_data = 0;
        v->m_data = ~v->m_data;
    }
    return v;
}

// hkgpTriangulator.inl:452-465
__forceinline hkgpTri::Triangle* hkgpTri::newTriangleNoRoot(hkgpTriVertex* a, hkgpTriVertex* b, hkgpTriVertex* c)
{
    Triangle* t = hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh(&m_mesh.m_triangles);
    if (t)
    {
        t->setVertices(a, b, c);
        t->m_constraints = 0;
        t->m_root = 0;
        t->m_marker = 0;
        t->m_region = 0;
        t->m_sets = 0;
    }
    return t;
}

// src: Havok 2013.2, hkgpTriangulator.inl:886-940
__forceinline hkgpTri::Location hkgpTri::locateVertex(const Edge& rootArg, int x, int y) const
{
    Edge root = rootArg;
    bool useRootArg = true;
    for (Triangle* base = m_mesh.m_triangles.getFirst(); base; useRootArg = false)
    {
        tExtInt last = 0;
        if (!useRootArg) { root = Edge(base, 0); base = base->next(); }
        while ((last = orientation(root, x, y)) < 0) root.turnCcwInPlace();
        for (int n = m_mesh.m_triangles.getSize(); n > 0; --n)
        {
            Edge es[2]; es[0].setNext(root); es[1].setPrev(root);
            const tExtInt dir[] = { orientation(es[0], x, y), orientation(es[1], x, y) };
            const tExtInt moi = dir[0] < dir[1] ? 0 : 1;
            const tExtInt mov = dir[moi];
            const Edge& med = es[moi];
            if (mov < 0) { last = -mov; root = med.link(); }
            else
            {
                const hkUint32 type = (last == 0 ? 1 : 0) + (dir[0] == 0 ? 2 : 0) + (dir[1] == 0 ? 4 : 0);
                switch (type & 7)
                {
                case 0: return Location(Location::IN_TRIANGLE, root);
                case 1: return Location(Location::ON_EDGE, root);
                case 2: return Location(Location::ON_EDGE, es[0]);
                case 4: return Location(Location::ON_EDGE, es[1]);
                case 3: return Location(Location::ON_VERTEX, es[0]);
                case 6: return Location(Location::ON_VERTEX, es[1]);
                case 5: return Location(Location::ON_VERTEX, root);
                default: return Location(Location::NOT_FOUND, Edge::null());
                }
            }
        }
    }
    // Q14: HK_ERROR(0xB8C66B5F, ...) expanded with original hkgpTriangulator.inl:938 path so locateExistingVertex matches 0-byte.
    if (1) { char assertBuf[512]; hkErrStream ostr(assertBuf, sizeof(assertBuf)); ostr << "Cycle detected during point location"; if (hkError::messageError(0xB8C66B5F, assertBuf, "Y:\\NightlyJobs\\06-23-Mon-05\\Source\\Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl", 938)) { __debugbreak(); } } else;
    return Location(Location::CYCLE, Edge::null());
}
// src: Havok 2013.2, hkgpTriangulator.inl:962-971 (locateExistingVertex, 0x1419728f0, header template, 5b)
inline hkgpTri::Edge hkgpTri::locateExistingVertex(const Edge& rootArg, const hkgpTriVertex* v) const
{
    Edge root = rootArg;
    if (root.start() != v) root = locateVertex(root, v->m_x, v->m_y).m_edge;
    return root;
}

// src: Havok 2013.2, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl:1124-1296 (insertVertex).
hkgpTri::Insertion hkgpTri::insertVertex(int x, int y, bool conform, const Location& location, bool edgeSplit)
{
    Edge edge(location.m_edge);
    switch (location.m_type)
    {
    case Location::IN_TRIANGLE:
        {
            hkgpTriVertex* k = newVertex(x, y, true);
            if (!k) return Insertion(Insertion::OUT_OF_MEMORY, Edge::null());

            const hkBool32 c1 = edge.next().getAndClearConstraint();
            const hkBool32 c2 = edge.prev().getAndClearConstraint();

            Triangle* t0 = newTriangleNoRoot(edge.end(), edge.apex(), k);
            Triangle* t1 = newTriangleNoRoot(edge.apex(), edge.start(), k);
            if (!t0 || !t1) return Insertion(Insertion::OUT_OF_MEMORY, Edge::null());

            m_edgeDataPolicy.propagateDataOnSplitTriangle(edge, t0, t1);
            edge.apex() = k;
            copyDataset(edge.triangle(), t0);
            copyDataset(edge.triangle(), t1);
            Edge(t0, 0).bind(edge.prevCcw());
            Edge(t1, 0).bind(edge.prevCw());
            Edge(t0, 1).bind(Edge(t1, 2));
            Edge(t0, 2).bind(edge.next());
            Edge(t1, 1).bind(edge.prev());
            if (c1) Edge(t0, 0).setConstrained();
            if (c2) Edge(t1, 0).setConstrained();
            Edge e = Edge(t0, 2);
            const hkgpTriVertex* v = e.start();
            if (conform)
            {
                hkResult expandRes = m_stack.reserve(m_stack.getSize() + 3);
                if (expandRes == HK_FAILURE)
                {
                    m_status = STATUS_OUT_OF_MEMORY;
                    return Insertion(Insertion::OUT_OF_MEMORY, Edge::null());
                }

                Edge* stackEnd = m_stack.expandByUnchecked(3);
                stackEnd[0] = Edge(t0, 0);
                stackEnd[1] = Edge(t1, 0);
                stackEnd[2] = edge;
                flushConform();
                e = locateExistingVertex(e, v);
            }
            setRoot(e.triangle());
            return (Insertion(Insertion::SUCCESS, e));
        }
        break;
    case Location::ON_EDGE:
        if (edgeSplit || !edge.isConstrained())
        {
            hkgpTriVertex* k = newVertex(x, y, true);
            if (!k) return Insertion(Insertion::OUT_OF_MEMORY, Edge::null());

            const hkBool32 ce = edge.getAndClearConstraint();
            EdgeDataState eds; if (ce) m_edgeDataPolicy.backupBothEdgeData(*this, edge, eds);
            if (edge.isBound())
            {
                Edge link = edge.link();
                const hkBool32 c0 = edge.prev().getAndClearConstraint();
                const hkBool32 c1 = link.prev().getAndClearConstraint();

                Triangle* t0 = newTriangle(edge.apex(), edge.start(), k);
                Triangle* t1 = newTriangle(link.apex(), link.start(), k);
                if (!t0 || !t1) return Insertion(Insertion::OUT_OF_MEMORY, Edge::null());

                m_edgeDataPolicy.propagateDataOnSplitBoundEdge(edge, link, t0, t1);
                copyDataset(edge.triangle(), t0);
                copyDataset(link.triangle(), t1);
                edge.start() = link.start() = k;
                Edge(t0, 0).bind(edge.prevCw());
                Edge(t1, 0).bind(link.prevCw());
                Edge(t0, 1).bind(link);
                Edge(t1, 1).bind(edge);
                Edge(t0, 2).bind(edge.prev());
                Edge(t1, 2).bind(link.prev());
                if (c0) Edge(t0, 0).setConstrained();
                if (c1) Edge(t1, 0).setConstrained();
                if (edgeSplit && ce)
                {
                    Edge(t0, 1).setConstrained();
                    Edge(t1, 1).setConstrained();
                    m_edgeDataPolicy.restoreBothEdgeData(*this, Edge(t0, 1), eds);
                    m_edgeDataPolicy.restoreBothEdgeData(*this, Edge(t1, 1).link(), eds);
                }
                if (conform)
                {
                    hkResult expandRes = m_stack.reserve(m_stack.getSize() + 4);
                    if (expandRes == HK_FAILURE)
                    {
                        m_status = STATUS_OUT_OF_MEMORY;
                        return Insertion(Insertion::OUT_OF_MEMORY, Edge::null());
                    }

                    Edge* stackEnd = m_stack.expandByUnchecked(4);
                    stackEnd[0].setNext(edge);
                    stackEnd[1].setNext(link);
                    stackEnd[2] = Edge(t0, 0);
                    stackEnd[3] = Edge(t1, 0);
                }
            }
            else
            {
                const hkBool32 c0 = edge.prev().getAndClearConstraint();
                Triangle* t0 = newTriangle(edge.apex(), edge.start(), k);
                if (!t0) return Insertion(Insertion::OUT_OF_MEMORY, Edge::null());

                m_edgeDataPolicy.propagateDataOnSplitNakedEdge(edge, t0);
                copyDataset(edge.triangle(), t0);
                edge.start() = k;
                Edge(t0, 0).bind(edge.prevCw());
                Edge(t0, 1).bind(Edge::null());
                Edge(t0, 2).bind(edge.prev());
                if (c0) Edge(t0, 0).setConstrained();
                if (edgeSplit && ce)
                {
                    Edge(t0, 1).setConstrained();
                    Edge(t0, 2).link().next().setConstrained();
                    m_edgeDataPolicy.restoreBothEdgeData(*this, Edge(t0, 1), eds);
                    m_edgeDataPolicy.restoreBothEdgeData(*this, Edge(t0, 2).link(), eds);
                }
                if (conform)
                {
                    hkResult expandRes = m_stack.reserve(m_stack.getSize() + 2);
                    if (expandRes == HK_FAILURE)
                    {
                        m_status = STATUS_OUT_OF_MEMORY;
                        return Insertion(Insertion::OUT_OF_MEMORY, Edge::null());
                    }

                    Edge* stackEnd = m_stack.expandByUnchecked(2);
                    stackEnd[0].setNext(edge);
                    stackEnd[1] = Edge(t0, 0);
                }
            }
            if (conform)
            {
                const hkgpTriVertex* v = edge.start();
                flushConform();
                edge = locateExistingVertex(edge, v);
            }
            return (Insertion(Insertion::SUCCESS, edge));
        }
        else
        {
            return (Insertion(Insertion::ON_CONSTRAINED_EDGE, edge));
        }
        break;
    case Location::ON_VERTEX:
        if (!edge.start()->m_constraint)
        {
            edge.start()->m_constraint = true;
            return (Insertion(Insertion::SUCCESS, edge));
        }
        else
        {
            return (Insertion(Insertion::ALREADY_PRESENT, edge));
        }
        break;
    default:
        break;
    }
    return (Insertion(Insertion::FAILED, Edge::null()));
}
