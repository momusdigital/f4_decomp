// hkaNpRagdollPenetrationDetector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkaNpRagdollPenetrationDetector : public hkReferencedObject
{
public:
    // src: PC_PDB_2019
    enum BonePenetrationStatus
    {
        HK_NOP,
        HK_YESP,
        HK_YESP_DESCENDANT,
    };

    virtual ~hkaNpRagdollPenetrationDetector();
    void resetBoneStates();

    __declspec(align(8)) uint8_t m_setup[0x10];   // hkaNpRagdollPenetrationDetector::Setup, 0x10
    int m_numBones;   // 0x20
    __declspec(align(8)) uint8_t m_boneStates[0x10];   // hkArray<enum hkaNpRagdollPenetrationDetector::BonePenetrationStatus,hkContainerHeapAllocat, 0x28
    hkBool m_ragdollIsOut;   // 0x38
};   // 0x40
