#include "f4_common.h"
#define g_vectordConstants g_vectordConstants_2
#include "hkPlanarPrelude.h"
#include "havok_base.h"
// src: PC_PDB_2019 0x141a96070
bool hkRotationd::isOrthonormal(double epsilon) const {
 hkSimdDouble64 tolerance=hkSimdDouble64::fromFloat(epsilon);
 hkSimdDouble64 one=hkSimdDouble64::getConstant<HK_QUADREAL_1>();
 if((getColumn<0>().lengthSquared<3>()-one).isGreater(tolerance))return false;
 if((getColumn<1>().lengthSquared<3>()-one).isGreater(tolerance))return false;
 if((getColumn<2>().lengthSquared<3>()-one).isGreater(tolerance))return false;
 hkVector4d cross;cross.setCross(getColumn<0>(),getColumn<1>());
 return cross.allEqual<3>(getColumn<2>(),tolerance);
}

