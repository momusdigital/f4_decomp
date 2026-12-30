extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

struct hkMemoryResourceContainer : hkReferencedObject
{
};

// src: PC_PDB_2019 0x141efb3d0
template void hkArrayBase<hkRefPtr<hkMemoryResourceContainer> >::removeAtAndCopy(int);
