// Functions of Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hclOperator.h"

// @f4 0x141ebda30  Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu.cpp:141
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];

class hkMonitorStream {
  struct TimerCommand {
    const char *m_command;
    unsigned m_time0, m_time1;
  };
  char *m_start, *m_end, *m_capacity, *m_capacityMinus16;

public:
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
  void timer(const char *label) {
    if (m_end < m_capacityMinus16) {
      TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end);
      command->m_command = label;
      command->m_time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
};

class hclSimClothInstance;
class hclClothData;
class hclBuffer;
class hclShape;
class hclCollidable : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkTransformf m_transform;
    hkVector4f m_linearVelocity, m_angularVelocity;
    hkBool m_pinchDetectionEnabled;
    char m_pinchDetectionPriority;
    float m_pinchDetectionRadius;
    const hclShape* m_shape;
    void implicitSet(const hkTransformf& goal, const hkTransformf& transform, float timeStep, bool normalize);

    __forceinline void advance(float timeStep) {
        hkSimdFloat32 dt;
        dt.m_real = _mm_set1_ps(timeStep);
        m_transform.getTranslation().addMul(dt, m_linearVelocity);
        hkQuaternionf rotation;
        rotation.set(m_transform.getRotation());
        hkQuaternionf current;
        current.m_vec.m_quad = rotation.m_vec.m_quad;
        hkSimdFloat32 halfStep;
        halfStep.m_real = _mm_set1_ps(timeStep * 0.5f);
        hkVector4f angularStep;
        angularStep.setMul(halfStep, m_angularVelocity);
        const float angleSquared = angularStep.lengthSquared<3>().getReal() * 0.405284703f;
        const float fourth = angleSquared * angleSquared;
        angularStep(3) = 1.0f - angleSquared * 0.822947979f - fourth * 0.130529001f
                             - angleSquared * 0.044408001f * fourth;
        hkQuaternionf increment;
        increment.m_vec = angularStep;
        rotation.setMul(increment, current);
        rotation.normalize();
        m_transform.getRotation().set(rotation);
    }
};

class hclTransformSet : public hkReferencedObject {
public:
    hkArray<hkMatrix4f> m_transforms;
};
class hclClothInstance : public hkReferencedObject {
public:
    const hclClothData* m_clothData;
    unsigned m_currentState;
    float m_stateTiming;
    hkArray<hclSimClothInstance*> m_simClothInstances;
    hkArray<hclBuffer*> m_buffers;
    hkArray<hclTransformSet*> m_transformSets;
};

class hclSimClothData : public hkReferencedObject {
public:
    struct OverridableSimulationInfo {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond, m_collisionTolerance;
        unsigned m_subSteps;
        hkBool m_pinchDetectionEnabled, m_landscapeCollisionEnabled, m_transferMotionEnabled;
    };
    struct CollidableTransformMap {
        int m_transformSetIndex;
        hkArray<unsigned> m_transformIndices;
        hkArray<hkMatrix4f> m_offsets;
    };
    struct TransferMotionData {
        unsigned m_transformSetIndex, m_transformIndex;
        hkBool m_transferTranslationMotion;
        float m_minTranslationSpeed, m_maxTranslationSpeed, m_minTranslationBlend, m_maxTranslationBlend;
        hkBool m_transferRotationMotion;
        float m_minRotationSpeed, m_maxRotationSpeed, m_minRotationBlend, m_maxRotationBlend;
    };
    struct ParticleData;
    OverridableSimulationInfo m_simulationInfo;
    hkStringPtr m_name;
    hkArray<ParticleData> m_particleDatas;
    hkArray<hkUint16> m_fixedParticles;
    hkArray<hkUint16> m_triangleIndices;
    hkArray<hkUint8> m_triangleFlips;
    float m_totalMass;
    CollidableTransformMap m_collidableTransformMap;
    char constraintsAndCollisionData[0x148 - 0xa8];
    unsigned m_numLandscapeCollidableParticles;
    hkBool m_doNormals;
    TransferMotionData m_transferMotionData;
};

class hclCollisionTriangles : public hkReferencedObject {
public:
    struct Triangle;
    hkArray<Triangle> m_triangles;
};
class hclCollisionConvexes : public hkReferencedObject {
public:
    struct Convex;
    hkArray<Convex> m_convexes;
};
class hclContactPointSet {
public:
    struct ContactPoint;
    ContactPoint* m_contactPoints;
    hkUint16* m_particleIndices;
    hkBool* m_contactEnabled;
    hkBool* m_particlePinched;
    char* m_contactPinchPriority;
    int m_numContactPoints;
};

class hclSimClothInstance : public hkReferencedObject {
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f> m_particlePositions, m_particlePositionsPrevious, m_particleNormals;
    hkAabb m_particlesAabb, m_collisionParticlesAabb, m_landscapeCollisionParticlesAabb;
    struct ConstraintInstanceData;
    hkArray<ConstraintInstanceData> m_constraintInstanceDatas, m_antiPinchConstraintInstanceDatas;
    hkArray<hclCollidable*> m_instanceCollidables;
    hkArray<const hclCollidable*> m_worldCollidables;
    hclCollidable* m_landscapePlanes;
    hclCollisionTriangles* m_landscapeTriangles;
    hclCollisionConvexes* m_landscapeConvexes;
    char timingAndActions[0x120 - 0x108];
    hkTransformf m_previousTransferWorldFromModel;
    char forcesAndActions[0x188 - 0x160];
    hclContactPointSet m_contactPointSet;
    int m_runtimeCollidablesSize, m_runtimeCollidablesCapacity;
    hclCollidable* m_runtimeCollidables;
    bool m_updateCollisionAabbs;
    int m_constraintStiffnessModelType;
    float m_slowMotionFactor;
    const hclSimClothData::OverridableSimulationInfo& getSimulationInfo() const;
    void updateParticlesAabb();
    void updateAabbs();

    __forceinline bool hasLandscapeCollision() const {
        if (getSimulationInfo().m_landscapeCollisionEnabled &&
               ((m_landscapeTriangles && m_landscapeTriangles->m_triangles.getSize()) ||
                (m_landscapeConvexes && m_landscapeConvexes->m_convexes.getSize())) &&
               m_simClothData->m_numLandscapeCollidableParticles > 0 && m_landscapePlanes)
            return true;
        return false;
    }
};

template <class T> class hkLocalBuffer {
    T* m_data;
    int m_size;
public:
    __forceinline hkLocalBuffer(int size) : m_data(hkAllocateStack<T>(size)), m_size(size) {}
    __forceinline ~hkLocalBuffer() { hkDeallocateStack(m_data, m_size); }
    __forceinline T& operator[](int i) { return m_data[i]; }
    __forceinline T* begin() { return m_data; }
};

class hclSimulateOperator : public hclOperator {
public:
    unsigned m_simClothIndex, m_subSteps;
    int m_numberOfSolveIterations;
    hkArray<int> m_constraintExecution;
    hkBool m_adaptConstraintStiffness;
    hkResult executeCpu(hclClothInstance* clothInstance, float worldTimeStep) const;
    void _transferMotionTaskCpu(hclSimClothInstance*, const hkTransformf&, const hkTransformf&, float) const;
    void _computeContactPlanesCpu(hclSimClothInstance*, hkVector4f*) const;
    void _integrateTaskCpu(hclClothInstance*, hclSimClothInstance*, float) const;
    void _solveTaskOrderedCpu(const hclClothInstance*, hclSimClothInstance*, float, unsigned) const;
    void _solveTaskCpu(const hclClothInstance*, hclSimClothInstance*, float, unsigned) const;
    void _updateNormalsCpu(hclSimClothInstance*) const;
};

// src: PC_PDB_2019 0x141ebda30
hkResult hclSimulateOperator::executeCpu(hclClothInstance* clothInstance, float worldTimeStep) const {
    hkMonitorStream::getInstance().timer("TtSimulate");
    hclSimClothInstance* sim = clothInstance->m_simClothInstances[m_simClothIndex];
    const hclSimClothData* data = sim->m_simClothData;
    const float timeStep = worldTimeStep / sim->m_slowMotionFactor;
    if (sim->getSimulationInfo().m_transferMotionEnabled) {
        const hclSimClothData::TransferMotionData transferMotionData = data->m_transferMotionData;
        const hkMatrix4f& matrix = clothInstance->m_transformSets[transferMotionData.m_transformSetIndex]
                                        ->m_transforms[transferMotionData.m_transformIndex];
        hkTransformf currentWorldFromModel;
        currentWorldFromModel.set4x4ColumnMajor(&matrix(0, 0));
        _transferMotionTaskCpu(sim, sim->m_previousTransferWorldFromModel, currentWorldFromModel, timeStep);
        sim->m_previousTransferWorldFromModel = currentWorldFromModel;
    }
    const hclSimClothData::CollidableTransformMap& map = data->m_collidableTransformMap;
    if (map.m_transformSetIndex >= 0) {
        hkMonitorStream::getInstance().timer("TtDrive Collidables");
        const hclTransformSet* set = clothInstance->m_transformSets[map.m_transformSetIndex];
        for (int i = 0; i < sim->m_instanceCollidables.getSize(); ++i) {
            const int transformIndex = map.m_transformIndices[i];
            hclCollidable* collidable = sim->m_instanceCollidables[i];
            const hkMatrix4f& world = set->m_transforms[transformIndex];
            hkMatrix4f targetWorld;
            targetWorld.setMulAffine(world, map.m_offsets[i]);
            // The affine product passes directly as four aligned transform columns.
            collidable->implicitSet(reinterpret_cast<const hkTransformf&>(targetWorld),
                                    collidable->m_transform, timeStep, false);
        }
        hkMonitorStream::getInstance().timer(str_Et);
    }
    unsigned subSteps = sim->getSimulationInfo().m_subSteps;
    if (!subSteps)
        subSteps = m_subSteps;
    const float fraction = 1.0f / subSteps;
    const float step = timeStep * fraction;
    const int instanceCount = sim->m_instanceCollidables.getSize();
    const int worldCount = sim->m_worldCollidables.getSize();
    const int landscapeCount = sim->hasLandscapeCollision() ? 1 : 0;
    const int count = instanceCount + worldCount + landscapeCount;
    if (sim->m_runtimeCollidablesCapacity < count) {
        hkDeallocate(sim->m_runtimeCollidables);
        sim->m_runtimeCollidables = hkAllocate<hclCollidable>(count, 0);
        sim->m_runtimeCollidablesCapacity = count;
    }
    sim->m_runtimeCollidablesSize = count;
    // The copy takes a source pointer and the full collidable size.
    for (int i = 0; i < count - landscapeCount; ++i) {
        hclCollidable* destination = &sim->m_runtimeCollidables[i];
        if (i < instanceCount)
            hkString::memCpy(destination, sim->m_instanceCollidables[i], sizeof(hclCollidable));
        else
            hkString::memCpy(destination, sim->m_worldCollidables[i - instanceCount], sizeof(hclCollidable));
    }
    if (landscapeCount > 0)
        hkString::memCpy(&sim->m_runtimeCollidables[count - landscapeCount], sim->m_landscapePlanes,
                         sizeof(hclCollidable));

    hkVector4f* current = sim->m_particlePositions.begin();
    hkVector4f* previous = sim->m_particlePositionsPrevious.begin();
    struct FixedParticle { hkVector4f start, end; };
    hkLocalBuffer<FixedParticle> fixed(data->m_fixedParticles.getSize());
    for (int i = 0; i < data->m_fixedParticles.getSize(); ++i) {
        const hkUint16 index = data->m_fixedParticles[i];
        const hkVector4f end(current[index]);
        fixed[i].start = previous[index];
        fixed[i].end = end;
    }
    hkLocalBuffer<hkVector4f> contactPlanes(sim->m_particlePositions.getSize());
    for (unsigned subStepIndex = 0; subStepIndex < subSteps; ++subStepIndex) {
        hkMonitorStream::getInstance().timer("TtSubstep Collidables");
        for (int i = 0; i < count; ++i)
            sim->m_runtimeCollidables[i].advance(step);
        hkMonitorStream::getInstance().timer(str_Et);
        _computeContactPlanesCpu(sim, contactPlanes.begin());
        for (int i = 0; i < data->m_fixedParticles.getSize(); ++i) {
            hkSimdFloat32 t, remaining;
            t.m_real = _mm_set1_ps((subStepIndex + 1) * fraction);
            remaining.m_real = _mm_set1_ps(1.0f - ((subStepIndex + 1) * fraction));
            const FixedParticle& particle = fixed[i];
            hkVector4f position;
            position.setMul(remaining, particle.start);
            position.addMul(t, particle.end);
            const hkUint16 index = data->m_fixedParticles[i];
            previous[index] = position;
            current[index] = position;
        }
        sim->m_contactPointSet.m_numContactPoints = 0;
        _integrateTaskCpu(clothInstance, sim, step);
        if (m_constraintExecution.getSize() > 0)
            _solveTaskOrderedCpu(clothInstance, sim, step, subStepIndex);
        else
            _solveTaskCpu(clothInstance, sim, step, subStepIndex);
    }
    if (!sim->m_updateCollisionAabbs) {
        sim->updateParticlesAabb();
        sim->m_collisionParticlesAabb.setEmpty();
        sim->m_landscapeCollisionParticlesAabb.setEmpty();
    } else {
        sim->updateAabbs();
    }
    if (map.m_transformSetIndex >= 0) {
        for (int i = 0; i < sim->m_instanceCollidables.getSize(); ++i)
            sim->m_instanceCollidables[i]->m_transform = sim->m_runtimeCollidables[i].m_transform;
    }
    hkMonitorStream::getInstance().timer(str_Et);
    if (sim->m_simClothData->m_doNormals)
        _updateNormalsCpu(sim);
    return HK_SUCCESS;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
