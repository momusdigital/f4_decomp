extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

namespace hkMemoryResourceHandle
{
struct ExternalLink
{
    hkStringPtr m_a;
    hkStringPtr m_b;
};
}

// src: PC_PDB_2019 0x141efb2a0
template void hkArrayBase<hkMemoryResourceHandle::ExternalLink>::removeAt(int);
