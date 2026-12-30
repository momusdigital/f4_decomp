// src: Havok 2013.2, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl:1385-1501 (insertEdge),
//      hkgpTriangulator.inl:32-72, 117-166, 220-226, 360-364, 402-406, 419-426, 849-874, 886-986, 2368-2381;
//      hkGeometryProcessing.h:118-188; hkGeometryProcessing.inl:45-62, 107-122;
//      Topology/hkgpTopology.h:28-216; Topology/hkgpTopology.inl:5-85; AbstractMesh/hkgpAbstractMesh.h:27-113.
//      hkgpTriangulator.h is absent from the SDK drops; missing type layouts cited from PC_PDB_2019.
//      Nested Vertex is named hkgpTriangulatorType_Vertex to avoid colliding with hkPlanarPrelude.h's struct Vertex;
//      same-unit header template members referencing it use f4check's FUN_<addr> helper convention.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#include "hkPlanarPrelude.h"

// src: Havok 2013.2, Common/Internal/GeometryProcessing/hkGeometryProcessing.h:118-188, .inl:45-62, 107-122
struct hkGeometryProcessing
{
    template <typename VALUE, typename ALLOCATOR = hkContainerHeapAllocator>
    class HashTable
    {
    public:
        __forceinline hkArray<VALUE, ALLOCATOR>& lookupBucket(int hash) { return (m_buckets[((unsigned)hash) % m_buckets.getSize()]); }
        __forceinline VALUE* find(int hash, const VALUE& value)
        {
            hkArray<VALUE, ALLOCATOR>& values = lookupBucket(hash);
            const int index = values.indexOf(value);
            if (index == -1) return (0);
            else return (&values[index]);
        }
        __forceinline VALUE* insert(int hash, const VALUE& value)
        {
            ++m_numItems;
            hkArray<VALUE, ALLOCATOR>& values = lookupBucket(hash);
            values.expandOne() = value;
            return (&values[values.getSize() - 1]);
        }
        __forceinline VALUE* find(const VALUE& value) { return (find((int)value.getHash(), value)); }
        __forceinline VALUE* insert(const VALUE& value) { return (insert((int)value.getHash(), value)); }
        hkArray<hkArray<VALUE, ALLOCATOR>, ALLOCATOR> m_buckets;
        int m_numItems;
    };
    template <typename T, const int N, typename ALLOCATOR = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Item
        {
            __declspec(align(4)) hkUint8 m_data[sizeof(T)];
            __declspec(align(16)) void* m_pool;
        };
        struct Pool
        {
            Item m_items[N];
            Item* m_free;
            Pool* m_links[2];
            int m_used;
        };
        __forceinline T* allocate() { return (new (reinterpret_cast<hkPlacementNewArg*>(allocateItem())) T()); }
    private:
        inline Item* allocateItem()
        {
            Pool* pool = (m_firstPool && m_firstPool->m_free) ? m_firstPool : allocateNewPool();
            if (pool)
            {
                Item* item = pool->m_free;
                pool->m_free = *(Item**)item;
                item->m_pool = pool;
                ++pool->m_used;
                return (item);
            }
            else return 0;
        }
        inline Pool* allocateNewPool();
        Pool* m_firstPool;
    };
};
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
        __forceinline void prevInPlace() { m_index = ip2mod3(m_index); }   // hkgpTopology.h:101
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

// src: PC_PDB_2019 (hkgpTriangulatorBase, DefaultEdgeData, SparseEdgeDataPolicy; hkgpTriangulator.h absent from SDK)
class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct TriangleBase { };
    struct VertexBase { };
    template<class T0> struct DefaultEdgeData
    {
        hkInplaceArray<unsigned __int64,2,T0> m_tags;
        // hkgpTriangulator.h (absent from SDK); inlined into 0x14195e4a0 (matches 642/642 B)
        __forceinline void appendOrReplace(const DefaultEdgeData& o) { for (int i = 0; i < o.m_tags.getSize(); ++i) if (m_tags.indexOf(o.m_tags[i]) == -1) m_tags.pushBack(o.m_tags[i]); }
    };
    template<class T0, class T1> struct SparseEdgeDataPolicy
    {
        struct TriangleExtras { };
        template <typename E> __forceinline E flipEdge(const E& edge) { return edge.flip(); }
        struct EdgeDataBox
        {
            void* m_vertices[2];
            hkUint64 m_hash;
            T0* m_data;
            EdgeDataBox() { m_data = 0; m_vertices[0] = m_vertices[1] = 0; }
            template <typename E> EdgeDataBox(E edge)
            {
                m_vertices[0] = edge.start();
                m_vertices[1] = edge.end();
                m_hash = computeHash(edge.start(), edge.end());
                m_data = 0;
            }
            template <typename V> __forceinline static hkUint64 computeHash(const V* a, const V* b)
            {
                return (hkUint64)(((hkInt64)((a->m_x << 15) + a->m_y) * 0x3442a5) ^ ((hkInt64)((b->m_x << 15) + b->m_y) * 0x1958e9));
            }
            __forceinline hkUint64 getHash() const { return m_hash; }
            bool operator==(const EdgeDataBox& o) const { return m_vertices[0] == o.m_vertices[0] && m_vertices[1] == o.m_vertices[1]; }
        };
        typedef hkGeometryProcessing::HashTable<EdgeDataBox, T1> EdgeDataHashTable;
        void createEdgeDataHashTable();
        // src: Havok 2013.2, hkgpTriangulator.inl:2368-2381 (0x14195e4a0, 642 B exact, header template, 5b)
        template <typename EDGE> inline void setEdgeData(const EDGE& edge, const T0& data)
        {
            if (!m_edgeData) createEdgeDataHashTable();
            EdgeDataBox box(edge);
            EdgeDataBox* edgeData = m_edgeData->find(box);
            if (!edgeData)
            {
                edgeData = m_edgeData->insert(box);
                edgeData->m_data = m_edgeDataAllocator.allocate();
            }
            edgeData->m_data->appendOrReplace(data);
        }
        EdgeDataHashTable* m_edgeData;
        hkGeometryProcessing::PoolAllocator<T0, 32, T1> m_edgeDataAllocator;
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
        __forceinline bool isBoundary() const { return (m_x == 0) || (m_x == cfgBoundary) || (m_y == 0) || (m_y == cfgBoundary); }
        int compare(const hkgpTriangulatorType_Vertex& o) const
        {
            if (m_x < o.m_x) return -1;
            if (m_x > o.m_x) return 1;
            if (m_y < o.m_y) return -1;
            if (m_y > o.m_y) return 1;
            return 0;
        }
        __forceinline bool isEqual(int x, int y) const { return m_x == x && m_y == y; }   // hkgpTriangulator.h, not in the SDK drop
        __forceinline static bool isOrdered(const hkgpTriangulatorType_Vertex* a, const hkgpTriangulatorType_Vertex* b)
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
        __forceinline void setVertices(hkgpTriangulatorType_Vertex* const& a, hkgpTriangulatorType_Vertex* const& b, hkgpTriangulatorType_Vertex* const& c) { m_vertices[0] = a; m_vertices[1] = b; m_vertices[2] = c; }   // hkgpAbstractMesh.h:99
        __forceinline hkgpTriangulatorType_Vertex* vertex(int i) const { return m_vertices[i]; }
        __forceinline hkgpTriangulatorType_Vertex*& vertex(int i) { return m_vertices[i]; }
        __forceinline hkgpTopology::Uid link(int i) const { return m_links[i]; }
        __forceinline hkgpTopology::Uid& link(int i) { return m_links[i]; }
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
        __forceinline void turnCwInPlace() { tBase::prevInPlace(); tBase::linkInPlace(); }   // turnCw() = prev().link(), hkgpTopology.h:116 (the InPlace form is in hkgpTriangulator.h, not in the SDK drop)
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
        enum eType { SUCCESS = 0, ALREADY_PRESENT = 1, ON_CONSTRAINED_EDGE = 2, CROSSING_CONSTRAINED_EDGE = 3, CROSSING_CONSTRAINED_VERTEX = 4, CANNOT_LOCATE_ORIGIN = 6, CANNOT_LOCATE_DESTINATION = 7, INVALID_ORIENTATION = 8, EDGE_IS_VERTEX = 9, OUT_OF_MEMORY = 10, FAILED = 11 };   // values from the game's stores
        Insertion() {}
        Insertion(eType t, const Edge& e) : m_type(t), m_edge(e) {}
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

    // HKGP_FORCE_INLINE: hkgpTriangulator.inl:419
    __forceinline void setRoot(Triangle* t)
    {
        const hkgpTriangulatorType_Vertex* const* v = &t->vertex(0);
        const hkInt32 cx = (v[0]->m_x * 2 + v[1]->m_x + v[2]->m_x) >> 2;
        const hkInt32 cy = (v[0]->m_y * 2 + v[1]->m_y + v[2]->m_y) >> 2;
        m_roots[rootIndex(cx, cy)] = t;
        t->m_root = 1;
    }

    void flushConform();
    typedef hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> EdgeData;
    enum { cfgIsCW = cfgOrientation < 0 ? 1 : 0 };
    // HKGP_FORCE_INLINE: hkgpTriangulator.inl:117
    __forceinline static tExtInt orientation(const hkgpTriangulatorType_Vertex* a, hkInt32 bx, hkInt32 by, hkInt32 cx, hkInt32 cy)
    {
        return orientation(a->m_x, a->m_y, bx, by, cx, cy);
    }
    // HKGP_FORCE_INLINE: hkgpTriangulator.inl:142
    __forceinline static tExtInt orientation(const Edge& e, const hkgpTriangulatorType_Vertex* c)
    {
        return orientation(e, c->m_x, c->m_y);
    }
    // HKGP_FORCE_INLINE: hkgpTriangulator.inl:148
    __forceinline static hkBool32 checkOrientation(hkInt32 x0, hkInt32 y0, hkInt32 x1, hkInt32 y1);
    // HKGP_FORCE_INLINE: hkgpTriangulator.inl:220
    __forceinline static hkBool32 sameBoundary(const hkgpTriangulatorType_Vertex* v0, const hkgpTriangulatorType_Vertex* v1)
    {
        if (v0->m_x == v1->m_x)
            if ((v0->m_x == 0) || (v0->m_x == cfgBoundary)) return (true);
        if (v0->m_y == v1->m_y)
            if ((v0->m_y == 0) || (v0->m_y == cfgBoundary)) return (true);
        return (false);
    }
    // Q14: __forceinline (hkgpTriangulator.inl:402 writes inline; under /Ob1 MSVC leaves it out-of-line at 4572 vs 5505 B,
    //      whereas the game inlines it into insertEdge). SparseEdgeDataPolicy::flipEdge is in the missing hkgpTriangulator.h.
    __forceinline Edge flipEdge(const Edge& edge) { return m_edgeDataPolicy.flipEdge(edge); }
    // HKGP_FORCE_INLINE: hkgpTriangulator.inl:849
    __forceinline Edge conformEdge(const Edge& edge);
    __forceinline Location locateVertex(const Edge& rootArg, int x, int y) const;
    Location locateVertex(int x, int y) const;
    void setEdgeData(const Edge& edge, const EdgeData& data);
    inline Edge hkgpTriangulatorType_locateExistingVertex(const Edge& rootArg, const hkgpTriangulatorType_Vertex* v) const;
    inline Edge locateExistingEdge(const Edge& rootArg, const hkgpTriangulatorType_Vertex* v0, const hkgpTriangulatorType_Vertex* v1) const;
    Insertion insertEdge(int x0, int y0, int x1, int y1, bool conform, const EdgeData* data);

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
extern unsigned int hkgpTopology_Edge_local_static_guard_hkgpTriangulatorType;
extern hkgpTri::Edge hkgpTopology_Edge_e_hkgpTriangulatorType;

// Q14: hkgpTopology.h:79 `static const EDGE e(0, 0); return e;` bound to the game's hkgpTopology_Edge_local_static_guard_hkgpTriangulatorType/hkgpTopology_Edge_e_hkgpTriangulatorType
//      (absent from f4decomp_symbols.json; hkgpTriangulatorType_Vertex also changes the local-static mangling).
//      Direct Edge::Edge(0, 0) ctor call reproduces MSVC 2012's exact local-static initialization (and matches
//      verbatim `static const EDGE e(0, 0);` byte-for-byte with 0 diff on all 5,505 B).
__forceinline const hkgpTri::Edge& hkgpTri::Edge::null()
{
    if (!(hkgpTopology_Edge_local_static_guard_hkgpTriangulatorType & 1))
    {
        hkgpTopology_Edge_local_static_guard_hkgpTriangulatorType |= 1;
        hkgpTopology_Edge_e_hkgpTriangulatorType.Edge::Edge(0, 0);
    }
    return hkgpTopology_Edge_e_hkgpTriangulatorType;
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
    // Q14: HK_ERROR(0xB8C66B5F, ...) expanded with original hkgpTriangulator.inl:938 path so inline helper bodies match 0-byte.
    if (1) { char assertBuf[512]; hkErrStream ostr(assertBuf, sizeof(assertBuf)); ostr << "Cycle detected during point location"; if (hkError::messageError(0xB8C66B5F, assertBuf, "Y:\\NightlyJobs\\06-23-Mon-05\\Source\\Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl", 938)) { __debugbreak(); } } else;
    return Location(Location::CYCLE, Edge::null());
}
// src: Havok 2013.2, hkgpTriangulator.inl:962-971 (locateExistingVertex, 0x1419728f0, header template, 5b)
inline hkgpTri::Edge hkgpTri::hkgpTriangulatorType_locateExistingVertex(const Edge& rootArg, const hkgpTriVertex* v) const
{
    Edge root = rootArg;
    if (root.start() != v) root = locateVertex(root, v->m_x, v->m_y).m_edge;
    return root;
}

// src: Havok 2013.2, hkgpTriangulator.inl:974-986 (locateExistingEdge, 0x1419727c0, header template, 5b)
inline hkgpTri::Edge hkgpTri::locateExistingEdge(const Edge& rootArg, const hkgpTriVertex* v0, const hkgpTriVertex* v1) const
{
    Edge root = rootArg;
    root = hkgpTriangulatorType_locateExistingVertex(root, v0);
    if (root.end() != v1)
    {
        if (root.start()->isBoundary())
        {
            while (!root.isNaked()) root.turnCcwInPlace();
        }
        while (root.end() != v1) root.turnCwInPlace();
    }
    return root;
}

// src: Havok 2013.2, hkgpTriangulator.inl:943-946 (locateVertex(int,int), 0x141973130, header template, 5b)
inline hkgpTri::Location hkgpTri::locateVertex(int x, int y) const
{
    return locateVertex(Edge(getRoot(x, y), 0), x, y);
}

// src: Havok 2013.2, hkgpTriangulator.inl:360-364 (setEdgeData thunk, 12 B, header template, 5b)
// @f4-second-body 0x141977540
void hkgpTri::setEdgeData(const Edge& edge, const EdgeData& data) { m_edgeDataPolicy.setEdgeData(edge, data); }

// hkMath::swap: hkMathFuncs.h:1239, already in the shared prelude

// hkgpTriangulator.inl:148-166
__forceinline hkBool32 hkgpTri::checkOrientation(hkInt32 x0, hkInt32 y0, hkInt32 x1, hkInt32 y1)
{
    if (cfgIsCW)
    {
        hkMath::swap(x0, x1);
        hkMath::swap(y0, y1);
    }
    if (x0 == x1)
    {
        if ((x0 == 0) && (y0 < y1)) return (false);
        else if ((x0 == cfgBoundary) && (y0 > y1)) return (false);
    }
    if (y0 == y1)
    {
        if ((y0 == 0) && (x0 > x1)) return (false);
        else if ((y0 == cfgBoundary) && (x0 < x1)) return (false);
    }
    return (true);
}

// hkgpTriangulator.inl:849-874
__forceinline hkgpTri::Edge hkgpTri::conformEdge(const Edge& edge)
{
    const hkgpTriVertex* v0 = edge.start();
    const hkgpTriVertex* v1 = edge.end();
    hkBool32 isNaked = edge.isNaked();

    const int expandSize = isNaked ? 2 : 4;
    hkResult expandRes = m_stack.reserve(m_stack.getSize() + expandSize);
    if (expandRes == HK_FAILURE)
    {
        m_status = STATUS_OUT_OF_MEMORY;
        return Edge::null();
    }

    Edge* stackEnd = m_stack.expandByUnchecked(expandSize);
    stackEnd[0].setNext(edge);
    stackEnd[1].setPrev(edge);

    if (!isNaked)
    {
        stackEnd[2].setNextCcw(edge);
        stackEnd[3].setNextCw(edge);
    }

    flushConform();
    return locateExistingEdge(edge, v0, v1);
}

// src: Havok 2013.2, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl:1385-1501 (insertEdge)
hkgpTri::Insertion hkgpTri::insertEdge(int x0, int y0, int x1, int y1, bool conform, const EdgeData* data)
{
    /* Zero length */
    if ((x0 == x1) && (y0 == y1)) return (Insertion(Insertion::EDGE_IS_VERTEX, Edge::null()));
    /* Locate origin */
    const Location l0 = locateVertex(x0, y0);
    if (l0.m_type != Location::ON_VERTEX) return (Insertion(Insertion::CANNOT_LOCATE_ORIGIN, Edge::null()));
    Edge edge = l0.m_edge;
    const hkgpTriVertex* v0 = edge.start();
    /* Focus */
    while (orientation(edge, x1, y1) < 0) edge.turnCcwInPlace();
    while (edge.isValid() && orientation(edge.prev(), x1, y1) <= 0) edge.turnCwInPlace();
    if (!edge.isValid()) return (Insertion(Insertion::INVALID_ORIENTATION, Edge::null()));
    Edge focal = edge.next();
    /* Already inserted */
    if (edge.end()->isEqual(x1, y1))
    {
        if (edge.isConstrained()) return (Insertion(Insertion::ALREADY_PRESENT, edge));
        edge.setConstrained();
        if (data) setEdgeData(edge, *data);
        if (conform)
        {
            edge = conformEdge(edge);
        }
        return (Insertion(Insertion::SUCCESS, edge));
    }
    /* Check orientation wrt. bounds */
    if (!checkOrientation(x0, y0, x1, y1)) return (Insertion(Insertion::INVALID_ORIENTATION, Edge::null()));
    /* Walk to destination */
    while (orientation(focal, x1, y1) < 0)
    {
        if (focal.isConstrained())
        {
            if (orientation(focal.start(), x0, y0, x1, y1) == 0) return (Insertion(Insertion::CROSSING_CONSTRAINED_VERTEX, focal));
            else if (orientation(focal.end(), x0, y0, x1, y1) == 0) return (Insertion(Insertion::CROSSING_CONSTRAINED_VERTEX, focal.next()));
            else return (Insertion(Insertion::CROSSING_CONSTRAINED_EDGE, focal));
        }
        focal = focal.link();
        const tExtInt o = orientation(v0, focal.apex(), x1, y1);
        if (o < 0)
        {
            focal = focal.next();
        }
        else if (o > 0)
        {
            focal = focal.prev();
        }
        else
        {
            if (!focal.apex()->isEqual(x1, y1)) return (Insertion(Insertion::CROSSING_CONSTRAINED_VERTEX, focal.prev()));
            focal = focal.prev();
        }
    }
    const hkgpTriVertex* v1 = focal.start();
    if (v0 == v1) return (Insertion(Insertion::EDGE_IS_VERTEX, Edge::null()));
    if (orientation(focal, x1, y1) != 0) return (Insertion(Insertion::CANNOT_LOCATE_DESTINATION, Edge::null()));
    if (!v1->isEqual(x1, y1)) { return (Insertion(Insertion::CANNOT_LOCATE_DESTINATION, focal)); }   // the HK_ASSERT2 is compiled out
    if (sameBoundary(v0, v1)) return (Insertion(Insertion::INVALID_ORIENTATION, focal));
    if (orientation(edge, v1) == 0) return (Insertion(Insertion::CROSSING_CONSTRAINED_VERTEX, edge.next()));
    if (orientation(edge, v1) < 0) return (Insertion(Insertion::CROSSING_CONSTRAINED_VERTEX, focal));
    /* Insert */
    int skippedA = 0;
    while (edge.end() != v1)
    {
        Edge root = edge;
        edge = edge.next();
        while (orientation(v0, v1, edge.end()) > 0) edge.turnCcwInPlace();
        if (orientation(root.start(), edge.start(), edge.end()) > 0)
        {
            const hkgpTriVertex* q = edge.end();
            int skippedB = 0;
            edge = root.next();
            while (edge.end() != q)
            {
                if (edge.canFlip())
                {
                    edge = flipEdge(edge);
                    if (skippedB)
                    {
                        edge = edge.nextCcw().link();
                        --skippedB;
                    }
                    else
                    {
                        edge = edge.nextCw();
                    }
                }
                else
                {
                    ++skippedB;
                    edge.turnCcwInPlace();
                }
            }
            edge = edge.prevCcw();
            if (skippedA)
            {
                while (orientation(v0, v1, edge.apex()) > 0) edge.turnCwInPlace();
                edge = edge.prev();
                --skippedA;
            }
        }
        else
        {
            ++skippedA;
        }
    }

    edge.setConstrained();
    if (data) setEdgeData(edge, *data);
    if (conform)
    {
        edge = conformEdge(edge);
    }
    setRoot(edge.triangle());
    return (Insertion(Insertion::SUCCESS, edge));
}
