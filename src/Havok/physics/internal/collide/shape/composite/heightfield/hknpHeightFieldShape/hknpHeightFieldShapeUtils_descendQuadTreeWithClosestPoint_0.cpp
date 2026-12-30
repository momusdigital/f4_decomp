#define g_vectorfConstants g_vectorfConstants_2
extern "C" {
extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hknpHeightFieldShape[64];
}
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#include "hkPlanarPrelude.h"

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
void descendQuadTreeWithClosestPoint(
    QuadTreeWalkerStackElement *stack, int &stackSize, const hkAabb &aabb,
    const hkVector4f &minY, const hkVector4f &maxY, int x, int z, int nextlevel,
    const hkSimdFloat32 &maxSquaredDist, const hkVector4f &cvxHalfExtent,
    const hkVector4f &cvxCenter, const hkVector4f &intToFloatScale,
    const hkTransformf &heightfieldToWorld);
// src: PC_PDB_2019 0x1414f5960
template <>
void descendQuadTreeWithClosestPoint<0>(
    QuadTreeWalkerStackElement *stack, int &stackSize, const hkAabb &aabb,
    const hkVector4f &minY, const hkVector4f &maxY, int x, int z, int nextlevel,
    const hkSimdFloat32 &maxSquaredDist, const hkVector4f &cvxHalfExtent,
    const hkVector4f &cvxCenter, const hkVector4f &intToFloatScale,
    const hkTransformf &heightfieldToWorld) {
  --stackSize;
  hkVector4f distSquared[4];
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
    hkAabb scaledAabb;
    scaledAabb.m_min.setMul(subAabb[i].m_min, intToFloatScale);
    scaledAabb.m_max.setMul(subAabb[i].m_max, intToFloatScale);
    scaledAabb.m_min.sub(cvxHalfExtent);
    scaledAabb.m_max.add(cvxHalfExtent);
    hkVector4f nearest;
    nearest.setMin(scaledAabb.m_max, cvxCenter);
    nearest.setMax(scaledAabb.m_min, nearest);
    nearest.sub(cvxCenter);
    distSquared[i].setAll(nearest.lengthSquared<3>());
    distSquared[i].setInt24W(i);
  }
  sortByX(distSquared);
  for (int i = 0; i < 4; ++i) {
    hkSimdFloat32 distSq = distSquared[i].getComponent<0>();
    if (distSq > maxSquaredDist)
      continue;
    int index = distSquared[i].getInt16W();
    QuadTreeWalkerStackElement &newElement = stack[stackSize++];
    distSq.store<1>(&newElement.m_minSquaredDist);
    newElement.m_level = nextlevel;
    newElement.m_x = 2 * x + (((index + 1) >> 1) & 1);
    newElement.m_z = 2 * z + ((index >> 1) & 1);
    newElement.m_aabb = subAabb[index];
  }
}

} // namespace hknpHeightFieldShapeUtils
