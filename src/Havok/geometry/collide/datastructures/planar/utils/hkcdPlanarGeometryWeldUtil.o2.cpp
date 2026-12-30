// Functions of Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometryWeldUtil in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometryWeldUtil
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdPlanarGeometryWeldUtil[64];

// @f4 0x141ffd910  Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometryWeldUtil.cpp:34
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("hkVector4Comparison_maskToFirstIndex")

#define hkVector4Comparison_maskToFirstIndex hkVector4Comparison_maskToFirstIndex_2
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometryWeldUtil

namespace hkcdPlaneWeldUtilImpl {
// src: PC_PDB_2019 0x141ffd910
void approximateNormal(const hkcdPlanarGeometryPrimitives::Plane &plane,
                       hkIntVector &planeNormalOut) {
  hkInt64Vector4 vNrm;
  plane.getExactNormal(vNrm);
  hkInt64Vector4 vAbsNrm;
  vAbsNrm.setAbs(vNrm);
  const hkInt64 dominant =
      vNrm.getComponent(vAbsNrm.getIndexOfMaxComponent<3>());
  const int amount =
      33 - hkMath::countLeadingZeros<hkUint64>(hkMath::abs(dominant));
  const int shift = amount > 0 ? amount : 0;
  if (dominant < 0)
    vNrm.setNeg<4>(vNrm);
  planeNormalOut.set((int)(vNrm.getComponent<0>() >> shift),
                     (int)(vNrm.getComponent<1>() >> shift),
                     (int)(vNrm.getComponent<2>() >> shift), 0);
}
} // namespace hkcdPlaneWeldUtilImpl
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("hkVector4Comparison_maskToFirstIndex")
