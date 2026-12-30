extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

struct hkMeshTexture : hkReferencedObject
{
};

// src: PC_PDB_2019 0x141f5ace0
template void hkArrayBase<hkRefPtr<hkMeshTexture> >::_spliceInto(hkMemoryAllocator &, int, int, hkRefPtr<hkMeshTexture> const *, int);
