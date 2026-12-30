extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

namespace hkResource
{
struct Import
{
    unsigned __int64 m_a;
    unsigned __int64 m_b;
};
}

// src: PC_PDB_2019 0x141940a50
template void hkArrayBase<hkResource::Import>::removeAt(int);
