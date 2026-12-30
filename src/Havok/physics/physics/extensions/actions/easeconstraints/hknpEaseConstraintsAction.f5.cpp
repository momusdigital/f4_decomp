// Functions of Havok/physics/physics/extensions/actions/easeconstraints/hknpEaseConstraintsAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "types/hkpConstraintData.h"
#include "types/hkpConstraintAtom.h"
#include "types/hknpConstraint.h"

// @f4 0x141884780  Havok/physics/physics/extensions/actions/easeconstraints/hknpEaseConstraintsAction.cpp:195
namespace ns_hknpEaseConstraintsAction_applyAction {
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant> hknpConstraintId;
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
  ~Accessor() { m_owner.releaseReadAccess(); }
};
class hknpWorld;
class hknpConstraintManager {
public:
  hknpWorld *m_world;
  hknpConstraint *m_constraintBuffer;
  const hknpConstraint &getConstraint(hknpConstraintId id) const { return m_constraintBuffer[id.value()]; }
};
class hknpBody {
public:
  char transform[64];
  unsigned m_flags;
  char motionAndShape[76];
};
class hknpMotionManager;
class hknpBodyManager {
public:
  hknpWorld *m_world;
  hknpMotionManager* m_motionManager;
  hkArray<hknpBody> m_bodies;
};
class hknpWorld {
public:
  char referencedObject[16];
  hknpBodyManager m_bodyManager;
  char remainingBodyAndMotionState[0xf0];
  hkBool32 isBodyValid(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return id.value() != hknpBodyId::InvalidValue &&
           id.value() < static_cast<unsigned>(m_bodyManager.m_bodies.getCapacity()) &&
           (m_bodyManager.m_bodies[static_cast<int>(id.value())].m_flags & 3) != 0;
  }
  hknpConstraintManager m_constraintManager;
  char worldSystems[0x690 - 0x130];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  const hknpConstraintManager &getConstraintManager() const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return m_constraintManager;
  }
  const hknpConstraint &getConstraint(hknpConstraintId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return getConstraintManager().getConstraint(id);
  }
};
class hknpAction : public hkReferencedObject {
public:
  hkUlong m_userData;
  enum Result { RESULT_OK, RESULT_REMOVE };
};
class hknpArrayAction : public hknpAction {
public:
  hkArray<hknpBodyId> m_bodyIds;
};
class hknpEaseConstraintsAction : public hknpArrayAction {
public:
  float m_duration, m_timePassed;
  hkArray<hknpConstraintId> m_constraintIds;
  hkArray<float> m_originalLimits;
  virtual Result applyAction(hknpWorld *world, float deltaTime);
  void restoreConstraints(const hknpWorld &world, float duration);

protected:
  static int _partiallyRestoreConstraint(const hknpConstraint &constraint, float *originalLimitsPtr,
                                         float restorationWeight);
};

// src: PC_PDB_2019 0x141884780
hknpAction::Result hknpEaseConstraintsAction::applyAction(hknpWorld *world, float deltaTime) {
  int numBodies = m_bodyIds.getSize();
  for (int i = numBodies - 1; i >= 0; --i) {
    if (!world->isBodyValid(m_bodyIds[i])) {
      m_bodyIds.removeAt(i);
      --numBodies;
    }
  }
  if (numBodies < 2)
    return RESULT_REMOVE;
  if (m_duration <= 0.0f) {
    if (m_duration == 0.0f)
      return RESULT_REMOVE;
    return RESULT_OK;
  }
  const float restorationWeight = deltaTime / (m_duration - m_timePassed);
  m_timePassed += deltaTime;
  if (m_timePassed >= m_duration) {
    restoreConstraints(*world, 0.0f);
    return RESULT_REMOVE;
  }
  int limitIndex = 0;
  for (int i = 0; i < m_constraintIds.getSize(); ++i) {
    limitIndex += _partiallyRestoreConstraint(world->getConstraint(m_constraintIds[i]),
                                              &m_originalLimits[limitIndex], restorationWeight);
  }
  return RESULT_OK;
}
}   // namespace ns_hknpEaseConstraintsAction_applyAction
