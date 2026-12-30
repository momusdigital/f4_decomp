// hkbKeyframeBonesModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbModifier.h"

class hkStringPtr;
class hkbCharacter;

class hkbKeyframeBonesModifier : public hkbModifier
{
public:
    virtual ~hkbKeyframeBonesModifier();
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    void setKeyframedBone(int);

    __declspec(align(8)) uint8_t m_keyframeInfo[0x10];   // hkArray<hkbKeyframeBonesModifier::KeyframeInfo,hkContainerHeapAllocator>, 0x58
    __declspec(align(8)) uint8_t m_keyframedBonesList[0x8];   // hkRefPtr<hkbBoneIndexArray>, 0x68
};   // 0x70
