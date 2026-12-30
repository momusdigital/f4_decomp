// hclVolumeConstraintMx: class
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

class hclVolumeConstraintMx : public hclConstraintSet
{
public:
    virtual ~hclVolumeConstraintMx();
    virtual void apply(hclSimClothInstance *, const hclClothInstance *, int, float, bool) const;
    void _calculateSinglesFramePosition(hkTransformf &, const hkVector4f *) const;
    void _calculateSinglesOptimalRigidTransform(const hkTransformf &, hkMatrix3f &, const hkVector4f *) const;
    void _extractFrameRotation(hkTransformf &, hkMatrix3f &, hkMatrix3f &) const;
    void _applySinglesForces(const hkTransformf &, hkVector4f *, const hkSimdFloat32 &) const;

    __declspec(align(8)) uint8_t m_frameBatchDatas[0x10];   // hkArray<hclVolumeConstraintMx::FrameBatchData,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_frameSingleDatas[0x10];   // hkArray<hclVolumeConstraintMx::FrameSingleData,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_applyBatchDatas[0x10];   // hkArray<hclVolumeConstraintMx::ApplyBatchData,hkContainerHeapAllocator>, 0x40
    __declspec(align(8)) uint8_t m_applySingleDatas[0x10];   // hkArray<hclVolumeConstraintMx::ApplySingleData,hkContainerHeapAllocator>, 0x50
};   // 0x60
