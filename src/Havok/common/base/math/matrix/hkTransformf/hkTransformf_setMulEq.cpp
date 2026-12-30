#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

// src: Havok 2013.2 hkTransformf.cpp:179, hkTransformUtil.inl:46
// src: PC_PDB_2019 0x141507cb0
void hkTransformf::setMulEq( const hkTransformf& bTc )
{
	hkTransformf aTb = *this;
	hkVector4fUtil::rotatePoints( aTb.getRotation(), &bTc.getRotation().getColumn<0>(), 4, &getRotation().getColumn<0>() );
	getTranslation().add( aTb.getTranslation() );
}
