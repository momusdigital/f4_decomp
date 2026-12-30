extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x1415d99a0
template void  hkArrayBase<class hkVector4f>::_append(class hkMemoryAllocator &,class hkVector4f const *,int);
