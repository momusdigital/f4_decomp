#include "f4_common.h"
#include "havok_base.h"

// src: PC_PDB_2019 0x1419727c0

struct hkgpTriangulatorBase
{
    struct VertexBase { };
    struct TriangleBase { };

    template <typename ALLOCATOR>
    struct DefaultEdgeData { };

    template <typename EDGE_DATA, typename ALLOCATOR>
    struct SparseEdgeDataPolicy { };
};

template <typename ALLOCATOR, typename VERTEX, typename TRIANGLE, typename EDGE_DATA,
          typename EDGE_DATA_POLICY, int N, int A, int B, int C>
class hkgpTriangulatorType
{
public:
    struct Vertex;
    struct Triangle;
    struct Edge;

    Edge locateExistingVertex( Edge const& root, Vertex const* v0 ) const;
    Edge locateExistingEdge( Edge const& root, Vertex const* v0, Vertex const* v1 ) const;
};

typedef hkgpTriangulatorType<hkContainerHeapAllocator,
                             hkgpTriangulatorBase::VertexBase,
                             hkgpTriangulatorBase::TriangleBase,
                             hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<
                                 hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                                 hkContainerHeapAllocator>,
                             -1, 4, 15, 0> Triangulator;

template <typename ALLOCATOR, typename VERTEX, typename TRIANGLE, typename EDGE_DATA,
          typename EDGE_DATA_POLICY, int N, int A, int B, int C>
struct hkgpTriangulatorType<ALLOCATOR, VERTEX, TRIANGLE, EDGE_DATA, EDGE_DATA_POLICY, N, A, B, C>::Vertex
{
    char m_pad[0x10];
    int m_x;
    int m_y;
    unsigned __int64 m_data;
};

template <typename ALLOCATOR, typename VERTEX, typename TRIANGLE, typename EDGE_DATA,
          typename EDGE_DATA_POLICY, int N, int A, int B, int C>
struct hkgpTriangulatorType<ALLOCATOR, VERTEX, TRIANGLE, EDGE_DATA, EDGE_DATA_POLICY, N, A, B, C>::Triangle
{
    Triangle* m_next;
    Triangle* m_prev;
    Vertex* m_vertices[3];
    unsigned __int64 m_links[3];
};

template <typename ALLOCATOR, typename VERTEX, typename TRIANGLE, typename EDGE_DATA,
          typename EDGE_DATA_POLICY, int N, int A, int B, int C>
struct hkgpTriangulatorType<ALLOCATOR, VERTEX, TRIANGLE, EDGE_DATA, EDGE_DATA_POLICY, N, A, B, C>::Edge
{
    Triangle* m_triangle;
    int m_index;

    Edge() { }
    Edge( Triangle* t, int i ) : m_triangle( t ), m_index( i ) { }

    Triangle* triangle() const { return m_triangle; }
    int index() const { return m_index; }
    int ip1mod3() const { return ( 9 >> ( m_index + m_index ) ) & 3; }
};

Triangulator::Edge Triangulator::locateExistingEdge( Edge const& rootArg, Vertex const* v0, Vertex const* v1 ) const
{
    Edge edge = rootArg;
    edge = locateExistingVertex( edge, v0 );

    if ( edge.triangle()->m_vertices[edge.ip1mod3()] == v1 )
        return edge;

    Vertex* vertex = edge.triangle()->m_vertices[edge.index()];
    if ( vertex->m_x == 0 || vertex->m_x == 0x7fff || vertex->m_y == 0 || vertex->m_y == 0x7fff )
    {
        while ( edge.triangle()->m_links[edge.index()] & ~3ull )
        {
            unsigned __int64 link = edge.triangle()->m_links[edge.index()];
            int slot = (int)( link & 3 );
            edge.m_triangle = (Triangle*)( link & ~3ull );
            edge.m_index = slot;
            edge.m_index = ( 9 >> ( edge.m_index + edge.m_index ) ) & 3;
        }
    }

    for ( ;; )
    {
        int cur = edge.m_index;
        Triangle* tri = edge.m_triangle;
        if ( tri->m_vertices[( 9 >> ( cur + cur ) ) & 3] == v1 ) break;
        int next = ( 0x12 >> ( cur + cur ) ) & 3;
        edge.m_index = next;
        unsigned __int64 link = edge.triangle()->m_links[edge.index()];
        int slot = (int)( link & 3 );
        edge.m_triangle = (Triangle*)( link & ~3ull );
        edge.m_index = slot;
        edge.m_index = ( 9 >> ( slot + slot ) ) & 3;
        edge.m_index = slot;
    }
    return edge;
}