// Functions of Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <math.h>
#include <intrin.h>
#include <windows.h>
#include "shared/hclOperator.h"
#include "types/hclConstraintStiffnessModelUtil.h"

// @f4 0x141ebce50  Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu.cpp:573
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_hclSimulateOperator_notifyPreExecution {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2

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
enum hclActionSpuDispatchId : int;
class hclAction : public hkReferencedObject {
public:
    virtual void apply(hclSimClothInstance*, float, hkVector4f*) const;
    virtual hclActionSpuDispatchId getSpuDispatchId() const;
    virtual hkBool isActive() const;
};
typedef hkArray<const hclAction*> Actions;
class hclSimClothData : public hkReferencedObject {
public:
    struct OverridableSimulationInfo {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond, m_collisionTolerance;
        unsigned m_subSteps;
        hkBool m_pinchDetectionEnabled, m_landscapeCollisionEnabled, m_transferMotionEnabled;
    };
    struct TransferMotionData {
        unsigned m_transformSetIndex, m_transformIndex;
        hkBool m_transferTranslationMotion;
        float m_minTranslationSpeed, m_maxTranslationSpeed, m_minTranslationBlend, m_maxTranslationBlend;
        hkBool m_transferRotationMotion;
        float m_minRotationSpeed, m_maxRotationSpeed, m_minRotationBlend, m_maxRotationBlend;
    };
    char constraintsAndParticles[0xe8 - 0x10];
    Actions m_actions;
    char collisionSettings[0x150 - 0xf8];
    TransferMotionData m_transferMotionData;
};
class hclSimClothInstance : public hkReferencedObject {
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f> m_particlePositions, m_particlePositionsPrevious;
    char collisionState[0x108 - 0x38];
    float m_lastTimeStepUsed, m_effectiveGlobalDampingInv;
    Actions m_actions;
    hkTransformf m_previousTransferWorldFromModel;
    hkVector4f* m_forceAccumulator;
    Actions m_allActions;
    char contactState[0x1cc - 0x178];
    int m_constraintStiffnessModelType;
    float m_slowMotionFactor;
    const hclSimClothData::OverridableSimulationInfo& getSimulationInfo() const;

    __forceinline void updateDamping(float step) {
        hkMonitorStream::getInstance().timer("TtUpdate Effective Damping");
        float damping = getSimulationInfo().m_globalDampingPerSecond;
        if (damping >= 1.0f) m_effectiveGlobalDampingInv = 0.0f;
        else if (damping == 0.0f) m_effectiveGlobalDampingInv = 1.0f;
        else m_effectiveGlobalDampingInv = powf(1.0f - damping, step);
        hkMonitorStream::getInstance().timer(str_Et);
    }
    static __forceinline void collect(const Actions& actions, Actions& active) {
        for (int i = 0; i < actions.getSize(); ++i)
            if (actions[i]->isActive()) active.pushBack(actions[i]);
    }
};
class hclClothData : public hkReferencedObject {
public:
    char definitions[0x68 - 0x10];
    Actions m_actions;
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
    hkArray<void*> m_buffers;
    hkArray<hclTransformSet*> m_transformSets;
    Actions m_actions;
};
class hclWorld : public hkReferencedObject {
public:
    hkArray<hclClothInstance*> m_clothInstances;
    hkArray<void*> m_worldCollidables;
    Actions m_actions;
};
class hclOperatorExecutionData {
public:
    float m_timestep;
    hclWorld* m_world;
    hclClothInstance* m_clothInstance;
};
class hclSimulateOperator : public hclOperator {
public:
    unsigned m_simClothIndex, m_subSteps;
    virtual void notifyPreExecution(const hclOperatorExecutionData& data) const;
};
// src: PC_PDB_2019 0x141ebce50
void hclSimulateOperator::notifyPreExecution(const hclOperatorExecutionData& data) const {
    hclSimClothInstance* sim = data.m_clothInstance->m_simClothInstances[m_simClothIndex];
    const float slowMotion = sim->m_constraintStiffnessModelType == hclConstraintStiffnessModelUtil::NONE ? 1.0f : sim->m_slowMotionFactor;
    const unsigned overrideSteps = sim->getSimulationInfo().m_subSteps;
    const float step = data.m_timestep / (slowMotion * (overrideSteps ? overrideSteps : m_subSteps));
    if (sim->m_lastTimeStepUsed == 0.0f && sim->getSimulationInfo().m_transferMotionEnabled) {
        hclSimClothData::TransferMotionData transferMotionData = sim->m_simClothData->m_transferMotionData;
        hkMatrix4f worldFromModelMat;
        worldFromModelMat.setIdentity();
        worldFromModelMat = data.m_clothInstance->m_transformSets[transferMotionData.m_transformSetIndex]->m_transforms[transferMotionData.m_transformIndex];
        sim->m_previousTransferWorldFromModel.set4x4ColumnMajor(&worldFromModelMat(0, 0));
    }
    const float previousStep = sim->m_lastTimeStepUsed;
    if (previousStep != step) {
        if (previousStep == 0.0f) {
            sim->m_lastTimeStepUsed = step;
            sim->updateDamping(step);
        } else {
            hkMonitorStream::getInstance().timer("TtUpdate Particles Time Step");
            hkSimdFloat32 weight;
            weight.m_real = _mm_set1_ps(1.0f - step / previousStep);
            for (unsigned i = 0, count = sim->m_particlePositions.getSize(); i < count; ++i) {
                const hkVector4f& current = sim->m_particlePositions[i];
                const hkVector4f previous = sim->m_particlePositionsPrevious[i];
                hkVector4f updated;
                updated.setInterpolate(previous, current, weight);
                sim->m_particlePositionsPrevious[i] = updated;
            }
            sim->m_lastTimeStepUsed = step;
            hkMonitorStream::getInstance().timer(str_Et);
            sim->updateDamping(step);
        }
    }
    sim->m_allActions.clear();
    Actions& active = sim->m_allActions;
    hclSimClothInstance::collect(data.m_world->m_actions, active);
    hclSimClothInstance::collect(data.m_clothInstance->m_clothData->m_actions, active);
    hclSimClothInstance::collect(sim->m_simClothData->m_actions, active);
    hclSimClothInstance::collect(data.m_clothInstance->m_actions, active);
    hclSimClothInstance::collect(sim->m_actions, active);
}
}   // namespace ns_hclSimulateOperator_notifyPreExecution
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141ebf930  Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu.cpp:509
namespace ns_updateParticlesTimeStep {
// src: reasoned (Havok/Cloth/Internal/Cloth/Operator/Simulate/hclSimulateOperatorCpu.cpp, timer "Update Particles
// Time Step"): when the simulation time step changes, rescales every particle's implicit velocity (position minus
// previous position) by the new/old step ratio, moving the previous positions, then remembers the new step.

// src: Havok (hkMonitorStream, the fields the timer macros use)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (hkUint32)__rdtsc(); }

        hkUint32 m_time0;
    };

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};

// hkMonitorStream::m_instance: the thread's monitor stream
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

extern const char str_Et[];   // "Et": the timer-end command
extern const float real_3f800000;    // 1.0f

// The particle state of a cloth simulation (reduced).
struct ClothSimulationState
{
    char m_pad00[0x18];
    hkVector4f* m_positions;          // 18
    int m_numParticles;           // 20
    int m_positionsCapacity;      // 24
    hkVector4f* m_previousPositions;  // 28
    char m_pad30[0x108 - 0x30];
    float m_lastTimeStep;         // 108
};

static inline void timerBegin(const char* name)
{
    hkMonitorStream* mStream = hkMonitorStream_m_instance.getData();
    if (mStream->m_end < mStream->m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream->m_end);
        h->m_commandAndMonitor = name;
        h->setTime();
        mStream->m_end = reinterpret_cast<char*>(h + 1);
    }
}

void updateParticlesTimeStep(ClothSimulationState* simClothInstance, float newTimeStep)
{
    const float lastTimeStep = simClothInstance->m_lastTimeStep;
    timerBegin("TtUpdate Particles Time Step");

    const hkSimdFloat32 factor(1.0f - newTimeStep / lastTimeStep);
    const unsigned int numParticles = simClothInstance->m_numParticles;
    for (unsigned int i = 0; i < numParticles; ++i)
    {
        hkVector4f velocity;
        velocity.setSub(simClothInstance->m_positions[i], simClothInstance->m_previousPositions[i]);
        simClothInstance->m_previousPositions[i].addMul(velocity, factor);
    }
    simClothInstance->m_lastTimeStep = newTimeStep;

    timerBegin(str_Et);
}
}   // namespace ns_updateParticlesTimeStep

// @f4 0x141ebfa30  Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu.cpp:529
namespace ns_updateEffectiveDamping {
// The per-thread stream Havok's timers write into.  src: Havok SDK (hkMonitorStream)
struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

// One timer command: its name and the low word of the time stamp.  src: Havok SDK
struct hkMonitorTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

extern DWORD hkMonitorStream_m_instance;

// Writes one timer command when the stream has room.
inline void hkMonitorTimer(const char* command) {
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream->m_end < stream->m_capacityMinus16) {
        hkMonitorTimerCommand* timer = reinterpret_cast<hkMonitorTimerCommand*>(stream->m_end);
        timer->m_commandAndMonitor = command;
        timer->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(timer + 1);
    }
}

struct OverridableSimulationInfo {
    uint64_t unk00;
    uint64_t unk08;
    float m_globalDampingPerSecond;
};

class hclSimClothInstance;
OverridableSimulationInfo* hclSimClothInstance_getSimulationInfo(hclSimClothInstance* body);

// A body whose damping is scaled by the time step.
class hclSimClothInstance {
public:
    void updateEffectiveDamping(float timeStep);
    float& EffectiveDamping() { return *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x10C); }
};

// Updates the effective damping: (1 - damping) ^ timeStep, clamped at the ends.
void hclSimClothInstance::updateEffectiveDamping(float newTimeStep) {
    hkMonitorTimer("TtUpdate Effective Damping");
    float damping = hclSimClothInstance_getSimulationInfo(this)->m_globalDampingPerSecond;
    if (damping >= 1.0f) {
        EffectiveDamping() = 0.0f;
    } else if (damping == 0.0f) {
        EffectiveDamping() = 1.0f;
    } else {
        EffectiveDamping() = powf(1.0f - damping, newTimeStep);
    }
    hkMonitorTimer("Et");
}
}   // namespace ns_updateEffectiveDamping
