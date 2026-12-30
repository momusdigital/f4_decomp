// Functions of Havok/common/geometryutilities/inertia/hkInertiaTensorComputer in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkInertiaTensorComputer
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkInertiaTensorComputer[64];

// @f4 0x141767590  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:1452
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkInertiaTensorComputer
#define g_vectorfConstants g_vectorfConstants_2
struct hkGeometry : hkReferencedObject {
  hkArray<hkVector4f> m_vertices;
};
struct hkMassProperties {
  float m_volume, m_mass;
  hkVector4f m_centerOfMass;
  hkMatrix3f m_inertiaTensor;
  void setZero() {
    m_volume = 0;
    m_mass = 0;
    m_centerOfMass.setZero();
    m_inertiaTensor.setZero();
  }
};
class InternalInertiaTensorComputer {
public:
  int m_C;
  hkSimdFloat32 m_P1, m_Pab, m_Paab, m_Pabb;
  hkVector4f m_P_a, m_P_b;
  hkSimdFloat32 m_Faab, m_Fbbc, m_Fcca;
  hkVector4f m_F_a, m_F_b, m_F_c;
  hkSimdFloat32 m_T0;
  hkVector4f m_T1, m_T2, m_TP;
  static void compGeometryAabb(const float *, int, int, hkVector4f &,
                               hkVector4f &);
  void compVolumeIntegrals(const hkGeometry *, const hkVector4f &);
  void computeInertialTensorInternal(const hkSimdFloat32 &,
                                     const hkSimdFloat32 &, hkVector4f &,
                                     hkMatrix3f &);
};
class hkInertiaTensorComputer {
public:
  static hkResult computeBoxVolumeMassProperties(const hkVector4f &, float,
                                                 hkMassProperties &);
  static void computeGeometryVolumeMassProperties(const hkGeometry *, float,
                                                  hkMassProperties &);
};
// src: PC_PDB_2019 0x141767590
void hkInertiaTensorComputer::computeGeometryVolumeMassProperties(
    const hkGeometry *geom, float mass, hkMassProperties &result) {
  hkSimdFloat32 m = hkSimdFloat32::convert(_mm_set1_ps(mass));
  m.setSelect(m.lessEqualZero(), hkSimdFloat32::getConstant<HK_QUADREAL_1>(),
              m);
  const hkSimdFloat32 effectiveMass = m;
  hkMassProperties aabbInertia;
  hkVector4f aabbCenter;
  {
    hkVector4f centerOut, aabbExtents;
    InternalInertiaTensorComputer::compGeometryAabb(
        reinterpret_cast<const float *>(geom->m_vertices.begin()),
        geom->m_vertices.getSize(), sizeof(hkVector4f), centerOut, aabbExtents);
    aabbInertia.setZero();
    computeBoxVolumeMassProperties(aabbExtents, effectiveMass.getReal(),
                                   aabbInertia);
    aabbCenter = centerOut;
  }
  InternalInertiaTensorComputer computer;
  {
    hkVector4f shift;
    shift.setNeg<4>(aabbCenter);
    computer.compVolumeIntegrals(geom, shift);
  }
  if (!computer.m_T0.isGreaterZero()) {
    result.m_volume = aabbInertia.m_volume;
    result.m_mass = aabbInertia.m_mass;
    result.m_centerOfMass = aabbCenter;
    result.m_inertiaTensor = aabbInertia.m_inertiaTensor;
    return;
  }
  hkMatrix3f &tensor = result.m_inertiaTensor;
  {
    hkSimdFloat32 density;
    density.setDiv<HK_ACC_FULL, HK_DIV_IGNORE>(effectiveMass, computer.m_T0);
    result.m_volume = computer.m_T0.getReal();
    result.m_mass = effectiveMass.getReal();
    computer.computeInertialTensorInternal(m, density, result.m_centerOfMass,
                                           tensor);
  }
  result.m_centerOfMass.add(aabbCenter);
  hkVector4f d, minimum;
  d.setSelect<hkVector4ComparisonMask::MASK_Y>(tensor.getColumn<1>(),
                                               tensor.getColumn<0>());
  d.setSelect<hkVector4ComparisonMask::MASK_Z>(tensor.getColumn<2>(), d);
  const hkMatrix3f &box = aabbInertia.m_inertiaTensor;
  minimum.setSelect<hkVector4ComparisonMask::MASK_Y>(box.getColumn<1>(),
                                                     box.getColumn<0>());
  minimum.setSelect<hkVector4ComparisonMask::MASK_Z>(box.getColumn<2>(),
                                                     minimum);
  minimum.mul(hkSimdFloat32::fromFloat(0.1f));
  hkVector4fComparison small = d.less(minimum);
  d.setSelect(small, minimum, d);
  result.m_centerOfMass.setSelect(small, aabbCenter, result.m_centerOfMass);
  hkVector4f c0, c1, c2;
  c1.setSelect<hkVector4ComparisonMask::MASK_Y>(d, tensor.getColumn<1>());
  c0.setSelect<hkVector4ComparisonMask::MASK_X>(d, tensor.getColumn<0>());
  c2.setSelect<hkVector4ComparisonMask::MASK_Z>(d, tensor.getColumn<2>());
  tensor.setCols(c0, c1, c2);
  hkVector4f zero;
  zero.setZero();
  c0.setMax(zero, tensor.getColumn<0>());
  c1.setMax(zero, tensor.getColumn<1>());
  c2.setMax(zero, tensor.getColumn<2>());
  if (small.anyIsSet<hkVector4ComparisonMask::MASK_X>()) {
    tensor(1, 0) = tensor(0, 1) = c0(1);
    tensor(2, 0) = tensor(0, 2) = c0(2);
  }
  if (small.anyIsSet<hkVector4ComparisonMask::MASK_Y>()) {
    tensor(0, 1) = tensor(1, 0) = c1(0);
    tensor(2, 1) = tensor(1, 2) = c1(2);
  }
  if (small.anyIsSet<hkVector4ComparisonMask::MASK_Z>()) {
    tensor(0, 2) = tensor(2, 0) = c2(0);
    tensor(1, 2) = tensor(2, 1) = c2(1);
  }
}
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
