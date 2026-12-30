extern "C" unsigned char hkContainerTempAllocator_s_alloc[];
#define s_alloc hkContainerTempAllocator_s_alloc
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x1418237b0
template hkArray<int, hkContainerTempAllocator>::hkArray(int, int const &);
