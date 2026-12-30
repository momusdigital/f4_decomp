#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

namespace hkGeometryProcessing
{
    template <class T, class Allocator>
    struct HashTable
    {
        void clear()
        {
            for (int i = 0; i < m_buckets.getSize(); ++i)
            {
                m_buckets[i].clear();
            }
            m_numItems = 0;
        }

        hkArrayBase<hkArrayBase<T> > m_buckets;
        int m_numItems;
    };

    template <class T, int N, class Allocator>
    struct PoolAllocator
    {
        struct Page
        {
            uint8_t m_data[0x608];
            Page* m_prev;
            Page* m_next;
            uint64_t m_free;
        };

        Page* m_first;
    };
}

struct hkgpTriangulatorBase
{
    template <class Allocator>
    struct DefaultEdgeData
    {
    };

    template <class EdgeData>
    struct EdgeDataPolicy
    {
    };

    template <class EdgeData, class Allocator>
    struct SparseEdgeDataPolicy : public EdgeDataPolicy<EdgeData>
    {
        struct EdgeDataBox
        {
        };

        void reset();

        hkGeometryProcessing::HashTable<EdgeDataBox, Allocator>* m_edgeData;
        hkGeometryProcessing::PoolAllocator<EdgeData, 32, Allocator> m_edgeDataAllocator;
    };
};

// src: PC_PDB_2019 0x141975960
template <>
void hkgpTriangulatorBase::SparseEdgeDataPolicy<
    hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
    hkContainerHeapAllocator>::reset()
{
    typedef hkGeometryProcessing::PoolAllocator<
        hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
        32,
        hkContainerHeapAllocator>::Page Page;

    while (m_edgeDataAllocator.m_first)
    {
        Page* p = m_edgeDataAllocator.m_first;
        if (p->m_prev)
        {
            p->m_prev->m_next = p->m_next;
        }
        else
        {
            m_edgeDataAllocator.m_first = p->m_next;
        }
        if (p->m_next)
        {
            p->m_next->m_prev = p->m_prev;
        }
        hkMemoryAllocator& alloc = hkContainerHeapAllocator_s_alloc;
        alloc.blockFree(p, static_cast<int>(sizeof(Page)));
    }
    if (m_edgeData)
    {
        m_edgeData->clear();
    }
}
