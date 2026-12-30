// Functions of Havok/physics/physics/extensions/vehicle/driverinput/default/hknpVehicleDefaultAnalogDriverInput in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/Vector4.h"
#include "hknpCollisionTypes.h"
#include "fields/hknpVehicleDriverInputAnalogStatus.h"
#include "types/hknpAction.h"
#include "types/hknpMaterialLibrary.h"

// @f4 0x141f95a70  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
namespace ns_hkMath_quadReciprocalSquareRoot_hknpVehicleDefaultAnalogDriverInput {
// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hknpVehicleDefaultAnalogDriverInput(const Vector4* r)
{
    const __m128 estimate = _mm_rsqrt_ps(r->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(r->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace ns_hkMath_quadReciprocalSquareRoot_hknpVehicleDefaultAnalogDriverInput

// @f4 0x141f95aa0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:691
namespace ns_hkMath_quadFabs_hknpVehicleDefaultAnalogDriverInput {
// Quad of four floats the engine's math helpers work on.
typedef __m128 hkQuad;

namespace hkMath
{
hkQuad quadFabs(const hkQuad& q);
}

// src: PC_PDB_2019 0x141f95aa0
hkQuad hkMath::quadFabs(const hkQuad& v)
{
    __m128i i = _mm_castps_si128(v);
    i = _mm_slli_epi32(i, 1);
    i = _mm_srli_epi32(i, 1);
    return _mm_castsi128_ps(i);
}
}   // namespace ns_hkMath_quadFabs_hknpVehicleDefaultAnalogDriverInput

// @f4 0x141f95ac0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:702
float hkMath_fabs_hknpVehicleDefaultAnalogDriverInput(float value)
{
    float stored = value;
    __m128 bits = _mm_load_ss(&stored);
    bits = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(bits), 1), 1));
    return _mm_cvtss_f32(bits);
}

// @f4 0x141f95ae0  Havok/physics/physics/extensions/vehicle/driverinput/default/hknpVehicleDefaultAnalogDriverInput.cpp:23
namespace ns_hknpVehicleDriverInputAnalogStatus_clone {
// src: PC_PDB_2019 0x141f95ae0 (declaration types; members are read and written at byte offsets)

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hknpVehicleDriverInputAnalogStatus_vftable[];
extern "C" __declspec(dllimport) uint64_t __stdcall TlsGetValue(uint32_t);

uint8_t* hknpVehicleDriverInputAnalogStatus_clone(uint8_t* self)
{
    uint64_t v0;
    uint32_t t0;
    uint64_t r1;
    uint64_t t2;
    uint64_t t3;
    uint64_t r4;
    uint8_t* t5;
    t0 = hkMemoryRouter_s_memoryRouter;
    r1 = TlsGetValue(t0);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)r1 + 0x58);
    t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
    r4 = ((uint64_t (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x8))(t2, 0x20);
    t5 = *(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x8);
    if ((r4 != (uint64_t)0)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)r4 + 0x8) = 0xffff0001u;
        *(uint64_t*)((uint8_t*)(uint8_t*)r4) = (uint64_t)hknpVehicleDriverInputAnalogStatus_vftable;
        v0 = r4;
    } else {
        v0 = (uint64_t)0;
    }
    *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x10) = *(uint32_t *)&((fields::hknpVehicleDriverInputAnalogStatus *)self)->m_positionX;
    *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x14) = *(uint32_t *)&((fields::hknpVehicleDriverInputAnalogStatus *)self)->m_positionY;
    *(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x18) = (uint8_t)*(uint8_t *)&((fields::hknpVehicleDriverInputAnalogStatus *)self)->m_handbrakeButtonPressed_m_bool;
    *(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x19) = (uint8_t)*(uint8_t *)&((fields::hknpVehicleDriverInputAnalogStatus *)self)->m_reverseButtonPressed_m_bool;
    return (uint8_t*)v0;
}
}   // namespace ns_hknpVehicleDriverInputAnalogStatus_clone

// @f4 0x141f95b70  Havok/physics/physics/extensions/vehicle/driverinput/default/hknpVehicleDefaultAnalogDriverInput.cpp:177
namespace ns_hknpVehicleDefaultAnalogDriverInput_calcDriverInput {

class hknpVehicleInstance;
class hknpVehicleDriverInputStatus
{
public:
    char pad[0x18];
    hkBool m_handbrake;     // 0x18
};

class hknpVehicleDriverInput
{
public:
    struct FilteredDriverInputOutput
    {
        float m_acceleratorPedalInput;  // 0x00
        float m_brakePedalInput;        // 0x04
        float m_steeringWheelInput;     // 0x08
        hkBool m_handbrakeOn;           // 0x0c
        hkBool m_tryingToReverse;       // 0x0d
    };

    virtual ~hknpVehicleDriverInput();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void calcDriverInput(float deltaTime, const hknpVehicleInstance* vehicle, const hknpVehicleDriverInputStatus* deviceStatus, FilteredDriverInputOutput& filteredInputOut) = 0;
};

class hknpVehicleDefaultAnalogDriverInput : public hknpVehicleDriverInput
{
public:
    virtual void calcDriverInput(float deltaTime, const hknpVehicleInstance* vehicle, const hknpVehicleDriverInputStatus* deviceStatus, FilteredDriverInputOutput& filteredInputOut);
    virtual float calcAccelerator(float deltaTime, const hknpVehicleInstance* vehicle, const hknpVehicleDriverInputStatus* deviceStatus, FilteredDriverInputOutput& filteredInputOut);   // 5
    virtual float calcBrake(float deltaTime, const hknpVehicleInstance* vehicle, const hknpVehicleDriverInputStatus* deviceStatus, FilteredDriverInputOutput& filteredInputOut);   // 6
    virtual hkBool calcReverse(float deltaTime, const hknpVehicleInstance* vehicle, const hknpVehicleDriverInputStatus* deviceStatus, FilteredDriverInputOutput& filteredInputOut);   // 7
    virtual float calcSteering(float deltaTime, const hknpVehicleInstance* vehicle, const hknpVehicleDriverInputStatus* deviceStatus, FilteredDriverInputOutput& filteredInputOut);   // 8
};

// src: PC_PDB_2019 0x141f95b70
void hknpVehicleDefaultAnalogDriverInput::calcDriverInput(float deltaTime, const hknpVehicleInstance* vehicle, const hknpVehicleDriverInputStatus* deviceStatus, FilteredDriverInputOutput& filteredInputOut)
{
    filteredInputOut.m_acceleratorPedalInput = calcAccelerator(deltaTime, vehicle, deviceStatus, filteredInputOut);
    filteredInputOut.m_brakePedalInput = calcBrake(deltaTime, vehicle, deviceStatus, filteredInputOut);
    filteredInputOut.m_steeringWheelInput = calcSteering(deltaTime, vehicle, deviceStatus, filteredInputOut);
    filteredInputOut.m_handbrakeOn = deviceStatus->m_handbrake;
    filteredInputOut.m_tryingToReverse = calcReverse(deltaTime, vehicle, deviceStatus, filteredInputOut);
}
}   // namespace ns_hknpVehicleDefaultAnalogDriverInput_calcDriverInput

// @f4 0x141f95c30  Havok/physics/physics/extensions/vehicle/driverinput/default/hknpVehicleDefaultAnalogDriverInput.cpp:36
namespace ns_hknpVehicleDefaultAnalogDriverInput_calcAcceleratorInput {
// virtual float hknpVehicleDefaultAnalogDriverInput::calcAcceleratorInput(float deltaTime, hknpVehicleInstance const* vehicle,
//     hknpVehicleDriverInputAnalogStatus const* deviceStatus, hknpVehicleDriverInput::FilteredDriverInputOutput& input) const
// src: PC_PDB_2019 0x141f95c30
class hknpVehicleInstance
{
public:
    char pad[0x118];
    bool m_tryingToReverse;
};

class hknpVehicleDriverInputAnalogStatus
{
public:
    char pad[0x10];
    float m_positionX;
    float m_positionY;
    bool m_handbrakeButtonPressed;
    bool m_reverseButtonPressed;
};

class hknpVehicleDriverInput
{
public:
    struct FilteredDriverInputOutput
    {
        float m_acceleratorPedalInput;
        float m_brakePedalInput;
        float m_steeringWheelInput;
        bool m_handbrakeOn;
        bool m_tryingToReverse;
    };
};

class hknpVehicleDefaultAnalogDriverInput
{
public:
    virtual float calcAcceleratorInput(float deltaTime, const hknpVehicleInstance* vehicle,
                                       const hknpVehicleDriverInputAnalogStatus* deviceStatus,
                                       hknpVehicleDriverInput::FilteredDriverInputOutput& input) const;
    void* pad;
    float m_slopeChangePointX;
    float m_initialSlope;
    float m_deadZone;
    bool m_autoReverse;
};

// src: PC_PDB_2019 0x141f95c30
float hknpVehicleDefaultAnalogDriverInput::calcAcceleratorInput(float deltaTime, const hknpVehicleInstance* vehicle,
                                                                const hknpVehicleDriverInputAnalogStatus* deviceStatus,
                                                                hknpVehicleDriverInput::FilteredDriverInputOutput& input) const
{
    float acceleratorPedalInput = (vehicle->m_tryingToReverse && m_autoReverse) ? -deviceStatus->m_positionY : deviceStatus->m_positionY;
    if (!m_autoReverse && vehicle->m_tryingToReverse)
        return 1.0f;
    if (acceleratorPedalInput > 0.0f)
        return 0.0f;
    return acceleratorPedalInput * -1.0f;
}
}   // namespace ns_hknpVehicleDefaultAnalogDriverInput_calcAcceleratorInput

// @f4 0x141f95cd0  Havok/physics/physics/extensions/vehicle/driverinput/default/hknpVehicleDefaultAnalogDriverInput.cpp:117
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hknpVehicleDefaultAnalogDriverInput_calcTryingToReverse {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireWriteAccess();
  void releaseWriteAccess();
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
template <> struct hknpThreadSafetyCheck::Accessor<1> {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) { m_owner.acquireWriteAccess(); }
  ~Accessor() { m_owner.releaseWriteAccess(); }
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
  char m_simulationState[1240];
  hknpMaterialLibrary *m_materialLibrary;
  char m_worldSettings[192];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

  __forceinline const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpBody &body = m_bodyManager.getBody(id);
    return body;
  }
  __forceinline const hknpMotion &getMotion(hknpMotionId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return m_motionManager.getMotion(id);
  }

};

struct hknpVehicleSuspension;
struct hknpVehicleData : hkReferencedObject {
  struct WheelComponentParams {
    float m_radius, m_mass, m_width, m_friction, m_viscosityFriction,
        m_maxFriction;
    float m_slipAngle, m_forceFeedbackMultiplier, m_maxContactBodyAcceleration;
    char m_axle;
  };
  hkVector4f m_gravity;
  char m_numWheels;
  hkRotationf m_chassisOrientation;
  float m_torqueRollFactor, m_torquePitchFactor, m_torqueYawFactor,
      m_extraTorqueFactor;
  float m_maxVelocityForPositionalFriction, m_chassisUnitInertiaYaw,
      m_chassisUnitInertiaRoll;
  float m_chassisUnitInertiaPitch, m_frictionEqualizer,
      m_normalClippingAngleCos, m_maxFrictionSolverMassRatio;
  hkArray<WheelComponentParams> m_wheelParams;
  hkArray<signed char> m_numWheelsPerAxle;
  char m_frictionDescription[0xf0];
  bool m_alreadyInitialised;
  virtual void init(const void *suspensionWheelParams, const hknpBody &, hknpMotion &);
};
struct hkContactPoint {
  hkVector4f m_position, m_separatingNormal;
};

struct hknpVehicleSuspension : hkReferencedObject {
  struct SuspensionWheelParameters {
    hkVector4f m_hardpointChassisSpace, m_directionChassisSpace;
    float m_length;
  };
  hkArray<SuspensionWheelParameters> m_wheelParams;
};
class hknpUnaryAction : public hknpAction {
public:
  hknpBodyId m_bodyId;
};
class hknpVehicleInstance;
class hknpVehicleWheelCollide : public hkReferencedObject {
public:
  bool m_alreadyUsed;
  virtual void init(const hknpVehicleInstance *);
};
class hknpVehicleAerodynamics;
class hknpVehicleDriverInputStatus;
class hknpVehicleInstance : public hknpUnaryAction {
public:
  struct WheelInfo {
    void init();
    hkContactPoint m_contactPoint;
    float m_contactFriction;
    unsigned m_contactBodyId, m_contactShapeKey;
    hkVector4f m_hardPointWs, m_rayEndPointWs;
    float m_currentSuspensionLength;
    hkVector4f m_suspensionDirectionWs, m_spinAxisChassisSpace, m_spinAxisWs;
    hkQuaternionf m_steeringOrientationChassisSpace;
    float m_spinVelocity, m_noSlipIdealSpinVelocity, m_spinAngle,
        m_skidEnergyDensity;
    float m_sideForce, m_forwardSlipVelocity, m_sideSlipVelocity;
  };

  hknpWorld *m_world;
  hknpVehicleData *m_data;
  void *m_driverInput, *m_steering, *m_engine, *m_transmission, *m_brake;
  hknpVehicleSuspension *m_suspension;
  hknpVehicleAerodynamics* m_aerodynamics;
  hknpVehicleWheelCollide *m_wheelCollide;
  void *m_tyreMarks, *m_velocityDamper;
  hkArray<WheelInfo> m_wheelsInfo;
  float m_frictionStatus[18];
  hknpVehicleDriverInputStatus* m_deviceStatus;
  hkArray<hkBool> m_isFixed;
  float m_wheelsTimeSinceMaxPedalInput;
  hkBool m_tryingToReverse;
  float m_torque, m_rpm, m_mainSteeringAngle, m_mainSteeringAngleAssumingNoReduction;
  hkArray<float> m_wheelsSteeringAngle;
  hkBool m_isReversing;
  hkInt8 m_currentGear;
  hkBool m_delayed;
  float m_clutchDelayCountdown;
};
class hknpVehicleDriverInputAnalogStatus : public hkReferencedObject {
public:
    float m_positionX, m_positionY;
    hkBool m_handbrakeButtonPressed, m_reverseButtonPressed;
};
class hknpVehicleDriverInput : public hkReferencedObject {
public:
    struct FilteredDriverInputOutput {
        float m_acceleratorPedalInput, m_brakePedalInput, m_steeringWheelInput;
        hkBool m_handbrakeOn, m_tryingToReverse;
    };
};
class hknpVehicleDefaultAnalogDriverInput : public hknpVehicleDriverInput {
    float m_slopeChangePointX, m_initialSlope, m_deadZone;
    hkBool m_autoReverse;
public:
    virtual hkBool calcTryingToReverse(float, const hknpVehicleInstance *,
                    const hknpVehicleDriverInputAnalogStatus *, FilteredDriverInputOutput &);
};
// src: PC_PDB_2019 0x141f95cd0
hkBool hknpVehicleDefaultAnalogDriverInput::calcTryingToReverse(float deltaTime,
        const hknpVehicleInstance *vehicle, const hknpVehicleDriverInputAnalogStatus *deviceStatus,
        FilteredDriverInputOutput &FilteredDriverInputOutputOut) {
    if (!m_autoReverse) return deviceStatus->m_reverseButtonPressed;
    hknpMotionId motion = vehicle->m_world->getBody(vehicle->m_bodyId).m_motionId;
    hkVector4f velocity = vehicle->m_world->getMotion(motion).m_linearVelocity;
    hkSimdFloat32 speed = velocity.length<3>();
    bool reversing = vehicle->m_isReversing;
    bool slow = speed.isLess(hkSimdFloat32::fromFloat(5.0f / 3.6f));
    bool reverseInput = !(deviceStatus->m_positionY <= 0.1f);
    if (reverseInput && speed.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
        hkVector4f forward = vehicle->m_data->m_chassisOrientation.getColumn<1>();
        hkTransformf chassis_trans;
        const hkTransformf &body = vehicle->m_world->getBody(vehicle->m_bodyId).m_transform;
        hkString::memCpy16NonEmpty(&chassis_trans, &body, sizeof(hkTransformf)/16);
        forward._setRotatedDir(chassis_trans.getRotation(), forward);
        velocity.normalize<3>();
        forward.normalize<3>();
        if (forward.dot<3>(velocity).isLess(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) return true;
    }
    if (reversing) {
        if (slow) return reverseInput;
        return true;
    }
    if (slow && reverseInput) return true;
    return false;
}
}   // namespace ns_hknpVehicleDefaultAnalogDriverInput_calcTryingToReverse
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f96130  Havok/physics/physics/extensions/vehicle/driverinput/default/hknpVehicleDefaultAnalogDriverInput.h:37
namespace ns_hknpVehicleDriverInputAnalogStatus_operator_new_hknpVehicleDefaultAnalogDriverInput {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hknpVehicleDriverInputAnalogStatus_operator_new_hknpVehicleDefaultAnalogDriverInput(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hknpVehicleDriverInputAnalogStatus_operator_new_hknpVehicleDefaultAnalogDriverInput
