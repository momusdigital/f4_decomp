// Functions of Havok/physics/physics/extensions/vehicle/hknpVehicleInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"

// @f4 0x141f9ab40  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:648
namespace ns_hknpVehicleInstance_calcGroundBodyVelocities {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
  hknpBodyId() { m_value = InvalidValue; }
};
struct hknpThreadSafetyCheck {
  void acquireReadAccess();
  void releaseReadAccess();
  struct ReadAccess {
    hknpThreadSafetyCheck &owner;
    explicit ReadAccess(hknpThreadSafetyCheck &check) : owner(check) { owner.acquireReadAccess(); }
    ~ReadAccess() { owner.releaseReadAccess(); }
  };
};
struct hknpMotion {
  char m_massAndInertia[0x2c];
  int m_solverId;
  char m_velocities[0x50];
};
struct hknpWorld {
  char m_state[0x20];
  hkArray<hknpBody> m_bodies;
  char m_bodyManager[0xb0];
  hkArray<hknpMotion> m_motions;
  char m_managers[0x5a0];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

  const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::ReadAccess read(m_threadSafetyCheck);
    const hknpBody &body = m_bodies[int(id.value())];
    return body;
  }
  const hknpMotion &getMotion(hknpMotionId id) const {
    hknpThreadSafetyCheck::ReadAccess read(m_threadSafetyCheck);
    const hknpMotion &motion = m_motions[int(id.value())];
    return motion;
  }
};
struct hknpVehicleData {
  char m_chassisData[0xa0];
  hkArray<int> m_numWheelsPerAxle;
};
struct hkpVelocityAccumulator {
  char m_header[16];
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
  hkMatrix3f m_coreFromWorld;
};
struct hkpVehicleFrictionSolverAxleParams {
  hkVector4f m_contactPointWs, m_constraintNormalWs, m_forwardDirWs;
  const hkpVelocityAccumulator *m_groundObject;
  const hkpVelocityAccumulator *m_groundObjectAtLastIntegration;
  float m_frictionParameters[8];
};
class hknpVehicleInstance {
  char m_action[32];
  hknpWorld *m_world;
  hknpVehicleData *m_data;

protected:
  struct StepResults {
    hkVector4f m_chassisLinearVel, m_chassisAngularVel;
    hkVector4f m_groundBodyLinearVel[2], m_groundBodyAngularVel[2];
    hknpBodyId m_groundBodyPtr[2];
  };
  void calcGroundBodyVelocities(float deltaTime, const hkpVehicleFrictionSolverAxleParams axleParams[],
                                hknpBodyId groundBody[], StepResults &vehicleResults,
                                hkVector4f *originalLinearVels, hkVector4f *originalAngularVels);
};

// src: PC_PDB_2019 0x141f9ab40
void hknpVehicleInstance::calcGroundBodyVelocities(float deltaTime,
                                                   const hkpVehicleFrictionSolverAxleParams axleParams[],
                                                   hknpBodyId groundBody[], StepResults &vehicleResults,
                                                   hkVector4f *originalLinearVels,
                                                   hkVector4f *originalAngularVels) {
  for (int i = 0; i < m_data->m_numWheelsPerAxle.getSize(); ++i) {
    const hkVector4f *oldAngular = originalAngularVels;
    const hkVector4f *oldLinear = originalLinearVels;
    vehicleResults.m_groundBodyPtr[i] = hknpBodyId();
    if (groundBody[i].value() == hknpBodyId::InvalidValue)
      continue;
    hknpWorld *world = m_world;
    const hknpMotion &motion = world->getMotion(world->getBody(groundBody[i]).m_motionId);
    if (!motion.m_solverId || (i && groundBody[0] == groundBody[1]))
      continue;

    const hkpVelocityAccumulator &ground = *axleParams[i].m_groundObject;
    hkVector4f angular, linear;
    linear.load<4>(&ground.m_linearVel(0));
    angular._setRotatedInverseDir(ground.m_coreFromWorld, ground.m_angularVel);

    {
      hkVector4f maxChange, zero, upper, lower;
      maxChange.setAll(10.0f * deltaTime);
      zero.setZero();
      upper.setXYZ_W(maxChange, zero);
      lower.setNeg<4>(upper);
      angular.sub(oldAngular[i]);
      angular.m_quad = _mm_min_ps(angular.m_quad, upper.m_quad);
      angular.m_quad = _mm_max_ps(angular.m_quad, lower.m_quad);
      angular.setAdd(angular, oldAngular[i]);
    }
    {
      hkVector4f maxChange, zero, upper, lower;
      maxChange.setAll(10.0f * deltaTime);
      zero.setZero();
      upper.setXYZ_W(maxChange, zero);
      lower.setNeg<4>(upper);
      linear.sub(oldLinear[i]);
      linear.m_quad = _mm_min_ps(linear.m_quad, upper.m_quad);
      linear.m_quad = _mm_max_ps(linear.m_quad, lower.m_quad);
      linear.setAdd(linear, oldLinear[i]);
    }
    vehicleResults.m_groundBodyLinearVel[i] = linear;
    vehicleResults.m_groundBodyAngularVel[i] = angular;
    vehicleResults.m_groundBodyPtr[i] = groundBody[i];
  }
}
}   // namespace ns_hknpVehicleInstance_calcGroundBodyVelocities
