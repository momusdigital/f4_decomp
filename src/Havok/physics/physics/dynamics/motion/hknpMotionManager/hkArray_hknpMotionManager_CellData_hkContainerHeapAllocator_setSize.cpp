#include "f4_common.h"
#include "hkPlanarPrelude.h"

class hknpMotionManager {
public:
    // One cell's motions.  Reasoned layout: a 16-byte struct holding an array of 4-byte ids.
    struct CellData {
        hkArray<hkUint32> m_motionIds;
    };
};

// src: PC_PDB_2019 0x141760cc0
template void hkArray<hknpMotionManager::CellData, hkContainerHeapAllocator>::setSize(int size);
