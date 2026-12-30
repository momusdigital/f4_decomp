extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141639810
template class hkArray<class hkStringPtr,struct hkContainerHeapAllocator> &  hkArray<class hkStringPtr,struct hkContainerHeapAllocator>::operator=(class hkArray<class hkStringPtr,struct hkContainerHeapAllocator> const &);
