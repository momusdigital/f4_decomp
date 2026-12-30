#include "f4_common.h"
#include "hkPlanarPrelude.h"

template <typename T>
struct hkLifoArray
{
    T* m_data;
    int m_size;
    int m_capacity;

    T& operator[](int i) { return m_data[i]; }
    T& back() { return m_data[m_size - 1]; }
    void popBack() { m_size--; }
};

struct hkLifoNonLifoFree
{
    void* m_start;
    void* m_end;
    int m_size;
};

// Layout of hkLifoAllocator's private implementation block.
struct hkLifoImplState
{
    hkLifoArray<hkLifoNonLifoFree> m_nonLifoFrees;
    hkLifoArray<void*> m_slabs;
    int m_numExternalAllocations;
};

#define IMPL reinterpret_cast<hkLifoImplState*>(m_impl)

// src: PC_PDB_2019 0x141507060
void hkLifoAllocator::popNonLifoFrees()
{
    void* cur = m_cur;
    for (int i = IMPL->m_nonLifoFrees.m_size - 1; i >= 0; --i)
    {
        if (IMPL->m_nonLifoFrees[i].m_end != cur)
            break;
        cur = IMPL->m_nonLifoFrees[i].m_start;
        IMPL->m_nonLifoFrees.popBack();
    }
    while (IMPL->m_slabs.m_size > 1)
    {
        if (cur == IMPL->m_slabs.back() || hkUlong(cur) - hkUlong(IMPL->m_slabs.back()) > hkUlong(m_slabSize))
        {
            if (m_cachedEmptySlab)
            {
                m_slabAllocator->blockFree(m_cachedEmptySlab, m_slabSize);
                IMPL->m_numExternalAllocations--;
            }
            m_cachedEmptySlab = IMPL->m_slabs.back();
            IMPL->m_slabs.popBack();
        }
        else
            break;
    }
    m_cur = cur;
    m_end = IMPL->m_slabs.m_size ? static_cast<char*>(IMPL->m_slabs.back()) + m_slabSize : 0;
    m_firstNonLifoEnd = IMPL->m_nonLifoFrees.m_size ? IMPL->m_nonLifoFrees.back().m_end : 0;
}

#undef IMPL
