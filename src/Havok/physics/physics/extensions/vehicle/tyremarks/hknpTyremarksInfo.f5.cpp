// Functions of Havok/physics/physics/extensions/vehicle/tyremarks/hknpTyremarksInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

// @f4 0x141f949d0  Havok/physics/physics/extensions/vehicle/tyremarks/hknpTyremarksInfo.cpp:93
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
    m_owner.acquireReadAccess();
  }
  ~Accessor() { m_owner.releaseReadAccess(); }
};
struct hknpBodyManager {
  hknpWorld* m_world;
  void *m_motionManager;
  hkArray<hknpBody> m_bodies;
  char m_state[168];
  const hknpBody &getBody(hknpBodyId id) const {
    return m_bodies[int(id.value())];
  }
};
struct hknpMotionManager {
  hknpBodyManager *m_bodyManager;
  hkArray<hknpMotion> m_motions;
  const hknpMotion &getMotion(hknpMotionId id) const {
    return m_motions[int(id.value())];
  }
};
struct hknpWorld {
  char m_referenceObject[16];
  hknpBodyManager m_bodyManager;
  hknpMotionManager m_motionManager;
  char m_simulationState[1440];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  __forceinline const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpBody &body = m_bodyManager.getBody(id);
    return body;
  }
  __forceinline const hknpMotion &getMotion(hknpMotionId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpMotion &motion = m_motionManager.getMotion(id);
    return motion;
  }
};
class hknpVehicleData {
public:
  struct WheelComponentParams {
    float m_radius, m_mass, m_width, m_friction, m_viscosityFriction,
        m_maxFriction, m_slipAngle, m_forceFeedbackMultiplier,
        m_maxContactBodyAcceleration;
    char m_axle;
  };
  char gravityAndBase[32];
  signed char m_numWheels;
  hkMatrix3f m_chassisOrientation;
  char frictionParams[48];
  hkArray<WheelComponentParams> m_wheelParams;
};
class hknpVehicleInstance {
public:
  struct WheelInfo {
    hkVector4f m_position, m_normal;
    char suspensionAndSpin[140];
    float m_skidEnergyDensity;
    char slipAndForce[16];
  };
  char action[24];
  hknpBodyId m_bodyId;
  hknpWorld *m_world;
  hknpVehicleData *m_data;
  void *vehicleComponents[10];
  hkArray<WheelInfo> m_wheelsInfo;
};
struct hknpTyremarkPoint {
  hkVector4f m_pointLeft, m_pointRight;
};
// The point constructor clears both endpoints and returns the point.
// @f4-second-body 0x141f94670
hknpTyremarkPoint *hknpTyremarkPoint_ctor_hknpTyremarksInfo(hknpTyremarkPoint *point) {
  point->m_pointLeft.setZero();
  point->m_pointRight.setZero();
  return point;
}
class hknpTyremarksWheel : public hkReferencedObject {
public:
  int m_currentPosition;
  int m_numPoints;
  hkArray<hknpTyremarkPoint> m_tyremarkPoints;
};
// The first argument is the wheel that receives the new point.
// @f4-second-body 0x141f94760
void hknpTyremarksWheel_addTyremarkPoint(hknpTyremarksWheel *self, hknpTyremarkPoint &point) {
  int previous =
      (self->m_currentPosition + self->m_numPoints - 1) % self->m_numPoints;
  hkSimdFloat32 last =
      self->m_tyremarkPoints[previous].m_pointRight.getComponent<3>();
  if (point.m_pointRight.getComponent<3>().isEqualZero() && last.isEqualZero())
    return;
  self->m_tyremarkPoints[self->m_currentPosition] = point;
  self->m_currentPosition = (self->m_currentPosition + 1) % self->m_numPoints;
}

// The rotation writes its result into the first argument.
extern void hkVector4f_setRotatedDir_hkMatrix3f(hkVector4f *, const hkMatrix3f &, const hkVector4f &);

class hknpTyremarksInfo : public hkReferencedObject {
public:
  float m_minTyremarkEnergy, m_maxTyremarkEnergy;
  hkArray<hknpTyremarksWheel *> m_tyremarksWheel;
  virtual void updateTyremarksInfo(float, const hknpVehicleInstance *);
};
// src: PC_PDB_2019 0x141f949d0
void hknpTyremarksInfo::updateTyremarksInfo(
    float timestep, const hknpVehicleInstance *vehicle) {
  const hkTransformf &transform =
      vehicle->m_world->getBody(vehicle->m_bodyId).m_transform;
  const hknpMotion &motion = vehicle->m_world->getMotion(
      vehicle->m_world->getBody(vehicle->m_bodyId).m_motionId);
  hkVector4f offset;
  offset.setMul(hkSimdFloat32::fromFloat(timestep), motion.m_linearVelocity);
  hkVector4f right_ws;
  hkVector4f_setRotatedDir_hkMatrix3f(&right_ws, transform.getRotation(),
                vehicle->m_data->m_chassisOrientation.getColumn<2>());
  for (int i = 0; i < vehicle->m_data->m_numWheels; ++i) {
    const hknpVehicleInstance::WheelInfo &wheel = vehicle->m_wheelsInfo[i];
    hkSimdFloat32 minEnergy = hkSimdFloat32::fromFloat(m_minTyremarkEnergy);
    hkSimdFloat32 maxEnergy = hkSimdFloat32::fromFloat(m_maxTyremarkEnergy);
    hkSimdFloat32 energy =
        hkSimdFloat32::fromFloat(wheel.m_skidEnergyDensity) - minEnergy;
    hkSimdFloat32 intensity;
    if (energy.isGreaterZero()) {
      hkSimdFloat32 limit = hkSimdFloat32::getConstant<HK_QUADREAL_255>();
      energy.mul(limit);
      intensity.setMax(energy / (maxEnergy - minEnergy), limit);
    } else
      intensity.setZero();
    hkSimdFloat32 width =
        hkSimdFloat32::fromFloat(vehicle->m_data->m_wheelParams[i].m_width);

    hkVector4f contact;
    contact.setAddMul(wheel.m_position, wheel.m_normal,
                      hkSimdFloat32::fromFloat(0.05f));
    hkVector4f left;
    left.setAddMul(contact, right_ws,
                   -hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>() * width);
    left.add(offset);
    hknpTyremarkPoint new_point;
    hknpTyremarkPoint_ctor_hknpTyremarksInfo(&new_point);
    hkVector4f right;
    right.setAddMul(contact, right_ws,
                    width * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    right.add(offset);
    hknpTyremarksWheel *wheelMarks = m_tyremarksWheel[i];
    new_point.m_pointLeft.setXYZ_W(left, intensity);
    new_point.m_pointRight.setXYZ_W(right, intensity);
    hknpTyremarksWheel_addTyremarkPoint(wheelMarks, new_point);
  }
}
