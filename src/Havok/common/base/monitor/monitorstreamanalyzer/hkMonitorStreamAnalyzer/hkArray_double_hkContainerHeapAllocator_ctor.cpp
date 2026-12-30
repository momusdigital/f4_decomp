extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141aa5c50
template  hkArray<double,struct hkContainerHeapAllocator>::hkArray(int,double const &);
