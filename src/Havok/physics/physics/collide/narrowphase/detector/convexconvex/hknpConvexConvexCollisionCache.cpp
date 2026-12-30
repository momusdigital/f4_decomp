// Functions of Havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpConvexConvexCollisionCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <type_traits>
#include "hknpCollisionTypes.h"
#include "types/hknpSurfaceVelocity.h"
#include "types/hknpSignedDistanceFieldChildCollisionCache.h"

// @f4 0x1418eb170  Havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpConvexConvexCollisionCache.cpp:42
namespace ns_hknpGskCollisionCache_construct {
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  enum FlagsEnum {};
  hkFlags<FlagsEnum, hkUint16> m_flags;
  unsigned char m_numShapeKeyBits;
  unsigned char m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  class hkRefCountedProperties *m_properties;
  virtual int getType() const;
};


struct hknpMaterialId : hkHandle<hkUint16, 65535, struct hknpMaterialIdBaseDiscriminant> {};


struct hknpCollisionFlags : hkFlags<void, int> {};

class hknpBody {
public:
  hkTransformf m_transform;
  hknpCollisionFlags m_flags;
  unsigned m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id;
  char m_motionInfo[12];
  hknpMaterialId m_materialId;
  hknpBodyQualityId m_qualityId;
  hkUint8 m_timAngle;
  hkUint16 m_maxTimDistance, m_maxContactDistance;
};


struct hknpBodyQualityLibrary {
  char m_header[32];
  hknpBodyQuality m_qualities[32];
};

class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
  template <int Mode> struct Accessor {
    hknpThreadSafetyCheck &m_owner;
    __forceinline explicit Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
      m_owner.acquireReadAccess();
    }
    __forceinline ~Accessor() { m_owner.releaseReadAccess(); }
  };
};

struct hknpMaterial {
  char m_properties[12];
  hknpCollisionFlags m_flags;
  char m_response[40];
  hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
  char m_rest[22];
};

struct hknpMaterialLibrary {
  char m_header[40];
  hknpMaterial *m_entries;
};

class hknpMotionPropertiesLibrary;
class hknpWorld {
public:
  char m_simulation[0x330];
  hknpSolverInfo m_solverInfo;
  char m_managers[0x158];
  hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
  hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;
  hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
  char m_systems[0xb0];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  __forceinline const hknpBodyQualityLibrary &getBodyQualityLibrary() const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    return *m_qualityLibrary;
  }
  __forceinline const hknpMaterialLibrary &getMaterialLibrary() const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    return *m_materialLibrary;
  }
};

extern void *hkBlockStreamBase_Writer_allocateAndAccessNewBlock(void *self);
extern const __m128 g_vectorfConstants_2_m128_f32_0;

class hknpCollisionCacheWriter {
public:
  void *m_blockStream;
  struct Block {
    hkUint8 m_header[32];
    hkUint8 m_data[4064];
  };
  Block *m_currentBlock;
  int m_currentByteLocation, m_currentBlockNumElems;
  __forceinline void *reserve(int size) {
    if (m_currentByteLocation + size <= 4064)
      return &m_currentBlock->m_data[m_currentByteLocation];
    return hkBlockStreamBase_Writer_allocateAndAccessNewBlock(this);
  }
};

struct hknpSignedDistanceFieldCollisionCache {
  static void construct(const hknpWorld &, const hknpBody &, const hknpBody &,
                        hknpCollisionCacheWriter *);
};

struct hknpCollisionCache {
  hknpBodyId m_bodyA, m_bodyB;
  hkUint8 m_type, m_sizeDiv16;
  struct {
    hkUint8 m_scratchByte, m_propertyOffsetDiv16;
  } m_scratch;
  hkUint16 m_linearTim;
  hkFlags<hknpBodyQuality::FlagsEnum, hkUint16> m_qualityFlagsOrTriggerFlags;
};

struct hkcdGsk {
  struct Cache {
    hkUint8 m_vertexIds[4];
    hkUint8 m_dimAb;
  };
};

struct hknpGskCollisionCache : hknpCollisionCache {
  hkcdGsk::Cache m_gskCache;
  hkUint8 m_propertyKeysUsed;
  hknpMaterialId m_shapeBmaterialId;
  hkUint32 m_propertyOffsets, m_separatingNormal;
  static void construct(const hknpWorld &, const hknpBody &, const hknpBody &,
                        hknpCollisionCacheWriter *);
};

// src: PC_PDB_2019 0x1418eb170
void hknpGskCollisionCache::construct(
    const hknpWorld &world, const hknpBody &bodyA, const hknpBody &bodyB,
    hknpCollisionCacheWriter *cacheWriterInOut) {
  if (bodyA.m_shape->getType() == 3 && bodyB.m_shape->getType() == 3) {
    if (bodyA.m_shape->m_convexRadius < bodyB.m_shape->m_convexRadius)
      hknpSignedDistanceFieldCollisionCache::construct(world, bodyA, bodyB,
                                                       cacheWriterInOut);
    else
      hknpSignedDistanceFieldCollisionCache::construct(world, bodyB, bodyA,
                                                       cacheWriterInOut);
    return;
  }

  const hknpBodyQuality &qualityA =
      world.getBodyQualityLibrary().m_qualities[bodyA.m_qualityId.value()];
  const hknpBodyQuality &qualityB =
      world.getBodyQualityLibrary().m_qualities[bodyB.m_qualityId.value()];
  const hknpMaterial &materialA =
      world.getMaterialLibrary().m_entries[bodyA.m_materialId.value()];
  const hknpMaterial &materialB =
      world.getMaterialLibrary().m_entries[bodyB.m_materialId.value()];

  hknpGskCollisionCache *__restrict cache = static_cast<hknpGskCollisionCache *>(
      cacheWriterInOut->reserve(sizeof(hknpGskCollisionCache)));
  const hknpShape *shapeB = bodyB.m_shape;
  const hknpShape *shapeA = bodyA.m_shape;
  hkString::memSet16(cache, &g_vectorfConstants_2_m128_f32_0, sizeof(*cache) / 16);
  cache->m_qualityFlagsOrTriggerFlags.clear();
  cache->m_linearTim = 0;
  cache->m_scratch.m_propertyOffsetDiv16 = 0;
  cache->m_scratch.m_scratchByte = 0;
  cache->m_sizeDiv16 = sizeof(*cache) / 16;
  cache->m_type = 1;

  hkcdGsk::Cache &simplex = cache->m_gskCache;
  for (int i = 0; i < 4; ++i)
    simplex.m_vertexIds[i] = 0;
  simplex.m_dimAb = 0x41;
  cache->m_propertyOffsets = 0;
  cache->m_bodyA = bodyA.m_id;
  cache->m_bodyB = bodyB.m_id;

  hkFlags<hknpBodyQuality::FlagsEnum, hkUint32> flags =
      qualityA.m_priority >= qualityB.m_priority
          ? qualityB.m_supportedFlags.get() & qualityA.m_requestedFlags.get()
          : qualityB.m_requestedFlags.get() & qualityA.m_supportedFlags.get();
  if (((shapeA->m_flags.get() | shapeB->m_flags.get()) & 16) |
      ((materialA.m_flags.get() | materialB.m_flags.get()) & 0x200000))
    flags.orWith(4);
  cache->m_qualityFlagsOrTriggerFlags.setAll(hkUint16(flags.get()));

  if (bodyA.m_flags.get() & bodyB.m_flags.get() & 0x800) {
    hkSimdFloat32 distanceA, distanceB, thresholdA, thresholdB;
    distanceA.setFromUint16(bodyA.m_maxContactDistance);
    distanceB.setFromUint16(bodyB.m_maxContactDistance);
    thresholdA.setFromHalf(materialA.m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance);
    thresholdB.setFromHalf(materialB.m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance);
    hkSimdFloat32 tolerance;
    tolerance.setMax(thresholdA, thresholdB);
    hkSimdFloat32 value =
        tolerance * world.m_solverInfo.m_distanceToLinearTim + (distanceB + distanceA);
    value.storeSaturateUint16(&cache->m_linearTim);
  }

  cacheWriterInOut->m_currentByteLocation += sizeof(hknpGskCollisionCache);
  ++cacheWriterInOut->m_currentBlockNumElems;
}
}   // namespace ns_hknpGskCollisionCache_construct

// @f4 0x1418eb400  Havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpConvexConvexCollisionCache.cpp:105
namespace ns_hknpManifoldCollisionCache_setFrictionAndRestitution {
class hknpMaterial {
public:
    enum CombinePolicy {
        COMBINE_GEOMETRIC_MEAN = 0,
        COMBINE_MIN = 1,
        COMBINE_MAX = 2,
    };

    const char* m_name;
    unsigned int m_isExclusive;
    unsigned int m_flags;
    unsigned char m_triggerType;
    unsigned char m_triggerManifoldTolerance;
    hkHalf m_dynamicFriction;
    hkHalf m_staticFriction;
    hkHalf m_restitution;
    hkEnum<CombinePolicy, unsigned char> m_frictionCombinePolicy;
    hkEnum<CombinePolicy, unsigned char> m_restitutionCombinePolicy;
};


struct hknpManifoldCollisionCache : hknpGskCollisionCache {
    uint32_t m_manifoldSolverInfo;
    uint32_t m_collisionFlags;
    void* m_contactJacobianBlock;
    uint16_t m_contactJacobianOffset;
    hkHalf m_friction;
    hkHalf m_staticFrictionExtra;
    hkHalf m_restitution;
    void setFrictionAndRestitution(const hknpMaterial& x, const hknpMaterial& y);
};

static inline hkSimdReal combineMaterialValues(
    hknpMaterial::CombinePolicy policy, hkSimdRealParameter valueA, hkSimdRealParameter valueB)
{
    hkSimdReal result;
    if (policy == hknpMaterial::COMBINE_GEOMETRIC_MEAN) {
        result = (valueA * valueB).sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    } else if (policy == hknpMaterial::COMBINE_MIN) {
        result.setMin(valueA, valueB);
    } else {
        result.setMax(valueA, valueB);
    }
    return result;
}

// src: PC_PDB_2019 0x1418eb400
void hknpManifoldCollisionCache::setFrictionAndRestitution(const hknpMaterial& x, const hknpMaterial& y)
{
    hkSimdReal staticFrictionX;
    hkSimdReal staticFrictionY;
    staticFrictionX.load<1>(&x.m_staticFriction);
    staticFrictionY.load<1>(&y.m_staticFriction);
    hkSimdReal staticFriction;
    staticFriction.setMax(staticFrictionX, staticFrictionY);

    hknpMaterial::CombinePolicy frictionPolicy =
        hkMath::max2(x.m_frictionCombinePolicy, y.m_frictionCombinePolicy);
    hkSimdReal dynamicFrictionX;
    hkSimdReal dynamicFrictionY;
    dynamicFrictionX.load<1>(&x.m_dynamicFriction);
    dynamicFrictionY.load<1>(&y.m_dynamicFriction);
    hkSimdReal dynamicFriction = combineMaterialValues(frictionPolicy, dynamicFrictionX, dynamicFrictionY);

    hkSimdReal staticFrictionExtra;
    staticFrictionExtra.setMax(staticFriction - dynamicFriction, hkSimdReal::getConstant<HK_QUADREAL_0>());

    hknpMaterial::CombinePolicy restitutionPolicy =
        hkMath::max2(x.m_restitutionCombinePolicy, y.m_restitutionCombinePolicy);
    hkSimdReal restitutionX;
    hkSimdReal restitutionY;
    restitutionX.load<1>(&x.m_restitution);
    restitutionY.load<1>(&y.m_restitution);
    hkSimdReal restitution = combineMaterialValues(restitutionPolicy, restitutionX, restitutionY);

    restitution.store<1>(&m_restitution);
    dynamicFriction.store<1>(&m_friction);
    staticFrictionExtra.store<1>(&m_staticFrictionExtra);
}
}   // namespace ns_hknpManifoldCollisionCache_setFrictionAndRestitution

// @f4 0x1418eb550  Havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpConvexConvexCollisionCache.cpp:127
namespace ns_hknpManifoldCollisionCache_fireManifoldDestroyed_hknpConvexConvexCollisionCache {
class hknpManifoldCollisionCache;
namespace hknpCollisionCacheDestructReason {
enum Enum {};
}
class hknpManifoldCollisionCache {
public:
    void fireManifoldDestroyed(hknpSimulationThreadContext const & tl, hknpModifierSharedData const & sharedData, hknpCdBodyBase const & cdBodyA, hknpCdBodyBase const & cdBodyB, hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 0x1418eb550
void hknpManifoldCollisionCache::fireManifoldDestroyed(hknpSimulationThreadContext const & tl, hknpModifierSharedData const & sharedData, hknpCdBodyBase const & cdBodyA, hknpCdBodyBase const & cdBodyB, hknpCollisionCacheDestructReason::Enum reason)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&tl;
    uint8_t * a2 = (uint8_t *)&sharedData;
    uint8_t * a3 = (uint8_t *)&cdBodyA;
    uint8_t * a4 = (uint8_t *)&cdBodyB;
    uint32_t a5 = (uint32_t)reason;
    struct { uint32_t v; } w_v1;
    uint32_t *v2;
    int64_t *v3;
    uint32_t *v4;
    int index;

    v2 = *(uint32_t **)(a1 + 0x30);
    w_v1.v = *(uint32_t *)(self + 0x24);
    if ((*v2 & w_v1.v) != 0) {
        index = 0;
        v4 = v2;
        do {
            if ((v4[2] & w_v1.v) != 0) {
                v3 = *(int64_t **)(v4 + 4);
                (*(void (**)(int64_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint32_t))(*v3 + 0x20))(v3,a1,a2,a3,a4,self,a5);
            }
            index = index + 1;
            v4 = v4 + 4;
        } while (index < (int)v2[1]);
    }
    return;
}
}   // namespace ns_hknpManifoldCollisionCache_fireManifoldDestroyed_hknpConvexConvexCollisionCache

// @f4 0x1418eb610  Havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpConvexConvexCollisionCache.cpp:263
namespace ns_hknpManifoldCollisionCache_getPointIds {

struct hknpManifoldCollisionCache : hknpGskCollisionCache
{
    char pad20[0x3b - 0x20];
    unsigned char m_numContactPoints;   // 0x3b
    char pad3c[0x50 - 0x3c];
    void getPointIds(unsigned int* idsOut) const;
};

struct hknpConvexConvexManifoldCollisionCache : hknpManifoldCollisionCache
{
    unsigned short m_manifoldCollisionCacheIds[1];  // 0x50
    void getPointIds(unsigned int* idsOut) const;
};

// src: PC_PDB_2019 0x1418eb610
void hknpManifoldCollisionCache::getPointIds(unsigned int* idsOut) const
{
    if (m_type == 5)
    {
        const hknpConvexConvexManifoldCollisionCache* cc = (const hknpConvexConvexManifoldCollisionCache*)this;
        for (int i = 0; i < m_numContactPoints; i++)
            idsOut[i] = cc->m_manifoldCollisionCacheIds[i];
    }
    else
    {
        ((const hknpConvexConvexManifoldCollisionCache*)this)->getPointIds(idsOut);
    }
}
}   // namespace ns_hknpManifoldCollisionCache_getPointIds

// @f4 0x1418eb650  Havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpConvexConvexCollisionCache.cpp:162
namespace ns_hknpManifoldCollisionCache_allocateProperty {
class hknpContactPointSolverProperties {
public:
    void relocate(int shiftInBytes, int numContactPoints);
};
struct hknpCollisionCache {
  unsigned m_bodyA, m_bodyB;
  unsigned char m_type, m_sizeDiv16;
  struct {
    unsigned char m_scratchByte, m_propertyOffsetDiv16;
  } m_scratch;
  unsigned short m_linearTim, m_qualityFlagsOrTriggerFlags;
};
struct hknpGskCollisionCache : hknpCollisionCache {
  struct {
    unsigned char m_vertexIds[4], m_dimAb;
  } m_gskCache;
  unsigned char m_propertyKeysUsed;
  unsigned short m_shapeBmaterialId;
  unsigned m_propertyOffsets, m_separatingNormal;
  int propertyAreaOffset() const { return m_scratch.m_propertyOffsetDiv16 * 16; }
  int propertyBytes() const {
    int hasProperty = m_propertyKeysUsed & 1;
    int otherBytes = ((m_propertyOffsets & 15) * 4 + 15) & ~15;
    return (1 - hasProperty) * otherBytes + hasProperty * 64;
  }
  int solverPropertiesOffset() const { return propertyAreaOffset() + propertyBytes(); }
};
struct hknpManifoldCollisionCache : hknpGskCollisionCache {
  unsigned m_manifoldSolverInfo, m_collisionFlags;
  const void *m_contactJacobianBlock;
  unsigned short m_contactJacobianOffset;
  hkHalf m_friction, m_staticFrictionExtra, m_restitution, m_maxImpulse;
  unsigned char m_fractionOfClippedImpulseToApply, m_numContactPoints;
  unsigned m_scratch2;
  hkVector4f m_integratedFrictionRhs;


  enum PropertyKey : int;
  void *allocateProperty(PropertyKey key, unsigned sizeRequested, unsigned alignment);
};

// src: PC_PDB_2019 0x1418eb650
void *hknpManifoldCollisionCache::allocateProperty(PropertyKey key, unsigned sizeRequested,
                                                    unsigned alignment) {
  unsigned index = static_cast<hkUint8>(key);
  if (m_propertyKeysUsed & (1 << index))
    return 0;
  unsigned start = ((m_propertyOffsets & 15) * 4 + alignment - 1) & ~(alignment - 1);
  unsigned end = start + ((static_cast<hkUint8>(sizeRequested) + 3) & ~3);
  int propertySize = (end + 15) & ~15;
  if (propertySize > 64)
    return 0;

  m_propertyKeysUsed |= 1 << key;
  unsigned shift = index * 4;
  m_propertyOffsets = (m_propertyOffsets & ~(15u << shift)) | ((start >> 2) << shift);
  unsigned oldSize = m_sizeDiv16 * 16;
  unsigned newSize = propertyAreaOffset() + propertySize + ((m_numContactPoints + 3) & ~3) * 12;
  if (oldSize < newSize) {
    hknpContactPointSolverProperties *properties =
        reinterpret_cast<hknpContactPointSolverProperties *>(hkAddByteOffset(this, solverPropertiesOffset()));
    properties->relocate(newSize - oldSize, m_numContactPoints);
    m_sizeDiv16 = static_cast<hkUint8>(newSize / 16);
  }
  m_propertyOffsets = (m_propertyOffsets & ~15u) | (end >> 2);
  if (propertySize == 64)
    m_propertyKeysUsed |= 1;
  return hkAddByteOffset(this, unsigned(propertyAreaOffset()) + start);
}
}   // namespace ns_hknpManifoldCollisionCache_allocateProperty

// @f4 0x1418eb7b0  Havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpConvexConvexCollisionCache.cpp:243
namespace ns_hknpConvexConvexManifoldCollisionCache_getPointIds {
class hknpConvexConvexManifoldCollisionCache;
class hknpConvexConvexManifoldCollisionCache {
public:
    void getPointIds(unsigned int * idsOut) const;
};

// src: PC_PDB_2019 0x1418eb7b0
void hknpConvexConvexManifoldCollisionCache::getPointIds(unsigned int * idsOut) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t v1;
    int index;
    uint8_t *v3;
    uint32_t v4;

    if (*(uint16_t *)(self + 0x56) != 0xfefe) {
        v4 = (uint32_t)*(uint16_t *)(self + 0x56) << 0x10;
    }
    else {
        v4 = *(int *)(self + 0x70) * 0x4b ^ *(int *)(self + 0x74) * 0xd;
    }
    index = 0;
    if (self[0x3b] > 0) {
        v3 = self + 0x58;
        do {
            v1 = *v3;
            index = index + 1;
            *idsOut = (uint8_t)v1 ^ v4;
            v3 = v3 + 1;
            idsOut = idsOut + 1;
        } while (index < (int)(uint32_t)(uint8_t)self[0x3b]);
    }
    return;
}
}   // namespace ns_hknpConvexConvexManifoldCollisionCache_getPointIds

// @f4 0x1418eb820  Havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpConvexConvexCollisionCache.cpp:153
namespace ns_hknpContactPointSolverProperties_relocate {
struct SolverPropertyQuad {
    hkQuadFloat32 m_values;
};

struct hknpContactPointSolverProperties {
    void relocate(int offset, int numContactPoints);
};

// src: PC_PDB_2019 0x1418eb820
void hknpContactPointSolverProperties::relocate(int shiftInBytes, int numContactPoints)
{
    const int pointsPerQuad = 4;
    const int paddedPointCount = (numContactPoints + pointsPerQuad - 1) & ~(pointsPerQuad - 1);
    const int propertiesPerPoint = 3;
    const int propertyBytes = propertiesPerPoint * static_cast<int>(sizeof(hkReal)) * paddedPointCount;
    const int numQuads = propertyBytes >> 4;
    const SolverPropertyQuad* source = reinterpret_cast<const SolverPropertyQuad*>(this);
    SolverPropertyQuad* destination = reinterpret_cast<SolverPropertyQuad*>(hkAddByteOffset(this, shiftInBytes));

    // The new property storage can overlap the old storage at a higher address.
    for (int i = numQuads - 1; i >= 0; --i)
        destination[i] = source[i];
}
}   // namespace ns_hknpContactPointSolverProperties_relocate

// @f4 0x1418eb870  Havok/common/base/types/hkBaseTypes.h:44
// hkAddByteOffset_hknpContactPointSolverProperties: adds a byte offset to a buffer pointer.
char* hkAddByteOffset_hknpContactPointSolverProperties(char* a, size_t b) {
    return a + b;
}

// @f4 0x1418eb880  Havok/physics/physics/collide/narrowphase/detector/hknpcollisioncacheutils.h:53
struct Obj
{
    void hknpCollisionCacheUtils_checkConsistency();
};

void Obj::hknpCollisionCacheUtils_checkConsistency()
{
}

// @f4 0x1418eb890  Havok/physics/physics/dynamics/material/hknpMaterial.inl:59
namespace ns_hknpMaterial_getCombinedRestitution {

// src: PC_PDB_2019 0x1418eb890 (material layout)
class hknpMaterial
{
public:
    static hkSimdFloat32 getCombinedRestitution(const hknpMaterial& matA, const hknpMaterial& matB);

private:
    enum TriggerType : int;

    // src: reasoned from the restitution operations
    enum CombinePolicy
    {
        COMBINE_GEOMETRIC_MEAN,
        COMBINE_MIN,
        COMBINE_MAX
    };

    hkStringPtr m_name;
    hkUint32 m_isExclusive;
    hkUint32 m_flags;
    hkEnum<TriggerType, hkUint8> m_triggerType;
    hkUFloat8 m_triggerManifoldTolerance;
    hkHalf m_dynamicFriction;
    hkHalf m_staticFriction;
    hkHalf m_restitution;
    hkEnum<CombinePolicy, hkUint8> m_frictionCombinePolicy;
    hkEnum<CombinePolicy, hkUint8> m_restitutionCombinePolicy;
    hkHalf m_weldingTolerance;
    float m_maxContactImpulse;
    float m_fractionOfClippedImpulseToApply;
    enum MassChangerCategory : int;
    hkEnum<MassChangerCategory, hkUint8> m_massChangerCategory;
    hkHalf m_massChangerHeavyObjectFactor;
    hkHalf m_softContactForceFactor;
    hkHalf m_softContactDampFactor;
    hkUFloat8 m_softContactSeperationVelocity;
    hknpSurfaceVelocity* m_surfaceVelocity;
    hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
    hkUint64 m_userData;
    hkBool m_isShared;
};

// src: PC_PDB_2019 0x1418eb890
hkSimdFloat32 hknpMaterial::getCombinedRestitution(const hknpMaterial& matA, const hknpMaterial& matB)
{
    // src: reasoned from the policy precedence and the two material coefficients
    const CombinePolicy policy = hkMath::max2(matA.m_restitutionCombinePolicy, matB.m_restitutionCombinePolicy);
    hkSimdFloat32 restitutionA;
    hkSimdFloat32 restitutionB;
    restitutionA.load<1>(&matA.m_restitution);
    restitutionB.load<1>(&matB.m_restitution);

    hkSimdFloat32 result;
    if (policy == COMBINE_GEOMETRIC_MEAN)
    {
        result = (restitutionA * restitutionB).sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    }
    else if (policy == COMBINE_MIN)
    {
        result.setMin(restitutionA, restitutionB);
    }
    else
    {
        result.setMax(restitutionA, restitutionB);
    }
    return result;
}
}   // namespace ns_hknpMaterial_getCombinedRestitution

// @f4 0x1418eb910  Havok/physics/physics/dynamics/material/hknpMaterial.inl:50
namespace ns_hknpMaterial_getCombinedStaticFriction {
struct hkSimdFloat32 { __m128 lanes; };

struct hknpMaterial {
    unsigned char pad00[0x14];  // +0x00 .. +0x13
    short m_staticFriction;     // +0x14 (hkHalf)
};

static __forceinline __m128 halfToSimd(short h)
{
    __m128 v = _mm_castsi128_ps(_mm_cvtsi32_si128(((int)h) << 16));
    return _mm_shuffle_ps(v, v, 0);
}

// src: PC_PDB_2019 0x1418eb910
hkSimdFloat32 hknpMaterial_getCombinedStaticFriction(const hknpMaterial* matA, const hknpMaterial* matB)
{
    __m128 a = halfToSimd(matA->m_staticFriction);
    __m128 b = halfToSimd(matB->m_staticFriction);
    hkSimdFloat32 result;
    result.lanes = _mm_max_ps(a, b);
    return result;
}
}   // namespace ns_hknpMaterial_getCombinedStaticFriction

// @f4 0x1418eb940  Havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpConvexConvexCollisionCache.inl:280
namespace ns_hknpManifoldCollisionCache_getModifierPropertiesOffset {
// src: PC_PDB_2019 (hknpManifoldCollisionCache, 0x50 bytes; byte 0xb counts the 16-byte blocks in front of the
// modifier properties)
class hknpManifoldCollisionCache {
public:
    int getModifierPropertiesOffset() const;

    uint8_t unk00[0xb];
    uint8_t m_propertyBufferOffsetDiv16;   // 0b
    uint8_t unk0c[0x44];
};

// Byte offset of the modifier properties: the stored count of 16-byte blocks times 16.
// src: PC_PDB_2019 0x1418eb940
int hknpManifoldCollisionCache::getModifierPropertiesOffset() const
{
    return m_propertyBufferOffsetDiv16 << 4;
}
}   // namespace ns_hknpManifoldCollisionCache_getModifierPropertiesOffset

// @f4 0x1418eb950  Havok/physics/physics/collide/narrowphase/detector/signeddistancefield/hknpSignedDistanceCollisionCache.inl:23


// Writes the vertex id of every contact point, widened to 32 bits.
void hknpSignedDistanceFieldChildCollisionCache::getPointIds(unsigned int* idsOut) const
// src: PC_PDB_2019 0x1418eb950
{
    for (int i = 0; i < m_numContactPoints; i++) {
        idsOut[i] = m_vertexIds[i];
    }
}

// @f4 0x1418eb980  Havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpConvexConvexCollisionCache.cpp:137
namespace ns_hkString_memCpy16Backwards {
struct __declspec(align(16)) Entry {
    uint64_t unk00;
    uint64_t unk08;
};

void hkString_memCpy16Backwards(Entry* dst, Entry* src, int numQuads)
{
    for (int index = numQuads - 1; index >= 0; --index)
        dst[index] = src[index];
}
}   // namespace ns_hkString_memCpy16Backwards

// @f4 0x1418eb9c0  Havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpConvexConvexCollisionCache.inl:292
struct Field {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t value;
};

void hknpManifoldCollisionCache_setPropertyOffset(Field* self, uint8_t index, uint32_t data)
{
    uint32_t shift = (uint32_t)index * 4;
    uint32_t mask = ~(0xFu << shift);
    self->value = (self->value & mask) | ((data >> 2) << shift);
}
