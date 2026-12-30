extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141f945b0
template void  hkArrayBase<class hkRefPtr<class hkReferencedObject const > >::removeAt(int);
