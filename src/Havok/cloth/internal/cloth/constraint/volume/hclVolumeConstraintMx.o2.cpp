// Functions of Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintMx in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclVolumeConstraintMx
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hclConstraintSet.h"
extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hclVolumeConstraintMx[16*4];

// @f4 0x1420113b0  Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintMx.cpp:52
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclVolumeConstraintMx
   // float comparison mask table

extern "C" const hkVector4f g_vectorfConstants_35_m128_f32_0;   // g_vectorfConstants[HK_QUADREAL_EPS]

void hkMatrix3f_add(hkMatrix3f& m, const hkMatrix3f& a);   // hkMatrix3f::add


class hclVolumeConstraintMx : public hclConstraintSet
{
public:
    struct FrameBatchData;
    struct FrameSingleData
    {
        hkVector4f m_frameVector;   // 00
        hkUint16 m_particleIndex;   // 10
        hkFloat32 m_weight;         // 14
    };

    void _calculateSinglesOptimalRigidTransform(const hkTransformf& instanceTransform, hkMatrix3f& rigidTransform, const hkVector4f* positionsIn) const;

    hkArray<FrameBatchData, hkContainerHeapAllocator> m_frameBatchDatas;     // 20
    hkArray<FrameSingleData, hkContainerHeapAllocator> m_frameSingleDatas;   // 30
};

// src: PC_PDB_2019 0x1420113b0
void hclVolumeConstraintMx::_calculateSinglesOptimalRigidTransform(const hkTransformf& instanceTransform, hkMatrix3f& rigidTransform, const hkVector4f* positionsIn) const
{
    hkVector4f col0 = g_vectorfConstants_35_m128_f32_0;
    hkVector4f col1 = col0;
    hkVector4f col2 = col0;

    const int numSingles = m_frameSingleDatas.getSize();
    const FrameSingleData* data = m_frameSingleDatas.begin();
    for (int i = 0; i < numSingles; i++, data++)
    {
        hkVector4f diff;
        diff.setSub(positionsIn[data->m_particleIndex], instanceTransform.getTranslation());
        const hkVector4f& frame = data->m_frameVector;
        const hkSimdFloat32 x = frame.getComponent(0);
        const hkSimdFloat32 y = frame.getComponent(1);
        const hkSimdFloat32 z = frame.getComponent(2);
        hkSimdFloat32 weight; weight.setFromFloat(data->m_weight);

        hkVector4f v;
        v.setMul(x, diff); v.mul(weight); col0.add(v);
        v.setMul(y, diff); v.mul(weight); col1.add(v);
        v.setMul(z, diff); v.mul(weight); col2.add(v);
    }

    hkMatrix3f singlesRigidTransform;
    singlesRigidTransform.setCols(col0, col1, col2);
    hkMatrix3f_add(rigidTransform, singlesRigidTransform);
}
#pragma pop_macro("HK_MASKTOCMP_F")
