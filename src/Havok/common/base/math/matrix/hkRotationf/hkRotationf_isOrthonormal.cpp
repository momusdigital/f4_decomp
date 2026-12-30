#include "f4_common.h"

#include "hkPlanarPrelude.h"
#include "havok_base.h"
// src: PC_PDB_2019 0x1416a3950
bool hkRotationf::isOrthonormal(float epsilon) const {
 hkSimdFloat32 tolerance=hkSimdFloat32::fromFloat(epsilon);
 hkSimdFloat32 one=hkSimdFloat32::getConstant<HK_QUADREAL_1>();
 if((getColumn<0>().lengthSquared<3>()-one).isGreater(tolerance))return false;
 if((getColumn<1>().lengthSquared<3>()-one).isGreater(tolerance))return false;
 if((getColumn<2>().lengthSquared<3>()-one).isGreater(tolerance))return false;
 hkVector4f cross;cross.setCross(getColumn<0>(),getColumn<1>());
 return cross.allEqual<3>(getColumn<2>(),tolerance);
}


