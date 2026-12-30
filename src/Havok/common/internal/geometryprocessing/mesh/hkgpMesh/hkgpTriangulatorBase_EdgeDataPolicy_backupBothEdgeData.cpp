#include "f4_common.h"
#include "havok_base.h"


// src: PC_PDB_2019 (class and member names, layouts).  Havok geometry processing.
struct hkgpTriangulatorBase {
    struct VertexBase {
    };
    struct TriangleBase {
    };

    template <typename ALLOCATOR>
    struct DefaultEdgeData {
        DefaultEdgeData& operator=(const DefaultEdgeData& other);

        void* m_storage[4];
    };

    template <typename EDGE_DATA, typename ALLOCATOR>
    struct SparseEdgeDataPolicy {
    };

    template <typename EDGE_DATA>
    struct EdgeDataPolicy {
        struct EdgeDataValue {
            bool m_hasData;    // 00
            EDGE_DATA m_data;  // 08
        };

        struct EdgeDataState {
            EdgeDataValue m_values[2];
        };

        template <typename TRIANGULATOR, typename EDGE>
        void backupBothEdgeData(TRIANGULATOR& triangulator, EDGE edge, EdgeDataState& state);
    };
};

// src: PC_PDB_2019 (class and member names).  Reasoned layout: a triangle's three packed links (triangle | index).
template <typename ALLOCATOR, typename VERTEX, typename TRIANGLE, typename EDGE_DATA, typename EDGE_DATA_POLICY,
          int A, int B, int C, int D>
class hkgpTriangulatorType {
public:
    struct Triangle {
        uint8_t pad00[0x28];
        hkUlong m_links[3];  // 28
    };

    struct Edge {
        Edge() {}
        Edge(Triangle* t, int i) : m_triangle(t), m_index(i) {}

        hkUlong getLink() const { return m_triangle->m_links[m_index]; }
        bool isNaked() const { return (getLink() & ~(hkUlong)3) == 0; }
        Edge link() const
        {
            Edge e;
            const hkUlong l = getLink();
            e.m_index = static_cast<int>(l & 3);
            e.m_triangle = reinterpret_cast<Triangle*>(l & ~(hkUlong)3);
            return e;
        }

        Triangle* m_triangle;  // 00
        int m_index;           // 08
    };

    const EDGE_DATA* getEdgeData(const Edge& edge) const;
    void clearEdgeData(const Edge& edge);
};

typedef hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> hkgpEdgeData;
typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             hkgpEdgeData,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpEdgeData, hkContainerHeapAllocator>, -1, 4, 15, 0>
    hkgpTriangulator;

// src: PC_PDB_2019 0x1419582d0
template <>
template <>
void hkgpTriangulatorBase::EdgeDataPolicy<hkgpEdgeData>::backupBothEdgeData<hkgpTriangulator, hkgpTriangulator::Edge>(
    hkgpTriangulator& triangulator, hkgpTriangulator::Edge edge, EdgeDataState& state)
{
    state.m_values[0].m_hasData = false;
    state.m_values[1].m_hasData = false;
    for (int i = 0; i < 2; ++i) {
        const hkgpEdgeData* data = triangulator.getEdgeData(edge);
        if (data) {
            state.m_values[i].m_data = *data;
            state.m_values[i].m_hasData = true;
            triangulator.clearEdgeData(edge);
        }
        if (edge.isNaked())
            break;
        edge = edge.link();
    }
}
