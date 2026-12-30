#include "havok_base.h"
#include "shared/hkBlockStreamBase.h"


namespace BSTLocklessQueue
{
    template <class T, unsigned int Capacity, unsigned int SpinCount>
    class PtrMultiProdCons
    {
    public:
        unsigned int GetSize() const
        {
            const int write = m_write & (Capacity - 1);
            const int read = m_read & (Capacity - 1);
            if (write >= read) {
                return write - read;
            }
            return write - read + Capacity;
        }

    private:
        T* m_entries[Capacity];
        __declspec(align(128)) volatile unsigned int m_read;
        __declspec(align(128)) volatile unsigned int m_readComplete;
        __declspec(align(128)) volatile unsigned int m_write;
        __declspec(align(128)) volatile unsigned int m_writeReserve;
    };
}

template <int NumBlocks>
class bhkBlockStreamAllocator : public hkReferencedObject
{
public:
    virtual int getCapacity() const;

private:
    typedef hkBlockStreamBase::Block Block;
    BSTLocklessQueue::PtrMultiProdCons<Block, 2 * NumBlocks, 0>* m_freeBlocks;
    Block* m_blockPool;
    Block* m_extraBlocks;
    volatile unsigned int m_extraBlocksLock;
    volatile unsigned int m_bytesUsed;
};

// src: PC_PDB_2019 0x141d7d800
template <>
int bhkBlockStreamAllocator<2048>::getCapacity() const
{
    return static_cast<int>(m_bytesUsed + m_freeBlocks->GetSize() * static_cast<hk_size_t>(4096));
}

