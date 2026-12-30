// hclVolumeConstraint: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclConstraintSet.h"

class hclClothInstance;
class hclSimClothInstance;
class hkMatrix3f;
class hkSimdFloat32;
class hkTransformf;
class hkVector4f;

class hclVolumeConstraint : public hclConstraintSet
{
public:
    virtual ~hclVolumeConstraint();
    virtual void apply(hclSimClothInstance *, const hclClothInstance *, int, float, bool) const;
    void _calculateFramePosition(hkTransformf &, const hkVector4f *) const;
    void _calculateFrameRotation(hkTransformf &, hkMatrix3f &, const hkVector4f *) const;
    void _applyForcesCpu(const hkTransformf &, hkVector4f *, const hkSimdFloat32 &) const;

    __declspec(align(8)) uint8_t m_frameDatas[0x10];   // hkArray<hclVolumeConstraint::FrameData,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_applyDatas[0x10];   // hkArray<hclVolumeConstraint::ApplyData,hkContainerHeapAllocator>, 0x30
};   // 0x40
