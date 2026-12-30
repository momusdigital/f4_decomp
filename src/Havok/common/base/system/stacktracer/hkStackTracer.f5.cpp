// Functions of Havok/common/base/system/stacktracer/hkStackTracer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"

// @f4 0x1418e48f0  Havok/common/base/system/stacktracer/hkStackTracer.cpp:96
namespace hkStackTracer
{
    struct CallTreeNode
    {
        unsigned char data[1];
    };

    struct CallTreeArrayBase
    {
        CallTreeNode* m_data;
        int m_size;
        int m_capacityAndFlags;
    };

    struct CallTree
    {
        CallTreeArrayBase m_nodes;
        hkMemoryAllocator* m_allocator;
        int m_rootNode;
        int m_firstFreeNode;

        void swap(CallTree& rhs);
    };
}

// The capacity-and-flags word for an array that now owns a buffer of the given capacity: an empty one must not
// deallocate.
static int capacityOrFlag(int iCapacity)
{
    return iCapacity ? iCapacity : int(0x80000000);
}

namespace hkAlgorithm
{
    // Exchanges two values.
    template <typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }
}

// src: PC_PDB_2019 0x1418e48f0
void hkStackTracer::CallTree::swap(hkStackTracer::CallTree& rhs)
{
    CallTreeNode* lhsData = m_nodes.m_data;
    int lhsSize = m_nodes.m_size;
    int lhsCapacity = m_nodes.m_capacityAndFlags & 0x3fffffff;
    int rhsSize = rhs.m_nodes.m_size;
    int rhsCapacity = rhs.m_nodes.m_capacityAndFlags & 0x3fffffff;

    int newLhsCapacity = capacityOrFlag(rhsCapacity);
    CallTreeArrayBase& kNodes = m_nodes;
    kNodes.m_data = rhs.m_nodes.m_data;
    kNodes.m_capacityAndFlags = newLhsCapacity;
    kNodes.m_size = rhsSize;
    rhs.m_nodes.m_data = lhsData;
    rhs.m_nodes.m_size = lhsSize;

    int newRhsCapacity = capacityOrFlag(lhsCapacity);
    rhs.m_nodes.m_capacityAndFlags = newRhsCapacity;

    hkAlgorithm::swap(m_rootNode, rhs.m_rootNode);
    hkAlgorithm::swap(m_firstFreeNode, rhs.m_firstFreeNode);
    hkAlgorithm::swap(m_allocator, rhs.m_allocator);
}
