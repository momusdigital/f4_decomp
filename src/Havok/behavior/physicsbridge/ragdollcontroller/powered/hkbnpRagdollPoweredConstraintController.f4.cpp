// Functions of Havok/behavior/physicsbridge/ragdollcontroller/powered/hkbnpRagdollPoweredConstraintController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpThreadSafetyCheck.h"

// @f4 0x1419c0c20  Havok/behavior/physicsbridge/ragdollcontroller/powered/hkbnpRagdollPoweredConstraintController.cpp:69
namespace ns_hkbnpRagdollPoweredConstraintController_updateJointMotors {
struct __declspec(align(16)) hkbPoweredRagdollControlData {
  float m_maxForce, m_tau, m_damping;
  float m_proportionalRecoveryVelocity, m_constantRecoveryVelocity;
};
typedef hkHandle<unsigned, 0x7fffffff, hknpConstraintIdDiscriminant>
    ConstraintId;

class hkpConstraintMotor;
class hkpConstraintData : public hkReferencedObject {
public:
  hkUlong m_userData;
  virtual int getType() const = 0;
};
struct hkpSetLocalTransformsConstraintAtom {
  hkUint16 m_type;
  hkTransformf m_transformA, m_transformB;
};
struct hkpAngMotorConstraintAtom {
  hkUint16 m_type;
  hkBool m_isEnabled;
  hkUint8 m_motorAxis;
  hkInt16 m_initializedOffset, m_previousTargetAngleOffset,
      m_correspondingAngLimitSolverResultOffset;
  float m_targetAngle;
  hkpConstraintMotor *m_motor;
};
class hkpLimitedHingeConstraintData : public hkpConstraintData {
public:
  struct Atoms {
    hkpSetLocalTransformsConstraintAtom m_transforms;
    char m_setupStabilization[16];
    hkpAngMotorConstraintAtom m_angMotor;
  } m_atoms;
};
class hkpRagdollConstraintData : public hkpConstraintData {};
extern hkpConstraintMotor *hkpRagdollConstraintData_getPlaneMotor(const hkpRagdollConstraintData *);
extern hkpConstraintMotor *hkpRagdollConstraintData_getConeMotor(const hkpRagdollConstraintData *);
extern hkpConstraintMotor *hkpRagdollConstraintData_getTwistMotor(const hkpRagdollConstraintData *);
class WorldReadAccess {
  hknpThreadSafetyCheck &check;

public:
  explicit WorldReadAccess(hknpThreadSafetyCheck &c) : check(c) {
    check.acquireReadAccess();
  }
  ~WorldReadAccess() { check.releaseReadAccess(); }
};
struct hknpConstraint {
  unsigned m_bodyIdA, m_bodyIdB;
  hkpConstraintData *m_data;
  unsigned m_id;
  unsigned short m_immediateId;
  unsigned char m_flags;
  char m_solverState[33];
};
class hknpWorld;
struct hknpConstraintManager {
  hknpWorld *m_world;
  hknpConstraint *m_constraintBuffer;
  unsigned m_capacity;
};
class hknpWorld {
  char m_bodyAndMotionManagers[0x120];
  hknpConstraintManager m_constraintManager;
  char m_simulationState[0x690 - 0x138];
  hknpThreadSafetyCheck m_threadSafetyCheck;

public:
  bool isConstraintValid(unsigned id) {
    WorldReadAccess read(m_threadSafetyCheck);
    return id != 0x7fffffff && id < m_constraintManager.m_capacity &&
           m_constraintManager.m_constraintBuffer[id].m_bodyIdA != 0x7fffffff;
  }
  hknpConstraintManager &getConstraintManager() {
    WorldReadAccess read(m_threadSafetyCheck);
    return m_constraintManager;
  }
  hknpConstraint &getConstraint(unsigned id) {
    WorldReadAccess read(m_threadSafetyCheck);
    return getConstraintManager().m_constraintBuffer[id];
  }
  bool isConstraintEnabled(unsigned id) {
    WorldReadAccess read(m_threadSafetyCheck);
    return (getConstraint(id).m_flags & 4) == 0;
  }
};
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
};
class hknpPhysicsSystemData;
class hknpRagdoll : public hkReferencedObject {
public:
  hknpPhysicsSystemData* m_data;
  hknpWorld *m_world;
  hkArray<unsigned> m_bodyIds;
  hkArray<ConstraintId> m_constraintIds;
  const hkaSkeleton *m_skeleton;
  hkArray<int> m_boneToBodyMap;
  ConstraintId getConstraintId(int bone) const {
    int index = m_boneToBodyMap[bone] - 1;
    return index < 0 ? ConstraintId(ConstraintId::InvalidValue)
                     : m_constraintIds[index];
  }
};
class hknpRagdollController : public hkReferencedObject {
public:
  hknpRagdoll *m_ragdoll;
  float m_strength;
  hkArray<hkQsTransformf> m_desiredPose;
  hkArray<float> m_boneStrengths;
};
class hknpRagdollMotorController : public hknpRagdollController {};
class hkbnpRagdollPoweredConstraintController : public hkReferencedObject {
  hknpRagdollMotorController *m_controller;

protected:
  void updateJointMotors(const hkbPoweredRagdollControlData *, const int *,
                         const float *);
  void setMotor(hkpConstraintMotor *, const hkbPoweredRagdollControlData &,
                float) const;
};
// src: PC_PDB_2019 0x1419c0c20
void hkbnpRagdollPoweredConstraintController::updateJointMotors(
    const hkbPoweredRagdollControlData *poweredRagdollControlData,
    const int *poweredRagdollControlDataIndex, const float *boneWeights) {
  hknpRagdoll *ragdoll = m_controller->m_ragdoll;
  hknpWorld *world = ragdoll->m_world;
  int count = ragdoll->m_skeleton->m_bones.getSize();
  for (int i = 0; i < count; ++i) {
    unsigned id = ragdoll->getConstraintId(i).value();
    if (!world->isConstraintValid(id) || !world->isConstraintEnabled(id))
      continue;
    hkpConstraintData *joint = world->getConstraint(id).m_data;
    int index = poweredRagdollControlDataIndex[i];
    const hkbPoweredRagdollControlData *data =
        index == -1 ? 0 : &poweredRagdollControlData[index];
    float weight = boneWeights[i];
    if (data && weight > 0) {
      switch (joint->getType()) {
      case 2:
        setMotor(static_cast<hkpLimitedHingeConstraintData *>(joint)
                     ->m_atoms.m_angMotor.m_motor,
                 *data, weight);
        break;
      case 7: {
        hkpRagdollConstraintData *ragdollJoint =
            static_cast<hkpRagdollConstraintData *>(joint);
        setMotor(hkpRagdollConstraintData_getPlaneMotor(ragdollJoint), *data, weight);
        setMotor(hkpRagdollConstraintData_getConeMotor(ragdollJoint), *data, weight);
        setMotor(hkpRagdollConstraintData_getTwistMotor(ragdollJoint), *data, weight);
        break;
      }
      }
    }
  }
}
}   // namespace ns_hkbnpRagdollPoweredConstraintController_updateJointMotors

// @f4 0x1419c10c0  Havok/physics/physics/dynamics/world/hknpWorld.inl:355
namespace ns_hknpWorld_isConstraintEnabled {
struct hknpConstraintId
{
    unsigned int m_value;
};

struct hknpConstraint
{
    unsigned char m_padding00_16[0x16];
    unsigned char m_flags;
    unsigned char m_padding17_38[0x38 - 0x17];
};

class hknpConstraintManager
{
public:
    unsigned char m_padding00_08[0x08];
    hknpConstraint* m_constraints;
};


struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpReadAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpWorld
{
public:
    unsigned char m_padding00_120[0x120];
    hknpConstraintManager m_constraintManager;
    unsigned char m_padding128_690[0x690 - 0x120 - sizeof(hknpConstraintManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    bool isConstraintEnabled(hknpConstraintId constraintId) const;
};

// src: PC_PDB_2019 0x1419c10c0
bool hknpWorld::isConstraintEnabled(hknpConstraintId constraintId) const
{
    bool enabled;
    const hknpConstraint* constraint;
    {
        hknpReadAccessGuard guard1(m_threadSafetyCheck);
        {
            hknpReadAccessGuard guard2(m_threadSafetyCheck);
            {
                hknpReadAccessGuard guard3(m_threadSafetyCheck);
            }
            constraint = &m_constraintManager.m_constraints[constraintId.m_value];
        }
        enabled = !((constraint->m_flags >> 2) & 1);
    }
    return enabled;
}
}   // namespace ns_hknpWorld_isConstraintEnabled
