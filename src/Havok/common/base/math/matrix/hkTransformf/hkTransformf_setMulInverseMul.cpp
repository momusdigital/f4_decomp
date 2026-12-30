#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
// src: PC_PDB_2019 0x141507bd0
void hkTransformf::setMulInverseMul(hkTransformf const& bTa,hkTransformf const& bTc){
 hkVector4fUtil::rotateInversePoints(bTa.getRotation(),&bTc.getColumn<0>(),3,&getColumn(0));
 hkVector4f offset;offset.setSub(bTc.getTranslation(),bTa.getTranslation());
 m_translation._setRotatedInverseDir(bTa.getRotation(),offset);
}

