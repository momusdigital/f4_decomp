// hkaAnimationBinding: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkStringPtr.h"

class hkaAnimationBinding : public hkReferencedObject
{
public:
    virtual ~hkaAnimationBinding();
    bool isMonotonic() const;

    hkStringPtr m_originalSkeletonName;   // 0x10
    __declspec(align(8)) uint8_t m_animation[0x8];   // hkRefPtr<hkaAnimation>, 0x18
    __declspec(align(8)) uint8_t m_transformTrackToBoneIndices[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_floatTrackToFloatSlotIndices[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_partitionIndices[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x40
    uint8_t m_blendHint[0x1];   // hkEnum<enum hkaAnimationBinding::BlendHint,signed char>, 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static short findTrackIndexFromBoneIndex(short, int, const short *);
    short findTrackIndexFromBoneIndex(short) const;
    void setIdentity();
};   // 0x58
