// Functions of Havok/common/internal/geometryprocessing/hkGeometryProcessing in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14180a340  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:19
namespace ns_hkcdDynamicTree_Tree_insert_DynamicStorage32 {
namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent, m_children[2];
    void getAabb(hkAabb &out) const { out = m_aabb; }
};
struct CodecRawUint : CodecRaw<unsigned> {};
struct AnisotropicMetric {
    struct MetricData {
        hkVector4f m_center, m_extent;
    };
    template <class Node>
    int metricSelect(const MetricData &, const Node *__restrict, const Node *__restrict) const;
};
template <class Node>
inline int AnisotropicMetric::metricSelect(const MetricData &metricData, const Node *__restrict x,
                                           const Node *__restrict y) const {
    hkVector4f cx, ex, cy, ey;
    hkAabb xAabb;
    x->getAabb(xAabb);
    hkAabb yAabb;
    y->getAabb(yAabb);
    xAabb.getCenter2(cx);
    xAabb.getExtents(ex);
    cx.sub(metricData.m_center);
    ex.add(metricData.m_extent);
    yAabb.getCenter2(cy);
    yAabb.getExtents(ey);
    cy.sub(metricData.m_center);
    ey.add(metricData.m_extent);
    const hkSimdFloat32 xCost = cx.lengthSquared<3>() * ex.horizontalAdd<3>();
    const hkSimdFloat32 yCost = cy.lengthSquared<3>() * ey.horizontalAdd<3>();
    return (xCost > yCost) ? 1 : 0;
}
template <int fixed, class Metric, class Node> struct DynamicStorage : Metric {
    hkArray<Node> m_nodes;
    unsigned m_firstFree;
    hkResult reserveNodes(int);
    unsigned allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        unsigned index = m_firstFree;
        m_firstFree = reinterpret_cast<const unsigned *>(&m_nodes[index])[0];
        return index;
    }
    Node *node(unsigned index) { return m_nodes.begin() + index; }
};
struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path, m_root;

  protected:
    __forceinline void internalInsert(unsigned leafIndex, unsigned insertionPoint,
                                      const hkAabb &leafAabb) {
        if (insertionPoint) {
            unsigned branchIndex = allocateNode();
            CodecRawUint *newParent = node(branchIndex);
            CodecRawUint *sibling = node(insertionPoint);
            unsigned left;
            while ((left = sibling->m_children[0]) != 0) {
                MetricData metric;
                metric.m_center.setAdd(leafAabb.m_max, leafAabb.m_min);
                metric.m_extent.setSub(leafAabb.m_max, leafAabb.m_min);
                CodecRawUint *children[2] = {node(left), node(sibling->m_children[1])};
                sibling->m_aabb.includeAabb(leafAabb);
                sibling = children[metricSelect(metric, children[0], children[1])];
            }
            unsigned parent = static_cast<unsigned>(newParent - m_nodes.begin());
            if (sibling->m_parent) {
                unsigned side = node(sibling->m_parent)->m_children[1] ==
                                static_cast<unsigned>(sibling - m_nodes.begin());
                node(sibling->m_parent)->m_children[side] = parent;
            } else {
                m_root = parent;
            }
            newParent->m_parent = sibling->m_parent;
            newParent->m_children[0] = static_cast<unsigned>(sibling - m_nodes.begin());
            newParent->m_children[1] = leafIndex;
            sibling->m_parent = parent;
            node(leafIndex)->m_parent = parent;
            hkAabb mergedAabb = sibling->m_aabb;
            mergedAabb.includeAabb(leafAabb);
            newParent->m_aabb = mergedAabb;
        } else {
            m_root = leafIndex;
            node(leafIndex)->m_parent = 0;
        }
    }
    __forceinline void internalInsert(unsigned leafIndex, unsigned insertionPoint) {
        const hkAabb leafAabb = node(leafIndex)->m_aabb;
        internalInsert(leafIndex, insertionPoint, leafAabb);
    }

  public:
    template <class T> unsigned insert(const hkAabb &aabb, T data);
};
template <>
template <>
// src: PC_PDB_2019 0x14180a340
unsigned Tree<DynamicStorage32>::insert<unsigned>(const hkAabb &aabb, unsigned data) {
    unsigned leaf = allocateNode();
    CodecRawUint *added = node(leaf);
    added->m_children[0] = 0;
    added->m_children[1] = data;
    added->m_aabb = aabb;
    internalInsert(leaf, m_root);
    ++m_numLeaves;
    return leaf;
}
}
}   // namespace ns_hkcdDynamicTree_Tree_insert_DynamicStorage32

// @f4 0x14180af80  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:539
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf_hkGeometryProcessingInternals {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants
#undef hkSse_floatTwo

struct hkGeometry : hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

namespace hkgpIndexedMeshDefinitions
{
struct Triangle
{
    char m_connectivity[0x40];
    int m_index;
};

struct Edge
{
    Triangle* m_triangle;
    int m_index;
};
}

namespace hkcdDynamicTree
{
struct DynamicStorage32
{
    struct Node
    {
        hkVector4f m_aabbMin;
        hkVector4f m_aabbMax;
        hkUint32 m_parent;
        hkUint32 m_links;
        int m_data;
    };
};

template <typename Storage>
struct Tree
{
    struct NodeContext
    {
        hkVector4f m_aabbMin;
        hkVector4f m_aabbMax;
        const typename Storage::Node* m_node;
    };
};
}

namespace hkGeometryProcessingInternals
{
static __forceinline hkSimdFloat32 clampEdgeFraction(hkSimdFloat32Parameter fraction)
{
    const __m128 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>().m_real;
    const __m128 raw = fraction.m_real;
    const __m128 mask = _mm_cmplt_ps(raw, one);
    const __m128 cap = _mm_andnot_ps(mask, one);
    const __m128 interior = _mm_and_ps(mask, raw);
    const __m128 clamped = _mm_or_ps(interior, cap);
    const __m128 zero = _mm_setzero_ps();
    return hkSimdFloat32::convert(_mm_max_ps(zero, clamped));
}

static __forceinline hkSimdFloat32 sumSquaredComponents(hkVector4fParameter value)
{
    const __m128 squares = _mm_mul_ps(value.m_quad, value.m_quad);
    const __m128 xSquared = _mm_shuffle_ps(squares, squares, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 ySquared = _mm_shuffle_ps(squares, squares, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 zSquared = _mm_shuffle_ps(squares, squares, _MM_SHUFFLE(2, 2, 2, 2));
    return hkSimdFloat32::convert(_mm_add_ps(_mm_add_ps(ySquared, xSquared), zSquared));
}

struct EdgeProjection
{
    hkSimdFloat32 m_distanceSquared;
    hkVector4f m_closest;
};

static __forceinline EdgeProjection projectOntoEdge(hkVector4fParameter start, hkVector4fParameter end, hkVector4fParameter vertex)
{
    EdgeProjection result;
    hkVector4f segment;
    segment.setSub(start, end);
    hkVector4f offset;
    offset.setSub(start, vertex);

    hkSimdFloat32 projection;
    projection.setDiv(offset.dot<3>(segment), sumSquaredComponents(segment));
    const hkSimdFloat32 fraction = clampEdgeFraction(projection);
    offset.subMul(fraction, segment);
    hkVector4f squaredOffset;
    squaredOffset.setMul(offset, offset);
    result.m_closest.setAdd(offset, vertex);
    result.m_distanceSquared = squaredOffset.horizontalAdd<3>();
    result.m_closest.setXYZ_W(result.m_closest, fraction);
    return result;
}

struct TJunctionsQuery
{
    bool m_found;
    hkSimdFloat32 m_toleranceSquared;
    hkGeometry& m_geometry;
    hkgpIndexedMeshDefinitions::Edge m_edge;
    int m_vertexIndices[3];
    hkVector4f m_vertices[3];

    __forceinline bool processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf)
    {
        if (m_found) {
            return false;
        }

        const int vertexIndex = leaf.m_node->m_data;
        if (vertexIndex == m_vertexIndices[0] || vertexIndex == m_vertexIndices[1] ||
            vertexIndex == m_vertexIndices[2]) {
            return true;
        }

        const hkVector4f start = m_vertices[0];
        const hkVector4f& end = m_vertices[1];
        const hkVector4f vertex = m_geometry.m_vertices[vertexIndex];
        const EdgeProjection projection = projectOntoEdge(start, end, vertex);
        const hkVector4f& closest = projection.m_closest;
        const hkSimdFloat32& distanceSquared = projection.m_distanceSquared;

        const hkSimdFloat32 toleranceSquared = m_toleranceSquared;
        if (distanceSquared.isGreater(toleranceSquared) ||
            closest.distanceToSquared(start).isLessEqual(toleranceSquared) ||
            closest.distanceToSquared(end).isLessEqual(toleranceSquared)) {
            return true;
        }

        hkGeometry::Triangle& second = m_geometry.m_triangles.expandOne();
        hkGeometry::Triangle& first = m_geometry.m_triangles[m_edge.m_triangle->m_index];
        second = first;
        second.m_a = m_vertexIndices[1];
        second.m_b = m_vertexIndices[2];
        second.m_c = vertexIndex;
        first.m_a = m_vertexIndices[2];
        first.m_b = m_vertexIndices[0];
        first.m_c = vertexIndex;
        m_found = true;
        return false;
    }
};
}

namespace hkcdTreeQueriesStacks
{
template <int Capacity, typename Key>
struct Dynamic;
}

template <template <int, typename> class Stack, int Capacity, int Options>
struct hkcdTreeQueries
{
    template <typename Query>
    struct AabbOverlapsWithEarlyExitWrapper
    {
        Query& m_query;
        hkBool32 m_continue;

        template <typename Context>
        void processLeaf(const Context& context);
    };
};

typedef hkGeometryProcessingInternals::TJunctionsQuery TJunctionsQuery;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext NodeContext;

// src: PC_PDB_2019 0x14180af80
template <>
template <>
template <>
void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<TJunctionsQuery>::
    processLeaf<NodeContext>(const NodeContext& context)
{
    m_continue = m_continue && m_query.processLeaf(context);
}
}   // namespace ns_hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf_hkGeometryProcessingInternals
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
