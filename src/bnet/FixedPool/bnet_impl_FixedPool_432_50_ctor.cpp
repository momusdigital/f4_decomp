// src: PC_PDB_2019 0x1425e8bc0
#include "f4_common.h"

namespace bnet {

// sdk/bethesdanet/bnet-sdk-cpp/include/allocator.h:15 - 16 bytes, two function pointers.
// Forward-declared only: the standards refuse a local definition of a shared type.
class Allocator;

// bnet::Allocator::Allocator(const bnet::Allocator&) - the SDK's copy constructor.
void bnet_Allocator_ctor(void* dst, const Allocator& src);

namespace _impl {

// sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/pool.h:18 - the pool interface, 8 bytes.
// Its destructor is non-trivial, so a constructor that runs after it has something to unwind.
class IPoolInterface {
public:
    virtual ~IPoolInterface();
};

// A fixed pool: Count elements of ElemSize bytes, with a free list pointing at each one.
template <int ElemSize, int Count>
class FixedPool : public IPoolInterface {
public:
    FixedPool(const Allocator& a);

private:
    struct Element {
        char m_data[ElemSize];
    };

    unsigned char m_Allocator[16];   // +0x008, filled by the SDK copy constructor
    Element m_Elements[Count];       // +0x018
    Element* m_Free[Count];          // +0x5478
    int m_Count;                     // +0x5608
    int m_Pad;                       // +0x560c
};

template <int ElemSize, int Count>
FixedPool<ElemSize, Count>::FixedPool(const Allocator& a)
{
    bnet_Allocator_ctor(m_Allocator, a);

    m_Count = 0;
    m_Pad = 0;

    for (int i = 0; i < Count; i++)
        m_Free[i] = &m_Elements[i];
}

template class FixedPool<432, 50>;

}

}
