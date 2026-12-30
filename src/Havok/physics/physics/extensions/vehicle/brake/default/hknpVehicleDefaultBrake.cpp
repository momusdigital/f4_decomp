// Functions of Havok/physics/physics/extensions/vehicle/brake/default/hknpVehicleDefaultBrake in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include "types/hknpAction.h"
#include "types/hknpTyremarksInfo.h"
#include "types/hknpUnaryAction.h"

// @f4 0x141f96200  Havok/physics/physics/extensions/vehicle/brake/default/hknpVehicleDefaultBrake.cpp:21
class hknpVehicleDriverInput {
public:
  struct FilteredDriverInputOutput {
    float m_acceleratorPedalInput, m_brakePedalInput, m_steeringWheelInput;
    hkBool m_handbrakeOn, m_tryingToReverse;
  };
};
class hknpVehicleBrake : public hkReferencedObject {
public:
  struct WheelBreakingOutput {
    hkInplaceArray<float, 32> m_brakingTorque;
    hkInplaceArray<hkBool, 32> m_isFixed;
    float m_wheelsTimeSinceMaxPedalInput;
  };
};
class hknpVehicleData : public hkReferencedObject {
public:
  struct WheelComponentParams {
    float m_radius, m_mass, m_width, m_friction, m_viscosityFriction, m_maxFriction;
    float m_slipAngle, m_forceFeedbackMultiplier, m_maxContactBodyAcceleration;
    char m_axle;
  };
  hkVector4f m_gravity;
  char m_numWheels;
  hkRotationf m_chassisOrientation;
  float m_torqueRollFactor, m_torquePitchFactor, m_torqueYawFactor, m_extraTorqueFactor;
  float m_maxVelocityForPositionalFriction, m_chassisUnitInertiaYaw, m_chassisUnitInertiaRoll;
  float m_chassisUnitInertiaPitch, m_frictionEqualizer, m_normalClippingAngleCos,
      m_maxFrictionSolverMassRatio;
  hkArray<WheelComponentParams> m_wheelParams;
};
struct hkContactPoint {
  hkVector4f m_position, m_separatingNormal;
};

class hknpWorld;
class hknpVehicleSteering;
class hknpVehicleEngine;
class hknpVehicleTransmission;
class hknpVehicleSuspension;
class hknpVehicleAerodynamics;
class hknpVehicleWheelCollide;
class hknpVehicleVelocityDamper;
class hknpVehicleInstance : public hknpUnaryAction {
public:
  struct WheelInfo {
    hkContactPoint m_contactPoint;
    float m_contactFriction;
    unsigned m_contactBodyId, m_contactShapeKey;
    hkVector4f m_hardPointWs, m_rayEndPointWs;
    float m_currentSuspensionLength;
    hkVector4f m_suspensionDirectionWs, m_spinAxisChassisSpace, m_spinAxisWs;
    hkQuaternionf m_steeringOrientationChassisSpace;
    float m_spinVelocity, m_noSlipIdealSpinVelocity, m_spinAngle, m_skidEnergyDensity;
    float m_sideForce, m_forwardSlipVelocity, m_sideSlipVelocity;
  };
  hknpWorld* m_world;
  hknpVehicleData *m_data;
  hknpVehicleDriverInput* m_driverInput;
  hknpVehicleSteering* m_steering;
  hknpVehicleEngine* m_engine;
  hknpVehicleTransmission* m_transmission;
  hknpVehicleBrake *m_brake;
  hknpVehicleSuspension* m_suspension;
  hknpVehicleAerodynamics* m_aerodynamics;
  hknpVehicleWheelCollide* m_wheelCollide;
  hknpTyremarksInfo* m_tyreMarks;
  hknpVehicleVelocityDamper* m_velocityDamper;
  hkArray<WheelInfo> m_wheelsInfo;
};
class hknpVehicleDefaultBrake : public hknpVehicleBrake {
public:
  struct WheelBrakingProperties {
    float m_maxBreakingTorque, m_minPedalInputToBlock;
    hkBool m_isConnectedToHandbrake;
  };
  hkArray<WheelBrakingProperties> m_wheelBrakingProperties;
  float m_wheelsMinTimeToBlock;
  virtual void calcBreakingInfo(float, const hknpVehicleInstance *,
                                const hknpVehicleDriverInput::FilteredDriverInputOutput &,
                                WheelBreakingOutput &);
};

// src: PC_PDB_2019 0x141f96200
void hknpVehicleDefaultBrake::calcBreakingInfo(
    float deltaTime, const hknpVehicleInstance *vehicle,
    const hknpVehicleDriverInput::FilteredDriverInputOutput &filteredDriverInfo,
    WheelBreakingOutput &breakingInfo) {
  const float pedal = filteredDriverInfo.m_brakePedalInput;
  const hkBool handbrake = filteredDriverInfo.m_handbrakeOn;
  bool blocking = false;
  for (int i = 0; i < vehicle->m_data->m_numWheels; ++i) {
    breakingInfo.m_isFixed[i] = bool(m_wheelBrakingProperties[i].m_isConnectedToHandbrake) & bool(handbrake);
    const float radius = vehicle->m_data->m_wheelParams[i].m_radius;
    const float limit = pedal * m_wheelBrakingProperties[i].m_maxBreakingTorque;
    const hknpVehicleData::WheelComponentParams &wheel = vehicle->m_data->m_wheelParams[i];
    float linearSpeed = radius * vehicle->m_wheelsInfo[i].m_spinVelocity;
    float brakingForce = -(linearSpeed * (wheel.m_mass / deltaTime));
    float torque = brakingForce * radius;
    if (pedal > m_wheelBrakingProperties[i].m_minPedalInputToBlock)
      blocking = true;
    if (hkMath::fabs(torque) > limit)
      torque = torque > 0.0f ? limit : -limit;
    breakingInfo.m_brakingTorque[i] = torque;
  }
  if (blocking) {
    if (breakingInfo.m_wheelsTimeSinceMaxPedalInput >= m_wheelsMinTimeToBlock) {
      for (int i = 0; i < vehicle->m_data->m_numWheels; ++i)
        if (pedal > m_wheelBrakingProperties[i].m_minPedalInputToBlock)
          breakingInfo.m_isFixed[i] = true;
    } else {
      breakingInfo.m_wheelsTimeSinceMaxPedalInput += deltaTime;
    }
  } else {
    breakingInfo.m_wheelsTimeSinceMaxPedalInput = 0.0f;
  }
}
