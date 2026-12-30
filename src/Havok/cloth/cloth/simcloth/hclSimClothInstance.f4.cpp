// Functions of Havok/cloth/cloth/simcloth/hclSimClothInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stddef.h>
#include <intrin.h>
#include "types/hclShape.h"
#include "types/hclAction.h"

// @f4 0x141dd9d80  Havok/cloth/cloth/simcloth/hclSimClothInstance.cpp:44
#pragma push_macro("g_vectorfConstants")
namespace ns_hclSimClothInstance_ctor {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hclSimClothInstance;
class hclSimClothPose;
class hclShape;
class hclCollisionTriangles;
class hclCollisionConvexes;
enum hclActionSpuDispatchId
{
};
enum hclConstraintSetType
{
};

class hclConstraintStiffnessModelUtil
{
  public:
    enum Type
    {
    };
};

class hclCollidable : public hkReferencedObject
{
  public:
    hkStringPtr m_name;
    hkTransformf m_transform;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkBool m_pinchDetectionEnabled;
    char m_pinchDetectionPriority;
    float m_pinchDetectionRadius;
    const hclShape *m_shape;
    virtual ~hclCollidable();
    hclCollidable *createCopy() const;
};

class hclConstraintSet : public hkReferencedObject
{
  public:
    hkStringPtr m_name;
    hkEnum<hclConstraintSetType, unsigned int> m_type;
    virtual ~hclConstraintSet();
    virtual hkReferencedObject *createInstanceData(const hclSimClothInstance *instance) const;
};

class hclContactPointSet
{
  public:
    struct ContactPoint;
    ContactPoint *m_contactPoints;
    unsigned short *m_particleIndices;
    hkBool *m_contactEnabled;
    hkBool *m_particlePinched;
    char *m_contactPinchPriority;
    int m_numContactPoints;
    hclContactPointSet();
};

class hclSimClothData : public hkReferencedObject
{
  public:
    struct ParticleData;
    struct OverridableSimulationInfo
    {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond;
        float m_collisionTolerance;
        unsigned int m_subSteps;
        hkBool m_pinchDetectionEnabled;
        hkBool m_landscapeCollisionEnabled;
        hkBool m_transferMotionEnabled;
    };
    struct CollidableTransformMap
    {
        int m_transformSetIndex;
        hkArray<unsigned int> m_transformIndices;
        hkArray<hkMatrix4f> m_offsets;
    };
    struct CollidablePinchingData
    {
        hkBool m_pinchDetectionEnabled;
        char m_pinchDetectionPriority;
        float m_pinchDetectionRadius;
    };
    struct LandscapeCollisionData
    {
        float m_landscapeRadius;
        hkBool m_enableStuckParticleDetection;
        float m_stuckParticlesStretchFactorSq;
        hkBool m_pinchDetectionEnabled;
        char m_pinchDetectionPriority;
        float m_pinchDetectionRadius;
    };
    struct TransferMotionData
    {
        unsigned int m_transformSetIndex;
        unsigned int m_transformIndex;
        hkBool m_transferTranslationMotion;
        float m_minTranslationSpeed;
        float m_maxTranslationSpeed;
        float m_minTranslationBlend;
        float m_maxTranslationBlend;
        hkBool m_transferRotationMotion;
        float m_minRotationSpeed;
        float m_maxRotationSpeed;
        float m_minRotationBlend;
        float m_maxRotationBlend;
    };

    OverridableSimulationInfo m_simulationInfo;
    hkStringPtr m_name;
    hkArray<ParticleData> m_particleDatas;
    hkArray<unsigned short> m_fixedParticles;
    hkArray<unsigned short> m_triangleIndices;
    hkArray<unsigned char> m_triangleFlips;
    float m_totalMass;
    CollidableTransformMap m_collidableTransformMap;
    hkArray<const hclCollidable *> m_perInstanceCollidables;
    hkArray<const hclConstraintSet *> m_staticConstraintSets;
    hkArray<const hclConstraintSet *> m_antiPinchConstraintSets;
    hkArray<const hclSimClothPose *> m_simClothPoses;
    hkArray<const hclAction *> m_actions;
    hkArray<unsigned int> m_staticCollisionMasks;
    hkArray<hkBool> m_perParticlePinchDetectionEnabledFlags;
    hkArray<CollidablePinchingData> m_collidablePinchingDatas;
    unsigned short m_minPinchedParticleIndex;
    unsigned short m_maxPinchedParticleIndex;
    unsigned int m_maxCollisionPairs;
    float m_maxParticleRadius;
    LandscapeCollisionData m_landscapeCollisionData;
    unsigned int m_numLandscapeCollidableParticles;
    hkBool m_doNormals;
    TransferMotionData m_transferMotionData;
    virtual ~hclSimClothData();
};

class hclSimClothInstance : public hkReferencedObject
{
  public:
    struct ConstraintInstanceData
    {
        int m_constraintSetIndex;
        hkReferencedObject *m_data;
    };
    const hclSimClothData *m_simClothData;
    hkArray<hkVector4f> m_particlePositions;
    hkArray<hkVector4f> m_particlePositionsPrevious;
    hkArray<hkVector4f> m_particleNormals;
    hkAabb m_particlesAabb;
    hkAabb m_collisionParticlesAabb;
    hkAabb m_landscapeCollisionParticlesAabb;
    hkArray<ConstraintInstanceData> m_constraintInstanceDatas;
    hkArray<ConstraintInstanceData> m_antiPinchConstraintInstanceDatas;
    hkArray<hclCollidable *> m_instanceCollidables;
    hkArray<const hclCollidable *> m_worldCollidables;
    hclCollidable *m_landscapePlanes;
    hclCollisionTriangles *m_landscapeTriangles;
    hclCollisionConvexes *m_landscapeConvexes;
    float m_lastTimeStepUsed;
    float m_effectiveGlobalDampingInv;
    hkArray<const hclAction *> m_actions;
    hkTransformf m_previousTransferWorldFromModel;
    hkVector4f *m_forceAccumulator;
    hkArray<const hclAction *> m_allActions;
    hkArray<hclActionSpuDispatchId> m_allActionIds;
    hclContactPointSet m_contactPointSet;
    int m_runtimeCollidablesSize;
    int m_runtimeCollidablesCapacity;
    hclCollidable *m_runtimeCollidables;
    bool m_updateCollisionAabbs;
    hclConstraintStiffnessModelUtil::Type m_constraintStiffnessModelType;
    float m_slowMotionFactor;
    float m_worldSteppingFactor;
    hclSimClothData::OverridableSimulationInfo *m_overriddenSimulationInfo;
    virtual ~hclSimClothInstance();
    hclSimClothInstance(const hclSimClothData *simClothData, const hkTransformf &initTransform);
};

static_assert(sizeof(hkReferencedObject) == 16, "hkReferencedObject layout");
static_assert(sizeof(hkVector4f) == 16, "hkVector4f layout");
static_assert(sizeof(hkTransformf) == 64, "hkTransformf layout");
static_assert(sizeof(hkAabb) == 32, "hkAabb layout");
static_assert(sizeof(hclCollidable) == 144, "hclCollidable layout");
static_assert(sizeof(hclConstraintSet) == 32, "hclConstraintSet layout");
static_assert(sizeof(hclContactPointSet) == 48, "hclContactPointSet layout");
static_assert(sizeof(hclSimClothData::OverridableSimulationInfo) == 32,
              "hclSimClothData::OverridableSimulationInfo layout");
static_assert(sizeof(hclSimClothData::CollidableTransformMap) == 40, "hclSimClothData::CollidableTransformMap layout");
static_assert(sizeof(hclSimClothData::CollidablePinchingData) == 8, "hclSimClothData::CollidablePinchingData layout");
static_assert(sizeof(hclSimClothData::LandscapeCollisionData) == 20, "hclSimClothData::LandscapeCollisionData layout");
static_assert(sizeof(hclSimClothData::TransferMotionData) == 48, "hclSimClothData::TransferMotionData layout");
static_assert(sizeof(hclSimClothData) == 384, "hclSimClothData layout");
static_assert(sizeof(hclSimClothInstance::ConstraintInstanceData) == 16,
              "hclSimClothInstance::ConstraintInstanceData layout");
static_assert(sizeof(hclSimClothInstance) == 480, "hclSimClothInstance layout");
static_assert(offsetof(hclSimClothInstance, m_simClothData) == 16, "m_simClothData offset");
static_assert(offsetof(hclSimClothInstance, m_particlePositions) == 24, "m_particlePositions offset");
static_assert(offsetof(hclSimClothInstance, m_particlePositionsPrevious) == 40, "m_particlePositionsPrevious offset");
static_assert(offsetof(hclSimClothInstance, m_particleNormals) == 56, "m_particleNormals offset");
static_assert(offsetof(hclSimClothInstance, m_particlesAabb) == 80, "m_particlesAabb offset");
static_assert(offsetof(hclSimClothInstance, m_collisionParticlesAabb) == 112, "m_collisionParticlesAabb offset");
static_assert(offsetof(hclSimClothInstance, m_landscapeCollisionParticlesAabb) == 144,
              "m_landscapeCollisionParticlesAabb offset");
static_assert(offsetof(hclSimClothInstance, m_constraintInstanceDatas) == 176, "m_constraintInstanceDatas offset");
static_assert(offsetof(hclSimClothInstance, m_antiPinchConstraintInstanceDatas) == 192,
              "m_antiPinchConstraintInstanceDatas offset");
static_assert(offsetof(hclSimClothInstance, m_instanceCollidables) == 208, "m_instanceCollidables offset");
static_assert(offsetof(hclSimClothInstance, m_worldCollidables) == 224, "m_worldCollidables offset");
static_assert(offsetof(hclSimClothInstance, m_landscapePlanes) == 240, "m_landscapePlanes offset");
static_assert(offsetof(hclSimClothInstance, m_landscapeTriangles) == 248, "m_landscapeTriangles offset");
static_assert(offsetof(hclSimClothInstance, m_landscapeConvexes) == 256, "m_landscapeConvexes offset");
static_assert(offsetof(hclSimClothInstance, m_lastTimeStepUsed) == 264, "m_lastTimeStepUsed offset");
static_assert(offsetof(hclSimClothInstance, m_effectiveGlobalDampingInv) == 268, "m_effectiveGlobalDampingInv offset");
static_assert(offsetof(hclSimClothInstance, m_actions) == 272, "m_actions offset");
static_assert(offsetof(hclSimClothInstance, m_previousTransferWorldFromModel) == 288,
              "m_previousTransferWorldFromModel offset");
static_assert(offsetof(hclSimClothInstance, m_forceAccumulator) == 352, "m_forceAccumulator offset");
static_assert(offsetof(hclSimClothInstance, m_allActions) == 360, "m_allActions offset");
static_assert(offsetof(hclSimClothInstance, m_allActionIds) == 376, "m_allActionIds offset");
static_assert(offsetof(hclSimClothInstance, m_contactPointSet) == 392, "m_contactPointSet offset");
static_assert(offsetof(hclSimClothInstance, m_runtimeCollidablesSize) == 440, "m_runtimeCollidablesSize offset");
static_assert(offsetof(hclSimClothInstance, m_runtimeCollidablesCapacity) == 444,
              "m_runtimeCollidablesCapacity offset");
static_assert(offsetof(hclSimClothInstance, m_runtimeCollidables) == 448, "m_runtimeCollidables offset");
static_assert(offsetof(hclSimClothInstance, m_updateCollisionAabbs) == 456, "m_updateCollisionAabbs offset");
static_assert(offsetof(hclSimClothInstance, m_constraintStiffnessModelType) == 460,
              "m_constraintStiffnessModelType offset");
static_assert(offsetof(hclSimClothInstance, m_slowMotionFactor) == 464, "m_slowMotionFactor offset");
static_assert(offsetof(hclSimClothInstance, m_worldSteppingFactor) == 468, "m_worldSteppingFactor offset");
static_assert(offsetof(hclSimClothInstance, m_overriddenSimulationInfo) == 472, "m_overriddenSimulationInfo offset");
static_assert(offsetof(hclSimClothData, m_simulationInfo) == 16, "m_simulationInfo offset");
static_assert(offsetof(hclSimClothData, m_name) == 48, "m_name offset");
static_assert(offsetof(hclSimClothData, m_particleDatas) == 56, "m_particleDatas offset");
static_assert(offsetof(hclSimClothData, m_fixedParticles) == 72, "m_fixedParticles offset");
static_assert(offsetof(hclSimClothData, m_triangleIndices) == 88, "m_triangleIndices offset");
static_assert(offsetof(hclSimClothData, m_triangleFlips) == 104, "m_triangleFlips offset");
static_assert(offsetof(hclSimClothData, m_totalMass) == 120, "m_totalMass offset");
static_assert(offsetof(hclSimClothData, m_collidableTransformMap) == 128, "m_collidableTransformMap offset");
static_assert(offsetof(hclSimClothData, m_perInstanceCollidables) == 168, "m_perInstanceCollidables offset");
static_assert(offsetof(hclSimClothData, m_staticConstraintSets) == 184, "m_staticConstraintSets offset");
static_assert(offsetof(hclSimClothData, m_antiPinchConstraintSets) == 200, "m_antiPinchConstraintSets offset");
static_assert(offsetof(hclSimClothData, m_simClothPoses) == 216, "m_simClothPoses offset");
static_assert(offsetof(hclSimClothData, m_actions) == 232, "m_actions offset");
static_assert(offsetof(hclSimClothData, m_staticCollisionMasks) == 248, "m_staticCollisionMasks offset");
static_assert(offsetof(hclSimClothData, m_perParticlePinchDetectionEnabledFlags) == 264,
              "m_perParticlePinchDetectionEnabledFlags offset");
static_assert(offsetof(hclSimClothData, m_collidablePinchingDatas) == 280, "m_collidablePinchingDatas offset");
static_assert(offsetof(hclSimClothData, m_minPinchedParticleIndex) == 296, "m_minPinchedParticleIndex offset");
static_assert(offsetof(hclSimClothData, m_maxPinchedParticleIndex) == 298, "m_maxPinchedParticleIndex offset");
static_assert(offsetof(hclSimClothData, m_maxCollisionPairs) == 300, "m_maxCollisionPairs offset");
static_assert(offsetof(hclSimClothData, m_maxParticleRadius) == 304, "m_maxParticleRadius offset");
static_assert(offsetof(hclSimClothData, m_landscapeCollisionData) == 308, "m_landscapeCollisionData offset");
static_assert(offsetof(hclSimClothData, m_numLandscapeCollidableParticles) == 328,
              "m_numLandscapeCollidableParticles offset");
static_assert(offsetof(hclSimClothData, m_doNormals) == 332, "m_doNormals offset");
static_assert(offsetof(hclSimClothData, m_transferMotionData) == 336, "m_transferMotionData offset");
static_assert(offsetof(hclSimClothData::OverridableSimulationInfo, m_gravity) == 0, "m_gravity offset");
static_assert(offsetof(hclSimClothData::OverridableSimulationInfo, m_globalDampingPerSecond) == 16,
              "m_globalDampingPerSecond offset");
static_assert(offsetof(hclSimClothData::OverridableSimulationInfo, m_collisionTolerance) == 20,
              "m_collisionTolerance offset");
static_assert(offsetof(hclSimClothData::OverridableSimulationInfo, m_subSteps) == 24, "m_subSteps offset");
static_assert(offsetof(hclSimClothData::OverridableSimulationInfo, m_pinchDetectionEnabled) == 28,
              "m_pinchDetectionEnabled offset");
static_assert(offsetof(hclSimClothData::OverridableSimulationInfo, m_landscapeCollisionEnabled) == 29,
              "m_landscapeCollisionEnabled offset");
static_assert(offsetof(hclSimClothData::OverridableSimulationInfo, m_transferMotionEnabled) == 30,
              "m_transferMotionEnabled offset");
static_assert(offsetof(hclSimClothData::CollidableTransformMap, m_transformSetIndex) == 0,
              "m_transformSetIndex offset");
static_assert(offsetof(hclSimClothData::CollidableTransformMap, m_transformIndices) == 8, "m_transformIndices offset");
static_assert(offsetof(hclSimClothData::CollidableTransformMap, m_offsets) == 24, "m_offsets offset");
static_assert(offsetof(hclSimClothData::CollidablePinchingData, m_pinchDetectionEnabled) == 0,
              "m_pinchDetectionEnabled offset");
static_assert(offsetof(hclSimClothData::CollidablePinchingData, m_pinchDetectionPriority) == 1,
              "m_pinchDetectionPriority offset");
static_assert(offsetof(hclSimClothData::CollidablePinchingData, m_pinchDetectionRadius) == 4,
              "m_pinchDetectionRadius offset");
static_assert(offsetof(hclSimClothData::LandscapeCollisionData, m_landscapeRadius) == 0, "m_landscapeRadius offset");
static_assert(offsetof(hclSimClothData::LandscapeCollisionData, m_enableStuckParticleDetection) == 4,
              "m_enableStuckParticleDetection offset");
static_assert(offsetof(hclSimClothData::LandscapeCollisionData, m_stuckParticlesStretchFactorSq) == 8,
              "m_stuckParticlesStretchFactorSq offset");
static_assert(offsetof(hclSimClothData::LandscapeCollisionData, m_pinchDetectionEnabled) == 12,
              "m_pinchDetectionEnabled offset");
static_assert(offsetof(hclSimClothData::LandscapeCollisionData, m_pinchDetectionPriority) == 13,
              "m_pinchDetectionPriority offset");
static_assert(offsetof(hclSimClothData::LandscapeCollisionData, m_pinchDetectionRadius) == 16,
              "m_pinchDetectionRadius offset");
static_assert(offsetof(hclSimClothData::TransferMotionData, m_transformSetIndex) == 0, "m_transformSetIndex offset");
static_assert(offsetof(hclSimClothData::TransferMotionData, m_transformIndex) == 4, "m_transformIndex offset");
static_assert(offsetof(hclSimClothData::TransferMotionData, m_transferTranslationMotion) == 8,
              "m_transferTranslationMotion offset");
static_assert(offsetof(hclSimClothData::TransferMotionData, m_minTranslationSpeed) == 12,
              "m_minTranslationSpeed offset");
static_assert(offsetof(hclSimClothData::TransferMotionData, m_maxTranslationSpeed) == 16,
              "m_maxTranslationSpeed offset");
static_assert(offsetof(hclSimClothData::TransferMotionData, m_minTranslationBlend) == 20,
              "m_minTranslationBlend offset");
static_assert(offsetof(hclSimClothData::TransferMotionData, m_maxTranslationBlend) == 24,
              "m_maxTranslationBlend offset");
static_assert(offsetof(hclSimClothData::TransferMotionData, m_transferRotationMotion) == 28,
              "m_transferRotationMotion offset");
static_assert(offsetof(hclSimClothData::TransferMotionData, m_minRotationSpeed) == 32, "m_minRotationSpeed offset");
static_assert(offsetof(hclSimClothData::TransferMotionData, m_maxRotationSpeed) == 36, "m_maxRotationSpeed offset");
static_assert(offsetof(hclSimClothData::TransferMotionData, m_minRotationBlend) == 40, "m_minRotationBlend offset");
static_assert(offsetof(hclSimClothData::TransferMotionData, m_maxRotationBlend) == 44, "m_maxRotationBlend offset");
static_assert(offsetof(hclCollidable, m_name) == 16, "m_name offset");
static_assert(offsetof(hclCollidable, m_transform) == 32, "m_transform offset");
static_assert(offsetof(hclCollidable, m_linearVelocity) == 96, "m_linearVelocity offset");
static_assert(offsetof(hclCollidable, m_angularVelocity) == 112, "m_angularVelocity offset");
static_assert(offsetof(hclCollidable, m_pinchDetectionEnabled) == 128, "m_pinchDetectionEnabled offset");
static_assert(offsetof(hclCollidable, m_pinchDetectionPriority) == 129, "m_pinchDetectionPriority offset");
static_assert(offsetof(hclCollidable, m_pinchDetectionRadius) == 132, "m_pinchDetectionRadius offset");
static_assert(offsetof(hclCollidable, m_shape) == 136, "m_shape offset");
static_assert(offsetof(hclConstraintSet, m_name) == 16, "m_name offset");
static_assert(offsetof(hclConstraintSet, m_type) == 24, "m_type offset");
static_assert(offsetof(hclContactPointSet, m_contactPoints) == 0, "m_contactPoints offset");
static_assert(offsetof(hclContactPointSet, m_particleIndices) == 8, "m_particleIndices offset");
static_assert(offsetof(hclContactPointSet, m_contactEnabled) == 16, "m_contactEnabled offset");
static_assert(offsetof(hclContactPointSet, m_particlePinched) == 24, "m_particlePinched offset");
static_assert(offsetof(hclContactPointSet, m_contactPinchPriority) == 32, "m_contactPinchPriority offset");
static_assert(offsetof(hclContactPointSet, m_numContactPoints) == 40, "m_numContactPoints offset");
static_assert(offsetof(hclSimClothInstance::ConstraintInstanceData, m_constraintSetIndex) == 0,
              "m_constraintSetIndex offset");
static_assert(offsetof(hclSimClothInstance::ConstraintInstanceData, m_data) == 8, "m_data offset");

// src: PC_PDB_2019 0x141dd9d80
hclSimClothInstance::hclSimClothInstance(const hclSimClothData *simClothData, const hkTransformf &initTransform)
    : m_simClothData(simClothData), m_landscapePlanes(0), m_landscapeTriangles(0), m_landscapeConvexes(0),
      m_lastTimeStepUsed(0.0f), m_effectiveGlobalDampingInv(1.0f), m_updateCollisionAabbs(false),
      m_constraintStiffnessModelType(static_cast<hclConstraintStiffnessModelUtil::Type>(1)), m_slowMotionFactor(1.0f),
      m_worldSteppingFactor(1.0f), m_overriddenSimulationInfo(0)
{
    m_runtimeCollidablesSize = 0;
    m_runtimeCollidablesCapacity = 0;
    m_runtimeCollidables = 0;
    simClothData->addReference();
    m_particlePositions._setSize(hkContainerHeapAllocator_s_alloc, simClothData->m_particleDatas.getSize());
    m_particlePositionsPrevious._setSize(hkContainerHeapAllocator_s_alloc, simClothData->m_particleDatas.getSize());
    if (simClothData->m_doNormals)
        m_particleNormals._setSize(hkContainerHeapAllocator_s_alloc, simClothData->m_particleDatas.getSize(), hkVector4f::getZero());
    else
        m_particleNormals.clear();

    for (int index = 0; index < simClothData->m_perInstanceCollidables.getSize(); ++index)
    {
        const hclCollidable *original = simClothData->m_perInstanceCollidables[index];
        hclCollidable *copy = original->createCopy();
        const hclSimClothData::CollidablePinchingData &pinching = simClothData->m_collidablePinchingDatas[index];
        copy->m_pinchDetectionEnabled = pinching.m_pinchDetectionEnabled;
        copy->m_pinchDetectionPriority = pinching.m_pinchDetectionPriority;
        copy->m_pinchDetectionRadius = pinching.m_pinchDetectionRadius;
        copy->m_transform.setMul(initTransform, original->m_transform);
        m_instanceCollidables._pushBack(hkContainerHeapAllocator_s_alloc, copy);
    }
    for (int index = 0; index < simClothData->m_staticConstraintSets.getSize(); ++index)
    {
        hkReferencedObject *data = simClothData->m_staticConstraintSets[index]->createInstanceData(this);
        if (data)
        {
            ConstraintInstanceData &entry = m_constraintInstanceDatas._expandOne(hkContainerHeapAllocator_s_alloc);
            entry.m_constraintSetIndex = index;
            entry.m_data = data;
        }
    }
    for (int index = 0; index < simClothData->m_antiPinchConstraintSets.getSize(); ++index)
    {
        hkReferencedObject *data = simClothData->m_antiPinchConstraintSets[index]->createInstanceData(this);
        if (data)
        {
            ConstraintInstanceData &entry = m_antiPinchConstraintInstanceDatas._expandOne(hkContainerHeapAllocator_s_alloc);
            entry.m_constraintSetIndex = index;
            entry.m_data = data;
        }
    }
    m_previousTransferWorldFromModel.setIdentity();
}
}   // namespace ns_hclSimClothInstance_ctor
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141dda250  Havok/cloth/cloth/simcloth/hclSimClothInstance.cpp:112
namespace ns_hclSimClothInstance_dtor {
// hclSimClothInstance::~hclSimClothInstance (src: RTTI vtable name stored first). Frees the
// thread-allocated blocks, releases the referenced objects it holds, then frees the arrays.

class MemoryAllocator {
public:
    virtual ~MemoryAllocator();
    virtual void* BlockAlloc(int n);
    virtual void BlockFree(void* p, int n);
    virtual void* BufAlloc(int& n);
    virtual void BufFree(void* p, int n);
};
extern char hkContainerHeapAllocator_s_alloc[];

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int size);
    virtual void BlockFree(void* p, int size);
};

struct ThreadMemory {
    uint8_t unk00[0x58];
    hkMemoryAllocator* allocator;  // +0x58
};

void hkMemoryRouter_easyFree(hkMemoryAllocator* allocator, void* p);

template <class T>
struct HkArray {
    T* data;
    int32_t size;
    int32_t capacityAndFlags;
    ~HkArray()
    {
        size = 0;
        if (capacityAndFlags >= 0)
            ((MemoryAllocator*)hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void Unk01();
    virtual void getClassType();
    virtual void DeleteThisReferencedObject();
    union {
        uint32_t memSizeAndRefCount;  // +0x08
        struct {
            uint16_t refCount;        // +0x08
            uint16_t memSize;         // +0x0a
        };
    };
};

struct Vector16 {
    float v[4];
};

static inline void RemoveReference(hkReferencedObject* obj)
{
    if (obj->memSize != 0) {
        uint32_t old;
        uint32_t next;
        do {
            old = obj->memSizeAndRefCount;
            next = ((old - 1) ^ old) & 0xffff ^ old;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&obj->memSizeAndRefCount, next, old) != old);
        if ((uint16_t)next == 0)
            obj->DeleteThisReferencedObject();
    }
}

struct ObjectSlot {
    uint64_t unk00;
    hkReferencedObject* object;  // +0x08
};

static inline void ReleaseSlots(HkArray<ObjectSlot>& slots)
{
    for (int i = 0; i < slots.size; ++i)
        RemoveReference(slots.data[i].object);
}

class hclCollidable;
class hclSimClothInstance : public hkReferencedObject {
public:
    virtual ~hclSimClothInstance();

    hkReferencedObject* clothData;                // +0x10
    HkArray<Vector16> array18;                    // +0x18
    HkArray<Vector16> array28;                    // +0x28
    HkArray<Vector16> array38;                    // +0x38
    uint8_t unk48[0x68];
    HkArray<ObjectSlot> slotsB0;                  // +0xb0
    HkArray<ObjectSlot> slotsC0;                  // +0xc0
    HkArray<hkReferencedObject*> objectsD0;       // +0xd0
    HkArray<hkReferencedObject*> objectsE0;       // +0xe0
    hkReferencedObject* objectF0;                 // +0xf0
    uint8_t unkF8[0x18];
    HkArray<hkReferencedObject*> objects110;      // +0x110
    uint8_t unk120[0x48];
    HkArray<uint64_t> array168;                   // +0x168
    HkArray<uint32_t> array178;                   // +0x178
    uint8_t unk188[0x34];
    int32_t blockCount;                           // +0x1bc
    hclCollidable* block;                                  // +0x1c0
    uint8_t unk1c8[0x10];
    void* smallBlock;                             // +0x1d8
};

hclSimClothInstance::~hclSimClothInstance()
{
    if (blockCount) {
        void* p = block;
        ThreadMemory* tm = (ThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryRouter_easyFree(tm->allocator, p);
    }
    void* small = smallBlock;
    if (small) {
        ThreadMemory* tm = (ThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tm->allocator->BlockFree(small, 0x20);
        smallBlock = 0;
    }
    RemoveReference(clothData);
    for (int i = 0; i < objectsD0.size; ++i)
        RemoveReference(objectsD0.data[i]);
    for (int i = 0; i < objectsE0.size; ++i)
        RemoveReference(objectsE0.data[i]);
    for (int i = 0; i < objects110.size; ++i)
        RemoveReference(objects110.data[i]);
    ReleaseSlots(slotsB0);
    for (int i = 0; i < slotsC0.size; ++i)
        RemoveReference(slotsC0.data[i].object);
    if (objectF0)
        RemoveReference(objectF0);
}
}   // namespace ns_hclSimClothInstance_dtor

// @f4 0x141ddb330  Havok/cloth/cloth/simcloth/hclSimClothInstance.cpp:328
namespace ns_hclSimClothInstance_addLandscapeCollision {
// src: PC_PDB_2019 (class name)
class hclShape : public hkReferencedObject {
};

// src: PC_PDB_2019 (class name)
class hclPointContactPlanesShape : public hclShape {
public:
    hclPointContactPlanesShape();

    uint8_t unk10[0x20 - 0x10];
};

// src: PC_PDB_2019 (class name). Only the pinch-detection fields this unit sets.
class hclCollidable : public hkReferencedObject {
public:
    hclCollidable(const hclShape* shape);

    uint8_t unk10[0x80 - 0x10];
    hkBool m_pinchDetectionEnabled;
    hkInt8 m_pinchDetectionPriority;
    uint8_t unk82[0x84 - 0x82];
    hkReal m_pinchDetectionRadius;
    uint8_t unk88[0x90 - 0x88];
};

// src: PC_PDB_2019 (class name). Only the landscape collision settings this unit reads.
class hclSimClothData : public hkReferencedObject {
public:
    uint8_t unk10[0x2c - 0x10];
    hkBool m_doNormals;
    uint8_t unk2D[0x140 - 0x2d];
    hkBool m_landscapePinchDetectionEnabled;
    hkInt8 m_landscapePinchDetectionPriority;
    uint8_t unk142[0x144 - 0x142];
    hkReal m_landscapePinchDetectionRadius;
};

class hclCollisionTriangles;
class hclCollisionConvexes;

// src: PC_PDB_2019 (class layout)
class hclSimClothInstance {
public:
    void addLandscapeCollision(hclCollisionTriangles* landscapeTriangles, hclCollisionConvexes* landscapeConvexes);
    void enableCollisionAabbsUpdate(bool enable);

    uint8_t unk00[0x10];
    const hclSimClothData* m_simClothData;
    uint8_t unk18[0xf0 - 0x18];
    hclCollidable* m_landscapePlanes;
    hclCollisionTriangles* m_landscapeTriangles;
    hclCollisionConvexes* m_landscapeConvexes;
};

// src: PC_PDB_2019 0x141ddb330
void hclSimClothInstance::addLandscapeCollision(hclCollisionTriangles* landscapeTriangles, hclCollisionConvexes* landscapeConvexes)
{
    hclPointContactPlanesShape* shape = new hclPointContactPlanesShape();
    m_landscapePlanes = new hclCollidable(shape);
    shape->removeReference();
    if (m_simClothData->m_doNormals && m_simClothData->m_landscapePinchDetectionEnabled) {
        m_landscapePlanes->m_pinchDetectionEnabled = m_simClothData->m_landscapePinchDetectionEnabled;
        m_landscapePlanes->m_pinchDetectionPriority = m_simClothData->m_landscapePinchDetectionPriority;
        m_landscapePlanes->m_pinchDetectionRadius = m_simClothData->m_landscapePinchDetectionRadius;
    }
    m_landscapeTriangles = landscapeTriangles;
    m_landscapeConvexes = landscapeConvexes;
    enableCollisionAabbsUpdate(true);
}
}   // namespace ns_hclSimClothInstance_addLandscapeCollision

// @f4 0x141ddb650  Havok/cloth/cloth/collide/hclCollidable.inl:11
class hclCollidable : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkTransformf m_transform;
    hkVector4f m_linearVelocity,m_angularVelocity;
    hkBool m_pinchDetectionEnabled;
    char m_pinchDetectionPriority;
    float m_pinchDetectionRadius;
    const hclShape* m_shape;
    hclCollidable(const hclShape* shape);
    virtual ~hclCollidable();
};

// src: PC_PDB_2019 0x141ddb650
hclCollidable::hclCollidable(const hclShape* shape):m_shape(shape) {
    shape->addReference();
    m_transform.setIdentity();
    m_linearVelocity.setZero();
    m_angularVelocity.setZero();
    m_name=0;
    m_pinchDetectionEnabled=false;
    m_pinchDetectionPriority=0;
    m_pinchDetectionRadius=0.01f;
}
