extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

namespace hkgpMeshBase
{
struct Edge
{
	unsigned __int64 m0;
	unsigned __int64 m1;
};
}

// src: PC_PDB_2019 0x141977800
template void hkArray<hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator>,hkContainerHeapAllocator>::setSize(int);
