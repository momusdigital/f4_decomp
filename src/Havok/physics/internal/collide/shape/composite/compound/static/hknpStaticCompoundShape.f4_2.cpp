// Functions of Havok/physics/internal/collide/shape/composite/compound/static/hknpStaticCompoundShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14154b800  Havok/geometry/internal/datastructures/statictree/hkcdStaticTree.inl:15
namespace ns_hkcdStaticTree_Tree_convertFromDynamicTree_DynamicStoragePtr {
extern const hkVector4 g_vectorfConstants_33_m128_f32_0; // Maximum finite float in each lane.

namespace hkcdDynamicTree
{
struct DynamicStoragePtr
{
    struct Node
    {
        hkAabb m_aabb;
        hkUlong m_parent;
        hkUlong m_left;
        hkUlong m_right;
    };

    void clear()
    {
        m_nodes.clearAndDeallocate();
        m_firstFree = 0;
    }

    hkArray<Node> m_nodes;
    hkUlong m_firstFree;
};

template <typename Storage>
struct Tree : Storage
{
    Tree() { clear(); }

    void clear()
    {
        Storage::clear();
        m_root = 0;
        m_numLeaves = 0;
        m_path = 0;
    }

    template <typename OtherTree>
    void copyTo(OtherTree& destination) const;

    int m_numLeaves;
    unsigned int m_path;
    hkUlong m_root;
};
}

namespace hkcdStaticTree
{
struct Codec3Axis
{
    static void pack(const hkAabb& parentBounds, const hkAabb& bounds, Codec3Axis& output);
    static void unpack(const hkAabb& parentBounds, const Codec3Axis& input, hkAabb& bounds);

    hkUint8 m_xyz[3];
};

struct Codec3Axis6 : Codec3Axis
{
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
protected:
    hkArray<Codec3Axis6> m_nodes;
    hkAabb m_domain;
};

template <typename Storage>
struct Tree : Storage
{
    template <typename DynamicTree>
    void convertFromDynamicTree(const DynamicTree& source);
};
}

static_assert(sizeof(hkcdDynamicTree::DynamicStoragePtr::Node) == 64, "Dynamic tree node layout");
static_assert(sizeof(hkcdStaticTree::Codec3Axis6) == 6, "Packed tree node layout");

// src: PC_PDB_2019 0x14154b800
template <>
template <>
void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::convertFromDynamicTree(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>& dTree)
{
    m_nodes.clear();
    m_domain.m_min = g_vectorfConstants_33_m128_f32_0;
    m_domain.m_max.setNeg<4>(m_domain.m_min);
    if (dTree.m_numLeaves != 0) {
        hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> compactedTree;
        dTree.copyTo(compactedTree);

        const int numNodes = 2 * compactedTree.m_numLeaves - 1;
        hkArray<hkAabb> decodedBounds(numNodes + 1);
        decodedBounds[0] = compactedTree.m_nodes[1].m_aabb;
        m_nodes.setSize(numNodes);
        m_domain = decodedBounds[0];

        // Each child is encoded against its parent's reconstructed bounds.
        hkAabb* const decoded = decodedBounds.begin();
        Codec3Axis6* const dstNodes = m_nodes.begin();
        const hkcdDynamicTree::DynamicStoragePtr::Node* const orderedNodes = compactedTree.m_nodes.begin();
        for (int dstIndex = 0; dstIndex < numNodes; ++dstIndex) {
            const hkcdDynamicTree::DynamicStoragePtr::Node& node = orderedNodes[dstIndex + 1];
            const hkAabb childAabb = node.m_aabb;
            const hkAabb& parentAabb = decoded[static_cast<int>(node.m_parent)];
            const hkUlong srcData = node.m_right;
            Codec3Axis6& packed = dstNodes[dstIndex];
            Codec3Axis::pack(parentAabb, childAabb, packed);
            const int nextIndex = dstIndex + 1;
            Codec3Axis::unpack(parentAabb, packed, decoded[nextIndex]);

            int data = static_cast<int>(srcData);
            Codec3Axis6& payload = dstNodes[dstIndex];
            hkUint8 highData;
            if (static_cast<int>(node.m_left) != 0) {
                data = (data - dstIndex - 1) >> 1;
                highData = static_cast<hkUint8>((data >> 16) | 0x80);
                payload.m_loData = static_cast<hkUint16>(data);
            } else {
                highData = static_cast<hkUint8>((data >> 16) & 0x7f);
                payload.m_loData = static_cast<hkUint16>(data);
            }
            payload.m_hiData = highData;
        }
    }
}
}   // namespace ns_hkcdStaticTree_Tree_convertFromDynamicTree_DynamicStoragePtr

// @f4 0x14154bad0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:761
namespace ns_hkcdDynamicTree_Tree_copyTo_DynamicStoragePtr {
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

// src: shared decorated symbol
template <>
template <>
void Tree<DynamicStoragePtr>::copyTo(Tree<DynamicStoragePtr>& output) const
{
    typedef DynamicStoragePtr Storage;
    typedef Tree<Storage> Destination;
    typedef Storage::NodeIndex SourceIndex;
    typedef Destination::NodeIndex DestinationIndex;

    output.clear();
    output.reserveNodes(2 * this->m_numLeaves);
    if (this->m_root)
    {
        hkArray<DestinationIndex> parents;
        parents.setSize(this->m_nodes.getSize(), 0);
        hkInplaceArray<SourceIndex, 64> stack;
        // A null pending node ends the depth-first traversal.
        stack.pushBackUnchecked(0);
        hkUlong childSlot = 0;
        SourceIndex srcIndex = this->m_root;
        do
        {
            const Storage::Node& srcPtr = this->m_nodes.begin()[srcIndex];
            const DestinationIndex dstParent = parents[static_cast<int>(srcIndex)];
            const hkAabb bounds = srcPtr.m_aabb;

            const DestinationIndex index = output.allocateNode();
            Destination::Node& dstNode = output.m_nodes.begin()[index];
            dstNode.m_parent = dstParent;
            dstNode.m_aabb = bounds;
            if (dstParent)
                output.m_nodes.begin()[dstParent].m_children[childSlot] = index;
            else
                output.m_root = index;

            const SourceIndex left = srcPtr.m_children[0];
            const SourceIndex right = srcPtr.m_children[1];
            if (srcPtr.isInternal())
            {
                parents[static_cast<int>(left)] = index;
                parents[static_cast<int>(right)] = index;
                stack.pushBack(right);
                srcIndex = left;
                childSlot = 0;
            }
            else
            {
                dstNode.m_children[1] = right;
                dstNode.m_children[0] = left;
                srcIndex = stack.back();
                stack.popBack();
                childSlot = 1;
            }
        } while (srcIndex);
    }
    output.m_numLeaves = this->m_numLeaves;
    output.m_path = this->m_path;
}

} // namespace hkcdDynamicTree
}   // namespace ns_hkcdDynamicTree_Tree_copyTo_DynamicStoragePtr
