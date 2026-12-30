// hkbLayerGeneratorInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkbLayerGeneratorInternalState : public hkReferencedObject
{
public:
    virtual ~hkbLayerGeneratorInternalState();

    int m_numActiveLayers;   // 0x10
    __declspec(align(8)) uint8_t m_layerInternalStates[0x10];   // hkArray<hkbLayerGenerator::LayerInternalState,hkContainerHeapAllocator>, 0x18
    hkBool m_initSync;   // 0x28
};   // 0x30
