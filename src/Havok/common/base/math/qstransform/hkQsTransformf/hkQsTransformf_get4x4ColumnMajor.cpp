#include "f4_common.h"
#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"
#include "havok_base.h"
// src: PC_PDB_2019 0x141871270
void hkQsTransformf::get4x4ColumnMajor(float* d) const {
 hkRotationf rotMatrix;rotMatrix.set(m_rotation);
 hkMatrix3f scaMatrix;scaMatrix.setDiagonalMul(m_scale,hkMatrix3f::getIdentity());
 hkRotationf rotSca;rotSca.setMul(rotMatrix,scaMatrix);
 hkTransformf temp;
 temp.getRotation()=rotSca;
 temp.setTranslation(m_translation);
 temp.get4x4ColumnMajor(d);
}

