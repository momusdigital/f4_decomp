// Functions of Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintMxCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "types/hclVolumeConstraintMx.h"

// @f4 0x141f91670  Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintMx.cxx:169
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef g_vectorfConstants
#undef hkSse_floatThree
#undef hkSse_floatHalf

extern const hkFloat32 real_34000000;


// src: PC_PDB_2019 0x141f91670
void hclVolumeConstraintMx::_extractFrameRotation(hkTransformf& instanceTransform, hkMatrix3f& rigidTransform,
                                                 hkMatrix3f& cachedEigenVec) const
{
    const hkVector4f regularization = hkVector4f::getConstant<HK_QUADREAL_EPS>();
    hkMatrix3f rigidTransformTrans = rigidTransform;
    rigidTransformTrans.transpose();

    hkMatrix3f m;
    m.setMul(rigidTransformTrans, rigidTransform);

    hkVector4f eigenVal;
    m.diagonalizeSymmetricWarmStart(cachedEigenVec, eigenVal, 20, real_34000000);
    eigenVal.setAbs(eigenVal);

    hkVector4f singularValues;
    singularValues.setSqrt(eigenVal);
    singularValues.add(regularization);

    hkVector4f diagonalX = singularValues;
    hkVector4f diagonalY = singularValues;
    hkVector4f diagonalZ = singularValues;
    diagonalX.mul(hkVector4f::getConstant<HK_QUADREAL_1000>());
    diagonalY.mul(hkVector4f::getConstant<HK_QUADREAL_0100>());
    diagonalZ.mul(hkVector4f::getConstant<HK_QUADREAL_0010>());

    hkMatrix3f eigenValSq;
    eigenValSq.setCols(diagonalX, diagonalY, diagonalZ);

    hkMatrix3f cachedEigenVecTrans = cachedEigenVec;
    cachedEigenVecTrans.transpose();

    hkMatrix3f symmetricInv;
    symmetricInv.setMul(eigenValSq, cachedEigenVecTrans);
    symmetricInv.setMul(cachedEigenVec, symmetricInv);
    symmetricInv.invertSymmetric();

    hkRotationf rotation;
    rotation.setMul(rigidTransform, symmetricInv);
    instanceTransform.setRotation(rotation);
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
