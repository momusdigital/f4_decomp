// Functions of Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/hkCriticalSection.h"

// @f4 0x14183a8f0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:1523
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PDB 1.10.155 (hkcdFourAabb, hkcdSimdTree::Node, hkcdSimdTree, hkcdDynamicSimdTree::Location,
//      hkcdDynamicSimdTree::ThreadContext and hkcdDynamicSimdTree: their members, bases, sizes and
//      virtual slots; the member bodies below are the game's inline bodies)

// src: PDB 1.10.155 (hkcdFourAabb: the size, 0x60, and its members)
struct hkcdFourAabb
{
    void setEmpty()
    {
        m_lx.setConstant<HK_QUADREAL_MAX>();
        m_ly.setConstant<HK_QUADREAL_MAX>();
        m_lz.setConstant<HK_QUADREAL_MAX>();
        m_hx.setConstant<HK_QUADREAL_MINUS_MAX>();
        m_hy.setConstant<HK_QUADREAL_MINUS_MAX>();
        m_hz.setConstant<HK_QUADREAL_MINUS_MAX>();
    }

    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};




// src: PDB 1.10.155 (hkcdSimdTree: the base, the size, 0x18, its member and virtual slot 2, and
//      hkcdSimdTree::Node: the base, the size, 0x70, and its member)
struct hkcdSimdTree : public hkBaseObject
{
    struct Node : public hkcdFourAabb
    {
        void clear()
        {
            setEmpty();
            m_data[0] = m_data[1] = m_data[2] = m_data[3] = 0;
        }

        hkUint32 m_data[4];
    };

    virtual ~hkcdSimdTree();
    virtual void checkIntegrity() const;

    hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

// src: PDB 1.10.155 (hkcdDynamicSimdTree: the base, the size, 0x288, its members, and
//      hkcdDynamicSimdTree::Location: its bit fields; hkcdDynamicSimdTree::ThreadContext: its base)
struct hkcdDynamicSimdTree : public hkcdSimdTree
{
    struct Location
    {
        void clear()
        {
            m_node = 0;
            m_child = 0;
        }

        bool isValid() const { return m_node != 0; }

        unsigned int m_node : 30;
        unsigned int m_child : 2;
    };

    struct ThreadContext : public hkInplaceArray<int, 64, hkContainerHeapAllocator>
    {
    };

    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeLeaves;
    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeNodes;
    hkArray<Location, hkContainerHeapAllocator> m_nodesParents;
    hkArray<Location, hkContainerHeapAllocator> m_leavesLocations;
    hkCriticalSection m_allocationLock;
    int m_numAllocations;

    // src: PC_PDB_2019 0x14183a8f0
    void initializeThreadContexts(ThreadContext* contexts, int numContexts, int reserve);
};

// src: PC_PDB_2019 0x14183a8f0
void hkcdDynamicSimdTree::initializeThreadContexts(ThreadContext* contexts, int numContexts, int reserve)
{
    const int blockSize = m_freeNodes.getSize() / numContexts;
    for (int i = 0; i < numContexts; i++)
    {
        contexts[i].append(&m_freeNodes[i * blockSize], blockSize);
    }

    for (int i = blockSize * numContexts; i < m_freeNodes.getSize(); i++)
    {
        contexts[i % numContexts].pushBack(m_freeNodes[i]);
    }

    m_freeNodes.clear();

    for (int i = 0; i < numContexts; i++)
    {
        const int leftOvers = reserve - contexts[i].getSize();
        if (leftOvers > 0)
        {
            const int firstIndex = m_nodes.getSize();
            hkcdSimdTree::Node* nodes = m_nodes.expandBy(leftOvers);
            Location* locations = m_nodesParents.expandBy(leftOvers);
            for (int j = 0; j < leftOvers; j++)
            {
                nodes[j].clear();
                locations[j].clear();
                contexts[i].pushBack(firstIndex + j);
            }
        }
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
