#include "hkPlanarPrelude.h"
class hknpHeightFieldShape {
public:
  char shapeHeader[96];
  struct Bounds {
    hkVector4f m_min, m_max;
  } m_aabb;
  hkVector4f m_floatToIntScale, m_intToFloatScale;
  int m_intSizeX, m_intSizeZ;
};

namespace {
struct StackEntry {
  hkVector4f m_min, m_max;
  int m_level, m_x, m_z, m_child;
};
namespace hknpHeightFieldShapeUtils {
__forceinline void rayCastFindStartCell(StackEntry &startOut,
                                        const hkVector4f &from,
                                        const hkVector4f &to, int sizeX,
                                        int sizeZ, float minHeight,
                                        float maxHeight) {
  int x1 = hkMath::clamp(int(from(0)), 0, sizeX - 1);
  int z1 = hkMath::clamp(int(from(2)), 0, sizeZ - 1);
  int x2 = hkMath::clamp(int(to(0)), 0, sizeX - 1);
  int z2 = hkMath::clamp(int(to(2)), 0, sizeZ - 1);
  unsigned leadingEqualBitsX = hkMath::countLeadingZeros(x1 ^ x2);
  unsigned leadingEqualBitsZ = hkMath::countLeadingZeros(z1 ^ z2);
  int level = 32 - hkMath::min2(leadingEqualBitsX, leadingEqualBitsZ);
  x1 >>= level;
  z1 >>= level;
  int gridSize = 1 << level;
  startOut.m_level = level;
  startOut.m_x = x1;
  startOut.m_z = z1;
  startOut.m_min.set(float(x1 * gridSize), minHeight, float(z1 * gridSize),
                     0.f);
  startOut.m_max.set(float((x1 + 1) * gridSize), maxHeight,
                     float((z1 + 1) * gridSize), 0.f);
}
} // namespace hknpHeightFieldShapeUtils
template <int flipX, int flipZ> class QuadTreeWalker {
  StackEntry m_stack[48];
  int m_stackSize;
  const hknpHeightFieldShape *m_shape;
  hkVector4f m_query[2];
  const hknpHeightFieldShape *m_heightField;

public:
  QuadTreeWalker(const hknpHeightFieldShape *__restrict shape,
                 const hkVector4f &posA, const hkVector4f &posB);
};
template <>
// src: PC_PDB_2019 0x1414f8660
QuadTreeWalker<1, 0>::QuadTreeWalker(
    const hknpHeightFieldShape *__restrict shape, const hkVector4f &posA,
    const hkVector4f &posB)
    : m_heightField(shape) {
  hkVector4f lo, hi;
  m_shape = shape;
  lo.setMul(m_shape->m_aabb.m_min, shape->m_floatToIntScale);
  hi.setMul(m_shape->m_aabb.m_max, shape->m_floatToIntScale);
  hknpHeightFieldShapeUtils::rayCastFindStartCell(
      m_stack[0], posA, posB, m_shape->m_intSizeX, m_shape->m_intSizeZ,
      lo.getComponent<1>().getReal(), hi.getComponent<1>().getReal());
  m_stack[0].m_child = 0;
  m_stackSize = 1;
}
} // namespace
