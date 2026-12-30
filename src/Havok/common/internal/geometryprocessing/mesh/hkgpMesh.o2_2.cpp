// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"

// @f4 0x14194b250  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1202
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef g_vectorfConstants

namespace hkAabbUtil
{
void calcAabb(const hkVector4f* const* vertices, int numVertices, hkAabb& aabb);
}

namespace hkcdDynamicTree
{
struct CodecRawUlong
{
    typedef hkUlong Index;

    hkAabb m_aabb;
    Index m_parent;
    Index m_children[2];

    __forceinline bool isLeaf() const { return static_cast<int>(m_children[0]) == 0; }

    // The free list reuses the first word of an unused node's bounds.
    __forceinline Index getNextFreeNode() const { return m_aabb.m_min.getQuad().m128_u64[0]; }

    __forceinline static hkAabb unionBounds(const hkAabb& left, const hkAabb& right)
    {
        hkAabb bounds = left;
        bounds.includeAabb(right);
        return bounds;
    }
};

static_assert(sizeof(CodecRawUlong) == 64, "Dynamic tree node stride");

struct AnisotropicMetric
{
    struct MetricData
    {
        hkVector4f m_center2;
        hkVector4f m_extents;
    };

    template <class Codec>
    __forceinline int metricSelect(const MetricData& data, const Codec* __restrict left,
                                    const Codec* __restrict right) const
    {
        const hkAabb leftBounds = left->m_aabb;
        const hkAabb rightBounds = right->m_aabb;
        hkVector4f leftCenter2;
        hkVector4f rightCenter2;
        hkVector4f leftExtents;
        hkVector4f rightExtents;
        leftBounds.getExtents(leftExtents);
        rightBounds.getExtents(rightExtents);
        leftCenter2.setAdd(leftBounds.m_max, leftBounds.m_min);
        rightCenter2.setAdd(rightBounds.m_max, rightBounds.m_min);
        leftCenter2.sub(data.m_center2);
        leftExtents.add(data.m_extents);
        rightCenter2.sub(data.m_center2);
        rightExtents.add(data.m_extents);
        const hkSimdFloat32 leftExtent = leftExtents.horizontalAdd<3>();
        const hkSimdFloat32 rightExtent = rightExtents.horizontalAdd<3>();
        const hkSimdFloat32 leftDistance = leftCenter2.lengthSquared<3>();
        const hkSimdFloat32 rightDistance = rightCenter2.lengthSquared<3>();
        const hkSimdFloat32 leftCost = leftDistance * leftExtent;
        const hkSimdFloat32 rightCost = rightDistance * rightExtent;
        return leftCost > rightCost;
    }
};

template <int Mode, class Metric, class Codec>
struct DynamicStorage
{
    typedef Codec Node;
    typedef typename Codec::Index Index;

    hkResult reserveNodes(int additionalNodes);

    __forceinline Index allocateNode()
    {
        if (!m_firstFreeNode) {
            reserveNodes(1);
        }
        const Index index = m_firstFreeNode;
        m_firstFreeNode = m_nodes[static_cast<int>(index)].getNextFreeNode();
        return index;
    }

    __forceinline Node* getNode(Index index) { return m_nodes.begin() + index; }
    __forceinline Index getIndex(const Node* node) const { return node - m_nodes.begin(); }

    hkArray<Codec> m_nodes;
    Index m_firstFreeNode;
};

struct DynamicStoragePtr : DynamicStorage<0, AnisotropicMetric, CodecRawUlong>
{
};

template <class Storage>
struct Tree : Storage
{
    typedef typename Storage::Node Node;
    typedef typename Storage::Index Index;

    hkResult rebuildBranchSAH(Index branch, hkBool pack, int numBins, int maxIterations);
    void compactIndices();

    __forceinline void rebuild()
    {
        const hkResult result = rebuildBranchSAH(m_root, true, 32, 16);
        if (result == HK_SUCCESS) {
            compactIndices();
        }
    }

    __forceinline void clear()
    {
        this->m_nodes.clearAndDeallocate();
        this->m_firstFreeNode = 0;
        m_root = 0;
        m_numLeaves = 0;
        m_path = 0;
    }

    __forceinline Index insert(const hkAabb& aabb, hkUlong data)
    {
        const Index leaf = this->allocateNode();
        Node* node = this->getNode(leaf);
        node->m_children[0] = 0;
        node->m_children[1] = data;
        node->m_aabb = aabb;
        internalInsert(leaf);
        ++m_numLeaves;
        return leaf;
    }

    __forceinline void internalInsert(Index leaf)
    {
        Node* node = this->getNode(leaf);
        const hkAabb aabb = node->m_aabb;
        const Index root = m_root;
        if (root) {
            const Index branch = this->allocateNode();
            Node* sibling = this->getNode(root);
            Node* parent = this->getNode(branch);
            if (!sibling->isLeaf()) {
                AnisotropicMetric::MetricData data;
                data.m_center2.setAdd(aabb.m_max, aabb.m_min);
                aabb.getExtents(data.m_extents);
                const AnisotropicMetric metric;
                do {
                    const Index left = sibling->m_children[0];
                    const Index right = sibling->m_children[1];
                    Node* const children[2] = { this->getNode(left), this->getNode(right) };
                    sibling->m_aabb.includeAabb(aabb);
                    sibling = children[static_cast<bool>(metric.metricSelect(data, children[0], children[1]))];
                } while (!sibling->isLeaf());
            }

            const Index parentIndex = this->getIndex(parent);
            const Index oldParent = sibling->m_parent;
            if (oldParent) {
                const bool replaceRight = this->getNode(oldParent)->m_children[1] == this->getIndex(sibling);
                this->getNode(oldParent)->m_children[replaceRight] = parentIndex;
            } else {
                m_root = parentIndex;
            }
            parent->m_parent = sibling->m_parent;
            parent->m_children[0] = this->getIndex(sibling);
            parent->m_children[1] = leaf;
            sibling->m_parent = parentIndex;
            this->getNode(leaf)->m_parent = parentIndex;
            parent->m_aabb = Node::unionBounds(sibling->m_aabb, aabb);
        } else {
            m_root = leaf;
            node->m_parent = 0;
        }
    }

    int m_numLeaves;
    unsigned int m_path;
    Index m_root;
};
}

struct hkgpMeshBase
{
    struct Edge;
    struct Triangle;

    struct MeshVertex
    {
        MeshVertex* m_next;
        MeshVertex* m_prev;
        hkVector4f m_originalPosition;
        hkVector4f m_position;
    };

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        MeshVertex* m_vertices[3];
        hkUlong m_links[3];
        hkVector4f m_plane;
        int m_partId;
        int m_flags;
        int m_material;
        void* m_userData;
        hkUlong m_treeIndex;
    };
};

template <class Item>
struct hkgpMeshList
{
    struct Pool;
    Pool* m_pool;
    Item* m_first;
    int m_size;
};

template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh : public hkReferencedObject
{
protected:
    hkgpMeshList<Vertex> m_vertices;
    hkgpMeshList<Triangle> m_triangles;
};

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::MeshVertex, hkgpMeshBase::Triangle,
                                        hkContainerHeapAllocator>
{
public:
    void rebuildTrianglesTree(float margin);

private:
    class IConvexOverlap;
    typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> TriangleTree;

    const IConvexOverlap* m_iconvexoverlap;
    TriangleTree* m_trianglesTree;
};

// src: PC_PDB_2019 0x14194b250
void hkgpMesh::rebuildTrianglesTree(float margin)
{
    TriangleTree& tree = *m_trianglesTree;
    tree.clear();
    tree.reserveNodes(m_triangles.m_size * 2);

    const hkSimdFloat32 padding = hkSimdFloat32::fromFloat(margin);
    for (hkgpMeshBase::Triangle* triangle = m_triangles.m_first; triangle; triangle = triangle->m_next) {
        const hkVector4f* v[3] = {
            &triangle->m_vertices[0]->m_position, &triangle->m_vertices[1]->m_position,
            &triangle->m_vertices[2]->m_position
        };
        if (triangle->m_plane.isNormalized<3>()) {
            hkAabb volume;
            hkAabbUtil::calcAabb(v, 3, volume);
            if (padding.isGreaterZero()) {
                volume.expandBy(padding);
            } else {
                const hkSimdFloat32 relativePadding = hkSimdFloat32::fromFloat(0.01f);
                const hkSimdFloat32 diagonal = volume.m_min.distanceToSquared(volume.m_max).sqrt();
                const hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
                volume.expandBy(diagonal * half * relativePadding);
            }
            triangle->m_treeIndex = tree.insert(volume, reinterpret_cast<hkUlong>(triangle));
        } else {
            triangle->m_treeIndex = 0;
        }
    }

    tree.rebuild();
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
