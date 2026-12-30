// Functions of Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" {
extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hknpHeightFieldShape[64];
}

// @f4 0x1414f64b0  Havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshapeutils.inl:302
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
#define g_vectorfConstants g_vectorfConstants_2

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape

struct hknpQueryAabbNmpUtil {
  static unsigned checkOverlapWithNmp(const hkAabb &query, const hkAabb &child,
                                      hkAabb *nmp);
  template <int Mode>
  static __forceinline unsigned overlaps(const hkAabb &query,
                                         const hkAabb &child, hkAabb *nmp) {
    if (Mode)
      return checkOverlapWithNmp(query, child, nmp);
    return child.overlaps(query);
  }
};
namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
  hkAabb m_aabb;
  int m_level, m_x, m_z;
  float m_minSquaredDist;
};

// src: PC_PDB_2019 0x1414f64b0
template <int Mode>
void descendQuadTreeWithAabb(QuadTreeWalkerStackElement *stack, int &stackSize,
                             const hkAabb &aabb, const hkVector4f &minY,
                             const hkVector4f &maxY, int x, int z,
                             int nextlevel, const hkAabb &intAabb,
                             hkAabb *nmpInOut) {
  --stackSize;
  hkVector4f center;
  aabb.getCenter(center);
  hkVector4fComparison mask0, mask1, mask2, mask3;
  hkAabb aabb0, aabb1, aabb2, aabb3;
  mask3.set(hkVector4ComparisonMask::MASK_Z);
  mask2.set(hkVector4ComparisonMask::MASK_XZ);
  mask1.set(hkVector4ComparisonMask::MASK_X);
  mask0.set(hkVector4ComparisonMask::MASK_NONE);
  aabb0.m_min.setSelect(mask0, center, aabb.m_min);
  aabb0.m_max.setSelect(mask0, aabb.m_max, center);
  aabb0.m_min.setComponent<1>(minY.getComponent<0>());
  aabb0.m_max.setComponent<1>(maxY.getComponent<0>());
  aabb1.m_min.setSelect(mask1, center, aabb.m_min);
  aabb1.m_max.setSelect(mask1, aabb.m_max, center);
  aabb1.m_min.setComponent<1>(minY.getComponent<1>());
  aabb1.m_max.setComponent<1>(maxY.getComponent<1>());
  aabb2.m_min.setSelect(mask2, center, aabb.m_min);
  aabb2.m_max.setSelect(mask2, aabb.m_max, center);
  aabb2.m_min.setComponent<1>(minY.getComponent<2>());
  aabb2.m_max.setComponent<1>(maxY.getComponent<2>());
  aabb3.m_min.setSelect<hkVector4ComparisonMask::MASK_Z>( center, aabb.m_min);
  aabb3.m_max.setSelect(mask3, aabb.m_max, center);
  aabb3.m_min.setComponent<1>(minY.getComponent<3>());
  aabb3.m_max.setComponent<1>(maxY.getComponent<3>());
  if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb0, nmpInOut)) {
    QuadTreeWalkerStackElement &newElement = stack[stackSize++];
    newElement.m_level = nextlevel;
    newElement.m_x = 2 * x;
    newElement.m_z = 2 * z;
    newElement.m_aabb = aabb0;
  }
  if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb1, nmpInOut)) {
    QuadTreeWalkerStackElement &newElement = stack[stackSize++];
    newElement.m_level = nextlevel;
    newElement.m_x = 2 * x + 1;
    newElement.m_z = 2 * z;
    newElement.m_aabb = aabb1;
  }
  if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb2, nmpInOut)) {
    QuadTreeWalkerStackElement &newElement = stack[stackSize++];
    newElement.m_level = nextlevel;
    newElement.m_x = 2 * x + 1;
    newElement.m_z = 2 * z + 1;
    newElement.m_aabb = aabb2;
  }
  if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb3, nmpInOut)) {
    QuadTreeWalkerStackElement &newElement = stack[stackSize++];
    newElement.m_level = nextlevel;
    newElement.m_x = 2 * x;
    newElement.m_z = 2 * z + 1;
    newElement.m_aabb = aabb3;
  }
}

template void descendQuadTreeWithAabb<1>(QuadTreeWalkerStackElement *stack,
                                         int &stackSize, const hkAabb &aabb,
                                         const hkVector4f &minY,
                                         const hkVector4f &maxY, int x, int z,
                                         int nextlevel, const hkAabb &intAabb,
                                         hkAabb *nmpInOut);
} // namespace hknpHeightFieldShapeUtils
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
