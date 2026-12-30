#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometry
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// src: PC_PDB_2019 0x141651fc0
template <>
hkBool32 hkVector4f::normalizeIfNotZero<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>() {
  const hkSimdFloat32 lengthSqrd = lengthSquared<3>();
  const hkVector4fComparison less0 = (-lengthSqrd).lessZero();
  hkVector4f normThis;
  normThis.setMul(*this, lengthSqrd.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>());
  setSelect(less0, normThis, *this);
  return less0.anyIsSet();
}
