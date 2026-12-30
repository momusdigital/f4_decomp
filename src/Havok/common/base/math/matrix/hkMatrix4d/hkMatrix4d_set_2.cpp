#include "f4_common.h"
#include "hkPlanarPrelude.h"

extern const hkQuadDouble64 g_vectordConstants_3_xy_m128d_f64_0;   // g_vectordConstants[HK_QUADREAL_1]: 1.0 in all four lanes

// src: PC_PDB_2019 0x141a7db00
void hkMatrix4d::set(const hkQsTransformd& qst)
{
	hkRotationd rotMatrix;
	rotMatrix.set(qst.m_rotation);
	hkVector4d c0; c0.setMul(rotMatrix.getColumn<0>(), qst.m_scale.getComponent<0>());
	hkVector4d c1; c1.setMul(rotMatrix.getColumn<1>(), qst.m_scale.getComponent<1>());
	hkVector4d c2; c2.setMul(rotMatrix.getColumn<2>(), qst.m_scale.getComponent<2>());
	m_col0.setXYZ_0(c0);
	m_col1.setXYZ_0(c1);
	m_col2.setXYZ_0(c2);
	m_col3.setXYZ_W(qst.m_translation, hkSimdDouble64::convert(g_vectordConstants_3_xy_m128d_f64_0.xy));
}
