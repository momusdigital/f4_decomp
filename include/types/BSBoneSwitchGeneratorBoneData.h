// BSBoneSwitchGeneratorBoneData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbBindable.h"

class hkbGenerator;

class BSBoneSwitchGeneratorBoneData : public hkbBindable
{
public:
    virtual ~BSBoneSwitchGeneratorBoneData();

    hkbGenerator *m_pGenerator;   // 0x30
    __declspec(align(8)) uint8_t m_spBoneWeight[0x8];   // hkRefPtr<hkbBoneWeightArray>, 0x38
};   // 0x40
