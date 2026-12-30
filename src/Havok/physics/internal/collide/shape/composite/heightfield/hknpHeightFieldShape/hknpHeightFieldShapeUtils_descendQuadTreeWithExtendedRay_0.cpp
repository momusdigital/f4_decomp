#define g_vectorfConstants g_vectorfConstants_2
extern "C" {
extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hknpHeightFieldShape[64];
}
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#include "hkPlanarPrelude.h"

struct hkcdRay {
  hkVector4f m_origin, m_direction, m_invDirection;
};
namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
  hkAabb m_aabb;
  int m_level, m_x, m_z;
  float m_minSquaredDist;
};
static __forceinline void orderByX(hkVector4f &a, hkVector4f &b) {
  hkVector4f left = a;
  hkVector4f right = b;
  hkVector4fComparison mask =
      right.getComponent<0>().greater(left.getComponent<0>());
  hkVector4f hi;
  hi.setSelect(mask, right, left);
  hkVector4f lo;
  lo.setSelect(mask, left, right);
  a = hi;
  b = lo;
}
static __forceinline void sortByX(hkVector4f *values) {
  orderByX(values[0], values[2]);
  orderByX(values[1], values[3]);
  orderByX(values[0], values[1]);
  orderByX(values[2], values[3]);
  orderByX(values[1], values[2]);
}
template <int Mode>
void descendQuadTreeWithExtendedRay(
    QuadTreeWalkerStackElement *stack, int &stackSize, const hkAabb &aabb,
    const hkVector4f &minY, const hkVector4f &maxY, int x, int z, int nextlevel,
    const hkcdRay &ray, const hkVector4f &rayHalfExtent,
    const hkSimdFloat32 &earlyOutHitFraction, const hkVector4f &intToFloatScale,
    const hkTransformf &heightfieldToWorld);
// src: PC_PDB_2019 0x1414f5560
template <>
void descendQuadTreeWithExtendedRay<0>(
    QuadTreeWalkerStackElement *stack, int &stackSize, const hkAabb &aabb,
    const hkVector4f &minY, const hkVector4f &maxY, int x, int z, int nextlevel,
    const hkcdRay &ray, const hkVector4f &rayHalfExtent,
    const hkSimdFloat32 &earlyOutHitFraction, const hkVector4f &intToFloatScale,
    const hkTransformf &heightfieldToWorld) {
  --stackSize;
  hkVector4f fractions[4];
  hkVector4fComparison mask[4];
  mask[0].set(hkVector4ComparisonMask::MASK_NONE);
  mask[1].set(hkVector4ComparisonMask::MASK_X);
  mask[2].set(hkVector4ComparisonMask::MASK_XZ);
  mask[3].set(hkVector4ComparisonMask::MASK_Z);
  hkAabb subAabb[4];
  hkVector4f center;
  aabb.getCenter(center);
  for (int i = 0; i < 4; ++i) {
    subAabb[i].m_min.setSelect(mask[i], center, aabb.m_min);
    subAabb[i].m_max.setSelect(mask[i], aabb.m_max, center);
    subAabb[i].m_min.setComponent<1>(minY.getComponent(i));
    subAabb[i].m_max.setComponent<1>(maxY.getComponent(i));
    hkVector4f nearPoint, farPoint, nearTime, farTime;
    nearPoint.setSub(subAabb[i].m_min, rayHalfExtent);
    farPoint.setAdd(subAabb[i].m_max, rayHalfExtent);
    nearPoint.sub(ray.m_origin);
    farPoint.sub(ray.m_origin);
    nearPoint.mul(ray.m_invDirection);
    farPoint.mul(ray.m_invDirection);
    nearTime.setMin(nearPoint, farPoint);
    farTime.setMax(nearPoint, farPoint);
    hkSimdFloat32 entry, exit;
    entry.setMax(nearTime.horizontalMax<3>(),
                 hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    exit.setMin(farTime.horizontalMin<3>(), earlyOutHitFraction);
    fractions[i].setAll(entry);
    fractions[i].setInt24W(entry <= exit ? i : 8);
  }
  sortByX(fractions);
  for (int i = 0; i < 4; ++i) {
    int index = fractions[i].getInt16W();
    if (index >= 4)
      continue;
    QuadTreeWalkerStackElement &newElement = stack[stackSize++];
    newElement.m_level = nextlevel;
    newElement.m_x = 2 * x + (((index + 1) >> 1) & 1);
    newElement.m_z = 2 * z + ((index >> 1) & 1);
    newElement.m_aabb = subAabb[index];
  }
}

} // namespace hknpHeightFieldShapeUtils
