// Functions of Havok/cloth/internal/cloth/operator/simulate/solve/hclSolveTaskCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "havok_base.h"
#include "types/hclClothInstance.h"
#include "types/hclAntiPinchConstraintInstanceData.h"

// @f4 0x141fb73c0  Havok/cloth/internal/cloth/operator/simulate/solve/hclSolveTaskCpu.cpp:21
namespace ns_hclSimulateOperator_solveTaskCpu {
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
class hclClothInstance;
class hclSimClothInstance;
class hclConstraintSet {
public:
  void **vtable;
  char constraintInfo[16];
  int m_type;
  void solve(hclSimClothInstance *sim, const hclClothInstance *cloth, int index,
             float stiffness, bool adapt) const {
    typedef void (*Solve)(const hclConstraintSet *, hclSimClothInstance *,
                          const hclClothInstance *, int, float, bool);
    reinterpret_cast<Solve>(vtable[9])(this, sim, cloth, index, stiffness,
                                       adapt);
  }
};
struct hclSimClothData {
  struct OverridableSimulationInfo {
    char gravityAndDamping[24];
    int m_subSteps;
    bool m_pinchDetectionEnabled;
  };
  char particleData[184];
  struct ConstraintSets {
    const hclConstraintSet **data;
    int size, capacity;
  } m_staticConstraintSets;
};
class hclSimClothInstance {
public:
  char objectHeader[16];
  const hclSimClothData *m_simClothData;
  struct Positions {
    const char *data;
    int size, capacity;
  } m_particlePositions;
  char particleState[152];
  char m_runtimeData[268];
  int m_stiffnessModel;
  float m_slowMotionFactor, m_worldSteppingFactor;
  const hclSimClothData::OverridableSimulationInfo &getSimulationInfo() const;
};
class hclConstraintStiffnessModelUtil {
public:
  enum Type { Default, Normal, Adaptive };
  static float getStiffness(const hclConstraintSet *, Type, int, int, float,
                            float);
};
class hclSimulateOperator {
public:
  char operatorData[32];
  unsigned m_simClothIndex, m_subSteps;
  int m_numberOfSolveIterations;
  int *m_constraintExecution;
  int m_numExecutions, m_capacity;
  bool m_adaptConstraintStiffness;
  void _collideAndSolveTaskCpu(const hclClothInstance *, hclSimClothInstance *,
                               float) const;
  void _solveTaskCpu(const hclClothInstance *, hclSimClothInstance *, float,
                     unsigned) const;
};
// src: PC_PDB_2019 0x141fb73c0
void hclSimulateOperator::_solveTaskCpu(const hclClothInstance *clothInstance,
                                        hclSimClothInstance *simClothInstance,
                                        float timeStep,
                                        unsigned subStepIndex) const {
  hkMonitorStream::getInstance().timer("TtSolve");
  const char *pos = simClothInstance->m_particlePositions.data;
  int count = simClothInstance->m_particlePositions.size / 8;
  for (int i = 0; i < count; ++i)
    _mm_prefetch(pos + i * 128, _MM_HINT_NTA);
  hclConstraintStiffnessModelUtil::Type model =
      static_cast<hclConstraintStiffnessModelUtil::Type>(
          simClothInstance->m_stiffnessModel);
  float slow = simClothInstance->m_slowMotionFactor,
        stepping = simClothInstance->m_worldSteppingFactor;
  if (model == hclConstraintStiffnessModelUtil::Normal &&
      m_adaptConstraintStiffness)
    model = hclConstraintStiffnessModelUtil::Adaptive;
  unsigned steps = simClothInstance->getSimulationInfo().m_subSteps;
  if (!steps)
    steps = m_subSteps;
  bool adapt = steps != 1 || slow != 1.f || stepping != 1.f;
  const hclSimClothData::ConstraintSets &sets =
      simClothInstance->m_simClothData->m_staticConstraintSets;
  for (int iteration = 0; iteration < m_numberOfSolveIterations; ++iteration) {
    for (int i = 0; i < sets.size; ++i) {
      const hclConstraintSet *set = sets.data[i];
      float stiffness = hclConstraintStiffnessModelUtil::getStiffness(
          set, model, subStepIndex, steps, slow, stepping);
      set->solve(simClothInstance, clothInstance, i, stiffness, adapt);
    }
    _collideAndSolveTaskCpu(clothInstance, simClothInstance, timeStep);
  }
  hkMonitorStream::getInstance().timer(str_Et);
}
}   // namespace ns_hclSimulateOperator_solveTaskCpu

// @f4 0x141fb7640  Havok/cloth/internal/cloth/operator/simulate/solve/hclSolveTaskCpu.cpp:74
namespace ns_hclSimulateOperator_solveTaskOrderedCpu {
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
  char constraintInfo[16];
  int m_type;
  void solve(hclSimClothInstance *sim, const hclClothInstance *cloth, int index,
             float stiffness, bool adapt) const {
    typedef void (*Solve)(const hclConstraintSet *, hclSimClothInstance *,
                          const hclClothInstance *, int, float, bool);
    reinterpret_cast<Solve>(vtable[9])(this, sim, cloth, index, stiffness,
                                       adapt);
  }
};
struct hclSimClothData {
  struct OverridableSimulationInfo {
    char gravityAndDamping[24];
    int m_subSteps;
    bool m_pinchDetectionEnabled;
  };
  char particleData[184];
  const hclConstraintSet **m_constraintSets;
  int m_numSets, m_capacity;
  const hclConstraintSet **m_antiPinchConstraintSets;
  int m_numAntiPinchSets;
};
class hclSimClothInstance {
public:
  char objectHeader[16];
  const hclSimClothData *m_simClothData;
  char particleState[168];
  struct AntiPinchData {
    int m_index;
    hclAntiPinchConstraintInstanceData *m_data;
  };
  AntiPinchData *m_antiPinchConstraintInstanceDatas;
  int m_numAntiPinchSets;
  char runtimeData[256];
  int m_stiffnessModel;
  float m_slowMotionFactor, m_worldSteppingFactor;
  const hclSimClothData::OverridableSimulationInfo &getSimulationInfo() const;
  hclAntiPinchConstraintInstanceData *antiPinchData(int index) const {
    for (int i = 0; i < m_numAntiPinchSets; ++i)
      if (m_antiPinchConstraintInstanceDatas[i].m_index == index)
        return m_antiPinchConstraintInstanceDatas[i].m_data;
    return 0;
  }
};
class hclConstraintStiffnessModelUtil {
public:
  enum Type { Default, Normal, Adaptive };
  static float getStiffness(const hclConstraintSet *, Type, int, int, float,
                            float);
};
class hclSimulateOperator {
public:
  char operatorData[32];
  unsigned m_simClothIndex, m_subSteps;
  int m_numberOfSolveIterations;
  int *m_constraintExecution;
  int m_numExecutions, m_capacity;
  bool m_adaptConstraintStiffness;
  void _collideAndSolveTaskCpu(const hclClothInstance *, hclSimClothInstance *,
                               float) const;
  void _solveTaskOrderedCpu(const hclClothInstance *, hclSimClothInstance *,
                            float, unsigned) const;
};
// src: PC_PDB_2019 0x141fb7640
void hclSimulateOperator::_solveTaskOrderedCpu(
    const hclClothInstance *clothInstance,
    hclSimClothInstance *simClothInstance, float timeStep,
    unsigned subStepIndex) const {
  hkMonitorStream::getInstance().timer("TtSolve");
  const hclConstraintSet *const *const &constraints =
      simClothInstance->m_simClothData->m_constraintSets;
  hclConstraintStiffnessModelUtil::Type model =
      static_cast<hclConstraintStiffnessModelUtil::Type>(
          simClothInstance->m_stiffnessModel);
  float slow = simClothInstance->m_slowMotionFactor,
        stepping = simClothInstance->m_worldSteppingFactor;
  if (model == hclConstraintStiffnessModelUtil::Normal &&
      m_adaptConstraintStiffness)
    model = hclConstraintStiffnessModelUtil::Adaptive;
  unsigned steps = simClothInstance->getSimulationInfo().m_subSteps;
  if (!steps)
    steps = m_subSteps;
  bool adapt = steps != 1 || slow != 1.f || stepping != 1.f;
  for (int iteration = 0; iteration < m_numberOfSolveIterations; ++iteration)
    for (int i = 0; i < m_numExecutions; ++i) {
      if (m_constraintExecution[i] == -1)
        _collideAndSolveTaskCpu(clothInstance, simClothInstance, timeStep);
      else {
        const hclConstraintSet *set = constraints[m_constraintExecution[i]];
        float stiffness = hclConstraintStiffnessModelUtil::getStiffness(
            set, model, subStepIndex, steps, slow, stepping);
        set->solve(simClothInstance, clothInstance, m_constraintExecution[i],
                   stiffness, adapt);
      }
    }
  if (simClothInstance->getSimulationInfo().m_pinchDetectionEnabled)
    for (int i = 0; i < simClothInstance->m_simClothData->m_numAntiPinchSets;
         ++i)
      if (simClothInstance->m_simClothData->m_antiPinchConstraintSets[i]
              ->m_type == 19)
        simClothInstance->antiPinchData(i)->step(timeStep);
  hkMonitorStream::getInstance().timer(str_Et);
}
}   // namespace ns_hclSimulateOperator_solveTaskOrderedCpu
