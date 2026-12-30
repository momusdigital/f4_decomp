extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141f6a730
template void  hkArray<class hkArray<short,struct hkContainerHeapAllocator>,struct hkContainerHeapAllocator>::setSize(int);
