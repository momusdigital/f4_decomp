extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

struct hknpAction : hkReferencedObject
{
};

// src: PC_PDB_2019 0x1414d7070
template void hkArrayBase<hkRefPtr<hknpAction> >::removeAtAndCopy(int);
