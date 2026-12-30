extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

namespace hkcdConvexCellsCollection
{
struct CellIdDiscriminant
{
};
}

// src: PC_PDB_2019 0x141fdcfe0
template void hkArray<hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int);
