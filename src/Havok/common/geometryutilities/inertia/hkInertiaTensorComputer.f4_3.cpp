// Functions of Havok/common/geometryutilities/inertia/hkInertiaTensorComputer in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_32_hkInertiaTensorComputer
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" const __declspec(align(16)) int hkVector4fComparison_maskToComparison_32_hkInertiaTensorComputer[64];

// @f4 0x141766ef0  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:440
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
#define g_vectorfConstants g_vectorfConstants_2
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_32_hkInertiaTensorComputer


struct hkMassProperties {
  float m_volume, m_mass;
  hkVector4f m_centerOfMass;
  hkMatrix3f m_inertiaTensor;
};
class hkInertiaTensorComputer {
public:
  static hkResult computeVertexCloudMassProperties(const float *, int, int,
                                                   float, hkMassProperties &);
};
// src: PC_PDB_2019 0x141766ef0
hkResult hkInertiaTensorComputer::computeVertexCloudMassProperties(
    const float *vertexIn, int striding, int numVertices, float mass,
    hkMassProperties &result) {
  if (numVertices <= 0)
    return HK_FAILURE;
  hkSimdFloat32 inverseCount;
  inverseCount.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(
      hkSimdFloat32::fromInt32(numVertices));
  hkArray<hkVector4f> verts;
  verts.setSize(numVertices);
  for (int i = 0; i < numVertices; ++i) {
    verts[i].load<3, HK_IO_NATIVE_ALIGNED>(vertexIn);
    verts[i].zeroComponent<3>();
    vertexIn = (const float *)((const char *)vertexIn + striding);
  }
  hkSimdFloat32 pointMass;
  pointMass.m_real = _mm_set1_ps(mass);
  pointMass.mul(inverseCount);
  result.m_mass = mass;
  result.m_centerOfMass.setZero();
  for (int i = 0; i < numVertices; ++i)
    result.m_centerOfMass.add(verts[i]);
  result.m_centerOfMass.mul(inverseCount);
  hkVector4f columnX, columnY, columnZ;
  columnX.setZero();
  columnY.setZero();
  columnZ.setZero();
  for (int i = 0; i < numVertices; ++i) {
    hkVector4f v, sq, diag, off, other;
    v.setSub(verts[i], result.m_centerOfMass);
    // Diagonal terms sum the squared distances to each axis.
    sq.setMul(v, v);
    hkVector4f zzYY, yxXY;
    zzYY.setPermutation<hkVectorPermutation::ZZYY>(sq);
    yxXY.setPermutation<hkVectorPermutation::YXXY>(sq);
    diag.setAdd(zzYY, yxXY);
    diag.mul(pointMass);
    diag.zeroComponent<3>();
    // The off-diagonal terms are the negative pairwise products.
    hkVector4f yzzw, xxyy;
    yzzw.setPermutation<hkVectorPermutation::YZZW>(v);
    xxyy.setPermutation<hkVectorPermutation::XXYY>(v);
    off.setMul(yzzw, xxyy);
    off.mul(-pointMass);
    hkVector4f col;
    other.setPermutation<hkVectorPermutation::XXYY>(off);
    hkVector4fComparison mx;
    mx.set<hkVector4ComparisonMask::MASK_X>();
    col.setSelect(mx, diag, other);
    columnX.add(col);
    hkVector4fComparison my;
    my.set<hkVector4ComparisonMask::MASK_Y>();
    col.setSelect(my, diag, off);
    columnY.add(col);
    other.setPermutation<hkVectorPermutation::YZZW>(off);
    col.m_quad = _mm_shuffle_ps(other.m_quad, diag.m_quad, 0xe4);
    columnZ.add(col);
  }
  result.m_inertiaTensor.setCols(columnX, columnY, columnZ);
  return HK_SUCCESS;
}
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
