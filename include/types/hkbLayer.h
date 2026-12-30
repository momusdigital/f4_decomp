// hkbLayer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbBindable.h"

class hkbGenerator;

class hkbLayer : public hkbBindable
{
public:
    virtual ~hkbLayer();

    hkbGenerator *m_generator;   // 0x30
    float m_weight;   // 0x38
    __declspec(align(8)) uint8_t m_boneWeights[0x8];   // hkRefPtr<hkbBoneWeightArray>, 0x40
    float m_fadeInDuration;   // 0x48
    float m_fadeOutDuration;   // 0x4c
    int m_onEventId;   // 0x50
    int m_offEventId;   // 0x54
    hkBool m_onByDefault;   // 0x58
    hkBool m_useMotion;   // 0x59
    hkBool m_forceFullFadeDurations;   // 0x5a
};   // 0x60
