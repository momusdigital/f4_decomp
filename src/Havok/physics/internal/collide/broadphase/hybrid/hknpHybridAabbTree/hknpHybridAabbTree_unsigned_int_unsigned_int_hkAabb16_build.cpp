#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

// The 15-bit fixed point box operations the tree builds with; the shared header carries the layout only.
namespace
{
    // src: reasoned from the coordinate averages
    inline void getCenter(const hkAabb16& box, hkUint32 center[3])
    {
        center[0] = (box.m_max[0] >> 1) + (box.m_min[0] >> 1);
        center[1] = (box.m_max[1] >> 1) + (box.m_min[1] >> 1);
        center[2] = (box.m_max[2] >> 1) + (box.m_min[2] >> 1);
    }
}

// src: PC_PDB_2019 0x141917550
template <typename KeyType, typename ValueType, typename BoundingVolumeType>
class hknpHybridAabbTree
{
public:
    // src: Node from symbols and field roles inferred from the tree layout
    struct __declspec(align(8)) Node
    {
        struct NodeDataType
        {
            unsigned int m_childIdx[2];
        };
        struct NodeLeafType
        {
            unsigned int m_leafArrayIdx;
            unsigned int m_leafFlg;
        };

        BoundingVolumeType m_volume;
        union
        {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;
    };

    struct LeafData;

    class NodeManager
    {
    public:
        void reserve(unsigned int numNodes) throw();
        Node* newNode(unsigned int& nodeIdx) throw();
        Node* getNode(unsigned int nodeIdx) { return &m_nodes[nodeIdx]; }

        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeNodeIdx;
    };

    // Q14: These calls precede or follow the lifetime of the temporary index array.
    void clear() throw();
    void build(BoundingVolumeType* volumes, ValueType* userDatas, int numObjects) throw();
    int fixupVolume(Node* node) throw();

private:
    int buildInternal(unsigned int nodeIdx, BoundingVolumeType& volume, BoundingVolumeType* volumes,
                      ValueType* userDatas, int* leafIdx, int numObjects) throw();

public:
    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

// src: PC_PDB_2019 0x141917550
template <>
void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::build(hkAabb16* volumes,
                                                                    unsigned int* userDatas,
                                                                    int numObjects) throw()
{
    if (numObjects == 0)
        return;

    clear();

    const int objPerLeafGroup = m_numObjPerLeaf >> 2;
    m_numObjects = numObjects;
    m_nodeManager.reserve(2 * (numObjects / objPerLeafGroup) + 1);
    m_nodeManager.newNode(m_rootNodeIdx);

    hkAabb16 cSpace;
    hkArray<int>::Temp leafIdx(numObjects);
    leafIdx.setSize(numObjects);

    // Q14: Keep the scalar bounds and the empty box initialized together.
    hkUint16 minZ = 0xffff;
    cSpace.m_min[2] = minZ;
    cSpace.m_min[1] = 0xffff;
    hkUint16 minY = 0xffff;
    hkUint16 minX = 0xffff;
    hkUint16 maxZ = 0;
    cSpace.m_key = 0;
    cSpace.m_max[0] = 0;
    cSpace.m_max[1] = 0;
    cSpace.m_max[2] = maxZ;
    hkUint16 maxY = 0;
    cSpace.m_min[0] = minX;
    hkUint16 maxX = 0;
    cSpace.m_key1 = 0;

    int i = 0;
    if (i < numObjects)
    {
        do
        {
            leafIdx[i] = i;

            hkUint32 c[3];
            getCenter(volumes[i], c);

            maxX = hkMath::max2(maxX, c[0]);
            maxY = hkMath::max2(maxY, c[1]);
            maxZ = hkMath::max2(maxZ, c[2]);
            minX = hkMath::min2(minX, c[0]);
            minY = hkMath::min2(minY, c[1]);
            minZ = hkMath::min2(minZ, c[2]);
            cSpace.m_min[2] = minZ;
        } while (++i < numObjects);

        // Q14: Preserve the update order when writing the accumulated bounds.
        cSpace.m_min[1] = minY;
        cSpace.m_min[0] = minX;
        cSpace.m_max[2] = maxZ;
        cSpace.m_max[1] = maxY;
        cSpace.m_max[0] = maxX;
    }

    buildInternal(m_rootNodeIdx, cSpace, volumes, userDatas, leafIdx.begin(), numObjects);
    fixupVolume(m_nodeManager.getNode(m_rootNodeIdx));
}
