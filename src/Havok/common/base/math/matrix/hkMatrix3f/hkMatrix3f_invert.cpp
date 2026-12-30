#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
// src: PC_PDB_2019 0x14169c5f0
hkResult hkMatrix3f::invert(hkFloat32 epsilon){
 hkVector4f r0,r1,r2;
 r0.setCross(m_col1,m_col2);
 r1.setCross(m_col2,m_col0);
 r2.setCross(m_col0,m_col1);
 hkSimdFloat32 determinant=m_col0.dot<3>(r0);
 hkSimdFloat32 eps=hkSimdFloat32::fromFloat(epsilon);
 hkSimdFloat32 absDet;absDet.setAbs(determinant);
 if(absDet.isGreater(eps*eps*eps)){
  hkSimdFloat32 dinv;dinv.setReciprocal(determinant);
  m_col0.setMul(dinv,r0);
  m_col1.setMul(dinv,r1);
  m_col2.setMul(dinv,r2);
  transpose();return HK_SUCCESS;
 }
 return HK_FAILURE;
}
