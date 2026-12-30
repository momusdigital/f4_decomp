#include "f4_common.h"
#include <new.h>
#include "hkPlanarPrelude.h"

struct TriangulatorVertexLayout
{
    void* m_next;
    void* m_prev;
    int m_x;
    int m_y;
    unsigned __int64 m_bits;
};

extern const char str_Y_NightlyJobs_06_23_Mon_05_Source_Common_3[];
extern const char str_Cycle_detected_during_point_location[];
extern unsigned __int64 hkgpTopology_Edge_e_hkgpTriangulatorType;
extern volatile unsigned hkgpTopology_Edge_local_static_guard_hkgpTriangulatorType;

class hkgpTopology
{
public:
    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

        static unsigned ip1mod3(unsigned i)
        {
            return (0x09 >> (i << 1)) & 3;
        }
        static unsigned ip2mod3(unsigned i)
        {
            return (0x12 >> (i << 1)) & 3;
        }
        static const EDGE& null()
        {
            unsigned guard = hkgpTopology_Edge_local_static_guard_hkgpTriangulatorType;
            if ((guard & 1) == 0)
            {
                guard |= 1;
                new ((void*)&hkgpTopology_Edge_e_hkgpTriangulatorType) EDGE(0, 0);
                hkgpTopology_Edge_local_static_guard_hkgpTriangulatorType = guard;
            }
            return *(const EDGE*)&hkgpTopology_Edge_e_hkgpTriangulatorType;
        }

        Edge()
        {
        }
        Edge(tTriangle* triangle, unsigned index) : m_triangle(triangle), m_index(index)
        {
        }
        Edge(const hkUlong& id)
        {
            hkUlong uid = id;
            m_index = static_cast<unsigned>(uid & 3);
            uid &= ~3;
            m_triangle = *reinterpret_cast<tTriangle**>(&uid);
        }

        EDGE next() const
        {
            return EDGE(m_triangle, ip1mod3(m_index));
        }
        void setNext(const EDGE& edge)
        {
            m_triangle = edge.m_triangle;
            m_index = ip1mod3(edge.m_index);
        }
        EDGE prev() const
        {
            return EDGE(m_triangle, ip2mod3(m_index));
        }
        void setPrev(const EDGE& edge)
        {
            m_triangle = edge.m_triangle;
            m_index = ip2mod3(edge.m_index);
        }
        void nextInPlace()
        {
            m_index = ip1mod3(m_index);
        }
        void linkInPlace()
        {
            hkUlong uid = m_triangle->link(m_index);
            m_index = static_cast<unsigned>(uid & 3);
            uid &= ~3;
            m_triangle = *reinterpret_cast<tTriangle**>(&uid);
        }
        EDGE link() const
        {
            return EDGE(m_triangle->link(m_index));
        }
        EDGE turnCcw() const
        {
            return link().next();
        }
        void turnCcwInPlace()
        {
            linkInPlace();
            nextInPlace();
        }
        tTriangle* triangle() const
        {
            return m_triangle;
        }
        unsigned index() const
        {
            return m_index;
        }
        tMVertex& start() const
        {
            return m_triangle->vertex(m_index);
        }
        tMVertex& end() const
        {
            return m_triangle->vertex(ip1mod3(m_index));
        }

    protected:
        tTriangle* m_triangle;
        unsigned m_index;
    };
};

struct hkGeometryProcessing
{
    template <typename T, int PoolSize, typename Allocator>
    struct PoolAllocator
    {
        struct Pool;
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    template <typename T, typename Allocator>
    struct List
    {
        struct Item
        {
            T* m_next;
            T* m_prev;
            T* next() const
            {
                return m_next;
            }
        };
        Allocator m_allocator;
        T* m_used;
        int m_numUsed;
        unsigned m_uid;
        T* getFirst() const
        {
            return m_used;
        }
        int getSize() const
        {
            return m_numUsed;
        }
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename Allocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    hkgpAbstractMeshDefinitions::List<VERTEX, hkGeometryProcessing::PoolAllocator<VERTEX, 32, Allocator> > m_vertices;
    hkgpAbstractMeshDefinitions::List<TRIANGLE, hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, Allocator> > m_triangles;
};

class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase;
    struct TriangleBase;
    template <typename Allocator>
    struct DefaultEdgeData
    {
        int m_tags[4];
    };
    template <typename EdgeData, typename Allocator>
    struct SparseEdgeDataPolicy
    {
        struct TriangleExtras;
    };
};

template <typename ALLOCATOR, typename VERTEX_BASE, typename TRIANGLE_BASE, typename EDGE_DATA,
          typename EDGE_DATA_POLICY, int MARKER, int FRACTIONAL_BITS, int INTEGER_BITS, int OPTIONS>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    struct Vertex;

    struct Triangle : hkgpAbstractMeshDefinitions::List<Triangle, hkGeometryProcessing::PoolAllocator<Triangle, 32, ALLOCATOR> >::Item
    {
        Vertex* m_vertices[3];
        hkUlong m_links[3];
        Vertex*& vertex(int i)
        {
            return m_vertices[i];
        }
        const Vertex*& vertex(int i) const
        {
            return m_vertices[i];
        }
        hkUlong& link(int i)
        {
            return m_links[i];
        }
        hkUlong link(int i) const
        {
            return m_links[i];
        }
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        Edge()
        {
        }
        Edge(Triangle* triangle, unsigned index) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(triangle, index)
        {
        }
        Edge(const hkUlong& id) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(id)
        {
        }
    };

    struct Location
    {
        enum eType
        {
            IN_TRIANGLE,
            ON_EDGE,
            ON_VERTEX,
            NOT_FOUND,
            CYCLE
        };
        int m_type;
        Edge m_edge;
        Location(eType type, const Edge& edge) : m_type(type), m_edge(edge)
        {
        }
    };

    typedef int tExtInt;

    static tExtInt __forceinline orientation(int ax, int ay, int bx, int by, int cx, int cy)
    {
        tExtInt bbx = bx - ax;
        tExtInt bby = by - ay;
        tExtInt ccx = cx - ax;
        tExtInt ccy = cy - ay;
        return bbx * ccy - bby * ccx;
    }
    static tExtInt __forceinline orientation(const Vertex* a, const Vertex* b, int x, int y)
    {
        return orientation(reinterpret_cast<const TriangulatorVertexLayout*>(a)->m_x, reinterpret_cast<const TriangulatorVertexLayout*>(a)->m_y,
                           reinterpret_cast<const TriangulatorVertexLayout*>(b)->m_x, reinterpret_cast<const TriangulatorVertexLayout*>(b)->m_y, x, y);
    }
    static tExtInt __forceinline orientation(const Edge& e, int x, int y)
    {
        return orientation(e.start(), e.end(), x, y);
    }

    __forceinline Location locateVertex(const Edge& rootArg, int x, int y) const;
    Edge locateExistingVertex(const Edge& rootArg, const Vertex* v) const;

private:
    hkgpAbstractMesh<Edge, Vertex, Triangle, ALLOCATOR> m_mesh;
};

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>
    TriangulatorInstance;

template <>
__forceinline TriangulatorInstance::Location TriangulatorInstance::locateVertex(const TriangulatorInstance::Edge& rootArg, int x, int y) const
{
    Edge root = rootArg;
    bool useRootArg = true;
    for (Triangle* base = m_mesh.m_triangles.getFirst(); base; useRootArg = false)
    {
        tExtInt last = 0;
        if (!useRootArg)
        {
            root = Edge(base, 0);
            base = base->next();
        }
        while ((last = orientation(root, x, y)) < 0)
        {
            root.turnCcwInPlace();
        }
        for (int n = m_mesh.m_triangles.getSize(); n > 0; --n)
        {
            Edge es[2];
            es[0].setNext(root);
            es[1].setPrev(root);
            const tExtInt dir[2] = { orientation(es[0], x, y), orientation(es[1], x, y) };
            const tExtInt moi = dir[0] < dir[1] ? 0 : 1;
            const tExtInt mov = dir[moi];
            const Edge& med = es[moi];
            if (mov < 0)
            {
                last = -mov;
                root = med.link();
            }
            else
            {
                const unsigned type = (last == 0 ? 1 : 0) + (dir[0] == 0 ? 2 : 0) + (dir[1] == 0 ? 4 : 0);
                switch (type & 7)
                {
                case 0:
                    return Location(Location::IN_TRIANGLE, root);
                case 1:
                    return Location(Location::ON_EDGE, root);
                case 2:
                    return Location(Location::ON_EDGE, es[0]);
                case 4:
                    return Location(Location::ON_EDGE, es[1]);
                case 3:
                    return Location(Location::ON_VERTEX, es[0]);
                case 6:
                    return Location(Location::ON_VERTEX, es[1]);
                case 5:
                    return Location(Location::ON_VERTEX, root);
                default:
                    return Location(Location::NOT_FOUND, Edge::null());
                }
            }
        }
    }
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << str_Cycle_detected_during_point_location;
        if (hkError::messageError(0xb8c66b5f, assertBuf, str_Y_NightlyJobs_06_23_Mon_05_Source_Common_3, 938))
        {
            __debugbreak();
        }
    }
    return Location(Location::CYCLE, Edge::null());
}

// src: PC_PDB_2019 0x1419728f0
template <>
TriangulatorInstance::Edge TriangulatorInstance::locateExistingVertex(const TriangulatorInstance::Edge& rootArg, const TriangulatorInstance::Vertex* v) const
{
    Edge root = rootArg;
    if (root.start() != v)
    {
        const TriangulatorVertexLayout* vertex = reinterpret_cast<const TriangulatorVertexLayout*>(v);
        root = locateVertex(root, vertex->m_x, vertex->m_y).m_edge;
    }
    return root;
}
