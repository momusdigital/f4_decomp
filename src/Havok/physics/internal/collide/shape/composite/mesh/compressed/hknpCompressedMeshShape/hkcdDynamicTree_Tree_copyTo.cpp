#include "hkPlanarPrelude.h"

namespace hkcdDynamicTree
{
struct AnisotropicMetric;

template <typename Index>
struct CodecRaw
{
    typedef Index NodeIndex;

    hkAabb m_aabb;
    Index m_parent;
    Index m_children[2];

    // A free node stores its successor in the first word of its bounds.
    Index getNextFree() const { return m_aabb.m_min.getQuad().m128_u64[0]; }
    hkUint32 isInternal() const { return static_cast<hkUint32>(m_children[0]); }
};

struct CodecRawUlong : CodecRaw<hkUlong>
{};

template <int, typename Metric, typename Codec>
struct DynamicStorage
{
    typedef typename Codec::NodeIndex NodeIndex;
    typedef Codec Node;

    hkArray<Codec> m_nodes;
    NodeIndex m_firstFree;
    int m_numLeaves;
    unsigned int m_path;
    NodeIndex m_root;

    hkResult reserveNodes(int numNodes);

    void clear()
    {
        m_nodes.clearAndDeallocate();
        m_firstFree = 0;
        m_root = 0;
        m_numLeaves = 0;
        m_path = 0;
    }

    NodeIndex allocateNode()
    {
        if (!m_firstFree)
            reserveNodes(1);
        const NodeIndex index = m_firstFree;
        m_firstFree = m_nodes[static_cast<int>(index)].getNextFree();
        return index;
    }
};

struct DynamicStoragePtr : DynamicStorage<0, AnisotropicMetric, CodecRawUlong>
{};

template <typename Storage>
struct Tree : Storage
{
    template <typename Destination>
    void copyTo(Destination& destination) const;
};

}

struct hknpCompressedMeshShapeTreeDataRun;

template <class T1, class T2, int N1, int N2>
struct hkcdStaticMeshTreeCommonConfig;

template <class Config, class DataRun>
struct hkcdStaticMeshTree {
    struct DynamicTree : hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> {};
};

typedef hkcdStaticMeshTree<
    hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 31>,
    hknpCompressedMeshShapeTreeDataRun>::DynamicTree StaticMeshDynamicTree;

namespace hkcdDynamicTree {

// src: shared decorated symbol
template <>
template <>
void Tree<DynamicStoragePtr>::copyTo<StaticMeshDynamicTree>(StaticMeshDynamicTree& destination) const
{
    typedef DynamicStoragePtr Storage;
    typedef StaticMeshDynamicTree Destination;
    typedef Storage::NodeIndex SourceIndex;
    typedef Destination::NodeIndex DestinationIndex;

    destination.clear();
    destination.reserveNodes(2 * this->m_numLeaves);
    if (this->m_root)
    {
        hkArray<DestinationIndex> parents;
        parents.setSize(this->m_nodes.getSize(), 0);
        hkInplaceArray<SourceIndex, 64> pending;
        // A null pending node ends the depth-first traversal.
        pending.pushBackUnchecked(0);
        hkUlong childSlot = 0;
        SourceIndex current = this->m_root;
        do
        {
            const Storage::Node& source = this->m_nodes.begin()[current];
            const DestinationIndex parent = parents[static_cast<int>(current)];
            const hkAabb bounds = source.m_aabb;

            const DestinationIndex index = destination.allocateNode();
            Destination::Node& node = destination.m_nodes.begin()[index];
            node.m_parent = parent;
            node.m_aabb = bounds;
            if (parent)
                destination.m_nodes.begin()[parent].m_children[childSlot] = index;
            else
                destination.m_root = index;

            const SourceIndex left = source.m_children[0];
            const SourceIndex right = source.m_children[1];
            if (source.isInternal())
            {
                parents[static_cast<int>(left)] = index;
                parents[static_cast<int>(right)] = index;
                pending.pushBack(right);
                current = left;
                childSlot = 0;
            }
            else
            {
                node.m_children[1] = right;
                node.m_children[0] = left;
                current = pending.back();
                pending.popBack();
                childSlot = 1;
            }
        } while (current);
    }
    destination.m_numLeaves = this->m_numLeaves;
    destination.m_path = this->m_path;
}

} // namespace hkcdDynamicTree
