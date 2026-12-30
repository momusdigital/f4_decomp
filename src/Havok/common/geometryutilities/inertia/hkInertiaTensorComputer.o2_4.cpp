// Functions of Havok/common/geometryutilities/inertia/hkInertiaTensorComputer in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_32_hkInertiaTensorComputer
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_32_hkInertiaTensorComputer[16*4]; }

// @f4 0x141768140  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:1376
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_32_hkInertiaTensorComputer

struct InternalInertiaTensorComputer
{
    int m_C;
    hkSimdFloat32 m_P1, m_Pab, m_Paab, m_Pabb;
    hkVector4f m_P_a, m_P_b;
    hkSimdFloat32 m_Faab, m_Fbbc, m_Fcca;
    hkVector4f m_F_a, m_F_b, m_F_c;
    hkSimdFloat32 m_T0;
    hkVector4f m_T1, m_T2, m_TP;
    void computeInertialTensorInternal(const hkSimdFloat32& mass, const hkSimdFloat32& density, hkVector4f& r, hkMatrix3f& J);
};
// src: PC_PDB_2019 0x141768140
void InternalInertiaTensorComputer::computeInertialTensorInternal(const hkSimdFloat32& mass, const hkSimdFloat32& density, hkVector4f& r, hkMatrix3f& J)
{
    hkSimdFloat32 inverseVolume;
    inverseVolume.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(m_T0);
    r.setMul(inverseVolume, m_T1);
    hkVector4f squaredCenter, centerA, centerB, centerShift;
    squaredCenter.setMul(r, r);
    centerA.setPermutation<hkVectorPermutation::ZZYY>(squaredCenter);
    centerB.setPermutation<hkVectorPermutation::YXXY>(squaredCenter);
    centerShift.setAdd(centerA, centerB);
    centerShift.mul(mass);
    hkVector4f momentA, momentB, diagonal;
    momentA.setPermutation<hkVectorPermutation::ZXYW>(m_T2);
    momentB.setPermutation<hkVectorPermutation::YZXW>(m_T2);
    diagonal.setAdd(momentA, momentB);
    diagonal.mul(density);
    diagonal.sub(centerShift);
    diagonal.zeroComponent<3>();
    hkVector4f permutedCenter, offDiagonal;
    permutedCenter.setPermutation<hkVectorPermutation::YZXW>(r);
    offDiagonal.setMul(permutedCenter, r);
    offDiagonal.mul(mass);
    hkSimdFloat32 negativeDensity;
    hkSimdFloat32 zero; zero.setZero();
    negativeDensity.setSub(zero, density);
    offDiagonal.addMul(negativeDensity, m_TP);
    hkVector4f c0, c1, c2;
    c0.setPermutation<hkVectorPermutation::XXZZ>(offDiagonal);
    c1.setPermutation<hkVectorPermutation::XXYY>(offDiagonal);
    c2.setPermutation<hkVectorPermutation::ZYZW>(offDiagonal);
    hkVector4fComparison maskX; maskX.set<hkVector4ComparisonMask::MASK_X>();
    J.getColumn<0>().setSelect(maskX, diagonal, c0);
    hkVector4fComparison maskY; maskY.set<hkVector4ComparisonMask::MASK_Y>();
    J.getColumn<1>().setSelect(maskY, diagonal, c1);
    J.getColumn<2>().setSelect<hkVector4ComparisonMask::MASK_ZW>(diagonal, c2);
}
#pragma pop_macro("HK_MASKTOCMP_F")
