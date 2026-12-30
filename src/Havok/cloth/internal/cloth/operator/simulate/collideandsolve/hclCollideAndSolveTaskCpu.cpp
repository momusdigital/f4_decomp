// Functions of Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclCollideAndSolveTaskCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include "types/hclClothInstance.h"

// @f4 0x1420212e0  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclCollideAndSolveTaskCpu.cpp:75
namespace ns_hclSimulateOperator_collideAndSolveTaskCpu {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
struct hkMonitorStream {
  struct TimerCommand {
    const char *name;
    unsigned ticks;
  };
  char *m_start;
  TimerCommand *m_end;
  char *m_capacity;
  TimerCommand *m_capacityMinus16;
  void timer(const char *name) {
    TimerCommand *entry = m_end;
    if (entry < m_capacityMinus16) {
      entry->name = name;
      entry->ticks = static_cast<unsigned>(__rdtsc());
      m_end = entry + 1;
    }
  }
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
};
class hclSimClothInstance;
class hclConstraintSet {
public:
  void **vtable;
  void solve(hclSimClothInstance *sim, const hclClothInstance *cloth, int index,
             float strength, bool adapt) const {
    typedef void (*Solve)(const hclConstraintSet *, hclSimClothInstance *,
                          const hclClothInstance *, int, float, bool);
    reinterpret_cast<Solve>(vtable[9])(this, sim, cloth, index, strength,
                                       adapt);
  }
};
struct hclSimClothData {
  struct OverridableSimulationInfo {
    char settings[28];
    bool m_pinchDetectionEnabled;
  };
  char particleAndConstraintData[200];
  const hclConstraintSet **m_antiPinchConstraintSets;
  int m_numAntiPinchSets;
};
struct hclCollidable {
  char shapeAndTransforms[128];
  bool m_pinchDetectionEnabled;
  char pinchData[15];
};
class hclSimClothInstance {
public:
  char objectHeader[16];
  hclSimClothData *m_simClothData;
  char simulationState[416];
  int m_runtimeCollidablesSize, m_runtimeCollidablesCapacity;
  hclCollidable *m_runtimeCollidables;
  __forceinline int countPinchCollidables() const {
    int pinchCount = 0;
    for (int i = 0; i < m_runtimeCollidablesSize; ++i)
      if (m_runtimeCollidables[i].m_pinchDetectionEnabled)
        ++pinchCount;
    return pinchCount;
  }
  __forceinline bool usePinch() const {
    return getSimulationInfo().m_pinchDetectionEnabled &&
           countPinchCollidables() > 1;
  }
  const hclSimClothData::OverridableSimulationInfo &getSimulationInfo() const;
};
extern "C" void hclCheckKeycode();
extern "C" void hclProcessFlyingColors(char *);
extern char HK_flyingcolors_cloth_hclCollideAndSolveTaskCpu;
extern void zeroCachedContacts(hclSimClothInstance *);
extern void iterateCollidables(hclSimClothInstance *, bool, bool, bool, float);
extern void solveEnabledCachedContactsCPU(hclSimClothInstance *, float);
class hclSimulateOperator {
public:
  void _collideAndSolveTaskCpu(const hclClothInstance *, hclSimClothInstance *,
                               float) const;
};

// src: PC_PDB_2019 0x1420212e0
void hclSimulateOperator::_collideAndSolveTaskCpu(
    const hclClothInstance *clothInstance,
    hclSimClothInstance *simClothInstance, float timestep) const {
  if (!HK_flyingcolors_cloth_hclCollideAndSolveTaskCpu) {
    hclCheckKeycode();
    hclProcessFlyingColors(&HK_flyingcolors_cloth_hclCollideAndSolveTaskCpu);
    if (!HK_flyingcolors_cloth_hclCollideAndSolveTaskCpu)
      return;
  }
  hkMonitorStream::getInstance().timer("TtCollide And Solve");
  if (simClothInstance->usePinch()) {
    hkMonitorStream::getInstance().timer("TtzeroCachedContacts");
    zeroCachedContacts(simClothInstance);
    hkMonitorStream::getInstance().timer(str_Et);
    hkMonitorStream::getInstance().timer("TtiterateCollidables pinch-enabled");
    iterateCollidables(simClothInstance, true, false, true, timestep);
    hkMonitorStream::getInstance().timer(str_Et);
    hkMonitorStream::getInstance().timer("Ttsolve contacts");
    solveEnabledCachedContactsCPU(simClothInstance, timestep);
    hkMonitorStream::getInstance().timer(str_Et);
    iterateCollidables(simClothInstance, false, true, false, timestep);
    for (int i = 0; i < simClothInstance->m_simClothData->m_numAntiPinchSets;
         ++i)
      simClothInstance->m_simClothData->m_antiPinchConstraintSets[i]->solve(
          simClothInstance, clothInstance, i, 1.0f, false);
  } else {
    iterateCollidables(simClothInstance, true, true, false, timestep);
  }
  hkMonitorStream::getInstance().timer(str_Et);
}
}   // namespace ns_hclSimulateOperator_collideAndSolveTaskCpu

// @f4 0x142021600  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetask.cxx:11
namespace ns_zeroCachedContacts {
class hclSimClothData:public hkReferencedObject {
public:unsigned char simulationData[280];unsigned short m_minPinchedParticleIndex,m_maxPinchedParticleIndex;
};
struct hclContactPointSet {
    struct ContactPoint;
    ContactPoint* m_contactPoints;unsigned short* m_particleIndices;
    hkBool* m_contactEnabled;hkBool* m_particlePinched;char* m_contactPinchPriority;int m_numContactPoints;
};
class hclSimClothInstance:public hkReferencedObject {
public:const hclSimClothData* m_simClothData;unsigned char simulationState[368];hclContactPointSet m_contactPointSet;
};
// src: PC_PDB_2019 0x142021600
void _zeroCachedContacts(hclSimClothInstance* simClothInstance) {
    const hclSimClothData* data=simClothInstance->m_simClothData;
    hkVector4f* enabled=reinterpret_cast<hkVector4f*>(simClothInstance->m_contactPointSet.m_contactEnabled);
    unsigned short count=static_cast<unsigned short>(data->m_maxPinchedParticleIndex-data->m_minPinchedParticleIndex+1);
    unsigned int paddedCount=count+15;
    int quads=paddedCount>>4;
    hkVector4f zero=hkVector4f::getZero();
    for(int i=quads-1;i>=0;--i)*enabled++=zero;
    zero=hkVector4f::getZero();
    hkVector4f* pinched=reinterpret_cast<hkVector4f*>(simClothInstance->m_contactPointSet.m_particlePinched);
    for(int i=quads-1;i>=0;--i)*pinched++=zero;
    hkString::memSet4(simClothInstance->m_contactPointSet.m_contactPinchPriority,-1,(paddedCount&~15u)/4);
}
}   // namespace ns_zeroCachedContacts

// @f4 0x142025fc0  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclCollideAndSolveTaskCpu.cpp:47
namespace ns_solveEnabledCachedContactsCPU {
// src: PDB 1.10.155 (class, members, offsets and size 0x180; gaps named by their offset)
class hclSimClothData : public hkReferencedObject
{
public:
    // src: PDB 1.10.155 (struct, members and size 0x10)
    struct ParticleData
    {
        float m_mass;
        float m_invMass;
        float m_radius;
        float m_friction;
    };

    unsigned char unknown010[0x28];
    hkArray<ParticleData, hkContainerHeapAllocator> m_particleDatas;
    unsigned char unknown048[0xe0];
    unsigned short m_minPinchedParticleIndex;
    unsigned short m_maxPinchedParticleIndex;
    unsigned char unknown12c[0x54];
};

// src: PDB 1.10.155 (class, members, offsets and size 0x30)
class hclContactPointSet
{
public:
    // src: PDB 1.10.155 (struct, members and size 0x30)
    struct ContactPoint
    {
        hkVector4f m_contactPoint;
        hkVector4f m_contactNormal;
        hkVector4f m_contactVelocity;
    };

    ContactPoint* m_contactPoints;
    unsigned short* m_particleIndices;
    hkBool* m_contactEnabled;
    hkBool* m_particlePinched;
    signed char* m_contactPinchPriority;
    int m_numContactPoints;
};

// src: PDB 1.10.155 (class, members, offsets and size 0x1e0; gaps named by their offset)
class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositionsPrevious;
    unsigned char unknown038[0x150];
    hclContactPointSet m_contactPointSet;
    unsigned char unknown1b8[0x28];
};

// src: PDB 1.10.155 0x142025fc0
void _solveEnabledCachedContactsCPU(hclSimClothInstance* simClothInstance, float timestep)
{
    const hclSimClothData* simClothData = simClothInstance->m_simClothData;
    const unsigned short firstParticleIndex = simClothData->m_minPinchedParticleIndex;
    const unsigned short lastParticleIndex = simClothData->m_maxPinchedParticleIndex;

    for (unsigned short particleIndex = firstParticleIndex; particleIndex <= lastParticleIndex; ++particleIndex)
    {
        unsigned short contactIndex = (unsigned short)(particleIndex - firstParticleIndex);   // the contact index relative to the first particle, used by the enabled test and the contact point (the PDB lists no such local)
        if (!simClothInstance->m_contactPointSet.m_contactEnabled[contactIndex])
            continue;

        const hclContactPointSet::ContactPoint& contactPoint = simClothInstance->m_contactPointSet.m_contactPoints[contactIndex];
        hkVector4f& particlePosition = simClothInstance->m_particlePositions[particleIndex];
        hkVector4f& particlePositionPrevious = simClothInstance->m_particlePositionsPrevious[particleIndex];
        hkVector4f previousPosition = particlePositionPrevious;   // Q14: a copy of the previous position, kept for the bytes (the PDB lists no such local); 314 B with it (exact), 307 B reading the previous position through its reference
        const hclSimClothData::ParticleData& particleData = simClothData->m_particleDatas[particleIndex];

        hkVector4f offsetFromContact;
        offsetFromContact.setSub(particlePosition, contactPoint.m_contactPoint);
        const hkSimdFloat32 offsetAlongNormal = offsetFromContact.dot<3>(contactPoint.m_contactNormal);

        hkSimdFloat32 radius;
        radius.setFromFloat(particleData.m_radius);
        hkVector4f newParticlePosition;
        newParticlePosition.setAddMul(particlePosition, contactPoint.m_contactNormal, radius - offsetAlongNormal);

        hkVector4f motion;
        motion.setSub(newParticlePosition, previousPosition);
        hkVector4f timeScaledVelocity;
        timeScaledVelocity.setMul(contactPoint.m_contactVelocity, hkSimdFloat32(timestep));
        motion.sub(timeScaledVelocity);
        const hkSimdFloat32 motionAlongNormal = motion.dot<3>(contactPoint.m_contactNormal);

        hkVector4f newParticlePositionPrevious;
        newParticlePositionPrevious.setSubMul(motion, contactPoint.m_contactNormal, motionAlongNormal);
        newParticlePositionPrevious.mul(hkSimdFloat32(particleData.m_friction));
        particlePosition = newParticlePosition;
        newParticlePositionPrevious.add(previousPosition);

        particlePositionPrevious = newParticlePositionPrevious;
    }
}
}   // namespace ns_solveEnabledCachedContactsCPU

// @f4 0x142027c60  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:24
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_collideAndSolveSingleCollidable_hclTaperedCapsuleShape_hclRegularContactHandler {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclShape {
  public:
    struct hclShapeBufferStorage {
        hkVector4f m_storage[32];
    };
};
class hclTaperedCapsuleShape : public hclShape {
  public:
    hclTaperedCapsuleShape *createTransformedShape(const hkTransformf &, hclShapeBufferStorage &) const;
    void getClosestPoint4(const hkVector4f *const, const hkVector4f &, const hkUint16 *const, hkVector4f *const,
                          hkVector4f *const, hkVector4f &) const;
    void getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, hkUint16, hkVector4f &, hkVector4f &,
                         hkSimdFloat32 &) const;
};
template <class T> class hkLocalArray : public hkArray<T> {
    T *m_localMemory;
    int m_initialCapacity;
};

class hclCollidable : public hkReferencedObject {
  public:
    hkStringPtr m_name;
    hkTransformf m_transform;
    hkVector4f m_linearVelocity, m_angularVelocity;
    hkBool m_pinchDetectionEnabled;
    char m_pinchDetectionPriority;
    float m_pinchDetectionRadius;
    const hclShape *m_shape;
};
class hclSimClothData : public hkReferencedObject {
  public:
    struct ParticleData {
        float m_mass, m_invMass, m_radius, m_friction;
    };
    char m_simulationInfo[32];
    hkStringPtr m_name;
    hkArray<ParticleData> m_particleDatas;
};
class hclSimClothInstance : public hkReferencedObject {
  public:
    const hclSimClothData *m_simClothData;
    hkArray<hkVector4f> m_particlePositions, m_particlePositionsPrevious;
};

class hclRegularContactHandler {
  public:
    static __forceinline void solve(const hclCollidable &pCollidable, hkVector4f &position,
                                    hkVector4f &previous, hkVector4f surface, const hkVector4f &normal,
                                    const hkSimdFloat32 &radius, float frictionValue,
                                    const hkSimdFloat32 &timestepf) {
        const hkSimdFloat32 friction = hkSimdFloat32::convert(_mm_load1_ps(&frictionValue));
        hkVector4f offset, arm, velocity, corrected, displacement;
        offset.setSub(position, surface);
        const hkSimdFloat32 depth = radius - offset.dot<3>(normal);
        corrected.setAddMul(position, normal, depth);
        arm.setSub(surface, pCollidable.m_transform.getTranslation());
        const hkVector4f &angular = pCollidable.m_angularVelocity;
        velocity.setCross(angular, arm);
        velocity.add(pCollidable.m_linearVelocity);
        displacement.setSub(corrected, previous);
        displacement.subMul(timestepf, velocity);
        displacement.subMul(displacement.dot<3>(normal), normal);
        previous.addMul(friction, displacement);
        position = corrected;
    }
};
template <class Shape, class Handler>
void _collideAndSolveSingleCollidable(const hclCollidable *pCollidable, const hkLocalArray<hkUint16> &particles,
                                      const hkLocalArray<float> &radii, const hkLocalArray<float> &frictions,
                                      hclSimClothInstance *simClothInstance, float timestepf,
                                      Handler &contactHandler);

template <>
// src: PC_PDB_2019 0x142027c60
void _collideAndSolveSingleCollidable<hclTaperedCapsuleShape, hclRegularContactHandler>(
    const hclCollidable *pCollidable, const hkLocalArray<hkUint16> &particles, const hkLocalArray<float> &radii,
    const hkLocalArray<float> &frictions, hclSimClothInstance *simClothInstance, float timestepf,
    hclRegularContactHandler &contactHandler) {
    hkSimdFloat32 dt;
    dt.load<1>(&timestepf);
    hclShape::hclShapeBufferStorage buffer;
    const hclTaperedCapsuleShape *shape =
        static_cast<const hclTaperedCapsuleShape *>(pCollidable->m_shape)
            ->createTransformedShape(pCollidable->m_transform, buffer);
    const hkUint16 *cursor = particles.begin();
    hkVector4f *positions = simClothInstance->m_particlePositions.begin();
    hkVector4f *__restrict previous = simClothInstance->m_particlePositionsPrevious.begin();
    const int numBatches = hkUint16(particles.getSize() / 4);
    for (hkUint16 batch = 0; batch < numBatches; ++batch) {
        hkVector4f particlePositions[4], contactPoints[4], contactNormals[4], signedDistances, particleRadii,
            particleFrictions;
        const hkReal *__restrict radiusValues = &radii[batch * 4];
        particleRadii.load<4>(radiusValues);
        hkVector4f *sources[4];
        const hkUint16 particleIndices[4] = {cursor[0], cursor[1], cursor[2], cursor[3]};
        cursor += 4;
        hkUint16 indices[4];
        for (int lane = 0; lane < 4; ++lane) {
            indices[lane] = particleIndices[lane];
            sources[lane] = &positions[indices[lane]];
        }
        particlePositions[0].load<4>(&(*sources[0])(0));
        particlePositions[1].load<4>(&(*sources[1])(0));
        particlePositions[2].load<4>(&(*sources[2])(0));
        particlePositions[3].load<4>(&(*sources[3])(0));
        shape->getClosestPoint4(particlePositions, particleRadii, particleIndices, contactPoints,
                                contactNormals, signedDistances);
        signedDistances.sub(particleRadii);
        const hkVector4fComparison contacts = signedDistances.lessZero();
        const hkReal *frictionValues = &frictions[batch * 4];
        particleFrictions.load<4>(frictionValues);
        if (contacts.anyIsSet(hkVector4ComparisonMask::MASK_X)) {
            hkVector4f &pos = *sources[0];
            hkVector4f old = previous[indices[0]];
            contactHandler.solve(*pCollidable, pos, old, contactPoints[0], contactNormals[0],
                                 hkSimdFloat32::convert(_mm_set1_ps(particleRadii(0))), particleFrictions(0),
                                 dt);
            previous[indices[0]] = old;
        }
        if (contacts.anyIsSet(hkVector4ComparisonMask::MASK_Y)) {
            hkVector4f &pos = *sources[1];
            hkVector4f old = previous[indices[1]];
            contactHandler.solve(*pCollidable, pos, old, contactPoints[1], contactNormals[1],
                                 hkSimdFloat32::convert(_mm_set1_ps(particleRadii(1))), particleFrictions(1),
                                 dt);
            previous[indices[1]] = old;
        }
        if (contacts.anyIsSet(hkVector4ComparisonMask::MASK_Z)) {
            hkVector4f &pos = *sources[2];
            hkVector4f old = previous[indices[2]];
            contactHandler.solve(*pCollidable, pos, old, contactPoints[2], contactNormals[2],
                                 hkSimdFloat32::convert(_mm_set1_ps(particleRadii(2))), particleFrictions(2),
                                 dt);
            previous[indices[2]] = old;
        }
        if (contacts.anyIsSet(hkVector4ComparisonMask::MASK_W)) {
            hkVector4f &pos = *sources[3];
            hkVector4f old = previous[indices[3]];
            contactHandler.solve(*pCollidable, pos, old, contactPoints[3], contactNormals[3],
                                 hkSimdFloat32::convert(_mm_set1_ps(particleRadii(3))), particleFrictions(3),
                                 dt);
            previous[indices[3]] = old;
        }
    }
    const hkUint16 count = hkUint16(particles.getSize());
    const hkUint16 &remaining = count & 3;
    for (hkUint16 i = 0; i < remaining; ++i) {
        const hkUint16 index = *cursor++;
        hkVector4f &position = simClothInstance->m_particlePositions[index];
        hkSimdFloat32 particleRadius = hkSimdFloat32::convert(
            _mm_load1_ps(&simClothInstance->m_simClothData->m_particleDatas[index].m_radius));
        hkVector4f contactPoint, contactNormal;
        hkSimdFloat32 signedDistance;
        shape->getClosestPoint(position, particleRadius, index, contactPoint, contactNormal, signedDistance);
        signedDistance.sub(particleRadius);
        if (_mm_comilt_ss(signedDistance.m_real, _mm_setzero_ps())) {
            hkVector4f &oldPosition = simClothInstance->m_particlePositionsPrevious[index];
            hkVector4f old = oldPosition;
            hkVector4f pos = position;
            contactHandler.solve(*pCollidable, pos, old, contactPoint, contactNormal, particleRadius,
                                 simClothInstance->m_simClothData->m_particleDatas[index].m_friction, dt);
            position = pos;
            oldPosition = old;
        }
    }
}
}   // namespace ns_collideAndSolveSingleCollidable_hclTaperedCapsuleShape_hclRegularContactHandler
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1420289f0  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:24
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_collideAndSolveSingleCollidable_hclConvexHeightFieldShape_hclRegularContactHandler {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclShape {
  public:
    struct hclShapeBufferStorage {
        hkVector4f m_storage[32];
    };
};
class hclConvexHeightFieldShape : public hclShape {
  public:
    hclConvexHeightFieldShape *createTransformedShape(const hkTransformf &, hclShapeBufferStorage &) const;
    void getClosestPoint4(const hkVector4f *const, const hkVector4f &, const hkUint16 *const, hkVector4f *const,
                          hkVector4f *const, hkVector4f &) const;
    void getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, hkUint16, hkVector4f &, hkVector4f &,
                         hkSimdFloat32 &) const;
};
template <class T> class hkLocalArray : public hkArray<T> {
    T *m_localMemory;
    int m_initialCapacity;
};

class hclCollidable : public hkReferencedObject {
  public:
    hkStringPtr m_name;
    hkTransformf m_transform;
    hkVector4f m_linearVelocity, m_angularVelocity;
    hkBool m_pinchDetectionEnabled;
    char m_pinchDetectionPriority;
    float m_pinchDetectionRadius;
    const hclShape *m_shape;
};
class hclSimClothData : public hkReferencedObject {
  public:
    struct ParticleData {
        float m_mass, m_invMass, m_radius, m_friction;
    };
    char m_simulationInfo[32];
    hkStringPtr m_name;
    hkArray<ParticleData> m_particleDatas;
};
class hclSimClothInstance : public hkReferencedObject {
  public:
    const hclSimClothData *m_simClothData;
    hkArray<hkVector4f> m_particlePositions, m_particlePositionsPrevious;
};

class hclRegularContactHandler {
  public:
    static __forceinline void solve(const hclCollidable &pCollidable, hkVector4f &position,
                                    hkVector4f &previous, hkVector4f surface, const hkVector4f &normal,
                                    const hkSimdFloat32 &radius, float frictionValue,
                                    const hkSimdFloat32 &timestepf) {
        const hkSimdFloat32 friction = hkSimdFloat32::convert(_mm_load1_ps(&frictionValue));
        hkVector4f offset, arm, velocity, corrected, displacement;
        offset.setSub(position, surface);
        const hkSimdFloat32 depth = radius - offset.dot<3>(normal);
        corrected.setAddMul(position, normal, depth);
        arm.setSub(surface, pCollidable.m_transform.getTranslation());
        const hkVector4f &angular = pCollidable.m_angularVelocity;
        velocity.setCross(angular, arm);
        velocity.add(pCollidable.m_linearVelocity);
        displacement.setSub(corrected, previous);
        displacement.subMul(timestepf, velocity);
        displacement.subMul(displacement.dot<3>(normal), normal);
        previous.addMul(friction, displacement);
        position = corrected;
    }
};
template <class Shape, class Handler>
void _collideAndSolveSingleCollidable(const hclCollidable *pCollidable, const hkLocalArray<hkUint16> &particles,
                                      const hkLocalArray<float> &radii, const hkLocalArray<float> &frictions,
                                      hclSimClothInstance *simClothInstance, float timestepf,
                                      Handler &contactHandler);

template <>
// src: PC_PDB_2019 0x1420289f0
void _collideAndSolveSingleCollidable<hclConvexHeightFieldShape, hclRegularContactHandler>(
    const hclCollidable *pCollidable, const hkLocalArray<hkUint16> &particles, const hkLocalArray<float> &radii,
    const hkLocalArray<float> &frictions, hclSimClothInstance *simClothInstance, float timestepf,
    hclRegularContactHandler &contactHandler) {
    hkSimdFloat32 dt;
    dt.load<1>(&timestepf);
    hclShape::hclShapeBufferStorage buffer;
    const hclConvexHeightFieldShape *shape =
        static_cast<const hclConvexHeightFieldShape *>(pCollidable->m_shape)
            ->createTransformedShape(pCollidable->m_transform, buffer);
    const hkUint16 *cursor = particles.begin();
    hkVector4f *positions = simClothInstance->m_particlePositions.begin();
    hkVector4f *__restrict previous = simClothInstance->m_particlePositionsPrevious.begin();
    const int numBatches = hkUint16(particles.getSize() / 4);
    for (hkUint16 batch = 0; batch < numBatches; ++batch) {
        hkVector4f particlePositions[4], contactPoints[4], contactNormals[4], signedDistances, particleRadii,
            particleFrictions;
        const hkReal *__restrict radiusValues = &radii[batch * 4];
        particleRadii.load<4>(radiusValues);
        hkVector4f *sources[4];
        const hkUint16 particleIndices[4] = {cursor[0], cursor[1], cursor[2], cursor[3]};
        cursor += 4;
        hkUint16 indices[4];
        for (int lane = 0; lane < 4; ++lane) {
            indices[lane] = particleIndices[lane];
            sources[lane] = &positions[indices[lane]];
        }
        particlePositions[0].load<4>(&(*sources[0])(0));
        particlePositions[1].load<4>(&(*sources[1])(0));
        particlePositions[2].load<4>(&(*sources[2])(0));
        particlePositions[3].load<4>(&(*sources[3])(0));
        shape->getClosestPoint4(particlePositions, particleRadii, particleIndices, contactPoints,
                                contactNormals, signedDistances);
        signedDistances.sub(particleRadii);
        const hkVector4fComparison contacts = signedDistances.lessZero();
        const hkReal *frictionValues = &frictions[batch * 4];
        particleFrictions.load<4>(frictionValues);
        if (contacts.anyIsSet(hkVector4ComparisonMask::MASK_X)) {
            hkVector4f &pos = *sources[0];
            hkVector4f old = previous[indices[0]];
            contactHandler.solve(*pCollidable, pos, old, contactPoints[0], contactNormals[0],
                                 hkSimdFloat32::convert(_mm_set1_ps(particleRadii(0))), particleFrictions(0),
                                 dt);
            previous[indices[0]] = old;
        }
        if (contacts.anyIsSet(hkVector4ComparisonMask::MASK_Y)) {
            hkVector4f &pos = *sources[1];
            hkVector4f old = previous[indices[1]];
            contactHandler.solve(*pCollidable, pos, old, contactPoints[1], contactNormals[1],
                                 hkSimdFloat32::convert(_mm_set1_ps(particleRadii(1))), particleFrictions(1),
                                 dt);
            previous[indices[1]] = old;
        }
        if (contacts.anyIsSet(hkVector4ComparisonMask::MASK_Z)) {
            hkVector4f &pos = *sources[2];
            hkVector4f old = previous[indices[2]];
            contactHandler.solve(*pCollidable, pos, old, contactPoints[2], contactNormals[2],
                                 hkSimdFloat32::convert(_mm_set1_ps(particleRadii(2))), particleFrictions(2),
                                 dt);
            previous[indices[2]] = old;
        }
        if (contacts.anyIsSet(hkVector4ComparisonMask::MASK_W)) {
            hkVector4f &pos = *sources[3];
            hkVector4f old = previous[indices[3]];
            contactHandler.solve(*pCollidable, pos, old, contactPoints[3], contactNormals[3],
                                 hkSimdFloat32::convert(_mm_set1_ps(particleRadii(3))), particleFrictions(3),
                                 dt);
            previous[indices[3]] = old;
        }
    }
    const hkUint16 count = hkUint16(particles.getSize());
    const hkUint16 &remaining = count & 3;
    for (hkUint16 i = 0; i < remaining; ++i) {
        const hkUint16 index = *cursor++;
        hkVector4f &position = simClothInstance->m_particlePositions[index];
        hkSimdFloat32 particleRadius = hkSimdFloat32::convert(
            _mm_load1_ps(&simClothInstance->m_simClothData->m_particleDatas[index].m_radius));
        hkVector4f contactPoint, contactNormal;
        hkSimdFloat32 signedDistance;
        shape->getClosestPoint(position, particleRadius, index, contactPoint, contactNormal, signedDistance);
        signedDistance.sub(particleRadius);
        if (_mm_comilt_ss(signedDistance.m_real, _mm_setzero_ps())) {
            hkVector4f &oldPosition = simClothInstance->m_particlePositionsPrevious[index];
            hkVector4f old = oldPosition;
            hkVector4f pos = position;
            contactHandler.solve(*pCollidable, pos, old, contactPoint, contactNormal, particleRadius,
                                 simClothInstance->m_simClothData->m_particleDatas[index].m_friction, dt);
            position = pos;
            oldPosition = old;
        }
    }
}
}   // namespace ns_collideAndSolveSingleCollidable_hclConvexHeightFieldShape_hclRegularContactHandler
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x142029080  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:24
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_collideAndSolveSingleCollidable_hclConvexGeometryShape_hclPinchedContactHandlerCPU {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclShape : public hkReferencedObject
{
  public:
    struct hclShapeBufferStorage
    {
        char m_storage[512];
    };

    int m_type;
};

class hclConvexGeometryShape : public hclShape
{
  public:
    hclConvexGeometryShape* createTransformedShape(const hkTransformf& transform,
                                                   hclShape::hclShapeBufferStorage& buffer) const;
    void getClosestPoint(const hkVector4f& position, const hkSimdFloat32& radius, unsigned short index,
                         hkVector4f& contactPoint, hkVector4f& contactNormal, hkSimdFloat32& signedDistance) const;
    inline void getClosestPoint4(const hkVector4f* const positions, const hkVector4f& radii,
                                 const unsigned short* const indices, hkVector4f* const contactPoints,
                                 hkVector4f* const contactNormals, hkVector4f& signedDistances) const
    {
        hkSimdFloat32 signedDistance0;
        hkSimdFloat32 signedDistance1;
        hkSimdFloat32 signedDistance2;
        hkSimdFloat32 signedDistance3;
        getClosestPoint(positions[0], radii.getComponent<0>(), indices[0], contactPoints[0], contactNormals[0],
                        signedDistance0);
        getClosestPoint(positions[1], radii.getComponent<1>(), indices[1], contactPoints[1], contactNormals[1],
                        signedDistance1);
        getClosestPoint(positions[2], radii.getComponent<2>(), indices[2], contactPoints[2], contactNormals[2],
                        signedDistance2);
        getClosestPoint(positions[3], radii.getComponent<3>(), indices[3], contactPoints[3], contactNormals[3],
                        signedDistance3);
        signedDistances.set(signedDistance0, signedDistance1, signedDistance2, signedDistance3);
    }
};

class hclCollidable : public hkReferencedObject
{
  public:
    const char* m_name;
    hkTransformf m_transform;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkBool m_pinchDetectionEnabled;
    hkInt8 m_pinchDetectionPriority;
    hkReal m_pinchDetectionRadius;
    const hclShape* m_shape;
    inline void getPointVelocity(const hkVector4f& point, hkVector4f& velocityOut) const
    {
        hkVector4f relativePosition;
        relativePosition.setSub(point, m_transform.getTranslation());
        velocityOut.setCross(m_angularVelocity, relativePosition);
        velocityOut.add(m_linearVelocity);
    }
};

struct ContactPoint
{
    hkVector4f m_contactPoint;
    hkVector4f m_contactNormal;
    hkVector4f m_contactVelocity;
};

class hclPinchedContactHandlerCPU
{
  public:
    hkBool* m_contactEnabledInOut;
    hkBool* m_particlePinchedInOut;
    hkInt8* m_contactPinchPriorityInOut;
    ContactPoint* m_contactPointsOut;
    hkUint16 m_minPinchedParticleIndex;
    // Q14: In the first lane and scalar remainder, select each vector into a local before storing it.
    inline void pinchedContactLogic(hkUint16 particleIndex, const hkSimdFloat32& signedDistance,
                                    const hkVector4f& contactPoint, const hkVector4f& contactNormal,
                                    hkVector4f contactVelocity, const hkSimdFloat32& pinchRadius,
                                    const hclCollidable* collidable)
    {
        const hkInt8 priority = collidable->m_pinchDetectionPriority;
        const hkUint16 localIndex = (hkUint16)(particleIndex - m_minPinchedParticleIndex);
        hkInt8& contactPriority = m_contactPinchPriorityInOut[localIndex];
        hkBool& wasContacted = m_particlePinchedInOut[localIndex];
        hkBool& isPinched = m_contactEnabledInOut[localIndex];
        wasContacted = contactPriority >= 0;
        if (priority > contactPriority)
        {
            contactPriority = priority;
            hkSimdFloat32 distance;
            distance.setAdd(signedDistance, pinchRadius);
            const hkVector4fComparison inContact = distance.signBitSet();
            ContactPoint& data = m_contactPointsOut[localIndex];
            hkVector4f selectedPoint = contactPoint;
            selectedPoint.setSelect(inContact, selectedPoint, data.m_contactPoint);
            data.m_contactPoint = selectedPoint;
            hkVector4f selectedNormal = contactNormal;
            selectedNormal.setSelect(inContact, selectedNormal, data.m_contactNormal);
            data.m_contactNormal = selectedNormal;
            hkVector4f selectedVelocity = contactVelocity;
            selectedVelocity.setSelect(inContact, selectedVelocity, data.m_contactVelocity);
            data.m_contactVelocity = selectedVelocity;
            isPinched = inContact.anyIsSet();
        }
        else if (priority == contactPriority)
        {
            isPinched = false;
        }
    }

    // Q14: In the remaining lanes, save the previous velocity before updating the contact.
    // The two masked halves implement the same selection as setSelect.
    inline void pinchedContactLogicRemaining(hkUint16 particleIndex, const hkSimdFloat32& signedDistance,
                                             const hkVector4f& contactPoint, const hkVector4f& contactNormal,
                                             hkVector4f contactVelocity, const hkSimdFloat32& pinchRadius,
                                             const hclCollidable* collidable)
    {
        const hkInt8 priority = collidable->m_pinchDetectionPriority;
        const hkUint16 localIndex = (hkUint16)(particleIndex - m_minPinchedParticleIndex);
        hkInt8& contactPriority = m_contactPinchPriorityInOut[localIndex];
        hkBool& wasContacted = m_particlePinchedInOut[localIndex];
        hkBool& isPinched = m_contactEnabledInOut[localIndex];
        wasContacted = contactPriority >= 0;
        if (priority > contactPriority)
        {
            contactPriority = priority;
            hkSimdFloat32 distance;
            distance.setAdd(signedDistance, pinchRadius);
            const hkVector4fComparison inContact = distance.signBitSet();
            ContactPoint& data = m_contactPointsOut[localIndex];
            hkVector4f previousVelocity = data.m_contactVelocity;
            data.m_contactPoint.setSelect(inContact, contactPoint, data.m_contactPoint);
            hkVector4f selectedNormal = contactNormal;
            selectedNormal.setSelect(inContact, selectedNormal, data.m_contactNormal);
            data.m_contactNormal = selectedNormal;
            hkVector4f candidate = contactVelocity;
            previousVelocity.zeroIfTrue(inContact);
            candidate.zeroIfFalse(inContact);
            data.m_contactVelocity.m_quad = _mm_or_ps(previousVelocity.m_quad, candidate.m_quad);
            isPinched = inContact.anyIsSet();
        }
        else if (priority == contactPriority)
        {
            isPinched = false;
        }
    }

    // Q14: Keep the regular and pinched handlers' common argument list for both inline paths.
    inline void handle1Contact(hkUint16 particleIndex, const hkReal& signedDistance, const hclCollidable* collidable,
                               const hkVector4f& contactPoint, const hkVector4f& contactNormal,
                               const hkSimdFloat32& particleRadius, const hkSimdFloat32& friction, hkVector4f* position,
                               hkVector4f* velocity, const hkSimdFloat32& timestep)
    {
        hkVector4f contactVelocity;
        collidable->getPointVelocity(contactPoint, contactVelocity);
        hkSimdFloat32 pinchRadius;
        pinchRadius.load<1>(&collidable->m_pinchDetectionRadius);
        hkSimdFloat32 distance;
        distance.load<1>(&signedDistance);
        pinchedContactLogic(particleIndex, distance, contactPoint, contactNormal, contactVelocity, pinchRadius,
                            collidable);
    }

    inline void handleRemainingContact(hkUint16 particleIndex, const hkReal& signedDistance,
                                       const hclCollidable* collidable, const hkVector4f& contactPoint,
                                       const hkVector4f& contactNormal, const hkSimdFloat32& particleRadius,
                                       const hkSimdFloat32& friction, hkVector4f* position, hkVector4f* velocity,
                                       const hkSimdFloat32& timestep)
    {
        hkVector4f contactVelocity;
        collidable->getPointVelocity(contactPoint, contactVelocity);
        hkSimdFloat32 pinchRadius;
        pinchRadius.load<1>(&collidable->m_pinchDetectionRadius);
        hkSimdFloat32 distance;
        distance.load<1>(&signedDistance);
        pinchedContactLogicRemaining(particleIndex, distance, contactPoint, contactNormal, contactVelocity, pinchRadius,
                                     collidable);
    }
};

struct hclSimClothDataParticleData
{
    float m_mass;
    float m_invMass;
    float m_radius;
    float m_friction;
};

class hclSimClothData : public hkReferencedObject
{
  public:
    struct OverridableSimulationInfo
    {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond;
        float m_collisionTolerance;
        unsigned int m_subSteps;
        hkBool m_pinchDetectionEnabled;
        hkBool m_landscapeCollisionEnabled;
    };
    OverridableSimulationInfo m_simulationInfo;
    const char* m_name;
    hkArray<hclSimClothDataParticleData> m_particleDatas;
};

class hclSimClothInstance : public hkReferencedObject
{
  public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f> m_particlePositions;
    hkArray<hkVector4f> m_particlePositionsPrevious;
};

template <typename TShape, typename TContactHandlerType>
static void _collideAndSolveSingleCollidable(const hclCollidable* pCollidable, const hkArray<unsigned short>& particles,
                                             const hkArray<float>& radii, const hkArray<float>& frictions,
                                             hclSimClothInstance* simClothInstance, float timestepf,
                                             TContactHandlerType& contactHandler);

// src: PC_PDB_2019 0x142029080
template <>
void _collideAndSolveSingleCollidable<hclConvexGeometryShape, hclPinchedContactHandlerCPU>(
    const hclCollidable* pCollidable, const hkArray<unsigned short>& particles, const hkArray<float>& radii,
    const hkArray<float>& frictions, hclSimClothInstance* simClothInstance, float timestepf,
    hclPinchedContactHandlerCPU& contactHandler)
{
    hkSimdFloat32 timestep;
    timestep.setFromFloat(timestepf);
    hclShape::hclShapeBufferStorage buffer;
    const hclConvexGeometryShape* shape = static_cast<const hclConvexGeometryShape*>(pCollidable->m_shape);
    shape = shape->createTransformedShape(pCollidable->m_transform, buffer);
    const unsigned short* particleIndexPtr = particles.begin();
    hkSimdFloat32 pinchRadius;
    pinchRadius.setFromFloat(pCollidable->m_pinchDetectionRadius);
    hkVector4f* positions = simClothInstance->m_particlePositions.begin();
    hkVector4f* velocities = simClothInstance->m_particlePositionsPrevious.begin();
    // Q14: Group indices use the same 16-bit range as the particle indices.
    const int numGroups = (unsigned short)(particles.getSize() / 4);
    unsigned short i;
    for (i = 0; i < numGroups; i++)
    {
        hkVector4f contactNormals[4];
        hkVector4f particleRadii;
        particleRadii.load<4>(&radii[i * 4]);
        uint16_t particleIndices[4];
        particleIndices[0] = particleIndexPtr[0];
        particleIndices[1] = particleIndexPtr[1];
        particleIndices[2] = particleIndexPtr[2];
        particleIndices[3] = particleIndexPtr[3];
        particleIndexPtr += 4;
        const hkVector4f& position0 = positions[particleIndices[0]];
        const hkVector4f& position1 = positions[particleIndices[1]];
        const hkVector4f& position2 = positions[particleIndices[2]];
        const hkVector4f& position3 = positions[particleIndices[3]];
        hkVector4f particlePositions[4];
        particlePositions[0] = position0;
        particlePositions[1] = position1;
        particlePositions[2] = position2;
        particlePositions[3] = position3;
        hkVector4f contactPoints[4];
        hkVector4f signedDistances;
        shape->getClosestPoint4(particlePositions, particleRadii, particleIndices, contactPoints, contactNormals,
                                signedDistances);
        signedDistances.sub(particleRadii);
        hkVector4f pinchRadii;
        pinchRadii.setAll(pinchRadius);
        signedDistances.sub(pinchRadii);
        hkVector4f particleFrictions;
        particleFrictions.load<4>(&frictions[i * 4]);
        const hkVector4fComparison inPinchRange = signedDistances.lessZero();
        if (inPinchRange.anyIsSet<hkVector4ComparisonMask::MASK_X>())
        {
            contactHandler.handle1Contact(particleIndices[0], signedDistances(0), pCollidable, contactPoints[0],
                                          contactNormals[0], particleRadii.getComponent<0>(),
                                          particleFrictions.getComponent<0>(), positions + particleIndices[0],
                                          velocities + particleIndices[0], timestep);
        }
        if (inPinchRange.anyIsSet<hkVector4ComparisonMask::MASK_Y>())
        {
            contactHandler.handleRemainingContact(particleIndices[1], signedDistances(1), pCollidable, contactPoints[1],
                                                  contactNormals[1], particleRadii.getComponent<1>(),
                                                  particleFrictions.getComponent<1>(), positions + particleIndices[1],
                                                  velocities + particleIndices[1], timestep);
        }
        if (inPinchRange.anyIsSet<hkVector4ComparisonMask::MASK_Z>())
        {
            contactHandler.handleRemainingContact(particleIndices[2], signedDistances(2), pCollidable, contactPoints[2],
                                                  contactNormals[2], particleRadii.getComponent<2>(),
                                                  particleFrictions.getComponent<2>(), positions + particleIndices[2],
                                                  velocities + particleIndices[2], timestep);
        }
        if (inPinchRange.anyIsSet<hkVector4ComparisonMask::MASK_W>())
        {
            contactHandler.handleRemainingContact(particleIndices[3], signedDistances(3), pCollidable, contactPoints[3],
                                                  contactNormals[3], particleRadii.getComponent<3>(),
                                                  particleFrictions.getComponent<3>(), positions + particleIndices[3],
                                                  velocities + particleIndices[3], timestep);
        }
    }

    // Q14: Bind the narrowed particle count by reference for the scalar loop.
    const unsigned short& numRemaining = (unsigned short)(particles.getSize() & 3);
    for (i = 0; i < numRemaining; i++)
    {
        hkVector4f contactNormal;
        hkVector4f contactPoint;
        const unsigned short particleIndex = *particleIndexPtr++;
        hkSimdFloat32 particleRadius;
        particleRadius.load<1>(&simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_radius);
        hkSimdFloat32 signedDistance;
        shape->getClosestPoint(simClothInstance->m_particlePositions[particleIndex], particleRadius, particleIndex,
                               contactPoint, contactNormal, signedDistance);
        signedDistance.sub(particleRadius);
        signedDistance.sub(pinchRadius);
        if (signedDistance.getReal() >= 0.0f)
        {
            continue;
        }
        hkSimdFloat32 particleFriction;
        particleFriction.setFromFloat(simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_friction);
        contactHandler.handle1Contact(particleIndex, signedDistance.getReal(), pCollidable, contactPoint, contactNormal,
                                      particleRadius, particleFriction,
                                      &simClothInstance->m_particlePositions[particleIndex],
                                      &simClothInstance->m_particlePositionsPrevious[particleIndex], timestep);
    }
}
}   // namespace ns_collideAndSolveSingleCollidable_hclConvexGeometryShape_hclPinchedContactHandlerCPU
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x142029860  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:24
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_collideAndSolveSingleCollidable_hclConvexGeometryShape_hclRegularContactHandler {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclShape : public hkReferencedObject
{
public:
	struct hclShapeBufferStorage
	{
		char m_storage[512];
	};

	int32_t m_type;
};

class hclConvexGeometryShape : public hclShape
{
public:
	hclConvexGeometryShape* createTransformedShape(const hkTransformf& transform, hclShape::hclShapeBufferStorage& buffer) const;
	void getClosestPoint(const hkVector4f& position, const hkSimdFloat32& radius, hkUint16 index, hkVector4f& contactPoint, hkVector4f& contactNormal, hkSimdFloat32& signedDistance) const;
};

class hclCollidable : public hkReferencedObject
{
public:
    const char* m_name;
	hkTransformf m_transform;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkBool m_pinchDetectionEnabled;
	hkInt8 m_pinchDetectionPriority;
	hkReal m_pinchDetectionRadius;
	const hclShape* m_shape;

	inline void getPointVelocity(const hkVector4f& point, hkVector4f& velocityOut) const
	{
		hkVector4f relativePosition;
		relativePosition.setSub(point, m_transform.getTranslation());
		velocityOut.setCross(m_angularVelocity, relativePosition);
		velocityOut.add(m_linearVelocity);
	}
};

class hclRegularContactHandler
{
public:
	inline void handle1Contact(hkUint16 particleIndex, const hkReal& signedDistance, const hclCollidable* collidable, const hkVector4f& contactPoint, const hkVector4f& contactNormal, const hkSimdFloat32& particleRadius, const hkSimdFloat32& friction, hkVector4f* position, hkVector4f* previousPosition, const hkSimdFloat32& timestep)
	{
		hkVector4f toParticle;
		toParticle.setSub(*position, contactPoint);
		const hkSimdFloat32 penetration = particleRadius - toParticle.dot<3>(contactNormal);
		hkVector4f newPosition;
		newPosition.setAddMul(*position, contactNormal, penetration);
		hkVector4f collidableVelocity;
		collidable->getPointVelocity(contactPoint, collidableVelocity);
		hkVector4f motion;
		motion.setSub(newPosition, *previousPosition);
		motion.subMul(timestep, collidableVelocity);
		motion.subMul(contactNormal, contactNormal.dot<3>(motion));
		*position = newPosition;
		previousPosition->addMul(motion, friction);
	}
	inline void resolveFirst(hkUint16 particleIndex, const hkReal& signedDistance, const hclCollidable* collidable, const hkVector4f& contactPoint, const hkVector4f& contactNormal, hkSimdFloat32 particleRadius, const hkSimdFloat32& friction, hkVector4f& position, hkVector4f* previousPosition, const hkSimdFloat32& timestep)
	{
		hkVector4f toParticle;
		toParticle.setSub(position, contactPoint);
		const hkSimdFloat32 penetration = particleRadius - contactNormal.dot<3>(toParticle);
		hkVector4f oldPosition; oldPosition = *previousPosition;
		hkVector4f newPosition;
		newPosition.setAddMul(position, contactNormal, penetration);
		hkVector4f collidableVelocity;
		collidable->getPointVelocity(contactPoint, collidableVelocity);
		hkVector4f motion;
		motion.setSub(newPosition, oldPosition);
		motion.subMul(timestep, collidableVelocity);
		motion.subMul(contactNormal, contactNormal.dot<3>(motion));
		oldPosition.addMul(motion, friction);
		position = newPosition;
		*previousPosition = oldPosition;
	}
	inline void resolveSingle(hkUint16 particleIndex, const hkReal& signedDistance, const hclCollidable* collidable, const hkVector4f& contactPoint, const hkVector4f& contactNormal, const hkSimdFloat32& particleRadius, const hkReal& frictionValue, hkVector4f* __restrict position, hkVector4f& previousPosition, const hkSimdFloat32& timestep)
	{
		hkVector4f oldPosition; oldPosition = previousPosition;
		hkVector4f toParticle;
		toParticle.setSub(*position, contactPoint);
		const hkSimdFloat32 penetration = particleRadius - toParticle.dot<3>(contactNormal);
		hkVector4f newPosition;
		newPosition.setAddMul(*position, contactNormal, penetration);
		hkVector4f collidableVelocity;
		collidable->getPointVelocity(contactPoint, collidableVelocity);
		hkVector4f motion;
		motion.setSub(newPosition, oldPosition);
		motion.subMul(collidableVelocity, timestep);
		motion.subMul(contactNormal, motion.dot<3>(contactNormal));
		hkSimdFloat32 friction; friction.load<1>(&frictionValue);
		oldPosition.setAddMul(oldPosition, motion, friction);
		*position = newPosition;
		previousPosition = oldPosition;
	}
};

struct hclSimClothDataParticleData
{
	float m_mass;
	float m_invMass;
	float m_radius;
	float m_friction;
};

class hclSimClothData : public hkReferencedObject
{
public:
    struct OverridableSimulationInfo {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond;
        float m_collisionTolerance;
        unsigned int m_subSteps;
        hkBool m_pinchDetectionEnabled;
        hkBool m_landscapeCollisionEnabled;
    };
    OverridableSimulationInfo m_simulationInfo;
    const char* m_name;
    hkArray<hclSimClothDataParticleData> m_particleDatas;
};

class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;
	hkArray<hkVector4f> m_particlePositions;
	hkArray<hkVector4f> m_particlePositionsPrevious;
};

template <typename TShape, typename TContactHandlerType>
static void _collideAndSolveSingleCollidable(const hclCollidable* pCollidable, const hkArray<unsigned short>& particles, const hkArray<float>& radii, const hkArray<float>& frictions, hclSimClothInstance* simClothInstance, float timestepf, TContactHandlerType& contactHandler);

// src: PC_PDB_2019 0x142029860
template <>
void _collideAndSolveSingleCollidable<hclConvexGeometryShape, hclRegularContactHandler>(const hclCollidable* pCollidable, const hkArray<unsigned short>& particles, const hkArray<float>& radii, const hkArray<float>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclRegularContactHandler& contactHandler)
{

	hkSimdFloat32 timestep; timestep.m_real = _mm_set1_ps(timestepf);
	hclShape::hclShapeBufferStorage buffer;
	const hclConvexGeometryShape* shape = static_cast<const hclConvexGeometryShape*>(pCollidable->m_shape);
	shape = shape->createTransformedShape(pCollidable->m_transform, buffer);
	const unsigned short* particleIndexPtr = particles.begin();
	hkVector4f* positions = simClothInstance->m_particlePositions.begin();
	hkVector4f* previousPositions = simClothInstance->m_particlePositionsPrevious.begin();


	const unsigned short numGroups = (unsigned short)(particles.getSize() / 4);

	hkVector4f contactNormals[4];
	unsigned short i;
	for (i = 0; i < numGroups; i++)
	{

		hkVector4f particleRadii;
		particleRadii.load<4>(&radii[i * 4]);
		const unsigned short index0 = particleIndexPtr[0];
		const unsigned short index1 = particleIndexPtr[1];
		const unsigned short index2 = particleIndexPtr[2];
		const unsigned short index3 = particleIndexPtr[3];
		particleIndexPtr += 4;
		hkVector4f* p0 = positions + index0;
		hkVector4f* p1 = positions + index1;
		hkVector4f* p2 = positions + index2;
		hkVector4f* p3 = positions + index3;
		hkVector4f* __restrict prev0 = previousPositions + index0;
		hkVector4f* prev2 = previousPositions + index2;
		hkVector4f particlePositions[4];
		particlePositions[0] = *p0;
		particlePositions[1] = *p1;
		particlePositions[2] = *p2;
		particlePositions[3] = *p3;
		hkVector4f contactPoints[4];
		hkVector4f signedDistances;
		hkSimdFloat32 distance0;
		hkSimdFloat32 distance1;
		hkSimdFloat32 distance2;
		hkSimdFloat32 distance3;
		shape->getClosestPoint(particlePositions[0], particleRadii.getComponent<0>(), index0, contactPoints[0], contactNormals[0], distance0);
		shape->getClosestPoint(particlePositions[1], particleRadii.getComponent<1>(), index1, contactPoints[1], contactNormals[1], distance1);
		shape->getClosestPoint(particlePositions[2], particleRadii.getComponent<2>(), index2, contactPoints[2], contactNormals[2], distance2);
		shape->getClosestPoint(particlePositions[3], particleRadii.getComponent<3>(), index3, contactPoints[3], contactNormals[3], distance3);
		signedDistances.set(distance0, distance1, distance2, distance3);
		signedDistances.sub(particleRadii);
		const hkVector4fComparison& inContact = signedDistances.lessZero();
		hkVector4f particleFrictions;
		particleFrictions.load<4>(&frictions[i * 4]);
		if (inContact.anyIsSet<hkVector4ComparisonMask::MASK_X>())
		{
			hkSimdFloat32 particleRadius;
			particleRadius.load<1>(&particleRadii(0));
			hkSimdFloat32 particleFriction;
			particleFriction.load<1>(&particleFrictions(0));
			contactHandler.resolveFirst(index0, signedDistances(0), pCollidable, contactPoints[0], *(contactNormals + 0), particleRadius, particleFriction, positions[index0], prev0, timestep);
		}
		if (inContact.anyIsSet<hkVector4ComparisonMask::MASK_Y>())
		{
			hkSimdFloat32 particleRadius;
			particleRadius.load<1>(&particleRadii(1));
			hkSimdFloat32 particleFriction;
			particleFriction.load<1>(&particleFrictions(1));
			contactHandler.handle1Contact(index1, signedDistances(1), pCollidable, contactPoints[1], contactNormals[1], particleRadius, particleFriction, positions + index1, previousPositions + index1, timestep);
		}
		if (inContact.anyIsSet<hkVector4ComparisonMask::MASK_Z>())
		{
			hkSimdFloat32 particleRadius;
			particleRadius.load<1>(&particleRadii(2));
			hkSimdFloat32 particleFriction;
			particleFriction.load<1>(&particleFrictions(2));
			contactHandler.handle1Contact(index2, signedDistances(2), pCollidable, contactPoints[2], contactNormals[2], particleRadius, particleFriction, positions + index2, prev2, timestep);
		}
		if (inContact.anyIsSet<hkVector4ComparisonMask::MASK_W>())
		{
			hkSimdFloat32 particleRadius;
			particleRadius.load<1>(&particleRadii(3));
			hkSimdFloat32 particleFriction;
			particleFriction.load<1>(&particleFrictions(3));
			contactHandler.handle1Contact(index3, signedDistances(3), pCollidable, contactPoints[3], contactNormals[3], particleRadius, particleFriction, p3, previousPositions + index3, timestep);
		}
	}

	const unsigned short& numRemaining = (unsigned short)(particles.getSize() & 3);
	for (i = 0; i < numRemaining; i++)
	{
		hkVector4f contactNormal;
		const unsigned short particleIndex = *particleIndexPtr++;
		hkVector4f contactPoint;

		hkSimdFloat32 particleRadius; particleRadius.load<1>(&simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_radius);
		hkSimdFloat32 signedDistance;
		hkVector4f& particlePosition = simClothInstance->m_particlePositions[particleIndex];
		shape->getClosestPoint(particlePosition, particleRadius, particleIndex, contactPoint, contactNormal, signedDistance);
		signedDistance.sub(particleRadius);
		if (signedDistance.getReal() >= 0.0f)
		{
			continue;
		}


		contactHandler.resolveSingle(particleIndex, signedDistance.getReal(), pCollidable, contactPoint, contactNormal, particleRadius, simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_friction, &particlePosition, simClothInstance->m_particlePositionsPrevious[particleIndex], timestep);
	}
}
}   // namespace ns_collideAndSolveSingleCollidable_hclConvexGeometryShape_hclRegularContactHandler
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14202c860  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:24
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_collideAndSolveSingleCollidable_hclPointContactPlanesShape_hclRegularContactHandler {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclShape : public hkReferencedObject {
public:
    unsigned m_type;
    unsigned m_shapeState;
};
class hclPointContactPlanesShape : public hclShape {
public:
    hkVector4f *m_contactPlanes;
    __forceinline void getClosestPoint4(const hkVector4f *current, const hkVector4f &radius,
            const hkUint16 *indices, hkVector4f *surfaces, hkVector4f *normals, hkVector4f &distances) const {
        normals[0] = m_contactPlanes[indices[0]];
        normals[1] = m_contactPlanes[indices[1]];
        normals[2] = m_contactPlanes[indices[2]];
        normals[3] = m_contactPlanes[indices[3]];
        hkVector4Util::dot3_4vs4(normals[0], current[0], normals[1], current[1],
                                normals[2], current[2], normals[3], current[3], distances);
        hkVector4f offsets;
        offsets.set(normals[0].getComponent<3>(), normals[1].getComponent<3>(),
                    normals[2].getComponent<3>(), normals[3].getComponent<3>());
        distances.add(offsets);
        distances.add(radius);
        surfaces[0] = current[0]; surfaces[0].subMul(distances.getComponent<0>(), normals[0]);
        surfaces[1] = current[1]; surfaces[1].subMul(distances.getComponent<1>(), normals[1]);
        surfaces[2] = current[2]; surfaces[2].subMul(distances.getComponent<2>(), normals[2]);
        surfaces[3] = current[3]; surfaces[3].subMul(distances.getComponent<3>(), normals[3]);
    }
    __forceinline void getClosestPoint(const hkVector4f &current, const hkSimdFloat32 &radius,
            hkUint16 index, hkVector4f &surface, hkVector4f &normal, hkSimdFloat32 &distance) const {
        normal = m_contactPlanes[index];
        distance = normal.dot4xyz1(current) + radius;
        surface = current; surface.subMul(distance, normal);
    }
};
class hclCollidable : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkTransformf m_transform;
    hkVector4f m_linearVelocity, m_angularVelocity;
    hkBool m_pinchDetectionEnabled;
    char m_pinchDetectionPriority;
    float m_pinchDetectionRadius;
    const hclShape* m_shape;
};
struct hclSimClothData : public hkReferencedObject {
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
    char m_simulationInfo[32];
    hkStringPtr m_name;
    hkArray<ParticleData> m_particleDatas;
};
struct hclSimClothInstance : public hkReferencedObject {
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f> m_particlePositions, m_particlePositionsPrevious;
};
template<class T> struct hkLocalArray : public hkArray<T> {
    T* m_localMemory;
    int m_initialCapacity;
};
struct hclRegularContactHandler {
    static __forceinline void solve(const hclCollidable& pCollidable, hkVector4f& position, hkVector4f& previous,
        const hkVector4f& surface, const hkVector4f& normal, const hkSimdFloat32 &radius, const hkSimdFloat32 &friction, const hkSimdFloat32 &timestepf) {
        hkVector4f offset, arm, velocity, corrected, displacement;
        offset.setSub(position, surface);
        const hkSimdFloat32 depth = radius - offset.dot<3>(normal);
        arm.setSub(surface, pCollidable.m_transform.getTranslation());
        corrected.setAddMul(position, normal, depth);
        velocity.setCross(pCollidable.m_angularVelocity, arm);
        velocity.add(pCollidable.m_linearVelocity);
        displacement.setSub(corrected, previous);
        displacement.subMul(timestepf, velocity);
        position = corrected;
        displacement.subMul(displacement.dot<3>(normal), normal);
        previous.addMul(friction, displacement);
    }
};
// Project each particle onto its contact plane and resolve motion relative to the collidable.
template <class Shape, class Handler>
void _collideAndSolveSingleCollidable(const hclCollidable *, const hkLocalArray<hkUint16> &,
    const hkLocalArray<float> &, const hkLocalArray<float> &, hclSimClothInstance *, float, Handler &);

template <>
// src: PC_PDB_2019 0x14202c860
void _collideAndSolveSingleCollidable<hclPointContactPlanesShape, hclRegularContactHandler>(
    const hclCollidable* pCollidable, const hkLocalArray<hkUint16>& particles,
    const hkLocalArray<float>& radii, const hkLocalArray<float>& frictions, hclSimClothInstance* simClothInstance,
    float timestepf, hclRegularContactHandler& contactHandler) {
    const hkSimdFloat32 dt = hkSimdFloat32::convert(_mm_set1_ps(timestepf));
    const hclPointContactPlanesShape* shape = static_cast<const hclPointContactPlanesShape*>(pCollidable->m_shape);
    const hkUint16* cursor = particles.begin();
    hkVector4f* positions = simClothInstance->m_particlePositions.begin();
    hkVector4f* __restrict previous = simClothInstance->m_particlePositionsPrevious.begin();
    const int numBatches = hkUint16(particles.getSize() / 4);
    for (hkUint16 batch = 0; batch < numBatches; ++batch) {
        hkVector4f current[4], surfaces[4], normals[4], distances, particleRadii, particleFrictions;
        const hkReal *radiusValues = &radii[batch * 4];
        particleRadii.load<4>(radiusValues);
        const hkUint16 first = cursor[0], second = cursor[1], third = cursor[2], fourth = cursor[3];
        hkUint16 indices[4] = {first, second, third, fourth};
        cursor += 4;
        current[0].load<4>(&positions[first](0));
        current[1].load<4>(&positions[second](0));
        current[2].load<4>(&positions[third](0));
        current[3].load<4>(&positions[fourth](0));
        shape->getClosestPoint4(current, particleRadii, indices, surfaces, normals, distances);
        distances.sub(particleRadii);
        const hkReal *frictionValues = &frictions[batch * 4];
        particleFrictions.load<4>(frictionValues);
        const int mask = distances.lessZero().getMask();
        if (mask & 1)
            contactHandler.solve(*pCollidable, positions[indices[0]], previous[indices[0]], surfaces[0], normals[0],
                hkSimdFloat32::convert(_mm_set1_ps(particleRadii(0))),
                hkSimdFloat32::convert(_mm_set1_ps(particleFrictions(0))), dt);
        if (mask & 2)
            contactHandler.solve(*pCollidable, positions[indices[1]], previous[indices[1]], surfaces[1], normals[1],
                hkSimdFloat32::convert(_mm_set1_ps(particleRadii(1))),
                hkSimdFloat32::convert(_mm_set1_ps(particleFrictions(1))), dt);
        if (mask & 4)
            contactHandler.solve(*pCollidable, positions[indices[2]], previous[indices[2]], surfaces[2], normals[2],
                hkSimdFloat32::convert(_mm_set1_ps(particleRadii(2))),
                hkSimdFloat32::convert(_mm_set1_ps(particleFrictions(2))), dt);
        if (mask & 8)
            contactHandler.solve(*pCollidable, positions[indices[3]], previous[indices[3]], surfaces[3], normals[3],
                hkSimdFloat32::convert(_mm_set1_ps(particleRadii(3))),
                hkSimdFloat32::convert(_mm_set1_ps(particleFrictions(3))), dt);
    }
    const hkUint16 count = hkUint16(particles.getSize());
    const hkUint16& remaining = count & 3;
    for (hkUint16 i = 0; i < remaining; ++i) {
        const hkUint16 index = *cursor++;
        hkVector4f& position = simClothInstance->m_particlePositions[index];
        hkSimdFloat32 radius = hkSimdFloat32::convert(_mm_load1_ps(&simClothInstance->m_simClothData->m_particleDatas[index].m_radius));
        hkVector4f surface, normal;
        hkSimdFloat32 distance;
        hkVector4f particlePosition;
        particlePosition.m_quad = _mm_load_ps(&position(0));
        shape->getClosestPoint(particlePosition, radius, index, surface, normal, distance);
        distance.sub(radius);
        if (_mm_comilt_ss(distance.m_real, _mm_setzero_ps())) {
            hkVector4f& oldPosition = simClothInstance->m_particlePositionsPrevious[index];
            hkVector4f old = oldPosition;
            hkVector4f pos = position;
            contactHandler.solve(*pCollidable, pos, old, surface, normal, radius,
                hkSimdFloat32::convert(_mm_load1_ps(&simClothInstance->m_simClothData->m_particleDatas[index].m_friction)), dt);
            position = pos;
            oldPosition = old;
        }
    }
}
}   // namespace ns_collideAndSolveSingleCollidable_hclPointContactPlanesShape_hclRegularContactHandler
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14202cf40  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:24
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_collideAndSolveSingleCollidable_hclConvexPlanesShape_hclPinchedContactHandlerCPU {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclShape : public hkReferencedObject
{
  public:
    struct hclShapeBufferStorage
    {
        char m_storage[512];
    };

    int m_type;
};

class hclConvexPlanesShape : public hclShape
{
  public:
    hclConvexPlanesShape* createTransformedShape(const hkTransformf& transform,
                                                   hclShape::hclShapeBufferStorage& buffer) const;
    void getClosestPoint(const hkVector4f& position, const hkSimdFloat32& radius, unsigned short index,
                         hkVector4f& contactPoint, hkVector4f& contactNormal, hkSimdFloat32& signedDistance) const;
    inline void getClosestPoint4(const hkVector4f* const positions, const hkVector4f& radii,
                                 const unsigned short* const indices, hkVector4f* const contactPoints,
                                 hkVector4f* const contactNormals, hkVector4f& signedDistances) const
    {
        hkSimdFloat32 signedDistance0;
        hkSimdFloat32 signedDistance1;
        hkSimdFloat32 signedDistance2;
        hkSimdFloat32 signedDistance3;
        getClosestPoint(positions[0], radii.getComponent<0>(), indices[0], contactPoints[0], contactNormals[0],
                        signedDistance0);
        getClosestPoint(positions[1], radii.getComponent<1>(), indices[1], contactPoints[1], contactNormals[1],
                        signedDistance1);
        getClosestPoint(positions[2], radii.getComponent<2>(), indices[2], contactPoints[2], contactNormals[2],
                        signedDistance2);
        getClosestPoint(positions[3], radii.getComponent<3>(), indices[3], contactPoints[3], contactNormals[3],
                        signedDistance3);
        signedDistances.set(signedDistance0, signedDistance1, signedDistance2, signedDistance3);
    }
};

class hclCollidable : public hkReferencedObject
{
  public:
    const char* m_name;
    hkTransformf m_transform;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkBool m_pinchDetectionEnabled;
    hkInt8 m_pinchDetectionPriority;
    hkReal m_pinchDetectionRadius;
    const hclShape* m_shape;
    inline void getPointVelocity(const hkVector4f& point, hkVector4f& velocityOut) const
    {
        hkVector4f relativePosition;
        relativePosition.setSub(point, m_transform.getTranslation());
        velocityOut.setCross(m_angularVelocity, relativePosition);
        velocityOut.add(m_linearVelocity);
    }
};

struct ContactPoint
{
    hkVector4f m_contactPoint;
    hkVector4f m_contactNormal;
    hkVector4f m_contactVelocity;
};

class hclPinchedContactHandlerCPU
{
  public:
    hkBool* m_contactEnabledInOut;
    hkBool* m_particlePinchedInOut;
    hkInt8* m_contactPinchPriorityInOut;
    ContactPoint* m_contactPointsOut;
    hkUint16 m_minPinchedParticleIndex;
    // Q14: In the first lane and scalar remainder, select each vector into a local before storing it.
    inline void pinchedContactLogic(hkUint16 particleIndex, const hkSimdFloat32& signedDistance,
                                    const hkVector4f& contactPoint, const hkVector4f& contactNormal,
                                    hkVector4f contactVelocity, const hkSimdFloat32& pinchRadius,
                                    const hclCollidable* collidable)
    {
        const hkInt8 priority = collidable->m_pinchDetectionPriority;
        const hkUint16 localIndex = (hkUint16)(particleIndex - m_minPinchedParticleIndex);
        hkInt8& contactPriority = m_contactPinchPriorityInOut[localIndex];
        hkBool& wasContacted = m_particlePinchedInOut[localIndex];
        hkBool& isPinched = m_contactEnabledInOut[localIndex];
        wasContacted = contactPriority >= 0;
        if (priority > contactPriority)
        {
            contactPriority = priority;
            hkSimdFloat32 distance;
            distance.setAdd(signedDistance, pinchRadius);
            const hkVector4fComparison inContact = distance.signBitSet();
            ContactPoint& data = m_contactPointsOut[localIndex];
            hkVector4f selectedPoint = contactPoint;
            selectedPoint.setSelect(inContact, selectedPoint, data.m_contactPoint);
            data.m_contactPoint = selectedPoint;
            hkVector4f selectedNormal = contactNormal;
            selectedNormal.setSelect(inContact, selectedNormal, data.m_contactNormal);
            data.m_contactNormal = selectedNormal;
            hkVector4f selectedVelocity = contactVelocity;
            selectedVelocity.setSelect(inContact, selectedVelocity, data.m_contactVelocity);
            data.m_contactVelocity = selectedVelocity;
            isPinched = inContact.anyIsSet();
        }
        else if (priority == contactPriority)
        {
            isPinched = false;
        }
    }

    // Q14: In the remaining lanes, save the previous velocity before updating the contact.
    // The two masked halves implement the same selection as setSelect.
    inline void pinchedContactLogicRemaining(hkUint16 particleIndex, const hkSimdFloat32& signedDistance,
                                             const hkVector4f& contactPoint, const hkVector4f& contactNormal,
                                             hkVector4f contactVelocity, const hkSimdFloat32& pinchRadius,
                                             const hclCollidable* collidable)
    {
        const hkInt8 priority = collidable->m_pinchDetectionPriority;
        const hkUint16 localIndex = (hkUint16)(particleIndex - m_minPinchedParticleIndex);
        hkInt8& contactPriority = m_contactPinchPriorityInOut[localIndex];
        hkBool& wasContacted = m_particlePinchedInOut[localIndex];
        hkBool& isPinched = m_contactEnabledInOut[localIndex];
        wasContacted = contactPriority >= 0;
        if (priority > contactPriority)
        {
            contactPriority = priority;
            hkSimdFloat32 distance;
            distance.setAdd(signedDistance, pinchRadius);
            const hkVector4fComparison inContact = distance.signBitSet();
            ContactPoint& data = m_contactPointsOut[localIndex];
            hkVector4f previousVelocity = data.m_contactVelocity;
            data.m_contactPoint.setSelect(inContact, contactPoint, data.m_contactPoint);
            hkVector4f selectedNormal = contactNormal;
            selectedNormal.setSelect(inContact, selectedNormal, data.m_contactNormal);
            data.m_contactNormal = selectedNormal;
            hkVector4f candidate = contactVelocity;
            previousVelocity.zeroIfTrue(inContact);
            candidate.zeroIfFalse(inContact);
            data.m_contactVelocity.m_quad = _mm_or_ps(previousVelocity.m_quad, candidate.m_quad);
            isPinched = inContact.anyIsSet();
        }
        else if (priority == contactPriority)
        {
            isPinched = false;
        }
    }

    // Q14: Keep the regular and pinched handlers' common argument list for both inline paths.
    inline void handle1Contact(hkUint16 particleIndex, const hkReal& signedDistance, const hclCollidable* collidable,
                               const hkVector4f& contactPoint, const hkVector4f& contactNormal,
                               const hkSimdFloat32& particleRadius, const hkSimdFloat32& friction, hkVector4f* position,
                               hkVector4f* velocity, const hkSimdFloat32& timestep)
    {
        hkVector4f contactVelocity;
        collidable->getPointVelocity(contactPoint, contactVelocity);
        hkSimdFloat32 pinchRadius;
        pinchRadius.load<1>(&collidable->m_pinchDetectionRadius);
        hkSimdFloat32 distance;
        distance.load<1>(&signedDistance);
        pinchedContactLogic(particleIndex, distance, contactPoint, contactNormal, contactVelocity, pinchRadius,
                            collidable);
    }

    inline void handleRemainingContact(hkUint16 particleIndex, const hkReal& signedDistance,
                                       const hclCollidable* collidable, const hkVector4f& contactPoint,
                                       const hkVector4f& contactNormal, const hkSimdFloat32& particleRadius,
                                       const hkSimdFloat32& friction, hkVector4f* position, hkVector4f* velocity,
                                       const hkSimdFloat32& timestep)
    {
        hkVector4f contactVelocity;
        collidable->getPointVelocity(contactPoint, contactVelocity);
        hkSimdFloat32 pinchRadius;
        pinchRadius.load<1>(&collidable->m_pinchDetectionRadius);
        hkSimdFloat32 distance;
        distance.load<1>(&signedDistance);
        pinchedContactLogicRemaining(particleIndex, distance, contactPoint, contactNormal, contactVelocity, pinchRadius,
                                     collidable);
    }
};

struct hclSimClothDataParticleData
{
    float m_mass;
    float m_invMass;
    float m_radius;
    float m_friction;
};

class hclSimClothData : public hkReferencedObject
{
  public:
    struct OverridableSimulationInfo
    {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond;
        float m_collisionTolerance;
        unsigned int m_subSteps;
        hkBool m_pinchDetectionEnabled;
        hkBool m_landscapeCollisionEnabled;
    };
    OverridableSimulationInfo m_simulationInfo;
    const char* m_name;
    hkArray<hclSimClothDataParticleData> m_particleDatas;
};

class hclSimClothInstance : public hkReferencedObject
{
  public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f> m_particlePositions;
    hkArray<hkVector4f> m_particlePositionsPrevious;
};

template <typename TShape, typename TContactHandlerType>
static void _collideAndSolveSingleCollidable(const hclCollidable* pCollidable, const hkArray<unsigned short>& particles,
                                             const hkArray<float>& radii, const hkArray<float>& frictions,
                                             hclSimClothInstance* simClothInstance, float timestepf,
                                             TContactHandlerType& contactHandler);

// src: PC_PDB_2019 0x14202cf40
template <>
void _collideAndSolveSingleCollidable<hclConvexPlanesShape, hclPinchedContactHandlerCPU>(
    const hclCollidable* pCollidable, const hkArray<unsigned short>& particles, const hkArray<float>& radii,
    const hkArray<float>& frictions, hclSimClothInstance* simClothInstance, float timestepf,
    hclPinchedContactHandlerCPU& contactHandler)
{
    hkSimdFloat32 timestep;
    timestep.setFromFloat(timestepf);
    hclShape::hclShapeBufferStorage buffer;
    const hclConvexPlanesShape* shape = static_cast<const hclConvexPlanesShape*>(pCollidable->m_shape);
    shape = shape->createTransformedShape(pCollidable->m_transform, buffer);
    const unsigned short* particleIndexPtr = particles.begin();
    hkSimdFloat32 pinchRadius;
    pinchRadius.setFromFloat(pCollidable->m_pinchDetectionRadius);
    hkVector4f* positions = simClothInstance->m_particlePositions.begin();
    hkVector4f* velocities = simClothInstance->m_particlePositionsPrevious.begin();
    // Q14: Group indices use the same 16-bit range as the particle indices.
    const int numGroups = (unsigned short)(particles.getSize() / 4);
    unsigned short i;
    for (i = 0; i < numGroups; i++)
    {
        hkVector4f contactNormals[4];
        hkVector4f particleRadii;
        particleRadii.load<4>(&radii[i * 4]);
        uint16_t particleIndices[4];
        particleIndices[0] = particleIndexPtr[0];
        particleIndices[1] = particleIndexPtr[1];
        particleIndices[2] = particleIndexPtr[2];
        particleIndices[3] = particleIndexPtr[3];
        particleIndexPtr += 4;
        const hkVector4f& position0 = positions[particleIndices[0]];
        const hkVector4f& position1 = positions[particleIndices[1]];
        const hkVector4f& position2 = positions[particleIndices[2]];
        const hkVector4f& position3 = positions[particleIndices[3]];
        hkVector4f particlePositions[4];
        particlePositions[0] = position0;
        particlePositions[1] = position1;
        particlePositions[2] = position2;
        particlePositions[3] = position3;
        hkVector4f contactPoints[4];
        hkVector4f signedDistances;
        shape->getClosestPoint4(particlePositions, particleRadii, particleIndices, contactPoints, contactNormals,
                                signedDistances);
        signedDistances.sub(particleRadii);
        hkVector4f pinchRadii;
        pinchRadii.setAll(pinchRadius);
        signedDistances.sub(pinchRadii);
        hkVector4f particleFrictions;
        particleFrictions.load<4>(&frictions[i * 4]);
        const hkVector4fComparison inPinchRange = signedDistances.lessZero();
        if (inPinchRange.anyIsSet<hkVector4ComparisonMask::MASK_X>())
        {
            contactHandler.handle1Contact(particleIndices[0], signedDistances(0), pCollidable, contactPoints[0],
                                          contactNormals[0], particleRadii.getComponent<0>(),
                                          particleFrictions.getComponent<0>(), positions + particleIndices[0],
                                          velocities + particleIndices[0], timestep);
        }
        if (inPinchRange.anyIsSet<hkVector4ComparisonMask::MASK_Y>())
        {
            contactHandler.handleRemainingContact(particleIndices[1], signedDistances(1), pCollidable, contactPoints[1],
                                                  contactNormals[1], particleRadii.getComponent<1>(),
                                                  particleFrictions.getComponent<1>(), positions + particleIndices[1],
                                                  velocities + particleIndices[1], timestep);
        }
        if (inPinchRange.anyIsSet<hkVector4ComparisonMask::MASK_Z>())
        {
            contactHandler.handleRemainingContact(particleIndices[2], signedDistances(2), pCollidable, contactPoints[2],
                                                  contactNormals[2], particleRadii.getComponent<2>(),
                                                  particleFrictions.getComponent<2>(), positions + particleIndices[2],
                                                  velocities + particleIndices[2], timestep);
        }
        if (inPinchRange.anyIsSet<hkVector4ComparisonMask::MASK_W>())
        {
            contactHandler.handleRemainingContact(particleIndices[3], signedDistances(3), pCollidable, contactPoints[3],
                                                  contactNormals[3], particleRadii.getComponent<3>(),
                                                  particleFrictions.getComponent<3>(), positions + particleIndices[3],
                                                  velocities + particleIndices[3], timestep);
        }
    }

    // Q14: Bind the narrowed particle count by reference for the scalar loop.
    const unsigned short& numRemaining = (unsigned short)(particles.getSize() & 3);
    for (i = 0; i < numRemaining; i++)
    {
        hkVector4f contactNormal;
        hkVector4f contactPoint;
        const unsigned short particleIndex = *particleIndexPtr++;
        hkSimdFloat32 particleRadius;
        particleRadius.load<1>(&simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_radius);
        hkSimdFloat32 signedDistance;
        shape->getClosestPoint(simClothInstance->m_particlePositions[particleIndex], particleRadius, particleIndex,
                               contactPoint, contactNormal, signedDistance);
        signedDistance.sub(particleRadius);
        signedDistance.sub(pinchRadius);
        if (signedDistance.getReal() >= 0.0f)
        {
            continue;
        }
        hkSimdFloat32 particleFriction;
        particleFriction.setFromFloat(simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_friction);
        contactHandler.handle1Contact(particleIndex, signedDistance.getReal(), pCollidable, contactPoint, contactNormal,
                                      particleRadius, particleFriction,
                                      &simClothInstance->m_particlePositions[particleIndex],
                                      &simClothInstance->m_particlePositionsPrevious[particleIndex], timestep);
    }
}
}   // namespace ns_collideAndSolveSingleCollidable_hclConvexPlanesShape_hclPinchedContactHandlerCPU
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14202d720  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:24
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_collideAndSolveSingleCollidable_hclConvexPlanesShape_hclRegularContactHandler {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclShape : public hkReferencedObject
{
public:
	struct hclShapeBufferStorage
	{
		char m_storage[512];
	};

	int32_t m_type;
};

class hclConvexPlanesShape : public hclShape
{
public:
	hclConvexPlanesShape* createTransformedShape(const hkTransformf& transform, hclShape::hclShapeBufferStorage& buffer) const;
	void getClosestPoint(const hkVector4f& position, const hkSimdFloat32& radius, hkUint16 index, hkVector4f& contactPoint, hkVector4f& contactNormal, hkSimdFloat32& signedDistance) const;
};

class hclCollidable : public hkReferencedObject
{
public:
    const char* m_name;
	hkTransformf m_transform;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkBool m_pinchDetectionEnabled;
	hkInt8 m_pinchDetectionPriority;
	hkReal m_pinchDetectionRadius;
	const hclShape* m_shape;

	inline void getPointVelocity(const hkVector4f& point, hkVector4f& velocityOut) const
	{
		hkVector4f relativePosition;
		relativePosition.setSub(point, m_transform.getTranslation());
		velocityOut.setCross(m_angularVelocity, relativePosition);
		velocityOut.add(m_linearVelocity);
	}
};

class hclRegularContactHandler
{
public:
	inline void handle1Contact(hkUint16 particleIndex, const hkReal& signedDistance, const hclCollidable* collidable, const hkVector4f& contactPoint, const hkVector4f& contactNormal, const hkSimdFloat32& particleRadius, const hkSimdFloat32& friction, hkVector4f* position, hkVector4f* previousPosition, const hkSimdFloat32& timestep)
	{
		hkVector4f toParticle;
		toParticle.setSub(*position, contactPoint);
		const hkSimdFloat32 penetration = particleRadius - toParticle.dot<3>(contactNormal);
		hkVector4f newPosition;
		newPosition.setAddMul(*position, contactNormal, penetration);
		hkVector4f collidableVelocity;
		collidable->getPointVelocity(contactPoint, collidableVelocity);
		hkVector4f motion;
		motion.setSub(newPosition, *previousPosition);
		motion.subMul(timestep, collidableVelocity);
		motion.subMul(contactNormal, contactNormal.dot<3>(motion));
		*position = newPosition;
		previousPosition->addMul(motion, friction);
	}
	inline void resolveFirst(hkUint16 particleIndex, const hkReal& signedDistance, const hclCollidable* collidable, const hkVector4f& contactPoint, const hkVector4f& contactNormal, hkSimdFloat32 particleRadius, const hkSimdFloat32& friction, hkVector4f& position, hkVector4f* previousPosition, const hkSimdFloat32& timestep)
	{
		hkVector4f toParticle;
		toParticle.setSub(position, contactPoint);
		const hkSimdFloat32 penetration = particleRadius - contactNormal.dot<3>(toParticle);
		hkVector4f oldPosition; oldPosition = *previousPosition;
		hkVector4f newPosition;
		newPosition.setAddMul(position, contactNormal, penetration);
		hkVector4f collidableVelocity;
		collidable->getPointVelocity(contactPoint, collidableVelocity);
		hkVector4f motion;
		motion.setSub(newPosition, oldPosition);
		motion.subMul(timestep, collidableVelocity);
		motion.subMul(contactNormal, contactNormal.dot<3>(motion));
		oldPosition.addMul(motion, friction);
		position = newPosition;
		*previousPosition = oldPosition;
	}
	inline void resolveSingle(hkUint16 particleIndex, const hkReal& signedDistance, const hclCollidable* collidable, const hkVector4f& contactPoint, const hkVector4f& contactNormal, const hkSimdFloat32& particleRadius, const hkReal& frictionValue, hkVector4f* __restrict position, hkVector4f& previousPosition, const hkSimdFloat32& timestep)
	{
		hkVector4f oldPosition; oldPosition = previousPosition;
		hkVector4f toParticle;
		toParticle.setSub(*position, contactPoint);
		const hkSimdFloat32 penetration = particleRadius - toParticle.dot<3>(contactNormal);
		hkVector4f newPosition;
		newPosition.setAddMul(*position, contactNormal, penetration);
		hkVector4f collidableVelocity;
		collidable->getPointVelocity(contactPoint, collidableVelocity);
		hkVector4f motion;
		motion.setSub(newPosition, oldPosition);
		motion.subMul(collidableVelocity, timestep);
		motion.subMul(contactNormal, motion.dot<3>(contactNormal));
		hkSimdFloat32 friction; friction.load<1>(&frictionValue);
		oldPosition.setAddMul(oldPosition, motion, friction);
		*position = newPosition;
		previousPosition = oldPosition;
	}
};

struct hclSimClothDataParticleData
{
	float m_mass;
	float m_invMass;
	float m_radius;
	float m_friction;
};

class hclSimClothData : public hkReferencedObject
{
public:
    struct OverridableSimulationInfo {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond;
        float m_collisionTolerance;
        unsigned int m_subSteps;
        hkBool m_pinchDetectionEnabled;
        hkBool m_landscapeCollisionEnabled;
    };
    OverridableSimulationInfo m_simulationInfo;
    const char* m_name;
    hkArray<hclSimClothDataParticleData> m_particleDatas;
};

class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;
	hkArray<hkVector4f> m_particlePositions;
	hkArray<hkVector4f> m_particlePositionsPrevious;
};

template <typename TShape, typename TContactHandlerType>
static void _collideAndSolveSingleCollidable(const hclCollidable* pCollidable, const hkArray<unsigned short>& particles, const hkArray<float>& radii, const hkArray<float>& frictions, hclSimClothInstance* simClothInstance, float timestepf, TContactHandlerType& contactHandler);

// src: PC_PDB_2019 0x142029860
template <>
void _collideAndSolveSingleCollidable<hclConvexPlanesShape, hclRegularContactHandler>(const hclCollidable* pCollidable, const hkArray<unsigned short>& particles, const hkArray<float>& radii, const hkArray<float>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclRegularContactHandler& contactHandler)
{

	hkSimdFloat32 timestep; timestep.m_real = _mm_set1_ps(timestepf);
	hclShape::hclShapeBufferStorage buffer;
	const hclConvexPlanesShape* shape = static_cast<const hclConvexPlanesShape*>(pCollidable->m_shape);
	shape = shape->createTransformedShape(pCollidable->m_transform, buffer);
	const unsigned short* particleIndexPtr = particles.begin();
	hkVector4f* positions = simClothInstance->m_particlePositions.begin();
	hkVector4f* previousPositions = simClothInstance->m_particlePositionsPrevious.begin();


	const unsigned short numGroups = (unsigned short)(particles.getSize() / 4);

	hkVector4f contactNormals[4];
	unsigned short i;
	for (i = 0; i < numGroups; i++)
	{

		hkVector4f particleRadii;
		particleRadii.load<4>(&radii[i * 4]);
		const unsigned short index0 = particleIndexPtr[0];
		const unsigned short index1 = particleIndexPtr[1];
		const unsigned short index2 = particleIndexPtr[2];
		const unsigned short index3 = particleIndexPtr[3];
		particleIndexPtr += 4;
		hkVector4f* p0 = positions + index0;
		hkVector4f* p1 = positions + index1;
		hkVector4f* p2 = positions + index2;
		hkVector4f* p3 = positions + index3;
		hkVector4f* __restrict prev0 = previousPositions + index0;
		hkVector4f* prev2 = previousPositions + index2;
		hkVector4f particlePositions[4];
		particlePositions[0] = *p0;
		particlePositions[1] = *p1;
		particlePositions[2] = *p2;
		particlePositions[3] = *p3;
		hkVector4f contactPoints[4];
		hkVector4f signedDistances;
		hkSimdFloat32 distance0;
		hkSimdFloat32 distance1;
		hkSimdFloat32 distance2;
		hkSimdFloat32 distance3;
		shape->getClosestPoint(particlePositions[0], particleRadii.getComponent<0>(), index0, contactPoints[0], contactNormals[0], distance0);
		shape->getClosestPoint(particlePositions[1], particleRadii.getComponent<1>(), index1, contactPoints[1], contactNormals[1], distance1);
		shape->getClosestPoint(particlePositions[2], particleRadii.getComponent<2>(), index2, contactPoints[2], contactNormals[2], distance2);
		shape->getClosestPoint(particlePositions[3], particleRadii.getComponent<3>(), index3, contactPoints[3], contactNormals[3], distance3);
		signedDistances.set(distance0, distance1, distance2, distance3);
		signedDistances.sub(particleRadii);
		const hkVector4fComparison& inContact = signedDistances.lessZero();
		hkVector4f particleFrictions;
		particleFrictions.load<4>(&frictions[i * 4]);
		if (inContact.anyIsSet<hkVector4ComparisonMask::MASK_X>())
		{
			hkSimdFloat32 particleRadius;
			particleRadius.load<1>(&particleRadii(0));
			hkSimdFloat32 particleFriction;
			particleFriction.load<1>(&particleFrictions(0));
			contactHandler.resolveFirst(index0, signedDistances(0), pCollidable, contactPoints[0], *(contactNormals + 0), particleRadius, particleFriction, positions[index0], prev0, timestep);
		}
		if (inContact.anyIsSet<hkVector4ComparisonMask::MASK_Y>())
		{
			hkSimdFloat32 particleRadius;
			particleRadius.load<1>(&particleRadii(1));
			hkSimdFloat32 particleFriction;
			particleFriction.load<1>(&particleFrictions(1));
			contactHandler.handle1Contact(index1, signedDistances(1), pCollidable, contactPoints[1], contactNormals[1], particleRadius, particleFriction, positions + index1, previousPositions + index1, timestep);
		}
		if (inContact.anyIsSet<hkVector4ComparisonMask::MASK_Z>())
		{
			hkSimdFloat32 particleRadius;
			particleRadius.load<1>(&particleRadii(2));
			hkSimdFloat32 particleFriction;
			particleFriction.load<1>(&particleFrictions(2));
			contactHandler.handle1Contact(index2, signedDistances(2), pCollidable, contactPoints[2], contactNormals[2], particleRadius, particleFriction, positions + index2, prev2, timestep);
		}
		if (inContact.anyIsSet<hkVector4ComparisonMask::MASK_W>())
		{
			hkSimdFloat32 particleRadius;
			particleRadius.load<1>(&particleRadii(3));
			hkSimdFloat32 particleFriction;
			particleFriction.load<1>(&particleFrictions(3));
			contactHandler.handle1Contact(index3, signedDistances(3), pCollidable, contactPoints[3], contactNormals[3], particleRadius, particleFriction, p3, previousPositions + index3, timestep);
		}
	}

	const unsigned short& numRemaining = (unsigned short)(particles.getSize() & 3);
	for (i = 0; i < numRemaining; i++)
	{
		hkVector4f contactNormal;
		const unsigned short particleIndex = *particleIndexPtr++;
		hkVector4f contactPoint;

		hkSimdFloat32 particleRadius; particleRadius.load<1>(&simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_radius);
		hkSimdFloat32 signedDistance;
		hkVector4f& particlePosition = simClothInstance->m_particlePositions[particleIndex];
		shape->getClosestPoint(particlePosition, particleRadius, particleIndex, contactPoint, contactNormal, signedDistance);
		signedDistance.sub(particleRadius);
		if (signedDistance.getReal() >= 0.0f)
		{
			continue;
		}


		contactHandler.resolveSingle(particleIndex, signedDistance.getReal(), pCollidable, contactPoint, contactNormal, particleRadius, simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_friction, &particlePosition, simClothInstance->m_particlePositionsPrevious[particleIndex], timestep);
	}
}
}   // namespace ns_collideAndSolveSingleCollidable_hclConvexPlanesShape_hclRegularContactHandler
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1420322a0  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:425
namespace ns_iterateParticles_hclCapsuleShape_hclPinchedContactHandlerCPU {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexHeightFieldShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_hclCapsuleShape(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x1420322a0
template <>
void iterateParticles<hclConvexHeightFieldShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclCapsuleShape(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclCapsuleShape_hclPinchedContactHandlerCPU

// @f4 0x142032500  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:425
namespace ns_iterateParticles_hclCapsuleShape_hclRegularContactHandler {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexHeightFieldShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_hclCapsuleShape_hclRegularContactHandler(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142032500
template <>
void iterateParticles<hclConvexHeightFieldShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclCapsuleShape_hclRegularContactHandler(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclCapsuleShape_hclRegularContactHandler

// @f4 0x142032760  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:425
namespace ns_iterateParticles_hclConvexGeometryShape_hclPinchedContactHandlerCPU {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexHeightFieldShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_hclConvexGeometryShape_hclPinchedContactHandlerCPU(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142032760
template <>
void iterateParticles<hclConvexHeightFieldShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclConvexGeometryShape_hclPinchedContactHandlerCPU(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclConvexGeometryShape_hclPinchedContactHandlerCPU

// @f4 0x1420329c0  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:425
namespace ns_iterateParticles_hclConvexGeometryShape_hclRegularContactHandler {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexHeightFieldShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_hclConvexGeometryShape_hclRegularContactHandler(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x1420329c0
template <>
void iterateParticles<hclConvexHeightFieldShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclConvexGeometryShape_hclRegularContactHandler(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclConvexGeometryShape_hclRegularContactHandler

// @f4 0x142032c20  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:425
namespace ns_iterateParticles_hclConvexHeightFieldShape_hclPinchedContactHandlerCPU {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexHeightFieldShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_hclConvexHeightFieldShape_hclPinchedContactHandlerCPU(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142032c20
template <>
void iterateParticles<hclConvexHeightFieldShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclConvexHeightFieldShape_hclPinchedContactHandlerCPU(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclConvexHeightFieldShape_hclPinchedContactHandlerCPU

// @f4 0x142032e80  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:425
namespace ns_iterateParticles_hclConvexHeightFieldShape_hclRegularContactHandler {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexHeightFieldShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_hclConvexHeightFieldShape_hclRegularContactHandler(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142032e80
template <>
void iterateParticles<hclConvexHeightFieldShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclConvexHeightFieldShape_hclRegularContactHandler(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclConvexHeightFieldShape_hclRegularContactHandler

// @f4 0x1420330e0  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:425
namespace ns_iterateParticles_hclConvexPlanesShape_hclPinchedContactHandlerCPU {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexPlanesShape;
class hclPinchedContactHandlerCPU;
extern void collideAndSolveSingleCollidable_hclConvexPlanesShape_hclPinchedContactHandlerCPU(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclPinchedContactHandlerCPU&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x1420330e0
template <>
void iterateParticles<hclConvexPlanesShape,hclPinchedContactHandlerCPU>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclPinchedContactHandlerCPU& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclConvexPlanesShape_hclPinchedContactHandlerCPU(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclConvexPlanesShape_hclPinchedContactHandlerCPU

// @f4 0x142033340  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:425
namespace ns_iterateParticles_hclConvexPlanesShape_hclRegularContactHandler {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexPlanesShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_hclConvexPlanesShape_hclRegularContactHandler(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142033340
template <>
void iterateParticles<hclConvexPlanesShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclConvexPlanesShape_hclRegularContactHandler(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclConvexPlanesShape_hclRegularContactHandler

// @f4 0x1420335a0  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:425
namespace ns_iterateParticles_hclPlaneShape_hclPinchedContactHandlerCPU {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclPlaneShape;
class hclPinchedContactHandlerCPU;
extern void collideAndSolveSingleCollidable_hclPlaneShape(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclPinchedContactHandlerCPU&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x1420335a0
template <>
void iterateParticles<hclPlaneShape,hclPinchedContactHandlerCPU>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclPinchedContactHandlerCPU& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclPlaneShape(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclPlaneShape_hclPinchedContactHandlerCPU

// @f4 0x142033800  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:425
namespace ns_iterateParticles_hclPlaneShape_hclRegularContactHandler {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclPlaneShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_hclPlaneShape_hclRegularContactHandler(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142033800
template <>
void iterateParticles<hclPlaneShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclPlaneShape_hclRegularContactHandler(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclPlaneShape_hclRegularContactHandler

// @f4 0x142033a60  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:425
namespace ns_iterateParticles_hclPointContactPlanesShape_hclPinchedContactHandlerCPU {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclPointContactPlanesShape;
class hclPinchedContactHandlerCPU;
extern void collideAndSolveSingleCollidable_hclPointContactPlanesShape_hclPinchedContactHandlerCPU(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclPinchedContactHandlerCPU&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142033a60
template <>
void iterateParticles<hclPointContactPlanesShape,hclPinchedContactHandlerCPU>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclPinchedContactHandlerCPU& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclPointContactPlanesShape_hclPinchedContactHandlerCPU(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclPointContactPlanesShape_hclPinchedContactHandlerCPU

// @f4 0x142033cc0  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:425
namespace ns_iterateParticles_hclPointContactPlanesShape_hclRegularContactHandler {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclPointContactPlanesShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_hclPointContactPlanesShape_hclRegularContactHandler(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142033cc0
template <>
void iterateParticles<hclPointContactPlanesShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclPointContactPlanesShape_hclRegularContactHandler(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclPointContactPlanesShape_hclRegularContactHandler

// @f4 0x142033f20  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:425
namespace ns_iterateParticles_hclSphereShape_hclPinchedContactHandlerCPU {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclSphereShape;
class hclPinchedContactHandlerCPU;
extern void collideAndSolveSingleCollidable_hclSphereShape(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclPinchedContactHandlerCPU&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142033f20
template <>
void iterateParticles<hclSphereShape,hclPinchedContactHandlerCPU>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclPinchedContactHandlerCPU& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclSphereShape(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclSphereShape_hclPinchedContactHandlerCPU

// @f4 0x142034180  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:425
namespace ns_iterateParticles_hclSphereShape_hclRegularContactHandler {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclSphereShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_hclSphereShape_hclRegularContactHandler(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142034180
template <>
void iterateParticles<hclSphereShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclSphereShape_hclRegularContactHandler(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclSphereShape_hclRegularContactHandler

// @f4 0x1420343e0  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:425
namespace ns_iterateParticles_hclTaperedCapsuleShape_hclPinchedContactHandlerCPU {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclTaperedCapsuleShape;
class hclPinchedContactHandlerCPU;
extern void collideAndSolveSingleCollidable_hclTaperedCapsuleShape_hclPinchedContactHandlerCPU(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclPinchedContactHandlerCPU&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x1420343e0
template <>
void iterateParticles<hclTaperedCapsuleShape,hclPinchedContactHandlerCPU>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclPinchedContactHandlerCPU& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclTaperedCapsuleShape_hclPinchedContactHandlerCPU(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclTaperedCapsuleShape_hclPinchedContactHandlerCPU

// @f4 0x142034640  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:425
namespace ns_iterateParticles_hclTaperedCapsuleShape_hclRegularContactHandler {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclTaperedCapsuleShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_hclTaperedCapsuleShape_hclRegularContactHandler(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142034640
template <>
void iterateParticles<hclTaperedCapsuleShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclTaperedCapsuleShape_hclRegularContactHandler(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclTaperedCapsuleShape_hclRegularContactHandler

// @f4 0x142034a80  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcontacthandler.h:523
namespace ns_hclPinchedContactHandlerCPU_handle1Contact {
class hclShape;

class hclCollidable : public hkReferencedObject
{
public:
	hkStringPtr m_name;
	hkTransformf m_transform;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkBool m_pinchDetectionEnabled;
	hkInt8 m_pinchDetectionPriority;
	float m_pinchDetectionRadius;
	const hclShape* m_shape;
};

class hclContactPointSet
{
public:
	class ContactPoint
	{
	public:
		hkVector4f m_contactPoint;
		hkVector4f m_contactNormal;
		hkVector4f m_contactVelocity;
	};
};

class hclPinchedContactHandlerCPU
{
public:
	void handle1Contact(unsigned short particleIndex, float signedDistance, hclCollidable const* pCollidable,
	                    hkVector4f const& contactPoint, hkVector4f const& contactNormal,
	                    hkSimdFloat32 const& particleRadius, hkSimdFloat32 const& particleFriction,
	                    hkVector4f* __restrict currentPositionPtr, hkVector4f* __restrict previousPositionPtr,
	                    hkSimdFloat32 const& timestep);

	inline void pinchedContactLogic(unsigned short particleIndex, hkSimdFloat32 const& signedDistance,
	                                hkVector4f const& contactPoint, hkVector4f const& contactNormal,
	                                hkVector4f const& contactVelocity, hkSimdFloat32 const& pinchDetectionRadius,
	                                hkInt8 pinchDetectionPriority)
	{
		const unsigned short index = particleIndex - m_minPinchedParticleIndex;
		hkInt8* pinchPriority = m_contactPinchPriorityInOut;
		hkBool& contactEnabled = m_contactEnabledInOut[index];
		m_particlePinchedInOut[index] = (pinchPriority[index] >= 0);

		if (pinchDetectionPriority > pinchPriority[index])
		{
			pinchPriority[index] = pinchDetectionPriority;
			hkSimdFloat32 dist;
			dist.setAdd(signedDistance, pinchDetectionRadius);
			hkVector4fComparison inside = dist.signBitSet();
			hclContactPointSet::ContactPoint& cp = m_contactPointsOut[index];
			cp.m_contactPoint.setSelect(inside, contactPoint, cp.m_contactPoint);
			cp.m_contactNormal.setSelect(inside, contactNormal, cp.m_contactNormal);
			cp.m_contactVelocity.setSelect(inside, contactVelocity, cp.m_contactVelocity);
			contactEnabled = inside.anyIsSet() != 0;
		}
		else if (pinchDetectionPriority == pinchPriority[index])
		{
			contactEnabled = false;
		}
	}

	hkBool* m_contactEnabledInOut;
	hkBool* m_particlePinchedInOut;
	hkInt8* m_contactPinchPriorityInOut;
	hclContactPointSet::ContactPoint* m_contactPointsOut;
	unsigned short m_minPinchedParticleIndex;
};

// src: PC_PDB_2019 0x142034a80
void hclPinchedContactHandlerCPU::handle1Contact(unsigned short particleIndex, float signedDistance,
                                                 hclCollidable const* pCollidable, hkVector4f const& contactPoint,
                                                 hkVector4f const& contactNormal, hkSimdFloat32 const& particleRadius,
                                                 hkSimdFloat32 const& particleFriction,
                                                 hkVector4f* __restrict currentPositionPtr,
                                                 hkVector4f* __restrict previousPositionPtr,
                                                 hkSimdFloat32 const& timestep)
{
	hkVector4f relPos;
	relPos.setSub(contactPoint, pCollidable->m_transform.getTranslation());
	hkVector4f contactVelocity;
	contactVelocity.setCross(pCollidable->m_angularVelocity, relPos);
	contactVelocity.add(pCollidable->m_linearVelocity);

	hkSimdFloat32 sd(signedDistance);
	hkSimdFloat32 pinchRadius(pCollidable->m_pinchDetectionRadius);

	pinchedContactLogic(particleIndex, sd, contactPoint, contactNormal, contactVelocity, pinchRadius,
	                    pCollidable->m_pinchDetectionPriority);
}
}   // namespace ns_hclPinchedContactHandlerCPU_handle1Contact

// @f4 0x142034c90  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcontacthandler.h:483
namespace ns_hclPinchedContactHandlerCPU_pinchedContactLogic {


class hkBool
{
public:
    bool m_value;
};

class hclContactPointSet
{
public:
    class ContactPoint
    {
    public:
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_velocity;
    };
};

class hclPinchedContactHandlerCPU
{
public:
    hkBool* m_contactEnabledInOut;
    hkBool* m_particlePinchedInOut;
    char* m_contactPinchPriorityInOut;
    hclContactPointSet::ContactPoint* m_contactPointsOut;
    unsigned short m_minPinchedParticleIndex;

    void pinchedContactLogic(unsigned short particleIndex, hkSimdFloat32 const& signedDistance, hkVector4f const& contactPoint, hkVector4f const& contactNormal, hkVector4f const& contactVelocity, hkSimdFloat32 const& pinchDetectionRadius, signed char currentCollidablePriority);
};

// src: PC_PDB_2019 0x142034c90
void hclPinchedContactHandlerCPU::pinchedContactLogic(unsigned short particleIndex, hkSimdFloat32 const& signedDistance, hkVector4f const& contactPoint, hkVector4f const& contactNormal, hkVector4f const& contactVelocity, hkSimdFloat32 const& pinchDetectionRadius, signed char currentCollidablePriority)
{
    unsigned short index = static_cast<unsigned short>(particleIndex - m_minPinchedParticleIndex);
    hkBool* enabled = &m_contactEnabledInOut[index];
    char* priority = &m_contactPinchPriorityInOut[index];
    m_particlePinchedInOut[index].m_value = (*priority >= 0);
    if (currentCollidablePriority > *priority)
    {
        *priority = currentCollidablePriority;
        __m128 sum = _mm_add_ps(signedDistance.m_real, pinchDetectionRadius.m_real);
        __m128 mask = _mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(sum), 31));
        hclContactPointSet::ContactPoint* out = &m_contactPointsOut[index];
        out->m_position.m_quad = _mm_or_ps(_mm_and_ps(contactPoint.m_quad, mask), _mm_andnot_ps(mask, out->m_position.m_quad));
        out->m_normal.m_quad = _mm_or_ps(_mm_and_ps(contactNormal.m_quad, mask), _mm_andnot_ps(mask, out->m_normal.m_quad));
        out->m_velocity.m_quad = _mm_or_ps(_mm_and_ps(contactVelocity.m_quad, mask), _mm_andnot_ps(mask, out->m_velocity.m_quad));
        enabled->m_value = (_mm_movemask_ps(mask) != 0);
    }
    else if (currentCollidablePriority == *priority)
    {
        enabled->m_value = false;
    }
}
}   // namespace ns_hclPinchedContactHandlerCPU_pinchedContactLogic
