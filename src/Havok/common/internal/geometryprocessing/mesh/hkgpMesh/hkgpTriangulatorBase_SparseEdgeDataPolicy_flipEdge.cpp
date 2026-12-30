#include "f4_common.h"
#include "havok_base.h"

namespace hkGeometryProcessing
{
template <class Value, class Allocator>
struct HashTable;

template <class Value, int BlockSize, class Allocator>
struct PoolAllocator
{
    struct Block;
    Block* m_blocks;
};
}

// src: PC_PDB_2019
class hkgpTriangulatorBase
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <class Allocator>
    struct DefaultEdgeData;

    template <class EdgeData>
    struct EdgeDataPolicy
    {
    };

    template <class EdgeData, class Allocator>
    struct SparseEdgeDataPolicy : EdgeDataPolicy<EdgeData>
    {
        struct EdgeDataBox;
        hkGeometryProcessing::HashTable<EdgeDataBox, Allocator>* m_edgeData;
        hkGeometryProcessing::PoolAllocator<EdgeData, 32, Allocator> m_edgeDataAllocator;

        template <class Edge>
        Edge flipEdge(const Edge& edge) const;
    };
};

// src: reasoned names based on the directed triangle topology
namespace hkgpTopology
{
__forceinline int previousIndex(int index)
{
    return (0x12 >> (2 * index)) & 3;
}

__forceinline int nextIndex(int index)
{
    return (0x09 >> (2 * index)) & 3;
}

template <class Derived, class TriangulationVertex, class TriangulationTriangle, class VertexRef>
struct Edge
{
    TriangulationTriangle* m_triangle;
    int m_index;

    __forceinline Edge(TriangulationTriangle* triangle, int index) : m_triangle(triangle), m_index(index)
    {
    }

    __forceinline explicit Edge(uintptr_t packed)
    {
        m_index = static_cast<int>(packed) & 3;
        m_triangle = reinterpret_cast<TriangulationTriangle*>(packed & ~uintptr_t(3));
    }

    __forceinline Derived previous() const
    {
        const int index = previousIndex(m_index);
        return Derived(m_triangle, index);
    }

    __forceinline Derived next() const
    {
        const int index = nextIndex(m_index);
        return Derived(m_triangle, index);
    }

    __forceinline Derived link() const
    {
        return m_triangle->m_neighbors[m_index].getEdge();
    }

    // src: PC_PDB_2019 0x141973630
    __forceinline Derived master() const
    {
        const int index = m_index;
        const VertexRef destination = end();
        const VertexRef origin = start();
        TriangulationTriangle* const triangle = m_triangle;
        if (origin->compare(*destination) > 0)
        {
            const auto opposite = triangle->m_neighbors[index];
            if (opposite.isValid())
            {
                return opposite.getEdge();
            }
        }
        return Derived(triangle, index);
    }

    __forceinline VertexRef& start() const
    {
        return m_triangle->m_vertices[m_index];
    }

    __forceinline VertexRef& end() const
    {
        return m_triangle->m_vertices[nextIndex(m_index)];
    }

    __forceinline void bind(const Edge& opposite) const
    {
        m_triangle->m_neighbors[m_index].setEdge(static_cast<const Derived&>(opposite));
        if (opposite.m_triangle)
        {
            opposite.m_triangle->m_neighbors[opposite.m_index].setEdge(
                static_cast<const Derived&>(*this));
        }
    }

    // src: PC_PDB_2019 0x14196b370
    __forceinline Derived flip() const
    {
        const Derived opposite = link();
        const Derived previousEdge = previous();
        const Derived oppositePrevious = opposite.previous();
        start() = oppositePrevious.start();
        opposite.start() = previousEdge.start();

        opposite.bind(previousEdge.link());
        bind(oppositePrevious.link());
        previousEdge.bind(oppositePrevious);

        return previous();
    }
};
}

// src: PC_PDB_2019
template <class Allocator, class VertexData, class TriangleData, class EdgeData,
          class EdgePolicy, int VertexLimit, int VertexAlignment, int Options, int Mode>
class hkgpTriangulatorType
{
public:
    struct TriangulationVertex;
    struct TriangulationTriangle;

    struct Edge : hkgpTopology::Edge<Edge, TriangulationVertex, TriangulationTriangle, TriangulationVertex*>
    {
        typedef hkgpTopology::Edge<Edge, TriangulationVertex, TriangulationTriangle, TriangulationVertex*> Base;

        __forceinline Edge(TriangulationTriangle* triangle, int index) : Base(triangle, index)
        {
        }

        __forceinline explicit Edge(uintptr_t packed) : Base(packed)
        {
        }

        __forceinline int getAndClearConstraint() const
        {
            const Edge edge = this->master();
            const int bit = 1 << edge.m_index;
            const unsigned int mask = static_cast<unsigned int>(bit) & edge.m_triangle->m_constraints;
            edge.m_triangle->m_constraints &= ~mask;
            return static_cast<int>(mask);
        }

        __forceinline void setConstrained() const
        {
            const Edge edge = this->master();
            edge.m_triangle->m_constraints |= 1 << edge.m_index;
        }

        // src: PC_PDB_2019 0x14196b4a0
        __forceinline Edge flip() const
        {
            const int constrained = this->previous().getAndClearConstraint();
            const int oppositeConstrained = this->link().previous().getAndClearConstraint();
            const Edge edge = Base::flip();
            if (constrained)
            {
                edge.link().next().setConstrained();
            }
            if (oppositeConstrained)
            {
                edge.next().setConstrained();
            }
            return edge;
        }
    };

    struct EdgeLink
    {
        uintptr_t m_packedEdge;

        __forceinline bool isValid() const
        {
            return (m_packedEdge >> 2) != 0;
        }

        __forceinline Edge getEdge() const
        {
            return Edge(m_packedEdge);
        }

        __forceinline void setEdge(const Edge& edge)
        {
            m_packedEdge = reinterpret_cast<uintptr_t>(edge.m_triangle) +
                           static_cast<unsigned int>(edge.m_index);
        }
    };

    // src: reasoned names based on the planar coordinates and list links
    struct TriangulationVertex : VertexData
    {
        TriangulationVertex* m_next;
        TriangulationVertex* m_prev;
        int m_x;
        int m_y;

        __forceinline int compare(const TriangulationVertex& other) const
        {
            if (m_x < other.m_x)
            {
                return -1;
            }
            if (m_x > other.m_x)
            {
                return 1;
            }
            if (m_y < other.m_y)
            {
                return -1;
            }
            if (m_y > other.m_y)
            {
                return 1;
            }
            return 0;
        }

    };

    // src: reasoned names based on triangle connectivity and constraint flags
    struct TriangulationTriangle : TriangleData
    {
        TriangulationTriangle* m_next;
        TriangulationTriangle* m_prev;
        TriangulationVertex* m_vertices[3];
        EdgeLink m_neighbors[3];
        unsigned short m_tag;
        unsigned short m_constraints : 3;
    };
};

typedef hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> MeshEdgeData;
typedef hkgpTriangulatorBase::SparseEdgeDataPolicy<MeshEdgeData, hkContainerHeapAllocator> MeshEdgePolicy;
typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase,
                            hkgpTriangulatorBase::TriangleBase, MeshEdgeData, MeshEdgePolicy,
                            -1, 4, 15, 0>::Edge MeshEdge;

// src: PC_PDB_2019 0x141959ee0
template <>
template <>
MeshEdge MeshEdgePolicy::flipEdge<MeshEdge>(const MeshEdge& edge) const
{
    return edge.flip();
}
