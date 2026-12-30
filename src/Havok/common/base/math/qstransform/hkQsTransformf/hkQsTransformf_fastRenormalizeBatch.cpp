#include "f4_common.h"
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#include "hkPlanarPrelude.h"
#include "havok_base.h"
// src: PC_PDB_2019 0x141871510
void hkQsTransformf::fastRenormalizeBatch(hkQsTransformf* poseOut,float* weight,unsigned numTransforms){
 for(unsigned i=0;i<numTransforms;++i){
  hkSimdFloat32 w,inverseWeight;
  w.setFromFloat(weight[i]);
  inverseWeight.setReciprocal<HK_ACC_23_BIT,HK_DIV_IGNORE>(w);
  poseOut[i].m_translation.mul(inverseWeight);
  poseOut[i].m_scale.mul(inverseWeight);
 }
 fastRenormalizeQuaternionBatch(poseOut,numTransforms);
}
