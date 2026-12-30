extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141639330
template class hkArray<float,struct hkContainerHeapAllocator> &  hkArray<float,struct hkContainerHeapAllocator>::operator=(class hkArray<float,struct hkContainerHeapAllocator> const &);
