#include "f4_common.h"

// src: PC_PDB_2019 0x1420abd90

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

struct RootDesc
{
    void* pObject;          // 0x00
    unsigned int Count;     // 0x08
    unsigned int Unk0C;     // 0x0C
};

template <unsigned int N>
class RefCountCollector
{
public:
    unsigned __int64 GetRootsCount(unsigned int uptoGen) const;

    unsigned char m_refCountBase[0x10];  // 0x00
    RootDesc Roots[3];                   // 0x10
};

template <unsigned int N>
unsigned __int64 RefCountCollector<N>::GetRootsCount(unsigned int uptoGen) const
{
    unsigned __int64 total = 0;
    for (unsigned int i = 0; i <= uptoGen; ++i)
        total += Roots[i].Count;
    return total;
}

template class RefCountCollector<328>;

}
}
}
