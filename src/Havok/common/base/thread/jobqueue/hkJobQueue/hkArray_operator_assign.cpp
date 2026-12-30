extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x1418f0d50
template class hkArray<class hkArray<int,struct hkContainerHeapAllocator>,struct hkContainerHeapAllocator> &  hkArray<class hkArray<int,struct hkContainerHeapAllocator>,struct hkContainerHeapAllocator>::operator=(class hkArray<class hkArray<int,struct hkContainerHeapAllocator>,struct hkContainerHeapAllocator> const &);
