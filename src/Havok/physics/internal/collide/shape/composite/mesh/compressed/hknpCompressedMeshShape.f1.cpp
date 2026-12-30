// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1415e7700  Havok/geometry/internal/algorithms/closestpoint/hkcdclosestpointlineline.inl:11
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
// src: PC_PDB_2019 0x1415e7700
unsigned hkcdClosestPointLineLine(hkVector4f const& A,hkVector4f const& dA,hkVector4f const& B,hkVector4f const& dB,hkSimdFloat32& t,hkSimdFloat32& u){
 hkVector4f d12;d12.setSub(B,A);
 hkSimdFloat32 R=dA.dot<3>(dB);
 hkSimdFloat32 S1=dA.dot<3>(d12);
 hkSimdFloat32 S2=dB.dot<3>(d12);
 hkSimdFloat32 D1=dA.dot<3>(dA);
 hkSimdFloat32 D2=dB.dot<3>(dB);
 hkSimdFloat32 numer=S1*D2-S2*R;
 hkSimdFloat32 denom=D1*D2-R*R;
 hkSimdFloat32 epsFactor=hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()*hkSimdFloat32::getConstant<HK_QUADREAL_8>();
 hkSimdFloat32 epsilon=(D1*D2+R*R)*epsFactor;
 hkVector4fComparison mask=denom.greater(epsilon);
 t=numer/denom;
 t.setSelect(mask,t,hkSimdFloat32::getConstant<HK_QUADREAL_1>());
 u=(t*R-S2)/D2;
 return mask.anyIsSet();
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
