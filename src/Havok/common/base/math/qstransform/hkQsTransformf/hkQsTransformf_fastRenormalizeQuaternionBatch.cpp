#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"


// src: PC_PDB_2019 0x1418715f0
void hkQsTransformf::fastRenormalizeQuaternionBatch(hkQsTransformf* poseOut, hkUint32 numTransforms)
{
    const hkUint32 numBlocks = numTransforms >> 2;
    for (hkUint32 i = 0; i < numBlocks; i++) {
        hkVector4f dots;
        hkVector4UtilImpl<hkFloat32>::dot4_4vs4(poseOut[0].m_rotation.m_vec, poseOut[0].m_rotation.m_vec, poseOut[1].m_rotation.m_vec, poseOut[1].m_rotation.m_vec,
                                                poseOut[2].m_rotation.m_vec, poseOut[2].m_rotation.m_vec, poseOut[3].m_rotation.m_vec, poseOut[3].m_rotation.m_vec, dots);
        hkVector4f invLength;
        invLength.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(dots);
        poseOut[0].m_rotation.m_vec.mul(invLength.getComponent<0>());
        poseOut[1].m_rotation.m_vec.mul(invLength.getComponent<1>());
        poseOut[2].m_rotation.m_vec.mul(invLength.getComponent<2>());
        poseOut[3].m_rotation.m_vec.mul(invLength.getComponent<3>());
        poseOut += 4;
    }
    const hkUint32 rest = numTransforms & 3;
    for (hkUint32 i = 0; i < rest; i++)
        poseOut[i].m_rotation.normalize();
}
