#include "f4_common.h"

// src: PC_PDB_2019 0x141961010

class hkMemoryAllocator
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Deallocate(void* apData, unsigned int auiSize);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct PoolBlock
{
    unsigned char m_data[0xC08];
    PoolBlock* m_pPrev;
    PoolBlock* m_pNext;
    unsigned char m_tail[8];
};

template <unsigned int kBlockSize>
class PoolAllocator
{
public:
    ~PoolAllocator()
    {
        while (m_pFirst)
        {
            PoolBlock* pNode = m_pFirst;

            if (pNode->m_pPrev)
                pNode->m_pPrev->m_pNext = pNode->m_pNext;
            else
                m_pFirst = pNode->m_pNext;

            if (pNode->m_pNext)
                pNode->m_pNext->m_pPrev = pNode->m_pPrev;

            hkMemoryAllocator& alloc = hkContainerHeapAllocator_s_alloc;
            alloc.Deallocate(pNode, 0xC20);
        }
    }

    PoolBlock* m_pFirst;
};

template class PoolAllocator<0xC20>;

