#include "f4_common.h"
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141507a80
void hkTransformf::setMul(const hkQsTransformf& aTb, const hkTransformf& bTc)
{
	const hkTransformf* __restrict src = &bTc;
	hkRotationf rotMatrix;
	rotMatrix.set(aTb.m_rotation);
	hkMatrix3f scaMatrix;
	scaMatrix.setDiagonalMul(aTb.m_scale, hkMatrix3f::getIdentity());
	hkMatrix3f rotSca;
	rotSca.setMul(rotMatrix, scaMatrix);

	getColumn(0)._setRotatedDir(rotSca, src->getColumn<0>());
	getColumn(1)._setRotatedDir(rotSca, src->getColumn<1>());
	getColumn(2)._setRotatedDir(rotSca, src->getColumn<2>());
	getColumn(3)._setRotatedDir(rotSca, src->getColumn<3>());
	m_translation.add(aTb.m_translation);
}
