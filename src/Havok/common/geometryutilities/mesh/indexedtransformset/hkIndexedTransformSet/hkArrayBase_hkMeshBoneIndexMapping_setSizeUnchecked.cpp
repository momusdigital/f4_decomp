extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

struct hkMeshBoneIndexMapping
{
	hkArray<unsigned short,hkContainerHeapAllocator> m_indices;
};

// src: PC_PDB_2019 0x141ab8310
template void hkArrayBase<hkMeshBoneIndexMapping>::setSizeUnchecked(int);
