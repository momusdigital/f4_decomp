// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::collectLeavesWithCollector<
// hkcdStaticMeshTree<...>::LeavesDataCollector>: visit the leaves under a node from left to right without a
// stack (walking back up through the parent links) and record each leaf's index and data.
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

class hkcdDynamicTree
{
public:
    // Private stand-in for the 64-byte pointer-indexed node: AABB, parent, two children (a leaf has no first
    // child and keeps its data in the second).
    struct NodePtr
    {
        hkAabb m_aabb;
        hkUint64 m_parent;

        hkUint64 m_children[2];
    };

    class DynamicStoragePtr
    {
    public:
        typedef hkUint64 Index;
        typedef NodePtr Node;

        __forceinline const Node& getNode(Index i) const { return m_nodes[i]; }
        __forceinline Node& getNode(Index i) { return m_nodes[i]; }

        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        typedef typename STORAGE::Index Index;

        __forceinline bool isInternal(Index i) const { return (hkUint32)this->getNode(i).m_children[0] != 0; }
        __forceinline Index getChild(Index i, int c) const { return this->getNode(i).m_children[c]; }
        // Private stand-in: the next node of a left-to-right walk under root (0 when done).
        __forceinline Index nextLeftNode(Index root, Index node) const
        {
            if (isInternal(node))
            {
                return getChild(node, 0);
            }
            Index prev = node;
            Index parent = this->getNode(node).m_parent;
            while (parent != root && getChild(parent, 1) == prev)
            {
                prev = parent;
                parent = this->getNode(parent).m_parent;
            }
            Index next = parent ? getChild(parent, 1) : prev;
            if (parent == root && next == prev)
            {
                return 0;
            }
            return next;
        }

        template <typename COLLECTOR>
        void collectLeavesWithCollector(Index root, COLLECTOR& collector) const;
    };
};

template <typename INDEX, typename KEY, int NUM_BITS_SECTION, int NUM_BITS_PRIMITIVE>
struct hkcdStaticMeshTreeCommonConfig
{
};

struct hknpCompressedMeshShapeTreeDataRun;

template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree
{
    // Private stand-in: a fixed-capacity array of 128 entries with its count behind the storage.
    template <typename T>
    struct FixedArray
    {
        __forceinline T& expandOne() { return m_data[m_size++]; }

        T m_data[128];
        int m_size;
    };

    // Private stand-in for the leaf buffers the collector fills: leaf data, then leaf node indices.
    struct LeavesData
    {
        hkUint8 m_pad0[0x20];
        FixedArray<hkUint64> m_data;
        FixedArray<hkUint64> m_leaves;
    };

    // Private stand-in: records each leaf's node index and its data (the second child slot).
    struct LeavesDataCollector
    {
        template <typename TREE>
        __forceinline void append(const TREE& tree, typename TREE::Index leaf)
        {
            m_leavesData->m_leaves.expandOne() = leaf;
            m_leavesData->m_data.expandOne() = tree.getChild(leaf, 1);
        }

        LeavesData* m_leavesData;
    };
};

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> hkcdStaticMeshTreeCms;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> hkcdDynamicTreePtr;

// src: PC_PDB_2019 0x141598e70
template <>
template <>
void hkcdDynamicTreePtr::collectLeavesWithCollector<hkcdStaticMeshTreeCms::LeavesDataCollector>(Index node, hkcdStaticMeshTreeCms::LeavesDataCollector& collector) const
{
    if (node)
    {
        if (isInternal(node))
        {
            const Index parent = node;
            node = getChild(parent, 0);
            while (node)
            {
                if (!isInternal(node))
                {
                    collector.append(*this, node);
                }
                const Index next = nextLeftNode(parent, node);
                node = next;
            }
        }
        else
        {
            collector.append(*this, node);
        }
    }
}
