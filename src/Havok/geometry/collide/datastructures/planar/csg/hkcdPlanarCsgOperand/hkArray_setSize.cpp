extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

namespace hkcdPlanarGeometryPolygonCollection
{
struct PolygonIdDiscriminant
{
};
}

// src: PC_PDB_2019 0x141f05730
template void hkArray<hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int);
