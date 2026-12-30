#include "f4_common.h"
#define hkSse_sinCoeff0 hkMath_hkSse_sinCoeff0
#define hkSse_sinCoeff1 hkMath_hkSse_sinCoeff1
#define hkSse_sinCoeff2 hkMath_hkSse_sinCoeff2
#define hkSse_cosCoeff0 hkMath_hkSse_cosCoeff0
#define hkSse_cosCoeff1 hkMath_hkSse_cosCoeff1
#define hkSse_cosCoeff2 hkMath_hkSse_cosCoeff2
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_fourOverPi hkMath_hkSse_fourOverPi
#define hkSse_DP1 hkMath_hkSse_DP1
#define hkSse_DP2 hkMath_hkSse_DP2
#define hkSse_DP3 hkMath_hkSse_DP3
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_intOne hkMath_hkSse_intOne
#include "hkPlanarPrelude.h"
#include "havok_base.h"
// src: PC_PDB_2019 0x14169a0d0
void hkQuaternionf::setAxisAngle(hkVector4fParameter axis,hkSimdFloat32Parameter angle){
 hkSimdFloat32 halfAngle=angle*hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
 hkSimdFloat32 sine,cosine;
 hkVector4fUtil::sinCos(halfAngle,sine,cosine);
 hkVector4f imaginary; imaginary.setMul(axis,sine);
 m_vec.setXYZ_W(imaginary,cosine);
}


