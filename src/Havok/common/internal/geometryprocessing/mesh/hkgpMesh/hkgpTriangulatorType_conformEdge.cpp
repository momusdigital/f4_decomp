#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

union GlobalPair
{
    hkUlong value;
    struct
    {
        hkUint32 low;
        hkUint32 high;
    } parts;
};
struct NullStorage
{
    hkUlong m_triangle;
    GlobalPair m_index;
    hkUint32 m_guard;
};
extern NullStorage hkgpTopology_Edge_e_hkgpTriangulatorType;

class hkgpTopology
{
public:
    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;
        typedef hkUlong Uid;

        static __forceinline unsigned ip1mod3(unsigned i)
        {
            return (0x09 >> (i << 1)) & 3;
        }
        static __forceinline unsigned ip2mod3(unsigned i)
        {
            return (0x12 >> (i << 1)) & 3;
        }
        static __forceinline hkUlong uid2ulong(void* t, hkUint32 i)
        {
            return (*(const hkUlong*)&t) + (hkUlong)i;
        }
        template <typename T>
        static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
        {
            i = (hkUint32)(uid & 3);
            uid = hkClearBits(uid, 3);
            t = *(T**)&uid;
        }
        static __forceinline Uid nullUid() { return 0; }
        static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
        template <typename T>
        static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

        __forceinline static const EDGE& null()
        {
            hkUint32 guard = hkgpTopology_Edge_e_hkgpTriangulatorType.m_guard;
            if ((guard & 1) == 0)
            {
                hkgpTopology_Edge_e_hkgpTriangulatorType.m_index.parts.low = 0;
                hkgpTopology_Edge_e_hkgpTriangulatorType.m_guard = guard | 1;
                hkgpTopology_Edge_e_hkgpTriangulatorType.m_triangle = 0;
            }
            return *&hkgpTopology_Edge_e_hkgpTriangulatorType;
        }

        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        __forceinline TRIANGLE* triangle() const { return m_triangle; }
        __forceinline int index() const { return (int)m_index; }
        __forceinline Uid uid() const { return packUid(m_triangle, m_index); }

        __forceinline EDGE link() const { return EDGE(m_triangle->link((int)m_index)); }
        __forceinline bool isValid() const { return triangle() != 0; }
        __forceinline bool isNaked() const { return !link().isValid(); }

        __forceinline void setNext(const EDGE& edge)
        {
            m_triangle = edge.m_triangle;
            m_index = ip1mod3(edge.m_index);
        }
        __forceinline void setPrev(const EDGE& edge)
        {
            m_triangle = edge.m_triangle;
            m_index = ip2mod3(edge.m_index);
        }
        __forceinline void setNextCcw(const EDGE& edge)
        {
            hkUint32 linkIndex;
            unpackUid(edge.m_triangle->link((int)edge.m_index), m_triangle, linkIndex);
            m_index = ip1mod3(linkIndex);
        }
        __forceinline void setNextCw(const EDGE& edge)
        {
            hkUint32 linkIndex;
            unpackUid(edge.m_triangle->link((int)edge.m_index), m_triangle, linkIndex);
            m_index = ip2mod3(linkIndex);
        }

        __forceinline tMVertex& start() const { return m_triangle->vertex((int)m_index); }
        __forceinline tMVertex& end() const { return m_triangle->vertex((int)ip1mod3(m_index)); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    struct VertexList
    {
        void* m_firstPool;
        VERTEX* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };
    struct TriangleList
    {
        void* m_firstPool;
        TRIANGLE* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };
    VertexList m_vertices;
    TriangleList m_triangles;
};

class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase {};
    struct TriangleBase {};

    template <typename ALLOCATOR>
    struct DefaultEdgeData
    {
        hkInplaceArray<hkUlong, 2, ALLOCATOR> m_tags;
    };

    template <typename EDGEDATA>
    struct EdgeDataPolicy
    {
    };

    template <typename EDGEDATA, typename ALLOCATOR>
    struct SparseEdgeDataPolicy : public EdgeDataPolicy<EDGEDATA>
    {
        void* m_edgeData;
        void* m_edgeDataAllocator;
    };
};

template <typename ALLOCATOR, typename VERTEXBASE, typename TRIANGLEBASE, typename EDGEDATA, typename EDGEPOLICY, int ORIENTATION, int BITS, int GRIDBITS, int UNUSED>
struct hkgpTriangulatorType : hkgpTriangulatorBase
{
    enum Status
    {
        STATUS_OK,
        STATUS_OUT_OF_MEMORY
    };

    struct Vertex;
    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
        unsigned short m_constraints : 3;
        unsigned short m_root : 1;
        unsigned short m_marker : 1;
        unsigned short m_region : 11;
        unsigned short m_sets;

        __forceinline Vertex* vertex(int i) const { return m_vertices[i]; }
        __forceinline Vertex*& vertex(int i) { return m_vertices[i]; }
        __forceinline hkUlong link(int i) const { return m_links[i]; }
        __forceinline hkUlong& link(int i) { return m_links[i]; }
    };
    struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;
        __forceinline Edge() : tBase() {}
        __forceinline Edge(Triangle* t, unsigned i) : tBase(t, i) {}
        __forceinline Edge(hkUlong id) : tBase(id) {}
    };

    typedef Edge tEdge;
    typedef Vertex tVertex;
    typedef Triangle tTriangle;

    Edge conformEdge(const Edge& edge);
    void flushConform();
    Edge locateExistingEdge(const Edge& edge, const Vertex* v0, const Vertex* v1) const;

    hkgpAbstractMesh<Edge, Vertex, Triangle, ALLOCATOR> m_mesh;
    hkInplaceArray<Edge, 64, ALLOCATOR> m_stack;
    EDGEPOLICY m_edgeDataPolicy;
    Triangle* m_roots[256];
    int m_margin;
    hkEnum<Status, unsigned char> m_status;
    hkMatrix4f m_localToWorld;
    hkMatrix4f m_worldToLocal;
};

template <typename ALLOCATOR, typename VERTEXBASE, typename TRIANGLEBASE, typename EDGEDATA, typename EDGEPOLICY, int ORIENTATION, int BITS, int GRIDBITS, int UNUSED>
struct hkgpTriangulatorType<ALLOCATOR, VERTEXBASE, TRIANGLEBASE, EDGEDATA, EDGEPOLICY, ORIENTATION, BITS, GRIDBITS, UNUSED>::Vertex : VERTEXBASE
{
    Vertex* m_next;
    Vertex* m_prev;
    int m_x;
    int m_y;
    unsigned __int64 m_constraint : 1;
    unsigned __int64 m_marker : 1;
    unsigned __int64 m_data : 62;
};

// src: PC_PDB_2019 0x141967bf0
hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Edge hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::conformEdge(hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Edge const& edge)
{
    const Vertex* v0 = edge.start();
    const Vertex* v1 = edge.end();
    hkBool32 isNaked = edge.isNaked();

    const int expandSize = isNaked ? 2 : 4;
    hkResult expandRes = m_stack.reserve(m_stack.getSize() + expandSize);
    if (expandRes == HK_FAILURE)
    {
        m_status = STATUS_OUT_OF_MEMORY;
        hkUint32 globalFlags = hkgpTopology_Edge_e_hkgpTriangulatorType.m_guard;
        if ((globalFlags & 1) == 0)
        {
            hkgpTopology_Edge_e_hkgpTriangulatorType.m_index.parts.low = 0;
            hkgpTopology_Edge_e_hkgpTriangulatorType.m_guard = globalFlags | 1;
            hkgpTopology_Edge_e_hkgpTriangulatorType.m_triangle = 0;
        }
        return *reinterpret_cast<const Edge*>(&hkgpTopology_Edge_e_hkgpTriangulatorType);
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
