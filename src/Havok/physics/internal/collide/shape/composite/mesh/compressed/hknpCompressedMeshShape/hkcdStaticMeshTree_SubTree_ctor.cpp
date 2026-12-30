#include "f4_common.h"
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 symbols for the dynamic tree storage and its node codec
namespace hkcdDynamicTree
{
    struct CodecRawUlong
    {
        // src: reasoned from the node bounds and traversal links
        hkAabb m_aabb;
        hkUlong m_parent;
        hkUlong m_left;
        hkUlong m_right;
    };

    struct DynamicStoragePtr
    {
        hkArray<CodecRawUlong> m_nodes;
    };

    template <typename Storage>
    struct Tree : Storage
    {
        // src: reasoned from the right-sibling search after visiting a leaf
        static hkUlong nextRightNode(const CodecRawUlong* nodes, hkUlong child, hkUlong root)
        {
            hkUlong parent = nodes[child].m_parent;
            while (parent != root && nodes[parent].m_right == child)
            {
                child = parent;
                parent = nodes[parent].m_parent;
            }

            const hkUlong next = parent != 0 ? nodes[parent].m_right : child;
            if (parent == root && next == child)
            {
                return 0;
            }
            return next;
        }

        // src: reasoned from the preorder traversal of a subtree
        static hkUlong nextNode(const CodecRawUlong* nodes, hkUlong current, hkUlong root,
                                bool isLeaf)
        {
            if (!isLeaf)
            {
                return nodes[current].m_left;
            }
            return nextRightNode(nodes, current, root);
        }

        // src: PC_PDB_2019 0x1415e14a0
        __forceinline int countLeaves(hkUlong node) const
        {
            int numLeaves = 0;
            if (node != 0)
            {
                const CodecRawUlong* nodes = this->m_nodes.begin();
                if (static_cast<hkUint32>(nodes[node].m_left) != 0)
                {
                    for (hkUlong current = nodes[node].m_left; current != 0;)
                    {
                        const CodecRawUlong& entry = nodes[current];
                        const hkUint32 left = static_cast<hkUint32>(entry.m_left);
                        numLeaves += left == 0;
                        current = nextNode(nodes, current, node, left == 0);
                    }
                }
                else
                {
                    numLeaves = 1;
                }
            }
            return numLeaves;
        }
    };
}

// src: PC_PDB_2019 0x1415d6a90
template <typename Key, typename NodeIndex, int SectionBits, int PrimitiveBits>
struct hkcdStaticMeshTreeCommonConfig;

struct hknpCompressedMeshShapeTreeDataRun;

template <typename Config, typename DataRun>
struct hkcdStaticMeshTree
{
    struct DynamicTree : hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>
    {
    };

    struct SubTree
    {
        SubTree(const DynamicTree& tree, hkUlong node, int layer);

        hkUlong m_node;
        int m_layer;
        int m_numLeaves;
        int m_numVertices;
    };
};

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, hkUlong, 11, 21>,
                          hknpCompressedMeshShapeTreeDataRun> CompressedMeshTree;

// src: PC_PDB_2019 0x1415d6a90
template <>
CompressedMeshTree::SubTree::SubTree(const DynamicTree& tree, hkUlong node, int layer)
    : m_node(node), m_layer(layer), m_numLeaves(tree.countLeaves(node)), m_numVertices(-1)
{
}
