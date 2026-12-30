// Functions of Havok/physics/physics/collide/shape/convex/hknpConvexShape in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpConvexShape
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkStridedVertices.h"

// @f4 0x14164de40  Havok/physics/physics/collide/shape/convex/hknpConvexShape.cpp:400
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpConvexShape
#define g_vectorfConstants g_vectorfConstants_2

struct __declspec(align(16)) hknpShape : hkReferencedObject {
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  class hkRefCountedProperties *m_properties;
  hkUint8 m_padding[8];
  struct MassConfig;
};
struct hknpShape::MassConfig {
  int m_quality;
  float m_inertiaFactor, m_massOrNegativeDensity;
  inline float calcMass(float volume) const {
    if (m_massOrNegativeDensity >= 0.0f)
      return m_massOrNegativeDensity;
    return -(m_massOrNegativeDensity * volume);
  }
};
struct hkDiagonalizedMassProperties {
  float m_volume, m_mass;
  hkVector4f m_centerOfMass, m_inertiaTensor;
  hkQuaternionf m_majorAxisSpace;
};
class hkCompressedMassProperties {
  unsigned short m_centerOfMass[4], m_inertia[4], m_majorAxisSpace[4];
  float m_mass, m_volume;

public:
  void pack(const hkDiagonalizedMassProperties &);
};
class hknpShapeMassProperties : public hkReferencedObject {
public:
  hkCompressedMassProperties m_compressedMassProperties;
};
class hkRefCountedProperties {
  struct Entry {
    hkReferencedObject *m_object;
    unsigned short m_key;
  };
  hkArray<Entry> m_entries;

public:
  enum ReferenceCountHandling { INCREMENT_REFERENCE_COUNT };
  hkRefCountedProperties();
  hkReferencedObject *accessProperty(unsigned short) const;

protected:
  friend class hknpConvexShape;
  void addPropertyInternal(unsigned short, hkReferencedObject *,
                           ReferenceCountHandling);

public:
  void *operator new(size_t n) {
    return hkMemoryRouter::getInstance().heap().blockAlloc((int)n);
  }
  void operator delete(void *p) {
    hkMemoryRouter::getInstance().heap().blockFree(
        p, sizeof(hkRefCountedProperties));
  }
};

extern const float real_3f800000;
class hkInertiaTensorComputer {
public:
  static hkResult computeBoxVolumeMassPropertiesDiagonalized(const hkVector4f &,
                                                             float,
                                                             hkVector4f &,
                                                             float &);
};
class hknpConvexShape : public hknpShape {
public:
  hknpShapeMassProperties *getMassProperties() const {
    if (!m_properties)
      return 0;
    return static_cast<hknpShapeMassProperties *>(
        m_properties->accessProperty(0xf100));
  }
  struct BuildConfig {
    float m_simplificationTolerance;
    hkBool m_shrinkByRadius;
    float m_featurePreservationFactor;
    hkBool m_buildFaces, m_buildMassProperties;
    MassConfig m_massConfig;
    hkTransformf *m_extraTransform;
    unsigned m_sizeOfBaseClass, m_maxNumVertices;
    hkBool m_checkForDegenerateFaces, m_verbose;
  };

  static hknpConvexShape *createFromVertices(const hkStridedVertices &, float,
                                             const BuildConfig &);
  static hknpConvexShape *createFromAabb(const hkAabb &, float,
                                         const BuildConfig &);
};

template <hkVector4ComparisonMask::Mask M>
static __forceinline void setCorner(hkVector4f &corner, const hkAabb &aabb) {
  corner.setSelect<M>(aabb.m_min, aabb.m_max);
  corner.zeroComponent<3>();
}

// src: PC_PDB_2019 0x14164de40
hknpConvexShape *hknpConvexShape::createFromAabb(const hkAabb &aabbIn,
                                                 float radius,
                                                 const BuildConfig &config) {
  hkAabb aabb = aabbIn;
  hkVector4f extents;
  aabb.getExtents(extents);
  hkSimdFloat32 shrink;
  if (config.m_shrinkByRadius) {
    hkSimdFloat32 limit = extents.horizontalMin<3>() *
                          hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>();
    hkSimdFloat32 nonnegative;
    nonnegative.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), limit);
    shrink.setMin(hkSimdFloat32::convert(_mm_set1_ps(radius)), nonnegative);
  } else {
    shrink.setZero();
  }
  aabb.m_min.setAdd(aabbIn.m_min, shrink);
  aabb.m_max.setSub(aabbIn.m_max, shrink);
  aabb.m_max.setMax(aabb.m_min, aabb.m_max);
  hkVector4f epsilon = hkVector4f::getConstant<HK_QUADREAL_EPS>();
  epsilon.zeroIfFalse(extents.equalZero());
  aabb.m_max.add(epsilon);
  aabb.m_min.sub(epsilon);
  BuildConfig conf = config;
  conf.m_shrinkByRadius = false;
  conf.m_buildMassProperties = false;
  hkVector4f verts[8];
  setCorner<hkVector4ComparisonMask::MASK_NONE>(verts[0], aabb);
  setCorner<hkVector4ComparisonMask::MASK_X>(verts[1], aabb);
  setCorner<hkVector4ComparisonMask::MASK_Y>(verts[2], aabb);
  setCorner<hkVector4ComparisonMask::MASK_XY>(verts[3], aabb);
  setCorner<hkVector4ComparisonMask::MASK_Z>(verts[4], aabb);
  setCorner<hkVector4ComparisonMask::MASK_XZ>(verts[5], aabb);
  setCorner<hkVector4ComparisonMask::MASK_YZ>(verts[6], aabb);
  setCorner<hkVector4ComparisonMask::MASK_XYZ>(verts[7], aabb);

  hkStridedVertices vertices = {&verts[0](0), 8, sizeof(hkVector4f)};
  hknpConvexShape *shape = createFromVertices(vertices, radius, conf);
  if (conf.m_buildFaces)
    shape->m_flags |= 0x80;
  if (config.m_buildMassProperties) {
    hkDiagonalizedMassProperties massProperties;
    hkVector4f halfExtents;
    aabb.getHalfExtents(halfExtents);
    halfExtents.setAdd(halfExtents,
                       hkSimdFloat32::convert(_mm_set1_ps(radius)));
    hkInertiaTensorComputer::computeBoxVolumeMassPropertiesDiagonalized(
        halfExtents, real_3f800000, massProperties.m_inertiaTensor,
        massProperties.m_volume);
    float weight = config.m_massConfig.calcMass(massProperties.m_volume);
    massProperties.m_mass = weight;
    aabb.getHalfExtents(massProperties.m_centerOfMass);
    massProperties.m_centerOfMass.add(aabb.m_min);
    massProperties.m_inertiaTensor.mul(
        hkSimdFloat32::fromFloat(weight * config.m_massConfig.m_inertiaFactor));
    if (!config.m_extraTransform) {
      massProperties.m_majorAxisSpace.setIdentity();
    } else {
      massProperties.m_centerOfMass.setTransformedPos(
          *config.m_extraTransform, massProperties.m_centerOfMass);
      massProperties.m_majorAxisSpace.set(
          config.m_extraTransform->getRotation());
    }
    hknpShapeMassProperties *old = shape->getMassProperties();
    hknpShapeMassProperties *property = old ? old : new hknpShapeMassProperties;
    property->m_compressedMassProperties.pack(massProperties);
    if (!shape->m_properties)
      shape->m_properties = new hkRefCountedProperties;
    shape->m_properties->addPropertyInternal(
        0xf100, property, hkRefCountedProperties::INCREMENT_REFERENCE_COUNT);
    if (!old)
      property->removeReference();
  }
  return shape;
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
