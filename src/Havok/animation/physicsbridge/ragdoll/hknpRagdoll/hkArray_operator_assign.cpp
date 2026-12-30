extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x1418dd740
template class hkArray<class hkRefPtr<class hkReferencedObject const >,struct hkContainerHeapAllocator> &  hkArray<class hkRefPtr<class hkReferencedObject const >,struct hkContainerHeapAllocator>::operator=(class hkArray<class hkRefPtr<class hkReferencedObject const >,struct hkContainerHeapAllocator> const &);
