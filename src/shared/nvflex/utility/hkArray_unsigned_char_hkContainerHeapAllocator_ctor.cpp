extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x14027df60
template  hkArray<unsigned char,struct hkContainerHeapAllocator>::hkArray(int,unsigned char const &);
