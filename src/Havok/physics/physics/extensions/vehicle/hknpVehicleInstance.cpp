// Functions of Havok/physics/physics/extensions/vehicle/hknpVehicleInstance in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <type_traits>
#include "hkAabb16.h"
#include <windows.h>
#include <cstdint>
#include "shared/ByteBuffer.h"
#include "shared/ValueBuffer.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpStepInput.h"
#include "shared/hkpVehicleFrictionStatus.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkSignal2.h"
#include "shared/hkSignal.h"
#include "shared/hknpBroadPhase.h"
#include "hkbGeneratorOutput.h"
#include "fields/hknpVehicleInstance.h"
#include "types/hknpSolverIdDiscriminant.h"
#include "types/hknpActionManager.h"
#include "types/hknpAction.h"
#include "types/hknpUnaryAction.h"

// @f4 0x141f96f80  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hknpVehicleInstance(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x141f96fa0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
extern __m128 hkMath_hkSse_floatThree;
extern __m128 hkMath_hkSse_floatHalf;

__m128 hkMath_quadReciprocalSquareRoot_hknpVehicleInstance(const __m128& r)
{
    __m128 e = _mm_rsqrt_ps(r);
    __m128 he = _mm_mul_ps(r, e);
    he = _mm_mul_ps(he, e);
    __m128 ree = _mm_sub_ps(hkMath_hkSse_floatThree, he);
    __m128 scaledE = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
    return _mm_mul_ps(ree, scaledE);
}

// @f4 0x141f96fd0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:691
// src: REASONED: clears the sign bit of each of the four 32-bit lanes of a vector.

__m128 hkMath_quadFabs_hknpVehicleInstance(const __m128& v)
{
    const __m128i shifted = _mm_slli_epi32(_mm_castps_si128(v), 1);
    return _mm_castsi128_ps(_mm_srli_epi32(shifted, 1));
}

// @f4 0x141f96ff0  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:63
// src: PC_PDB_2019 0x141f96ff0 (declaration types; members are read and written at byte offsets)

extern __m128 xmm_0000000000000000000000003f800000;
extern __m128 g_vectorfConstants_2_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;

void hknpVehicleInstance_WheelInfo_init(uint8_t* self)
{
    __m128 t0;
    __m128 t1;
    t0 = g_vectorfConstants_30_m128_f32_0;
    *(__m128*)(self) = g_vectorfConstants_2_m128_f32_0;
    *(__m128*)(self + 0x10) = t0;
    ((uint64_t*)(self + 0x1c))[0] = (uint64_t)0x3f800000;
    ((uint32_t*)(self + 0x24))[0] = 0x7fffffff;
    *(uint32_t*)(self + 0x28) = 0xffffffffu;
    *(uint32_t*)(self + 0x50) = 0;
    *(__m128*)(self + 0x30) = _mm_setzero_ps();
    *(__m128*)(self + 0x40) = _mm_setzero_ps();
    *(__m128*)(self + 0x60) = _mm_setzero_ps();
    *(__m128*)(self + 0x80) = _mm_setzero_ps();
    *(__m128*)(self + 0x70) = xmm_0000000000000000000000003f800000;
    t1 = g_vectorfConstants_32_m128_f32_0;
    *(uint64_t*)(self + 0xa0) = (uint64_t)0;
    *(uint64_t*)(self + 0xa8) = (uint64_t)0;
    *(uint64_t*)(self + 0xb0) = (uint64_t)0;
    *(uint32_t*)(self + 0xb8) = 0;
    *(__m128*)(self + 0x90) = t1;
}

// @f4 0x141f97080  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:47
namespace ns_hknpVehicleInstance_ctor_hknpBodyId {

class hknpWorld;


class hknpAction : public hkReferencedObject {
public:
    uint64_t m_userData;

    explicit hknpAction(uint64_t userData = 0) : m_userData(userData) {}
};

class hknpUnaryAction : public hknpAction {
public:
    hknpBodyId m_bodyId;

    explicit hknpUnaryAction(hknpBodyId bodyId, uint64_t userData = 0)
        : hknpAction(userData), m_bodyId(bodyId) {}
};


struct hkpVehicleFrictionStatus {
    uint64_t m_data[9];

    hkpVehicleFrictionStatus() {
        m_data[0] = 0;
        m_data[1] = 0;
        m_data[2] = 0;
        m_data[3] = 0;
        m_data[4] = 0;
        m_data[5] = 0;
        m_data[6] = 0;
        m_data[7] = 0;
        m_data[8] = 0;
    }
};

class hknpVehicleData;
class hknpVehicleDriverInput;
class hknpVehicleSteering;
class hknpVehicleEngine;
class hknpVehicleTransmission;
class hknpVehicleBrake;
class hknpVehicleSuspension;
class hknpVehicleAerodynamics;
class hknpVehicleWheelCollide;
class hknpTyremarksInfo;
class hknpVehicleVelocityDamper;
class hknpVehicleDriverInputStatus;
class hknpVehicleInstance : public hknpUnaryAction {
public:
    hknpVehicleInstance(hknpBodyId chassis, hknpWorld* world);

    hknpWorld* m_world;
    hknpVehicleData* m_data;
    hknpVehicleDriverInput* m_driverInput;
    hknpVehicleSteering* m_steering;
    hknpVehicleEngine* m_engine;
    hknpVehicleTransmission* m_transmission;
    hknpVehicleBrake* m_brake;
    hknpVehicleSuspension* m_suspension;
    hknpVehicleAerodynamics* m_aerodynamics;
    hknpVehicleWheelCollide* m_wheelCollide;
    hknpTyremarksInfo* m_tyreMarks;
    hknpVehicleVelocityDamper* m_velocityDamper;
    hkArray<uint8_t> m_wheelsInfo;
    hkpVehicleFrictionStatus m_frictionStatus;
    hknpVehicleDriverInputStatus* m_deviceStatus;
    hkArray<uint8_t> m_isFixed;
    float m_wheelsTimeSinceMaxPedalInput;
    uint8_t m_tryingToReverse;
    float m_torque;
    float m_rpm;
    float m_mainSteeringAngle;
    float m_mainSteeringAngleAssumingNoReduction;
    hkArray<float> m_wheelsSteeringAngle;
    uint8_t m_isReversing;
    char m_currentGear;
    uint8_t m_delayed;
    float m_clutchDelayCountdown;
};

// src: PC_PDB_2019 0x141f97080
hknpVehicleInstance::hknpVehicleInstance(hknpBodyId chassis, hknpWorld* world)
    : hknpUnaryAction(chassis), m_world(world)
{
    m_data = nullptr;
    m_driverInput = nullptr;
    m_steering = nullptr;
    m_engine = nullptr;
    m_transmission = nullptr;
    m_brake = nullptr;
    m_suspension = nullptr;
    m_aerodynamics = nullptr;
    m_wheelCollide = nullptr;
    m_tyreMarks = nullptr;
    m_velocityDamper = nullptr;
    m_deviceStatus = nullptr;
}
}   // namespace ns_hknpVehicleInstance_ctor_hknpBodyId

// @f4 0x141f97580  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:113
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hknpVehicleInstance_init {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

struct hknpMaterialLibrary;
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
  hknpMotion &accessMotion(hknpMotionId id) {
    hknpThreadSafetyCheck::Accessor<1> write(m_threadSafetyCheck);
    hknpMotion &motion = m_motionManager.m_motions[int(id.value())];
    return motion;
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
class hknpAction : public hkReferencedObject {
  hkUlong m_userData;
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
  virtual void init();
};


void hknpVehicleInstance::init() {
    const hknpBody &body = m_world->getBody(m_bodyId);
    hknpMotion &motion = m_world->accessMotion(body.m_motionId);
    if (!m_data->m_alreadyInitialised)
        m_data->init(&m_suspension->m_wheelParams, m_world->getBody(m_bodyId), motion);

    hkVector4f yaw, roll, pitch;
    yaw.setAbs(m_data->m_chassisOrientation.getColumn<0>());
    roll.setAbs(m_data->m_chassisOrientation.getColumn<1>());
    pitch.setAbs(m_data->m_chassisOrientation.getColumn<2>());
    hkSimdFloat32 y, r, p;
    y.setFromFloat(m_data->m_chassisUnitInertiaYaw);
    r.setFromFloat(m_data->m_chassisUnitInertiaRoll);
    p.setFromFloat(m_data->m_chassisUnitInertiaPitch);
    hkVector4f inverse;
    inverse.load<4, HK_IO_BYTE_ALIGNED>(motion.m_inverseInertia);
    hkSimdFloat32 mass;
    mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(inverse.getComponent<3>());
    yaw.mul(y); roll.mul(r); pitch.mul(p);
    yaw.add(roll); yaw.add(pitch); yaw.mul(mass);
    motion.m_inverseInertia[0].set<false>(1.0f / yaw(0));
    motion.m_inverseInertia[1].set<false>(1.0f / yaw(1));
    motion.m_inverseInertia[2].set<false>(1.0f / yaw(2));
    inverse.load<4, HK_IO_BYTE_ALIGNED>(motion.m_inverseInertia);
    mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(inverse.getComponent<3>());
    motion.m_inverseInertia[3].set<false>(1.0f / mass.getReal());
    m_wheelsInfo.setSize(m_data->m_numWheels);
    for (int i = 0; i < m_wheelsInfo.getSize(); ++i) m_wheelsInfo[i].init();
    m_isFixed.setSize(m_data->m_numWheels);
    for (int i = 0; i < m_isFixed.getSize(); ++i) m_isFixed[i] = false;
    m_wheelsTimeSinceMaxPedalInput = 0.f;
    m_mainSteeringAngle = m_mainSteeringAngleAssumingNoReduction = 0.f;
    m_wheelsSteeringAngle.setSize(m_data->m_numWheels);
    for (int i = 0; i < m_wheelsSteeringAngle.getSize(); ++i) m_wheelsSteeringAngle[i] = 0.f;
    m_torque = m_rpm = 0.f;
    m_isReversing = false;
    m_currentGear = 0;
    m_delayed = false;
    m_clutchDelayCountdown = 0.f;
    m_wheelCollide->init(this);
    m_wheelCollide->m_alreadyUsed = true;
}
}   // namespace ns_hknpVehicleInstance_init
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f97b70  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:1112
namespace ns_hknpVehicleInstance_onActionAdded {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hknpVehicleWheelCollide
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void init();
    virtual void collideWheels();
    virtual void updateBeforeCollisionDetection();
    virtual void addToWorld(uint64_t value);
};

struct hknpVehicleInstance
{
    uint8_t unknown000[0x68];
    hknpVehicleWheelCollide* m_wheelCollide;
};

struct hknpActionManager
{
    uint8_t unknown000[0x10];
    uint64_t m_world;
};

void hknpVehicleInstance_onActionAdded(hknpVehicleInstance* object, hknpActionManager* manager)
{
    hknpVehicleWheelCollide* collide = object->m_wheelCollide;
    uint64_t value = manager->m_world;
    collide->addToWorld(value);
}
}   // namespace ns_hknpVehicleInstance_onActionAdded

// @f4 0x141f97b90  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:1117
namespace ns_hknpVehicleInstance_onActionRemoved {
struct hknpVehicleInstance;
struct hknpVehicleWheelCollide;

struct hknpVehicleInstance
{
    uint8_t pad0[0x68];
    hknpVehicleWheelCollide* m_wheelCollide; // +0x68
};

struct hknpVehicleWheelCollide
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void init();
    virtual void collideWheels();
    virtual void updateBeforeCollisionDetection();
    virtual void addToWorld();
    virtual void removeFromWorld();
};


void hknpVehicleInstance_onActionRemoved(hknpVehicleInstance* apArg1)
{
    apArg1->m_wheelCollide->removeFromWorld();
}
}   // namespace ns_hknpVehicleInstance_onActionRemoved

// @f4 0x141f97bb0  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:194
namespace ns_hknpVehicleInstance_updateBeforeCollisionDetection {
// src: Havok 2014.1.0 SDK, hkMonitorStream.h (timer command and stream accessors)

class hkMonitorStream
{
public:
	struct TimerCommand
	{
		const char* m_commandAndMonitor;
		unsigned int m_time0;
		unsigned int m_time1;
		__forceinline void setTime();
	};

	static hkMonitorStream& getInstance()
	{
		extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
		return *hkMonitorStream__m_instance.getData();
	}

	__forceinline char* getEnd() { return m_end; }
	__forceinline char* getCapacityMinus16() { return m_capacityMinus16; }
	__forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	__forceinline void setEnd(char* ptr) { m_end = ptr; }

	char* m_start;
	char* m_end;
	char* m_capacity;
	char* m_capacityMinus16;
	unsigned char m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK (the timer command's setTime)
__forceinline void hkMonitorStream::TimerCommand::setTime()
{
	m_time0 = (unsigned int)__rdtsc();
}

// src: PDB 1.10.155 (the discriminant type name of the body id handle)
struct hknpBodyIdBaseDiscriminant {};


// src: PDB 1.10.155 (the state, the enabled flag, the two access methods and the size, 0x38)
class hknpThreadSafetyCheck
{
public:
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	void acquireReadAccess();
	void releaseReadAccess();
	// src: Havok 2014.1.0 SDK (the scoped accessor and its reference member; access 0 is the read access)
	template <int ACCESS>
	struct Accessor
	{
		Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
		~Accessor() { m_owner.releaseReadAccess(); }
		hknpThreadSafetyCheck& m_owner;
	};
	State m_state;
	unsigned char unknown004[4];
	unsigned char unknown008[0x28];
	hkBool m_enabled;
	unsigned char unknown031[7];
};


// src: PDB 1.10.155 (the body array and the getter, the size, 0xc8)
class hknpBodyManager
{
public:
	unsigned char unknown000[0x10];
	hkArrayBase<hknpBody> m_bodies;
	unsigned char unknown020[0xc8 - 0x20];

	const hknpBody& getBody(hknpBodyId bodyId) const
	{
		return m_bodies[(int)bodyId.valueUnchecked()];
	}
};

// src: PDB 1.10.155 (the body manager at 0x10, the thread-safety check at 0x690, getBody)
class hknpWorld
{
public:
	unsigned char unknown000[0x10];
	hknpBodyManager m_bodyManager;
	unsigned char unknown0d8[0x690 - 0xd8];
	mutable hknpThreadSafetyCheck m_threadSafetyCheck;

	const hknpBody& getBody(hknpBodyId bodyId) const
	{
		hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
		return m_bodyManager.getBody(bodyId);
	}
};

// src: PDB 1.10.155 (the wheel count, the wheel parameter array and the wheel parameter struct)
class hknpVehicleData
{
public:
	struct WheelComponentParams
	{
		float m_radius;
		unsigned char unknown004[0x24];
	};
	unsigned char unknown000[0x20];
	signed char m_numWheels;
	unsigned char unknown021[0x90 - 0x21];
	hkArrayBase<WheelComponentParams> m_wheelParams;
	unsigned char unknown0a0[0x1b0 - 0xa0];
};

// src: PDB 1.10.155 (the wheel parameter array and the wheel parameter struct)
class hknpVehicleSuspension
{
public:
	struct SuspensionWheelParameters
	{
		hkVector4f m_hardpointChassisSpace;
		hkVector4f m_directionChassisSpace;
		float m_length;
		unsigned char unknown024[12];
	};
	unsigned char unknown000[0x10];
	hkArrayBase<SuspensionWheelParameters> m_wheelParams;
};

// src: PDB 1.10.155 (the base, the members, the virtual slots up to updateBeforeCollisionDetection)
class hknpVehicleWheelCollide : public hkReferencedObject
{
public:
	struct CollisionDetectionWheelOutput;
	virtual void init(const class hknpVehicleInstance*);
	virtual void collideWheels(float, const class hknpVehicleInstance*, CollisionDetectionWheelOutput*, hknpWorld*);
	virtual void updateBeforeCollisionDetection(const class hknpVehicleInstance*) = 0;
	unsigned char m_alreadyUsed;
	unsigned char m_type;
	unsigned char unknown012[2];
	unsigned int m_wheelCollisionFilterInfo;
};

class hknpVehicleDriverInput;
class hknpVehicleSteering;
class hknpVehicleEngine;
class hknpVehicleTransmission;
class hknpVehicleBrake;
class hknpVehicleAerodynamics;
class hknpTyremarksInfo;
class hknpVehicleVelocityDamper;

// src: PDB 1.10.155 (the body id at 0x18 and the size, 0x20)
class hknpUnaryAction
{
	unsigned char unknown000[0x18];
public:
	hknpBodyId m_bodyId;
	unsigned char unknown01c[4];
};

// src: PDB 1.10.155 (the base, the members up to the wheel info array, the nested wheel info and the size, 0x120)
class hknpVehicleInstance : public hknpUnaryAction
{
public:
	struct WheelInfo
	{
		unsigned char unknown000[0x30];
		hkVector4f m_hardPointWs;
		hkVector4f m_rayEndPointWs;
		unsigned char unknown050[16];
		hkVector4f m_suspensionDirectionWs;
		unsigned char unknown070[0xc0 - 0x70];
	};

	hknpWorld* const m_world;
	hknpVehicleData* m_data;
	hknpVehicleDriverInput* m_driverInput;
	hknpVehicleSteering* m_steering;
	hknpVehicleEngine* m_engine;
	hknpVehicleTransmission* m_transmission;
	hknpVehicleBrake* m_brake;
	hknpVehicleSuspension* m_suspension;
	hknpVehicleAerodynamics* m_aerodynamics;
	hknpVehicleWheelCollide* m_wheelCollide;
	hknpTyremarksInfo* m_tyreMarks;
	hknpVehicleVelocityDamper* m_velocityDamper;
	hkArray<WheelInfo, hkContainerHeapAllocator> m_wheelsInfo;
	unsigned char unknown090[0x120 - 0x90];

	void updateBeforeCollisionDetection();
};

// src: PC_PDB_2019 0x141f97bb0
void hknpVehicleInstance::updateBeforeCollisionDetection()
{
	{
		hkMonitorStream& monitorStream = hkMonitorStream::getInstance();
		if (monitorStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* timerCommand = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
			timerCommand->m_commandAndMonitor = "T" "t" "UpdateBeforeCD";
			timerCommand->setTime();
			monitorStream.setEnd((char*)(timerCommand + 1));
		}
	}

	const hkTransformf& car_transform = m_world->getBody(m_bodyId).m_transform;

	hkArray<WheelInfo, hkContainerHeapAllocator>& wheelInfos = m_wheelsInfo;  // Q14: kept for the bytes (the PDB lists no such local); 486 B with it (exact), 487 B with the member array named in the loop instead

	for (int w_it = 0; w_it < m_data->m_numWheels; ++w_it)
	{
		WheelInfo& wheel_info = wheelInfos[w_it];

		wheel_info.m_suspensionDirectionWs.setRotatedDir(car_transform.getRotation(), m_suspension->m_wheelParams[w_it].m_directionChassisSpace);
		wheel_info.m_hardPointWs.setTransformedPos(car_transform, m_suspension->m_wheelParams[w_it].m_hardpointChassisSpace);

		wheel_info.m_rayEndPointWs.setAddMul(wheel_info.m_hardPointWs, wheel_info.m_suspensionDirectionWs, hkSimdFloat32::fromFloat(m_suspension->m_wheelParams[w_it].m_length + m_data->m_wheelParams[w_it].m_radius));
	}

	m_wheelCollide->updateBeforeCollisionDetection(this);

	{
		hkMonitorStream& monitorStream = hkMonitorStream::getInstance();
		if (monitorStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* timerCommand = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
			timerCommand->m_commandAndMonitor = "E" "t";
			timerCommand->setTime();
			monitorStream.setEnd((char*)(timerCommand + 1));
		}
	}
}
}   // namespace ns_hknpVehicleInstance_updateBeforeCollisionDetection

// @f4 0x141f97f70  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:973
namespace ns_hknpVehicleInstance_applyForcesFromStep {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_TtApplyVehicleForces[]; // Timer start: ApplyVehicleForces.
extern const char str_Et[]; // Timer end.

class hkMonitorStream {
public:
    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

    void addTimerCommand(const char* command)
    {
        TimerCommand* timer = reinterpret_cast<TimerCommand*>(m_end);
        if (m_end < m_capacityEnd) {
            timer->m_command = command;
            timer->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(timer + 1);
        }
    }

private:
    struct TimerCommand {
        const char* m_command;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityEnd;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdDiscriminant;


class hknpMotion {
public:
    void setAngularVelocity(const hkVector4f& angularVelocity);

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkUint8 m_inertiaAndMotionState[0x20];
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

class hknpBodyManager {
public:
    hkUint8 m_bodyOwnership[0x10];
    hkArray<hknpBody> m_bodies;
    hkUint8 m_remainingBodyManagementState[0xa8];
};

class hknpMotionManager {
public:
    hkUint8 m_motionOwnership[8];
    hkArray<hknpMotion> m_motions;
    hkUint8 m_remainingMotionManagementState[0x30];
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    class ScopedReadAccess {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

    class ScopedWriteAccess {
    public:
        explicit ScopedWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
        ~ScopedWriteAccess() { m_check.releaseWriteAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

private:
    hkUint8 m_accessState[0x40];
};

class hknpWorld : public hkReferencedObject {
public:
    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    hknpMotion& accessMotion(hknpMotionId motionId)
    {
        const hknpThreadSafetyCheck::ScopedWriteAccess writeAccess(m_threadSafetyCheck);
        return m_motionManager.m_motions[motionId.value()];
    }

private:
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hkUint8 m_simulationState[0x570];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpVehicleInstance : public hkReferencedObject {
public:
    struct StepResults {
        hkVector4f m_chassisLinearVel;
        hkVector4f m_chassisAngularVel;
    };

    void applyForcesFromStep(StepResults& stepResults);

private:
    hkUint8 m_actionState[8];
    hknpBodyId m_chassisBodyId;
    hknpWorld* m_world;
};

// src: PC_PDB_2019 0x141f97f70
void hknpVehicleInstance::applyForcesFromStep(StepResults& vehicleResults)
{
    hkMonitorStream::getInstance().addTimerCommand(str_TtApplyVehicleForces);
    const hknpBody& chassisBody = m_world->getBody(m_chassisBodyId);
    hknpMotion& chassisMotion = m_world->accessMotion(chassisBody.m_motionId);
    chassisMotion.setAngularVelocity(vehicleResults.m_chassisAngularVel);
    chassisMotion.m_linearVelocity = vehicleResults.m_chassisLinearVel;
    hkMonitorStream::getInstance().addTimerCommand(str_Et);
}
}   // namespace ns_hknpVehicleInstance_applyForcesFromStep

// @f4 0x141f98090  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:1061
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpVehicleInstance_calcCurrentPositionAndRotation {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

struct hknpVehicleData : hkReferencedObject {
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
  hkArray<signed char> m_numWheelsPerAxle;
};
struct hkContactPoint {
  hkVector4f m_position, m_separatingNormal;
};
class hknpWorld;
struct hknpVehicleSuspension : hkReferencedObject {
  struct SuspensionWheelParameters {
    hkVector4f m_hardpointChassisSpace, m_directionChassisSpace;
    float m_length;
  };
  hkArray<SuspensionWheelParameters> m_wheelParams;
};
class hknpAction : public hkReferencedObject {
  hkUlong m_userData;
};
class hknpUnaryAction : public hknpAction {
public:
  unsigned m_bodyId;
};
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

  hknpWorld *m_world;
  hknpVehicleData *m_data;
  void *m_driverInput, *m_steering, *m_engine, *m_transmission, *m_brake;
  hknpVehicleSuspension *m_suspension;
  void *m_aerodynamics, *m_wheelCollide, *m_tyreMarks, *m_velocityDamper;
  hkArray<WheelInfo> m_wheelsInfo;
  virtual void calcCurrentPositionAndRotation(const hkTransformf &, const hknpVehicleSuspension *, int,
                                              hkVector4f &, hkQuaternionf &);
};

// src: PC_PDB_2019 0x141f98090
void hknpVehicleInstance::calcCurrentPositionAndRotation(const hkTransformf &chassisTransform,
                                                         const hknpVehicleSuspension *suspension,
                                                         int wheelNo, hkVector4f &posOut,
                                                         hkQuaternionf &rotOut) {
  const WheelInfo &wheel = m_wheelsInfo[wheelNo];
  hkRotationf forward_rotation_cs;
  forward_rotation_cs.setCols(m_data->m_chassisOrientation.getColumn<1>(),
                              m_data->m_chassisOrientation.getColumn<0>(),
                              m_data->m_chassisOrientation.getColumn<2>());
  hkQuaternionf forward_orientation_cs;
  forward_orientation_cs.set(forward_rotation_cs);
  float angle = wheel.m_spinAngle;
  hkVector4f adjusted_spin_axis_chassis_space;
  adjusted_spin_axis_chassis_space.setRotatedInverseDir(forward_orientation_cs,
                                                        wheel.m_spinAxisChassisSpace);
  hkQuaternionf spin_rotation;
  spin_rotation.setAxisAngle(adjusted_spin_axis_chassis_space, -angle);
  hkQuaternionf chassis_orientation;
  chassis_orientation.set(chassisTransform.getRotation());
  hkQuaternionf steered;
  steered.setMul(chassis_orientation, wheel.m_steeringOrientationChassisSpace);
  steered.mul(forward_orientation_cs);
  rotOut.setMul(steered, spin_rotation);
  const float suspLen = hkMath::max2(0.0f, wheel.m_currentSuspensionLength);
  posOut._setTransformedPos(chassisTransform,
                            suspension->m_wheelParams[wheelNo].m_hardpointChassisSpace);
  posOut.addMul(hkSimdFloat32::fromFloat(suspLen), wheel.m_suspensionDirectionWs);
}
}   // namespace ns_hknpVehicleInstance_calcCurrentPositionAndRotation
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f98340  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:1093
namespace ns_hknpVehicleInstance_calcRPM {
struct hknpVehicleInstance;

struct hknpVehicleInstance
{
    uint8_t pad0[0xfc];
    float m_rpm; // +0xfc
};


float hknpVehicleInstance_calcRPM(const hknpVehicleInstance* apArg1)
{
    return apArg1->m_rpm;
}
}   // namespace ns_hknpVehicleInstance_calcRPM

// @f4 0x141f98350  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:1098
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpVehicleInstance_calcKMPH {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatHalf
class WorldReadAccess { hknpThreadSafetyCheck* check; public: WorldReadAccess(hknpThreadSafetyCheck& value):check(&value){check->acquireReadAccess();} ~WorldReadAccess(){check->releaseReadAccess();} };
struct hknpBodyId { int value; };
struct hknpMotionId { int value; };
class hknpBody { public: unsigned char unknown00[104]; hknpMotionId m_motionId; unsigned char unknown6c[36]; };
struct hknpBodyManager { unsigned char unknown00[16]; hkArray<hknpBody> m_bodies; };
struct hknpMotionManager { unsigned char unknown00[8]; hkArray<hknpMotion> m_motions; };
class hknpWorld {
    unsigned char unknown00[16]; hknpBodyManager m_bodyManager;
    unsigned char unknown30[168]; hknpMotionManager m_motionManager;
    unsigned char unknownf0[1440]; mutable hknpThreadSafetyCheck m_threadSafetyCheck;
public:
    const hknpBody& getBody(hknpBodyId id) const { WorldReadAccess guard(m_threadSafetyCheck); return m_bodyManager.m_bodies[id.value]; }
    const hknpMotion& getMotion(hknpMotionId id) const { WorldReadAccess guard(m_threadSafetyCheck); return m_motionManager.m_motions[id.value]; }
};
class hknpAction : public hkReferencedObject { void* unknown10; };
class hknpUnaryAction : public hknpAction { public: hknpBodyId m_bodyId; };
class hknpVehicleInstance : public hknpUnaryAction { public: hknpWorld* m_world; virtual float calcKMPH() const; };
extern const float real_3a83126f,real_45610000;
// src: PC_PDB_2019 0x141f98350
float hknpVehicleInstance::calcKMPH() const {
    const hknpBody& body=m_world->getBody(m_bodyId);
    const hknpMotion& motion=m_world->getMotion(body.m_motionId);
    return motion.m_linearVelocity.length<3>().getReal()*real_3a83126f*real_45610000;
}
}   // namespace ns_hknpVehicleInstance_calcKMPH
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f98440  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:1105
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpVehicleInstance_calcMPH {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatHalf
class WorldReadAccess { hknpThreadSafetyCheck* check; public: WorldReadAccess(hknpThreadSafetyCheck& value):check(&value){check->acquireReadAccess();} ~WorldReadAccess(){check->releaseReadAccess();} };
struct hknpBodyId { int value; };
struct hknpMotionId { int value; };
class hknpBody { public: unsigned char unknown00[104]; hknpMotionId m_motionId; unsigned char unknown6c[36]; };
struct hknpBodyManager { unsigned char unknown00[16]; hkArray<hknpBody> m_bodies; };
struct hknpMotionManager { unsigned char unknown00[8]; hkArray<hknpMotion> m_motions; };
class hknpWorld {
    unsigned char unknown00[16]; hknpBodyManager m_bodyManager;
    unsigned char unknown30[168]; hknpMotionManager m_motionManager;
    unsigned char unknownf0[1440]; mutable hknpThreadSafetyCheck m_threadSafetyCheck;
public:
    const hknpBody& getBody(hknpBodyId id) const { WorldReadAccess guard(m_threadSafetyCheck); return m_bodyManager.m_bodies[id.value]; }
    const hknpMotion& getMotion(hknpMotionId id) const { WorldReadAccess guard(m_threadSafetyCheck); return m_motionManager.m_motions[id.value]; }
};
class hknpAction : public hkReferencedObject { void* unknown10; };
class hknpUnaryAction : public hknpAction { public: hknpBodyId m_bodyId; };
class hknpVehicleInstance : public hknpUnaryAction { public: hknpWorld* m_world; virtual float calcMPH() const; };
extern const float real_3a22e4a7,real_45610000;
// src: PC_PDB_2019 0x141f98440
float hknpVehicleInstance::calcMPH() const {
    const hknpBody& body=m_world->getBody(m_bodyId);
    const hknpMotion& motion=m_world->getMotion(body.m_motionId);
    return motion.m_linearVelocity.length<3>().getReal()*real_3a22e4a7*real_45610000;
}
}   // namespace ns_hknpVehicleInstance_calcMPH
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f98530  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:188
namespace ns_hknpVehicleInstance_handleFixedGroundAccum {
extern const __m128 g_vectorfConstants_29_m128_f32_0;
extern const __m128 g_vectorfConstants_30_m128_f32_0;
extern const __m128 g_vectorfConstants_31_m128_f32_0;



class hkpVelocityAccumulator
{
public:
    void setFixed()
    {
        m_type = 1;
        m_context = 0;
        m_gravityFactor = 0.0f;
        m_invMasses.m_quad = _mm_setzero_ps();
        m_linearVel.m_quad = _mm_setzero_ps();
        m_angularVel.m_quad = _mm_setzero_ps();
        m_scratch3.m_quad = _mm_setzero_ps();
        m_scratch0.m_quad = g_vectorfConstants_29_m128_f32_0;
        m_scratch1.m_quad = g_vectorfConstants_30_m128_f32_0;
        m_scratch2.m_quad = g_vectorfConstants_31_m128_f32_0;
    }

    uint8_t m_type;                 // 0x00
    uint8_t m_context;              // 0x01
    char pad02[2];
    uint32_t m_deactivationClass;   // 0x04
    float m_gravityFactor;          // 0x08
    char pad0c[4];
    hkVector4f m_linearVel;         // 0x10
    hkVector4f m_angularVel;        // 0x20
    hkVector4f m_invMasses;         // 0x30
    hkVector4f m_scratch0;          // 0x40
    hkVector4f m_scratch1;          // 0x50
    hkVector4f m_scratch2;          // 0x60
    hkVector4f m_scratch3;          // 0x70
};

class hknpUnaryAction
{
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getBodies();
    virtual void removeBody();
    virtual void applyAction();
    virtual void onActionAdded();
    virtual void onActionRemoved();
    virtual void onWorldShifted();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void handleFixedGroundAccum(hknpBodyId ground, hkpVelocityAccumulator& accum);
};

class hknpVehicleInstance : public hknpUnaryAction
{
public:
    virtual void handleFixedGroundAccum(hknpBodyId ground, hkpVelocityAccumulator& accum);
};

// src: PC_PDB_2019 0x141f98530
void hknpVehicleInstance::handleFixedGroundAccum(hknpBodyId ground, hkpVelocityAccumulator& accum)
{
    accum.setFixed();
}
}   // namespace ns_hknpVehicleInstance_handleFixedGroundAccum

// @f4 0x141f98860  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:924
namespace ns_hknpVehicleInstance_simulateVehicle {

struct hknpVehicleInstance;
struct hknpVehicleAerodynamics
{
    struct AerodynamicsDragOutput;
};

struct hknpBodyId
{
    uint32_t value;
};

struct __declspec(align(16)) hkpVelocityAccumulator
{
    uint8_t data[0x80];
};

struct __declspec(align(16)) hkpVehicleFrictionSolverAxleParams
{
    hkVector4f vectors[3];
    uint64_t m_groundObject;
    uint64_t m_groundObjectAtLastIntegration;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint8_t m_wheelFixed;
    uint8_t padding[7];
};

struct __declspec(align(16)) hkpVehicleFrictionSolverParams
{
    hkpVehicleFrictionSolverAxleParams axles[2];
    uint64_t fieldC0[2];
    hkpVelocityAccumulator chassisAccum;
    uint64_t field150[16];
};

struct hknpWorld
{
    uint8_t padding0[0x20];
    uint8_t* m_bodyManager_m_bodies_m_data;
    uint8_t padding28[0xe0 - 0x28];
    uint8_t* m_motionManager_m_motions_m_data;
};

class hknpVehicleVelocityDamper;
struct hknpVehicleInstance
{
    struct StepResults;

    uint8_t padding0[0x18];
    int32_t m_bodyId;
    hknpWorld* m_world;
    uint8_t padding28[0x78 - 0x28];
    const hknpVehicleVelocityDamper* m_velocityDamper;

    void simulateVehicle(
        float deltaTime,
        const hknpVehicleAerodynamics::AerodynamicsDragOutput& aerodynamicsDragInfo,
        const hkArray<float, hkContainerHeapAllocator>& suspensionForceAtWheel,
        const hkArray<float, hkContainerHeapAllocator>& totalLinearForceAtWheel,
        StepResults& vehicleResults);
};

struct hknpVehicleInstance::StepResults
{
    uint8_t data[0x380];
};

extern int hkMonitorStream_m_instance;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern "C" void* hknpThreadSafetyCheck_acquireReadAccess(void*);
extern "C" void hknpThreadSafetyCheck_releaseReadAccess(void*);
extern "C" void hknpVehicleInstance_prepareAxleParams(
    const hknpVehicleInstance*, float,
    const hkArray<float, hkContainerHeapAllocator>&,
    const hkArray<float, hkContainerHeapAllocator>&,
    hknpBodyId*, hkpVehicleFrictionSolverParams&,
    hkpVelocityAccumulator*, hkpVelocityAccumulator*);
extern "C" void hknpVehicleInstance_prepareChassisParams(const hknpVehicleInstance*, hkpVehicleFrictionSolverParams&);
extern "C" void hknpVehicleInstance_applyAerodynamicDrag(
    const hknpVehicleInstance*, float,
    const hknpVehicleAerodynamics::AerodynamicsDragOutput&,
    hkpVehicleFrictionSolverParams&);
extern "C" void hknpVehicleInstance_applyVelocityDamping(
    const hknpVehicleInstance*, float, hkpVehicleFrictionSolverParams&,
    const void*);
extern "C" void hknpVehicleInstance_applySuspensionForces(
    const hknpVehicleInstance*, float,
    const hkArray<float, hkContainerHeapAllocator>&, hknpBodyId*,
    hkpVehicleFrictionSolverParams&, hkVector4f*);
extern "C" void hknpVehicleInstance_applyDampingToAxleAccumulators(
    const hknpVehicleInstance*, float, hknpBodyId*,
    hkpVehicleFrictionSolverParams&, hkVector4f*, hkVector4f*);
extern "C" void hknpVehicleInstance_applyDampingToChassisAccumulator(
    const hknpVehicleInstance*, float, hkpVelocityAccumulator&,
    const hknpMotion&);
extern "C" void hknpVehicleInstance_getExtraTorqueFactor(const hknpVehicleInstance*, float, hkpVelocityAccumulator&);
extern "C" void hknpVehicleInstance_applyFrictionSolver(const hknpVehicleInstance*, float, hkpVehicleFrictionSolverParams&);
extern "C" void hknpVehicleInstance_calcChassisVelocities(
    const hknpVehicleInstance*, hkpVelocityAccumulator&,
    hknpVehicleInstance::StepResults&);
extern "C" void hknpVehicleInstance_calcGroundBodyVelocities(
    const hknpVehicleInstance*, float,
    const hkpVehicleFrictionSolverAxleParams*, hknpBodyId*,
    hknpVehicleInstance::StepResults&, hkVector4f*, hkVector4f*);
extern "C" void hknpVehicleInstance_applyResultsToWheelInfo(
    const hknpVehicleInstance*, float, hknpBodyId*,
    const hkpVehicleFrictionSolverParams&);

void hknpVehicleInstance::simulateVehicle(
    float deltaTime,
    const hknpVehicleAerodynamics::AerodynamicsDragOutput& aerodynamicsDragInfo,
    const hkArray<float, hkContainerHeapAllocator>& suspensionForceAtWheel,
    const hkArray<float, hkContainerHeapAllocator>& totalLinearForceAtWheel,
    StepResults& vehicleResults)
{
    hknpWorld* world;
    void* monitor = TlsGetValue(static_cast<unsigned long>(hkMonitorStream_m_instance));
    uint8_t* position = *(uint8_t**)((uint8_t*)monitor + 8);
    if (position < *(uint8_t**)((uint8_t*)monitor + 0x18))
    {
        *(const char**)position = "TtSimulateVehicle";
        uint64_t timestamp = __rdtsc();
        *(uint32_t*)(position + 8) = (uint32_t)timestamp;
        *(uint8_t**)((uint8_t*)monitor + 8) = position + 0x10;
    }

    hkVector4f groundOriginalLinearVel[2];
    hkVector4f groundOriginalAngularVel[2];
    hkpVehicleFrictionSolverParams frictionParams;
    hkpVelocityAccumulator groundAccum[2];
    hkpVelocityAccumulator groundAccumAtIntegration[2];

    __m128 zeroVector = _mm_setzero_ps();
    uint64_t zeroValue = 0;
    hkpVehicleFrictionSolverAxleParams* axle = frictionParams.axles;
    for (int64_t axleIndex = 0; axleIndex < 2; ++axleIndex, ++axle)
    {
        _mm_store_ps((float*)&axle->vectors[0], zeroVector);
        _mm_store_ps((float*)&axle->vectors[1], zeroVector);
        _mm_store_ps((float*)&axle->vectors[2], zeroVector);
        axle->field40 = zeroValue;
        axle->field48 = zeroValue;
        axle->field50 = zeroValue;
        axle->m_wheelFixed = 0;
        axle->m_groundObject = zeroValue;
        axle->m_groundObjectAtLastIntegration = zeroValue;
    }

    hknpBodyId groundBody[2];
    groundBody[0].value = 0x7fffffff;
    groundBody[1].value = 0x7fffffff;

    hknpVehicleInstance_prepareAxleParams(
        this, deltaTime, suspensionForceAtWheel, totalLinearForceAtWheel,
        groundBody, frictionParams, groundAccum, groundAccumAtIntegration);
    hknpVehicleInstance_prepareChassisParams(this, frictionParams);
    hknpVehicleInstance_applyAerodynamicDrag(this, deltaTime, aerodynamicsDragInfo, frictionParams);
    hknpVehicleInstance_applyVelocityDamping(this, deltaTime, frictionParams, m_velocityDamper);
    hknpVehicleInstance_applySuspensionForces(
        this, deltaTime, suspensionForceAtWheel, groundBody, frictionParams,
        (hkVector4f*)((uint8_t*)&vehicleResults + 0x70));
    hknpVehicleInstance_applyDampingToAxleAccumulators(
        this, deltaTime, groundBody, frictionParams,
        groundOriginalLinearVel, groundOriginalAngularVel);

    struct PtrHolder
    {
        uint8_t* value;
    };
    PtrHolder groundHolder;
    int64_t bodyIndex;
    world = m_world;
    bodyIndex = (int64_t)m_bodyId;
    hknpThreadSafetyCheck_acquireReadAccess((uint8_t*)m_world + 0x690);
    groundHolder.value = world->m_bodyManager_m_bodies_m_data + bodyIndex * 144;
    hknpThreadSafetyCheck_releaseReadAccess((uint8_t*)world + 0x690);

    world = m_world;
    groundHolder.value = (uint8_t*)(int64_t)*(const int32_t*)(groundHolder.value + 0x68);
    hknpThreadSafetyCheck_acquireReadAccess((uint8_t*)world + 0x690);
    groundHolder.value = world->m_motionManager_m_motions_m_data + (int64_t)groundHolder.value * 128;
    hknpThreadSafetyCheck_releaseReadAccess((uint8_t*)world + 0x690);

    hknpVehicleInstance_applyDampingToChassisAccumulator(this, deltaTime, frictionParams.chassisAccum, *(const hknpMotion*)groundHolder.value);
    hknpVehicleInstance_getExtraTorqueFactor(this, deltaTime, frictionParams.chassisAccum);
    hknpVehicleInstance_applyFrictionSolver(this, deltaTime, frictionParams);
    hknpVehicleInstance_calcChassisVelocities(this, frictionParams.chassisAccum, vehicleResults);
    hknpVehicleInstance_calcGroundBodyVelocities(
        this, deltaTime, frictionParams.axles, groundBody, vehicleResults,
        groundOriginalLinearVel, groundOriginalAngularVel);
    hknpVehicleInstance_applyResultsToWheelInfo(this, deltaTime, groundBody, frictionParams);

    monitor = TlsGetValue(static_cast<unsigned long>(hkMonitorStream_m_instance));
    position = *(uint8_t**)((uint8_t*)monitor + 8);
    if (position < *(uint8_t**)((uint8_t*)monitor + 0x18))
    {
        *(const char**)position = "Et";
        uint64_t timestamp = __rdtsc();
        *(uint32_t*)(position + 8) = (uint32_t)timestamp;
        *(uint8_t**)((uint8_t*)monitor + 8) = position + 0x10;
    }
}
}   // namespace ns_hknpVehicleInstance_simulateVehicle

// @f4 0x141f98b30  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:223
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpVehicleInstance_updateWheels {
#define HK_DISABLE_MATH_CONSTRUCTORS
// src: constants used when refining the quaternion normalization estimate
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree

// src: reasoned layout from the body stride and rotation access
struct hknpBodyId
{
    hkInt32 m_value;
};



class hknpWorld;
class hknpMotionManager;

// src: body manager lookup and array offsets
class hknpBodyManager
{
public:
    const hknpBody& getBody(hknpBodyId id) const
    {
        return m_bodies[id.m_value];
    }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hknpBody* m_bodies;
    int m_bodyCount;
    int m_bodyCapacity;
};

class hknpWorld : public hkReferencedObject
{
public:
    const hknpBody& getBodyUnchecked(hknpBodyId id) const
    {
        return m_bodyManager.getBody(id);
    }

    // src: reasoned scope for the body lookup's read access
    class ScopedReadAccess
    {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
        {
            m_check.acquireReadAccess();
        }

        ~ScopedReadAccess()
        {
            m_check.releaseReadAccess();
        }

    private:
        hknpThreadSafetyCheck& m_check;
    };

    const hknpBody& getBody(hknpBodyId id) const
    {
        ScopedReadAccess access(m_threadSafetyCheck);
        return getBodyUnchecked(id);
    }

    const hkTransformf& getBodyTransform(hknpBodyId id) const
    {
        return getBody(id).m_transform;
    }

    hknpBodyManager m_bodyManager;
    std::aligned_storage<0x660, 8>::type m_simulationState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: reasoned action inheritance and body identifier layout
class hknpAction : public hkReferencedObject
{
protected:
    hkUlong m_userData;
};

class hknpUnaryAction : public hknpAction
{
protected:
    hknpBodyId m_bodyId;
};

// src: reasoned layouts from the wheel and chassis accesses
class hknpVehicleData : public hkReferencedObject
{
public:
    hkVector4f m_gravity;
    signed char m_numWheels;
    hkMatrix3f m_chassisOrientation;
};

class hknpVehicleSuspension : public hkReferencedObject
{
public:
    struct SuspensionWheelParameters
    {
        hkReal m_length;
        hkVector4f m_directionCs;
        hkVector4f m_hardpointCs;
    };

    hkArray<SuspensionWheelParameters> m_wheelParams;
};

class hkContactPoint
{
public:
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};

// src: PC_PDB_2019
class hknpVehicleWheelCollide
{
public:
    struct CollisionDetectionWheelOutput
    {
        hkContactPoint m_contactPoint;
        hkReal m_contactFriction;
        hknpBodyId m_contactBodyId;
        hkUint32 m_contactShapeKey;
        hkReal m_currentSuspensionLength;
        hkReal m_suspensionClosingSpeed;
        hkReal m_suspensionScalingFactor;
    };
};

class hknpVehicleDriverInput;
class hknpVehicleSteering;
class hknpVehicleEngine;
class hknpVehicleTransmission;
class hknpVehicleBrake;
class hknpVehicleAerodynamics;
class hknpTyremarksInfo;
class hknpVehicleVelocityDamper;
class hknpVehicleDriverInputStatus;

class hknpVehicleInstance : public hknpUnaryAction
{
public:
    // src: reasoned layout from contact and rotation accesses
    struct WheelInfo
    {
        hkContactPoint m_contactPoint;
        hkReal m_contactFriction;
        hknpBodyId m_contactBodyId;
        hkUint32 m_contactShapeKey;
        hkVector4f m_hardPointWs;
        hkVector4f m_rayEndPointWs;
        hkReal m_currentSuspensionLength;
        hkVector4f m_suspensionDirectionWs;
        hkVector4f m_spinAxisCs;
        hkVector4f m_spinAxisWs;
        hkQuaternionf m_steeringOrientationCs;
        hkReal m_spinVelocity;
        hkReal m_noSlipIdealSpinVelocity;
        hkReal m_spinAngle;
        hkReal m_skidEnergyDensity;
        hkReal m_sideForce;
        hkReal m_forwardSlipVelocity;
        hkReal m_sideSlipVelocity;
    };

    // src: PC_PDB_2019 0x141f95060
    const hkTransformf& getChassisTransform() const
    {
        return m_world->getBodyTransform(m_bodyId);
    }

protected:
    void updateWheels(float deltaTime, const hknpVehicleWheelCollide::CollisionDetectionWheelOutput* cdInfo);

    // src: PC_PDB_2019
    hknpWorld* m_world;
    hknpVehicleData* m_data;
    hknpVehicleDriverInput* m_driverInput;
    hknpVehicleSteering* m_steering;
    hknpVehicleEngine* m_engine;
    hknpVehicleTransmission* m_transmission;
    hknpVehicleBrake* m_brake;
    hknpVehicleSuspension* m_suspension;
    hknpVehicleAerodynamics* m_aerodynamics;
    hknpVehicleWheelCollide* m_wheelCollide;
    hknpTyremarksInfo* m_tyreMarks;
    hknpVehicleVelocityDamper* m_velocityDamper;
    hkArray<WheelInfo> m_wheelsInfo;
    std::aligned_storage<72, 8>::type m_frictionStatus;
    hknpVehicleDriverInputStatus* m_deviceStatus;
    hkArray<hkBool> m_isFixed;
    hkReal m_wheelsTimeSinceMaxPedalInput;
    hkBool m_tryingToReverse;
    hkReal m_torque;
    hkReal m_rpm;
    hkReal m_mainSteeringAngle;
    hkReal m_mainSteeringAngleAssumingNoReduction;
    hkArray<hkReal> m_wheelsSteeringAngle;
    hkBool m_isReversing;
    char m_currentGear;
    hkBool m_delayed;
    hkReal m_clutchDelayCountdown;
};

static_assert(sizeof(hknpVehicleInstance) == 0x120, "Vehicle instance size");
static_assert(sizeof(hknpBody) == 0x90, "Body stride");
static_assert(sizeof(hknpVehicleInstance::WheelInfo) == 0xc0, "Wheel stride");
static_assert(sizeof(hknpVehicleWheelCollide::CollisionDetectionWheelOutput) == 0x40, "Collision output stride");

// src: PC_PDB_2019 0x141f98b30
void hknpVehicleInstance::updateWheels(float deltaTime, const hknpVehicleWheelCollide::CollisionDetectionWheelOutput* cdInfo)
{
    const hkRotationf& chassisRotation = getChassisTransform().getRotation();
    int wheelIndex = 0;
    int numWheels = m_data->m_numWheels;
    while (wheelIndex < numWheels)
    {
        WheelInfo& wheel = m_wheelsInfo[wheelIndex];
        m_wheelsInfo[wheelIndex].m_currentSuspensionLength = cdInfo[wheelIndex].m_currentSuspensionLength;
        m_wheelsInfo[wheelIndex].m_contactPoint = cdInfo[wheelIndex].m_contactPoint;
        m_wheelsInfo[wheelIndex].m_contactFriction = cdInfo[wheelIndex].m_contactFriction;
        m_wheelsInfo[wheelIndex].m_contactBodyId = cdInfo[wheelIndex].m_contactBodyId;
        m_wheelsInfo[wheelIndex].m_contactShapeKey = cdInfo[wheelIndex].m_contactShapeKey;

        hkVector4f spin_axis_cs;
        hkQuaternionf steering_rotation;
        const hkReal halfAngle = m_wheelsSteeringAngle[wheelIndex] * 0.5f;
        steering_rotation.m_vec.setMul(hkSimdFloat32::fromFloat(halfAngle), m_suspension->m_wheelParams[wheelIndex].m_directionCs);
        steering_rotation.setReal(1.0f);
        steering_rotation.normalize<HK_ACC_MID, HK_SQRT_SET_ZERO>();
        wheel.m_steeringOrientationCs = steering_rotation;
        wheel.m_spinAxisCs = m_data->m_chassisOrientation.getColumn<2>();
        spin_axis_cs.setRotatedDir(wheel.m_steeringOrientationCs, wheel.m_spinAxisCs);
        wheel.m_spinAxisWs.setRotatedDir(chassisRotation, spin_axis_cs);
        numWheels = m_data->m_numWheels;
        ++wheelIndex;
    }
}
}   // namespace ns_hknpVehicleInstance_updateWheels
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f98d40  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:269
typedef void (*Callback5V)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpVehicleInstance_updateDriverInput(int64_t self,uint64_t deltaTime,int64_t filteredDriverInputInfo)
{
  *(uint8_t *)(filteredDriverInputInfo + 0xd) = *(uint8_t *)&((fields::hknpVehicleInstance *)self)->m_tryingToReverse_m_bool;
  ((Callback5V)(*(uint64_t *)(**(int64_t * *)&((fields::hknpVehicleInstance *)self)->m_driverInput + 0x20)))((uint64_t)(*(int64_t * *)&((fields::hknpVehicleInstance *)self)->m_driverInput), (uint64_t)(deltaTime), (uint64_t)(self), (uint64_t)(*(uint64_t *)&((fields::hknpVehicleInstance *)self)->m_deviceStatus), (uint64_t)(filteredDriverInputInfo))
  ;
  *(uint8_t *)&((fields::hknpVehicleInstance *)self)->m_tryingToReverse_m_bool = *(uint8_t *)(filteredDriverInputInfo + 0xd);
  return;
}

// @f4 0x141f98f20  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:302
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void hknpVehicleInstance_updateTransmission(int64_t self,uint64_t deltaTime,int64_t transmissionInfo)
{
  uint8_t value1;

  value1 = *(uint8_t *)(*(int64_t *)&((fields::hknpVehicleInstance *)self)->m_data + 0x20);
  *(uint8_t *)(transmissionInfo + 0x10) = value1;
  *(uint8_t *)(transmissionInfo + 0x11) = *(uint8_t *)&((fields::hknpVehicleInstance *)self)->m_isReversing_m_bool;
  *(uint8_t *)(transmissionInfo + 0x12) = *(uint8_t *)&((fields::hknpVehicleInstance *)self)->m_currentGear;
  *(uint8_t *)(transmissionInfo + 0x13) = *(uint8_t *)&((fields::hknpVehicleInstance *)self)->m_delayed_m_bool;
  *(uint32_t *)(transmissionInfo + 0x14) = *(uint32_t *)&((fields::hknpVehicleInstance *)self)->m_clutchDelayCountdown;
  ((Callback4V)(*(uint64_t *)(**(int64_t * *)&((fields::hknpVehicleInstance *)self)->m_transmission + 0x20)))((uint64_t)(*(int64_t * *)&((fields::hknpVehicleInstance *)self)->m_transmission), (uint64_t)(value1), (uint64_t)(self), (uint64_t)(transmissionInfo));
  *(uint8_t *)&((fields::hknpVehicleInstance *)self)->m_isReversing_m_bool = *(uint8_t *)(transmissionInfo + 0x11);
  *(uint8_t *)&((fields::hknpVehicleInstance *)self)->m_currentGear = *(uint8_t *)(transmissionInfo + 0x12);
  *(uint8_t *)&((fields::hknpVehicleInstance *)self)->m_delayed_m_bool = *(uint8_t *)(transmissionInfo + 0x13);
  *(uint32_t *)&((fields::hknpVehicleInstance *)self)->m_clutchDelayCountdown = *(uint32_t *)(transmissionInfo + 0x14);
  return;
}

// @f4 0x141f98fb0  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:320
namespace ns_hknpVehicleInstance_updateEngine {
// src: PC_PDB_2019 0x141f98fb0

class hknpVehicleInstance;

class hknpVehicleDriverInput {
public:
    struct FilteredDriverInputOutput {
        float m_acceleratorPedalInput;
        float m_brakePedalInput;
        float m_steeringWheelInput;
        char m_handbrakeOn;
        char m_tryingToReverse;
    };
};

class hknpVehicleTransmission {
public:
    struct TransmissionOutput {
        float m_transmissionRPM;
        float m_mainTransmittedTorque;
        float* m_wheelsTransmittedTorque;
        char m_numWheelsTramsmittedTorque;
        char m_isReversing;
        char m_currentGear;
        char m_delayed;
        float m_clutchDelayCountdown;
    };
};

class hknpVehicleEngine {
public:
    struct EngineOutput {
        float m_torque;
        float m_rpm;
    };

    virtual ~hknpVehicleEngine();
    virtual void _slot1();
    virtual void _slot2();
    virtual void _slot3();
    virtual void calcEngineInfo(
        float deltaTime,
        const hknpVehicleInstance* vehicle,
        const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredDriverInputInfo,
        const hknpVehicleTransmission::TransmissionOutput& transmissionInfo,
        EngineOutput& engineOutput);
};

class hknpVehicleInstance {
public:
    char m_pad00[0x40];
    hknpVehicleEngine* m_engine;
    char m_pad48[0xf8 - 0x48];
    float m_torque;
    float m_rpm;
    char m_pad100[288 - 0x100];

protected:
    void updateEngine(
        float deltaTime,
        const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredDriverInputInfo,
        const hknpVehicleTransmission::TransmissionOutput& transmissionInfo);
};

void hknpVehicleInstance::updateEngine(
    float deltaTime,
    const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredDriverInputInfo,
    const hknpVehicleTransmission::TransmissionOutput& transmissionInfo)
{
    hknpVehicleEngine::EngineOutput engineInfo;
    engineInfo.m_rpm = m_rpm;
    engineInfo.m_torque = m_torque;

    m_engine->calcEngineInfo(deltaTime, this, filteredDriverInputInfo, transmissionInfo, engineInfo);

    m_rpm = engineInfo.m_rpm;
    m_torque = engineInfo.m_torque;
}
}   // namespace ns_hknpVehicleInstance_updateEngine

// @f4 0x141f99020  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:334
namespace ns_hknpVehicleInstance_updateBrake {
// src: PC_PDB_2019 0x141f99020
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];



struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};


template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap * 2;
            int newCap = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(*(hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc, this, newCap, sizeof(T));
        }
        m_size = n;
    }
};

class hknpVehicleDriverInput {
public:
    struct FilteredDriverInputOutput {};
};

class hknpVehicleInstance;

class hknpVehicleBrake {
public:
    struct WheelBreakingOutput {
        hkArray<float> m_brakingTorque;
        unsigned char m_f10[0x80];
        hkArray<unsigned char> m_isWheelLocked;
        unsigned char m_fa0[0x20];
        float m_handbrakeTime;
    };

    virtual ~hknpVehicleBrake();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void calcBreakingInfo(float dt, const hknpVehicleInstance* vehicle,
                                  const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredInfo,
                                  WheelBreakingOutput& brakingOutput);
};

class hknpVehicleInstance {
public:
    unsigned char m_f00[0x50];
    hknpVehicleBrake* m_brake;
    unsigned char m_f58[0x88];
    hkArray<unsigned char> m_wheelsTimeSinceMaxPedalInput;
    float m_handbrakeTime;

protected:
    void updateBrake(float dt, const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredInfo,
                     hknpVehicleBrake::WheelBreakingOutput& brakingOutput);
};

void hknpVehicleInstance::updateBrake(float deltaTime, const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredDriverInputInfo,
                                      hknpVehicleBrake::WheelBreakingOutput& wheelBreakingInfo) {
    int n = m_wheelsTimeSinceMaxPedalInput.m_size;
    wheelBreakingInfo.m_isWheelLocked.setSize(n);
    wheelBreakingInfo.m_brakingTorque.setSize(n);
    for (int i = 0; i < n; ++i) {
        wheelBreakingInfo.m_isWheelLocked.m_data[i] = m_wheelsTimeSinceMaxPedalInput.m_data[i];
    }
    wheelBreakingInfo.m_handbrakeTime = m_handbrakeTime;
    m_brake->calcBreakingInfo(deltaTime, this, filteredDriverInputInfo, wheelBreakingInfo);
    for (int i = 0; i < n; ++i) {
        m_wheelsTimeSinceMaxPedalInput.m_data[i] = wheelBreakingInfo.m_isWheelLocked.m_data[i];
    }
    m_handbrakeTime = wheelBreakingInfo.m_handbrakeTime;
}
}   // namespace ns_hknpVehicleInstance_updateBrake

// @f4 0x141f99170  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:361
namespace ns_hknpVehicleInstance_updateSuspension {
struct hknpVehicleSuspension {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Handle(float time, void* owner, void* context, void* value);
};

// Passes the call on to the handler at +0x58 (its fifth virtual function) with the time, the object, the context and
// the value the holder points to.
void hknpVehicleInstance_updateSuspension(char* object, float deltaTime, void* cdInfo, void* const* suspensionForces)
{
    (*reinterpret_cast<hknpVehicleSuspension**>(object + 0x58))->Handle(deltaTime, object, cdInfo, *suspensionForces);
}
}   // namespace ns_hknpVehicleInstance_updateSuspension

// @f4 0x141f991a0  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:369
namespace ns_hknpVehicleInstance_updateAerodynamics {
struct hknpVehicleAerodynamics {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Handle(float time, void* owner, void* context);
};

// Passes the call on to the handler at +0x60 (its fifth virtual function) with the time, the object and the context.
void hknpVehicleInstance_updateAerodynamics(char* object, float deltaTime, void* aerodynamicsDragInfo)
{
    (*reinterpret_cast<hknpVehicleAerodynamics**>(object + 0x60))->Handle(deltaTime, object, aerodynamicsDragInfo);
}
}   // namespace ns_hknpVehicleInstance_updateAerodynamics

// @f4 0x141f991c0  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:620
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpVehicleInstance_prepareChassisParams {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?prepareChassisParams@hknpVehicleInstance@@IEAAXAEAUhkpVehicleFrictionSolverParams@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/Vehicle/hknpVehicleInstance.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkBitField;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkContactPoint;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hknpAction;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
struct hknpClosestPointsQuery;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
struct hknpTyremarkPoint;
class hknpTyremarksInfo;
class hknpTyremarksWheel;
class hknpUnaryAction;
class hknpVehicleAerodynamics;
class hknpVehicleBrake;
class hknpVehicleData;
class hknpVehicleDriverInput;
class hknpVehicleDriverInputStatus;
class hknpVehicleEngine;
class hknpVehicleInstance;
class hknpVehicleSteering;
class hknpVehicleSuspension;
class hknpVehicleTransmission;
class hknpVehicleVelocityDamper;
class hknpVehicleWheelCollide;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
class hkpVehicleFrictionDescription;
struct hkpVehicleFrictionSolverAxleParams;
struct hkpVehicleFrictionSolverParams;
class hkpVelocityAccumulator;
class hknpAction : public hkReferencedObject
{
public:
	unsigned __int64 m_userData;
};
class hknpUnaryAction : public hknpAction
{
public:
	hknpBodyId m_bodyId;
};
class hknpVehicleInstance : public hknpUnaryAction
{
public:
	struct WheelInfo;
protected:
	void prepareChassisParams(hkpVehicleFrictionSolverParams & frictionParams);
	void buildAccumulator(hknpMotion const & motion, hkTransformf const & transform, hkpVelocityAccumulator & accumulatorOut);
public:
	hknpWorld* m_world;
	hknpVehicleData* m_data;
	hknpVehicleDriverInput* m_driverInput;
	hknpVehicleSteering* m_steering;
	hknpVehicleEngine* m_engine;
	hknpVehicleTransmission* m_transmission;
	hknpVehicleBrake* m_brake;
	hknpVehicleSuspension* m_suspension;
	hknpVehicleAerodynamics* m_aerodynamics;
	hknpVehicleWheelCollide* m_wheelCollide;
	hknpTyremarksInfo* m_tyreMarks;
	hknpVehicleVelocityDamper* m_velocityDamper;
	hkArray<hknpVehicleInstance::WheelInfo,hkContainerHeapAllocator> m_wheelsInfo;
	hkpVehicleFrictionStatus m_frictionStatus;
	hknpVehicleDriverInputStatus* m_deviceStatus;
	hkArray<hkBool,hkContainerHeapAllocator> m_isFixed;
	float m_wheelsTimeSinceMaxPedalInput;
	hkBool m_tryingToReverse;
	float m_torque;
	float m_rpm;
	float m_mainSteeringAngle;
	float m_mainSteeringAngleAssumingNoReduction;
	hkArray<float,hkContainerHeapAllocator> m_wheelsSteeringAngle;
	hkBool m_isReversing;
	char m_currentGear;
	hkBool m_delayed;
	float m_clutchDelayCountdown;
};
struct hknpBodyIdBaseDiscriminant
{
};
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
};
class hkIntSpaceUtil
{
public:
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;
};
class hknpBodyManager
{
public:
	struct PropertyBuffer;
	struct ScheduledBodyChange;
	enum ScheduledBodyFlagsEnum {};
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
	hkBool m_bodyBufferIsUserOwned;
	hknpBodyId m_firstFreeBodyId;
	hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
	hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
	unsigned int m_numAllocatedBodies;
	unsigned int m_numMarkedBodies;
	unsigned int m_peakBodyIndex;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
	hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
	hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
	hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
class hknpConstraintManager
{
public:
	hknpWorld* m_world;
	hknpConstraint* m_constraintBuffer;
	unsigned int m_capacity;
	hkBool m_constraintBufferIsUserOwned;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;
	unsigned int m_numAllocatedConstraints;
	unsigned int m_numDestroyedConstraints;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;
};
struct hknpContactSolverType
{
	enum Enum {};
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpMotionManager
{
public:
	struct CellData;
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};
class hknpShapeManager
{
public:
	struct MutableShapeInfo;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;
	hkBool m_isAnyShapeMutated;
};
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
class hkCriticalSection
{
public:
	_RTL_CRITICAL_SECTION m_section;
};
class hknpThreadSafetyCheck
{
public:
	struct State;
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	void acquireReadAccess();
	void releaseReadAccess();
	hknpThreadSafetyCheck::State m_state;
	hkCriticalSection m_criticalSection;
	hkBool m_enabled;
};
struct hknpWorldCinfo
{
	enum LeavingBroadPhaseBehavior {};
	enum SimulationType {};
	int m_bodyBufferCapacity;
	hknpBody* m_userBodyBuffer;
	int m_motionBufferCapacity;
	hknpMotion* m_userMotionBuffer;
	int m_constraintBufferCapacity;
	hknpConstraint* m_userConstraintBuffer;
	hkBlockStreamAllocator* m_persistentStreamAllocator;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	int m_numSplitterCells;
	hkVector4f m_gravity;
	hkBool m_enableContactCaching;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hkAabb m_broadPhaseAabb;
	hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
	hkRefPtr<hknpCollisionFilter> m_collisionFilter;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	float m_collisionTolerance;
	float m_relativeCollisionAccuracy;
	hkBool m_enableWeldingForDefaultObjects;
	hkBool m_enableWeldingForCriticalObjects;
	float m_solverTau;
	float m_solverDamp;
	int m_solverIterations;
	int m_solverMicrosteps;
	float m_defaultSolverTimestep;
	float m_maxApproachSpeedForHighQualitySolver;
	hkBool m_enableDeactivation;
	hkBool m_deleteCachesOnDeactivation;
	int m_largeIslandSize;
	hkBool m_enableSolverDynamicScheduling;
	hknpContactSolverType::Enum m_contactSolverType;
	float m_unitScale;
	hkBool m_applyUnitScaleToStaticConstants;
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
template<> struct hkSignal1<hknpWorld *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkVector4f const &> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraint *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraintManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpSolverData *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpStepInput const &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,bool> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId> : public hkSignal
{
};
struct hknpWorldSignals
{
	struct BodyAddedSignal;
	struct BodyAttachToCompoundSignal;
	struct BodyBufferChangedSignal;
	struct BodyBufferFullSignal;
	struct BodyChangedSignal;
	struct BodyCreatedSignal;
	struct BodyDestroyedSignal;
	struct BodyDetachToCompoundSignal;
	struct BodyRemovedSignal;
	struct BodyShapeSetSignal;
	struct BodySwitchStaticDynamicSignal;
	struct ConstraintBufferChangedSignal;
	struct ConstraintBufferFullSignal;
	struct ConstraintCreatedSignal;
	struct ConstraintDestroyedSignal;
	struct ConstraintDisabledSignal;
	struct ConstraintEnabledSignal;
	struct ImmediateConstraintAddedSignal;
	struct MotionBufferChangedSignal;
	struct MotionBufferFullSignal;
	struct MotionCreatedSignal;
	struct MotionDestroyedSignal;
	struct PostCollideSignal;
	struct PostSolveSignal;
	struct PreCollideSignal;
	struct PreSolveSignal;
	struct StaticBodyMovedSignal;
	struct WorldDestroyedSignal;
	struct WorldShiftedSignal;
	struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
	{
	};
	struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
	{
	};
	struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
	{
	};
	struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
	{
	};
	struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
	{
	};
	struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
	{
	};
	struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
	{
	};
	struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
	{
	};
	struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
	{
	};
	struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
	{
	};
	struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
	{
	};
	struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PostSolveSignal : public hkSignal1<hknpWorld *>
	{
	};
	hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;
	hknpWorldSignals::WorldShiftedSignal m_worldShifted;
	hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;
	hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;
	hknpWorldSignals::BodyCreatedSignal m_bodyCreated;
	hknpWorldSignals::BodyAddedSignal m_bodyAdded;
	hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;
	hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;
	hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;
	hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;
	hknpWorldSignals::MotionCreatedSignal m_motionCreated;
	hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;
	hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;
	hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
	hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;
	hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;
	hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;
	hknpWorldSignals::BodyChangedSignal m_bodyChanged;
	hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;
	hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;
	hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;
	hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;
	hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;
	hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;
	hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;
	hknpWorldSignals::PreCollideSignal m_preCollide;
	hknpWorldSignals::PostCollideSignal m_postCollide;
	hknpWorldSignals::PreSolveSignal m_preSolve;
	hknpWorldSignals::PostSolveSignal m_postSolve;
};
class hknpWorld : public hkReferencedObject
{
public:
	enum SimulationStage {};
	hknpBodyManager m_bodyManager;
	hknpMotionManager m_motionManager;
	hknpConstraintManager m_constraintManager;
	hknpModifierManager* m_modifierManager;
	hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	hknpSimulation* m_simulation;
	hknpSpaceSplitter* m_spaceSplitter;
	hknpBroadPhase* m_broadPhase;
	hkIntSpaceUtil m_intSpaceUtil;
	hkSimdFloat32 m_collisionTolerance;
	hknpCollisionCacheManager* m_collisionCacheManager;
	hknpCollisionDispatcher* m_collisionDispatcher;
	hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
	hkBool m_contactCachingEnabled;
	hkBlockStream<char> m_lastFrameContactData;
	hknpContactSolverType::Enum m_contactSolverType;
	hknpContactConstraintSolver* m_contactSolver;
	hknpConstraintAtomSolver* m_constraintAtomSolver;
	hknpSolverInfo m_solverInfo;
	hkBool m_enableSolverDynamicScheduling;
	hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;
	hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;
	hkBool m_deactivationEnabled;
	hknpDeactivationManager* m_deactivationManager;
	hkBool m_deleteCachesOnDeactivation;
	hknpWorldSignals m_signals;
	hkPrimaryCommandDispatcher* m_commandDispatcher;
	hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
	unsigned __int64 m_userData;
	hkVector4f m_gravity;
	hkRefPtr<hkReferencedObject> m_defaultModifierSet;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkBitField m_dirtyMaterials;
	hkBitField m_dirtyQualities;
	hknpShapeManager m_shapeManager;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	hknpNullShapeTagCodec* m_nullShapeTagCodec;
	hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
	hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
	hkBool m_consistencyChecksEnabled;
	hknpPostCollideTask* m_postCollideTask;
	hknpPostSolveTask* m_postSolveTask;
	hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;
	hknpSimulationContext* m_simulationContext;
	hknpActionManager* m_actionManager;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hknpThreadSafetyCheck m_threadSafetyCheck;
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId() {}
	explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
	hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
	hknpMotionPropertiesId() {}
	explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
	hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
class hknpMotion
{
public:
	hkVector4f m_centerOfMassAndMassFactor;
	hkQuaternionf m_orientation;
	hkHalf m_inverseInertia[4];
	hknpBodyId m_firstAttachedBodyId;
	hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant> m_solverId;
	hkHalf m_linearVelocityCage[3];
	hkHalf m_integrationFactor;
	hknpMotionPropertiesId m_motionPropertiesId;
	hkHalf m_maxLinearAccelerationDistancePerStep;
	hkHalf m_maxRotationToPreventTunneling;
	unsigned char m_cellIndex;
	unsigned char m_spaceSplitterWeight;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkVector4f m_previousStepLinearVelocity;
	hkVector4f m_previousStepAngularVelocity;
};
struct hknpMotionIdBaseDiscriminant
{
};
class hkpConstraintData : public hkReferencedObject
{
public:
	enum ConstraintType {};
	unsigned __int64 m_userData;
};
class hknpConstraint
{
public:
	enum FlagsEnum {};
	hknpBodyId m_bodyIdA;
	hknpBodyId m_bodyIdB;
	hkRefPtr<hkpConstraintData> m_data;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_id;
	hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> m_immediateId;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
	hkEnum<hkpConstraintData::ConstraintType,unsigned char> m_type;
	const hkpConstraintAtom* m_atoms;
	unsigned short m_sizeOfAtoms;
	unsigned short m_sizeOfSchemas;
	unsigned char m_numSolverResults;
	unsigned char m_numSolverElemTemps;
	unsigned short m_runtimeSize;
	hkpConstraintRuntime* m_runtime;
	unsigned __int64 m_userData;
};
namespace hkBlockStreamBase {
	class Range
	{
	public:
		hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
	};
}
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
class hknpConstraintCinfo
{
public:
	hkRefPtr<hkpConstraintData> m_constraintData;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
};
namespace hkBlockStreamBase {
	class Writer
	{
	public:
		hkBlockStreamBase::Stream* m_blockStream;
		hkBlockStreamBase::Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		hkThreadLocalBlockStreamAllocator* m_tlAllocator;
		hkBool m_finalized;
		int m_accessSize;
	};
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
};
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		unsigned char pad_0018[0x8];
	};
}
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	unsigned char m_solverId;
	unsigned char pad_0021[0xf];
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
public:
};
template<> class hknpGrid<hknpCsAtomJacRange>
{
public:
	hkArray<hknpCsAtomJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
public:
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
	struct SolveStateInfo;
	struct SolveStateInfo
	{
		int totalBytes;
		int maxNumPoints;
	};
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
	unsigned char pad_0048[0x8];
};
template<> class hknpGrid<hknpCsContactJacRange>
{
public:
	hkArray<hknpCsContactJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
public:
};
class hknpSolverData : public hkBaseObject
{
public:
	struct ThreadData;
	unsigned char pad_0008[0x8];
	hknpCsContactJacGrid m_jacMovingGrid;
	hknpCsContactJacGrid m_jacFixedGrid;
	hknpCsAtomJacGrid m_jacConstraintsGrid;
	hkBlockStream<unsigned char> m_contactSolverTempsStream;
	hkArray<hknpSolverData::ThreadData,hkContainerHeapAllocator> m_threadData;
	hknpSimulationContext* m_simulationContext;
	unsigned char pad_0158[0x8];
};
class hkpVehicleFrictionDescription : public hkReferencedObject
{
public:
	struct AxisDescription;
	struct AxisDescription
	{
		float m_frictionCircleYtab[16];
		float m_xStep;
		float m_xStart;
		float m_wheelSurfaceInertia;
		float m_wheelSurfaceInertiaInv;
		float m_wheelChassisMassRatio;
		float m_wheelRadius;
		float m_wheelRadiusInv;
		float m_wheelDownForceFactor;
		float m_wheelDownForceSumFactor;
	};
	float m_wheelDistance;
	float m_chassisMassInv;
	hkpVehicleFrictionDescription::AxisDescription m_axleDescr[2];
};
class hknpVehicleData : public hkReferencedObject
{
public:
	struct WheelComponentParams;
	hkVector4f m_gravity;
	char m_numWheels;
	hkRotationf m_chassisOrientation;
	float m_torqueRollFactor;
	float m_torquePitchFactor;
	float m_torqueYawFactor;
	float m_extraTorqueFactor;
	float m_maxVelocityForPositionalFriction;
	float m_chassisUnitInertiaYaw;
	float m_chassisUnitInertiaRoll;
	float m_chassisUnitInertiaPitch;
	float m_frictionEqualizer;
	float m_normalClippingAngleCos;
	float m_maxFrictionSolverMassRatio;
	hkArray<hknpVehicleData::WheelComponentParams,hkContainerHeapAllocator> m_wheelParams;
	hkArray<signed char,hkContainerHeapAllocator> m_numWheelsPerAxle;
	hkpVehicleFrictionDescription m_frictionDescription;
	hkVector4f m_chassisFrictionInertiaInvDiag;
	hkBool m_alreadyInitialised;
};
struct hkpVehicleFrictionSolverAxleParams
{
	hkVector4f m_contactPointWs;
	hkVector4f m_constraintNormalWs;
	hkVector4f m_forwardDirWs;
	hkpVelocityAccumulator* m_groundObject;
	hkpVelocityAccumulator* m_groundObjectAtLastIntegration;
	float m_frictionCoefficient;
	float m_viscosityFrictionCoefficient;
	float m_maxFrictionCoefficient;
	float m_wheelDownForce;
	float m_forwardForce;
	float m_slipVelocityFactor;
	unsigned char m_wheelFixed;
};
class hkpVelocityAccumulator
{
public:
	enum hkpAccumulatorContext {};
	enum hkpAccumulatorType {};
	hkEnum<hkpVelocityAccumulator::hkpAccumulatorType,unsigned char> m_type;
	hkEnum<hkpVelocityAccumulator::hkpAccumulatorContext,unsigned char> m_context;
	unsigned int m_deactivationClass;
	float m_gravityFactor;
	hkVector4f m_linearVel;
	hkVector4f m_angularVel;
	hkVector4f m_invMasses;
	hkVector4f m_scratch0;
	hkVector4f m_scratch1;
	hkVector4f m_scratch2;
	hkVector4f m_scratch3;
};
struct hkpVehicleFrictionSolverParams
{
	hkpVehicleFrictionSolverAxleParams m_axleParams[2];
	float m_maxVelocityForPositionalFriction;
	hkpVelocityAccumulator m_chassis;
	hkpVelocityAccumulator m_chassisAtLastIntegration;
};
// src: rebuilt from the listing and PDB layouts
struct hkl_ReadCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_ReadCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    ~hkl_ReadCheck() throw() { m_check->releaseReadAccess(); }
};

void hknpVehicleInstance::prepareChassisParams(hkpVehicleFrictionSolverParams& frictionParams)
{
    const hkTransformf* transform;
    {
        hknpWorld* world = m_world;
        hknpBodyId bid = m_bodyId;
        hkl_ReadCheck rc(&world->m_threadSafetyCheck);
        transform = (const hkTransformf*)&world->m_bodyManager.m_bodies[(int)bid.value()];
    }
    const hknpBody* body;
    {
        hknpWorld* world = m_world;
        hknpBodyId bid = m_bodyId;
        hkl_ReadCheck rc(&world->m_threadSafetyCheck);
        body = &world->m_bodyManager.m_bodies[(int)bid.value()];
    }
    const hknpMotion* motion;
    {
        hknpWorld* world = m_world;
        hknpMotionId motionId = body->m_motionId;
        hkl_ReadCheck rc(&world->m_threadSafetyCheck);
        motion = &world->m_motionManager.m_motions[(int)motionId.value()];
    }
    buildAccumulator(*motion, *transform, frictionParams.m_chassis);
    frictionParams.m_chassis.m_invMasses = m_data->m_chassisFrictionInertiaInvDiag;
    frictionParams.m_chassisAtLastIntegration = frictionParams.m_chassis;
    frictionParams.m_chassisAtLastIntegration.m_angularVel.setRotatedDir(*(const hkMatrix3f*)&frictionParams.m_chassis.m_scratch0, motion->m_previousStepAngularVelocity);
    frictionParams.m_chassisAtLastIntegration.m_linearVel = motion->m_previousStepLinearVelocity;
}
}   // namespace ns_hknpVehicleInstance_prepareChassisParams
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f99360  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:518
namespace ns_hknpVehicleInstance_prepareAxleParams {
class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned m_solverId;
    hkUint16 m_linearVelocityCage[3], m_integrationFactor, m_motionPropertiesId;
    hkUint16 m_maxLinearAccelerationDistancePerStep, m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex, m_spaceSplitterWeight;
    hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
        m_previousStepAngularVelocity;

    __forceinline hkSimdFloat32 getInverseMass() const {
        hkVector4f inverse;
        inverse.load<4>(m_inverseInertia);
        return inverse.getComponent<3>();
    }
    void getAngularVelocity(hkVector4f&) const;
};
class hknpThreadSafetyCheck {
public:
    template <int Mode> struct Accessor;
    void acquireReadAccess();
    void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
    hknpThreadSafetyCheck& m_owner;
    __forceinline Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
    __forceinline ~Accessor() { m_owner.releaseReadAccess(); }
};
struct hknpBodyManager {
    hknpWorld* m_world;
    void* m_motionManager;
    hkArray<hknpBody> m_bodies;
    char m_state[168];
    __forceinline const hknpBody& getBody(hknpBodyId id) const { return m_bodies[int(id.value())]; }
};
struct hknpMotionManager {
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const { return m_motions[int(id.value())]; }
};
class hknpMotionPropertiesLibrary;
class hknpWorld : public hkReferencedObject {
public:
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    char m_simulationState[1248];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;
    char m_worldSettings[184];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId id) const {
        hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
        const hknpBody& body = m_bodyManager.getBody(id);
        return body;
    }
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const {
        hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
        const hknpMotion& motion = m_motionManager.getMotion(id);
        return motion;
    }
    __forceinline const hknpMotion& getBodyMotion(hknpBodyId id) const {
        return getMotion(getBody(id).m_motionId);
    }
};

class hkpVelocityAccumulator {
public:
    enum Type { DYNAMIC, KEYFRAMED };
    enum Context { BUILD, SOLVE };
    hkEnum<Type, hkUint8> m_type;
    hkEnum<Context, hkUint8> m_context;
    unsigned m_deactivationClass;
    float m_gravityFactor;
    hkVector4f m_linearVel, m_angularVel, m_invMasses;
    hkVector4f m_scratch0, m_scratch1, m_scratch2, m_scratch3;

    __forceinline const hkRotationf& getCoreFromWorldMatrix() const {
        return reinterpret_cast<const hkRotationf&>(m_scratch0);
    }

    __forceinline void setFixed() {
        m_context = BUILD;
        m_type = KEYFRAMED;
        m_gravityFactor = 0;
        m_invMasses.setZero();
        m_linearVel.setZero();
        m_angularVel.setZero();
        m_scratch3.setZero();
        m_scratch0.setConstant<HK_QUADREAL_1000>();
        m_scratch1.setConstant<HK_QUADREAL_0100>();
        m_scratch2.setConstant<HK_QUADREAL_0010>();
    }
};
struct hkpVehicleFrictionSolverAxleParams {
    hkVector4f m_contactPointWs, m_constraintNormalWs, m_forwardDirWs;
    hkpVelocityAccumulator* m_groundObject;
    hkpVelocityAccumulator* m_groundObjectAtLastIntegration;
    float m_frictionCoefficient, m_viscosityFrictionCoefficient, m_maxFrictionCoefficient;
    float m_wheelDownForce, m_forwardForce, m_slipVelocityFactor;
    hkBool m_wheelFixed;
};
struct hkpVehicleFrictionSolverParams {
    hkpVehicleFrictionSolverAxleParams m_axleParams[2];
    float m_maxVelocityForPositionalFriction;
};
struct hknpVehicleData : hkReferencedObject {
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
    float m_chassisUnitInertiaPitch, m_frictionEqualizer, m_normalClippingAngleCos, m_maxFrictionSolverMassRatio;
    hkArray<WheelComponentParams> m_wheelParams;
    hkArray<signed char> m_numWheelsPerAxle;
};
struct hkContactPoint {
    hkVector4f m_position, m_separatingNormal;
};
class hknpVehicleSuspension;
class hknpAction : public hkReferencedObject {
    hkUlong m_userData;
public:
    enum Result : int;
    virtual void getBodies(const hknpBodyId*&, int&) const;
    virtual void removeBody(hknpBodyId);
    virtual Result applyAction(hknpWorld*, float);
    virtual void onActionAdded(hknpActionManager*);
    virtual void onActionRemoved(hknpActionManager*);
    virtual void onWorldShifted(const hkVector4f&);
};
class hknpUnaryAction : public hknpAction {
protected:
    hknpBodyId m_bodyId;
};
class hknpVehicleInstance : public hknpUnaryAction {
    struct WheelInfo {
        hkContactPoint m_contactPoint;
        float m_contactFriction;
        hknpBodyId m_contactBodyId;
        unsigned m_contactShapeKey;
        hkVector4f m_hardPointWs, m_rayEndPointWs;
        float m_currentSuspensionLength;
        hkVector4f m_suspensionDirectionWs, m_spinAxisChassisSpace, m_spinAxisWs;
        hkQuaternionf m_steeringOrientationChassisSpace;
        float m_spinVelocity, m_noSlipIdealSpinVelocity, m_spinAngle, m_skidEnergyDensity;
        float m_sideForce, m_forwardSlipVelocity, m_sideSlipVelocity;
    };
    hknpWorld *m_world;
    hknpVehicleData *m_data;
    void *m_driverInput, *m_steering, *m_engine, *m_transmission, *m_brake;
    void *m_suspension, *m_aerodynamics, *m_wheelCollide, *m_tyreMarks, *m_velocityDamper;
    hkArray<WheelInfo> m_wheelsInfo;
public:
    virtual void init();
    virtual void calcCurrentPositionAndRotation(const hkTransformf&, const hknpVehicleSuspension*,
                                                int, hkVector4f&, hkQuaternionf&);
    virtual float calcRPM() const;
    virtual float calcKMPH() const;
    virtual float calcMPH() const;
    virtual void handleFixedGroundAccum(hknpBodyId, hkpVelocityAccumulator&);

protected:
    __forceinline const hknpMotion& getChassisMotion() const {
        const hknpBody& body = m_world->getBody(m_bodyId);
        return m_world->getMotion(body.m_motionId);
    }
    void buildAccumulator(const hknpMotion&, const hkTransformf&, hkpVelocityAccumulator&);
    void getAxleParamsFromWheel(int, float, float, float, hkpVehicleFrictionSolverAxleParams&);
    void prepareAxleParams(float, const hkArray<float>&, const hkArray<float>&,
                           hknpBodyId* const, hkpVehicleFrictionSolverParams&,
                           hkpVelocityAccumulator* const, hkpVelocityAccumulator* const);
};

// src: PC_PDB_2019 0x141f99360
void hknpVehicleInstance::prepareAxleParams(
    float deltaTime, const hkArray<float>& suspensionForceAtWheel,
    const hkArray<float>& totalLinearForceAtWheel, hknpBodyId* const groundBody,
    hkpVehicleFrictionSolverParams& frictionParams, hkpVelocityAccumulator* const groundAccum,
    hkpVelocityAccumulator* const groundAccumAtIntegration) {
    float estimatedCarSpeed = getChassisMotion().m_linearVelocity.length<3>().getReal();
    for (int w_it = 0; w_it < m_data->m_numWheels; ++w_it) {
        int axle = m_data->m_wheelParams[w_it].m_axle;
        hknpBodyId ground = m_wheelsInfo[w_it].m_contactBodyId;
        if (ground.isValid()) {
            hknpBodyId& current = groundBody[axle];
            if (!current.isValid() ||
                m_world->getBodyMotion(ground).getInverseMass().isLess(
                    m_world->getBodyMotion(current).getInverseMass())) {
                current = ground;
            }
        }
        getAxleParamsFromWheel(w_it, totalLinearForceAtWheel[w_it], suspensionForceAtWheel[w_it],
                               estimatedCarSpeed, frictionParams.m_axleParams[axle]);
    }

    frictionParams.m_maxVelocityForPositionalFriction = m_data->m_maxVelocityForPositionalFriction;
    for (int i = 0; i < m_data->m_numWheelsPerAxle.getSize(); ++i) {
        hkpVehicleFrictionSolverAxleParams& axle = frictionParams.m_axleParams[i];
        axle.m_constraintNormalWs.normalize<3>();
        axle.m_forwardDirWs.normalize<3>();
        hknpBodyId ground = groundBody[i];
        axle.m_groundObject = &groundAccum[i];
        axle.m_groundObjectAtLastIntegration = &groundAccum[i];
        if (!ground.isValid()) {
            groundAccum[i].setFixed();
        } else if (m_world->getBodyMotion(ground).m_solverId == 0) {
            handleFixedGroundAccum(ground, groundAccum[i]);
        } else if (i > 0 && ground == groundBody[0]) {
            axle.m_groundObject = frictionParams.m_axleParams[0].m_groundObject;
            axle.m_groundObjectAtLastIntegration = frictionParams.m_axleParams[0].m_groundObjectAtLastIntegration;
        } else {
            const hknpMotion& motion = m_world->getBodyMotion(ground);
            buildAccumulator(motion, hkTransformf::getIdentity(), groundAccum[i]);
            hkSimdFloat32 chassisInv = getChassisMotion().getInverseMass();
            hkSimdFloat32 groundInv = motion.getInverseMass();
            hkSimdFloat32 ratio = hkSimdFloat32::fromFloat(m_data->m_maxFrictionSolverMassRatio);
            if ((ratio * chassisInv).isLess(groundInv)) {
                groundAccum[i].m_invMasses.mul((chassisInv / groundInv) * ratio);
            }
            hkVector4f linear = motion.m_linearVelocity;
            hkVector4f angVel;
            motion.getAngularVelocity(angVel);
            groundAccumAtIntegration[i] = groundAccum[i];
            axle.m_groundObjectAtLastIntegration = &groundAccumAtIntegration[i];
            groundAccumAtIntegration[i].m_angularVel._setRotatedDir(groundAccum[i].getCoreFromWorldMatrix(), angVel);
            groundAccumAtIntegration[i].m_linearVel = linear;
        }
    }
}
}   // namespace ns_hknpVehicleInstance_prepareAxleParams

// @f4 0x141f99aa0  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:474
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpVehicleInstance_getAxleParamsFromWheel {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

struct hknpVehicleData : hkReferencedObject {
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
    float m_chassisUnitInertiaPitch, m_frictionEqualizer, m_normalClippingAngleCos, m_maxFrictionSolverMassRatio;
    hkArray<WheelComponentParams> m_wheelParams;
    hkArray<signed char> m_numWheelsPerAxle;
};
struct hkContactPoint {
    hkVector4f m_position, m_separatingNormal;
};
struct hkpVehicleFrictionSolverAxleParams {
    hkVector4f m_contactPointWs, m_constraintNormalWs, m_forwardDirWs;
    void *m_groundObject, *m_groundObjectAtLastIntegration;
    float m_frictionCoefficient, m_viscosityFrictionCoefficient, m_maxFrictionCoefficient;
    float m_wheelDownForce, m_forwardForce, m_slipVelocityFactor;
    unsigned char m_wheelFixed;
};
class hknpWorld;
class hknpVehicleDriverInputStatus;
class hknpVehicleInstance : public hknpUnaryAction {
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
    struct FrictionStatus { float m_axis[2][9]; };
    hknpWorld* m_world;
    hknpVehicleData *m_data;
    void *m_driverInput, *m_steering, *m_engine, *m_transmission, *m_brake;
    void *m_suspension, *m_aerodynamics, *m_wheelCollide, *m_tyreMarks, *m_velocityDamper;
    hkArray<WheelInfo> m_wheelsInfo;
    FrictionStatus m_frictionStatus;
    hknpVehicleDriverInputStatus* m_deviceStatus;
    hkArray<hkBool> m_isFixed;
protected:
    void getAxleParamsFromWheel(int, float, float, float, hkpVehicleFrictionSolverAxleParams&);
};

// src: PC_PDB_2019 0x141f99aa0
void hknpVehicleInstance::getAxleParamsFromWheel(int w_it, float linearForceAtWheel,
    float suspensionForceAtWheel, float estimatedCarSpeed, hkpVehicleFrictionSolverAxleParams& axleParamsOut)
{
    const int axle = m_data->m_wheelParams[w_it].m_axle;
    const WheelInfo *wheels = m_wheelsInfo.begin();
    const hkVector4f& spinAxis = wheels[w_it].m_spinAxisWs;
    const hkVector4f contactNormal = wheels[w_it].m_contactPoint.m_separatingNormal;
    hkVector4f forward, normal;
    forward.setCross(contactNormal, spinAxis);
    if (forward.lengthSquared<3>().isLess(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
    {
        const hkVector4f suspension = wheels[w_it].m_suspensionDirectionWs;
        forward.setCross(spinAxis, suspension);
    }
    forward.normalize<3>();
    normal.setCross(forward, contactNormal);
    const float wheel_importance = 1.0f / m_data->m_numWheelsPerAxle[axle];
    const float friction = wheel_importance * wheels[w_it].m_contactFriction;
    hkSimdFloat32 weight;
    weight.setFromFloat(wheel_importance);
    axleParamsOut.m_contactPointWs.addMul(weight, wheels[w_it].m_contactPoint.m_position);
    axleParamsOut.m_constraintNormalWs.add(normal);
    axleParamsOut.m_forwardDirWs.add(forward);
    axleParamsOut.m_frictionCoefficient += friction * m_data->m_wheelParams[w_it].m_friction;
    axleParamsOut.m_viscosityFrictionCoefficient += friction * m_data->m_wheelParams[w_it].m_viscosityFriction;
    axleParamsOut.m_maxFrictionCoefficient += friction * m_data->m_wheelParams[w_it].m_maxFriction;
    axleParamsOut.m_wheelDownForce += suspensionForceAtWheel;
    axleParamsOut.m_forwardForce += linearForceAtWheel;
    axleParamsOut.m_wheelFixed = axleParamsOut.m_wheelFixed || m_isFixed[w_it];
    axleParamsOut.m_slipVelocityFactor += wheel_importance * m_data->m_wheelParams[w_it].m_slipAngle * estimatedCarSpeed;
}
}   // namespace ns_hknpVehicleInstance_getAxleParamsFromWheel
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f99cf0  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:790
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpVehicleInstance_applyAerodynamicDrag {
// src: layouts from PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout; function body rebuilt from the listing and PDB line map (Havok 2014 SDK hkSseVector4.inl rotate/load inlines come from the prelude)
// target: ?applyAerodynamicDrag@hknpVehicleInstance@@IEAAXMAEBUAerodynamicsDragOutput@hknpVehicleAerodynamics@@AEAUhkpVehicleFrictionSolverParams@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/Vehicle/hknpVehicleInstance.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkBitField;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkContactPoint;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hknpAction;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhaseConfig;
struct hknpClosestPointsQuery;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
struct hknpTyremarkPoint;
class hknpTyremarksInfo;
class hknpTyremarksWheel;
class hknpUnaryAction;
class hknpVehicleAerodynamics;
class hknpVehicleBrake;
class hknpVehicleData;
class hknpVehicleDriverInput;
class hknpVehicleDriverInputStatus;
class hknpVehicleEngine;
class hknpVehicleInstance;
class hknpVehicleSteering;
class hknpVehicleSuspension;
class hknpVehicleTransmission;
class hknpVehicleVelocityDamper;
class hknpVehicleWheelCollide;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
class hkpVehicleFrictionDescription;
struct hkpVehicleFrictionSolverAxleParams;
struct hkpVehicleFrictionSolverParams;
class hkpVelocityAccumulator;
class hknpAction : public hkReferencedObject
{
public:
	unsigned __int64 m_userData;
};
class hknpUnaryAction : public hknpAction
{
public:
	hknpBodyId m_bodyId;
};
class hknpVehicleAerodynamics : public hkReferencedObject
{
public:
	struct AerodynamicsDragOutput;
	struct AerodynamicsDragOutput
	{
		hkVector4f m_aerodynamicsForce;
		hkVector4f m_aerodynamicsTorque;
	};
};
class hknpVehicleInstance : public hknpUnaryAction
{
public:
	struct WheelInfo;
protected:
	void applyAerodynamicDrag(float deltaTime, hknpVehicleAerodynamics::AerodynamicsDragOutput const & aerodynamicsDragInfo, hkpVehicleFrictionSolverParams & frictionParams);
public:
	hknpWorld* m_world;
	hknpVehicleData* m_data;
	hknpVehicleDriverInput* m_driverInput;
	hknpVehicleSteering* m_steering;
	hknpVehicleEngine* m_engine;
	hknpVehicleTransmission* m_transmission;
	hknpVehicleBrake* m_brake;
	hknpVehicleSuspension* m_suspension;
	hknpVehicleAerodynamics* m_aerodynamics;
	hknpVehicleWheelCollide* m_wheelCollide;
	hknpTyremarksInfo* m_tyreMarks;
	hknpVehicleVelocityDamper* m_velocityDamper;
	hkArray<hknpVehicleInstance::WheelInfo,hkContainerHeapAllocator> m_wheelsInfo;
	hkpVehicleFrictionStatus m_frictionStatus;
	hknpVehicleDriverInputStatus* m_deviceStatus;
	hkArray<hkBool,hkContainerHeapAllocator> m_isFixed;
	float m_wheelsTimeSinceMaxPedalInput;
	hkBool m_tryingToReverse;
	float m_torque;
	float m_rpm;
	float m_mainSteeringAngle;
	float m_mainSteeringAngleAssumingNoReduction;
	hkArray<float,hkContainerHeapAllocator> m_wheelsSteeringAngle;
	hkBool m_isReversing;
	char m_currentGear;
	hkBool m_delayed;
	float m_clutchDelayCountdown;
};
struct hknpBodyIdBaseDiscriminant
{
};
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
};
class hkIntSpaceUtil
{
public:
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;
};
class hknpBodyManager
{
public:
	struct PropertyBuffer;
	struct ScheduledBodyChange;
	enum ScheduledBodyFlagsEnum {};
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
	hkBool m_bodyBufferIsUserOwned;
	hknpBodyId m_firstFreeBodyId;
	hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
	hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
	unsigned int m_numAllocatedBodies;
	unsigned int m_numMarkedBodies;
	unsigned int m_peakBodyIndex;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
	hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
	hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
	hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
class hknpConstraintManager
{
public:
	hknpWorld* m_world;
	hknpConstraint* m_constraintBuffer;
	unsigned int m_capacity;
	hkBool m_constraintBufferIsUserOwned;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;
	unsigned int m_numAllocatedConstraints;
	unsigned int m_numDestroyedConstraints;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;
};
struct hknpContactSolverType
{
	enum Enum {};
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpMotionManager
{
public:
	struct CellData;
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};
class hknpShapeManager
{
public:
	struct MutableShapeInfo;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;
	hkBool m_isAnyShapeMutated;
};
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
class hkCriticalSection
{
public:
	_RTL_CRITICAL_SECTION m_section;
};
class hknpThreadSafetyCheck
{
public:
	struct State;
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	void acquireReadAccess();
	void releaseReadAccess();
	hknpThreadSafetyCheck::State m_state;
	hkCriticalSection m_criticalSection;
	hkBool m_enabled;
};
struct hknpWorldCinfo
{
	enum LeavingBroadPhaseBehavior {};
	enum SimulationType {};
	int m_bodyBufferCapacity;
	hknpBody* m_userBodyBuffer;
	int m_motionBufferCapacity;
	hknpMotion* m_userMotionBuffer;
	int m_constraintBufferCapacity;
	hknpConstraint* m_userConstraintBuffer;
	hkBlockStreamAllocator* m_persistentStreamAllocator;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	int m_numSplitterCells;
	hkVector4f m_gravity;
	hkBool m_enableContactCaching;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hkAabb m_broadPhaseAabb;
	hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
	hkRefPtr<hknpCollisionFilter> m_collisionFilter;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	float m_collisionTolerance;
	float m_relativeCollisionAccuracy;
	hkBool m_enableWeldingForDefaultObjects;
	hkBool m_enableWeldingForCriticalObjects;
	float m_solverTau;
	float m_solverDamp;
	int m_solverIterations;
	int m_solverMicrosteps;
	float m_defaultSolverTimestep;
	float m_maxApproachSpeedForHighQualitySolver;
	hkBool m_enableDeactivation;
	hkBool m_deleteCachesOnDeactivation;
	int m_largeIslandSize;
	hkBool m_enableSolverDynamicScheduling;
	hknpContactSolverType::Enum m_contactSolverType;
	float m_unitScale;
	hkBool m_applyUnitScaleToStaticConstants;
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
template<> struct hkSignal1<hknpWorld *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkVector4f const &> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraint *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraintManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpSolverData *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpStepInput const &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,bool> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId> : public hkSignal
{
};
struct hknpWorldSignals
{
	struct BodyAddedSignal;
	struct BodyAttachToCompoundSignal;
	struct BodyBufferChangedSignal;
	struct BodyBufferFullSignal;
	struct BodyChangedSignal;
	struct BodyCreatedSignal;
	struct BodyDestroyedSignal;
	struct BodyDetachToCompoundSignal;
	struct BodyRemovedSignal;
	struct BodyShapeSetSignal;
	struct BodySwitchStaticDynamicSignal;
	struct ConstraintBufferChangedSignal;
	struct ConstraintBufferFullSignal;
	struct ConstraintCreatedSignal;
	struct ConstraintDestroyedSignal;
	struct ConstraintDisabledSignal;
	struct ConstraintEnabledSignal;
	struct ImmediateConstraintAddedSignal;
	struct MotionBufferChangedSignal;
	struct MotionBufferFullSignal;
	struct MotionCreatedSignal;
	struct MotionDestroyedSignal;
	struct PostCollideSignal;
	struct PostSolveSignal;
	struct PreCollideSignal;
	struct PreSolveSignal;
	struct StaticBodyMovedSignal;
	struct WorldDestroyedSignal;
	struct WorldShiftedSignal;
	struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
	{
	};
	struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
	{
	};
	struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
	{
	};
	struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
	{
	};
	struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
	{
	};
	struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
	{
	};
	struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
	{
	};
	struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
	{
	};
	struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
	{
	};
	struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
	{
	};
	struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
	{
	};
	struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PostSolveSignal : public hkSignal1<hknpWorld *>
	{
	};
	hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;
	hknpWorldSignals::WorldShiftedSignal m_worldShifted;
	hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;
	hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;
	hknpWorldSignals::BodyCreatedSignal m_bodyCreated;
	hknpWorldSignals::BodyAddedSignal m_bodyAdded;
	hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;
	hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;
	hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;
	hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;
	hknpWorldSignals::MotionCreatedSignal m_motionCreated;
	hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;
	hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;
	hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
	hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;
	hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;
	hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;
	hknpWorldSignals::BodyChangedSignal m_bodyChanged;
	hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;
	hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;
	hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;
	hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;
	hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;
	hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;
	hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;
	hknpWorldSignals::PreCollideSignal m_preCollide;
	hknpWorldSignals::PostCollideSignal m_postCollide;
	hknpWorldSignals::PreSolveSignal m_preSolve;
	hknpWorldSignals::PostSolveSignal m_postSolve;
};
class hknpWorld : public hkReferencedObject
{
public:
	enum SimulationStage {};
	hknpBodyManager m_bodyManager;
	hknpMotionManager m_motionManager;
	hknpConstraintManager m_constraintManager;
	hknpModifierManager* m_modifierManager;
	hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	hknpSimulation* m_simulation;
	hknpSpaceSplitter* m_spaceSplitter;
	hknpBroadPhase* m_broadPhase;
	hkIntSpaceUtil m_intSpaceUtil;
	hkSimdFloat32 m_collisionTolerance;
	hknpCollisionCacheManager* m_collisionCacheManager;
	hknpCollisionDispatcher* m_collisionDispatcher;
	hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
	hkBool m_contactCachingEnabled;
	hkBlockStream<char> m_lastFrameContactData;
	hknpContactSolverType::Enum m_contactSolverType;
	hknpContactConstraintSolver* m_contactSolver;
	hknpConstraintAtomSolver* m_constraintAtomSolver;
	hknpSolverInfo m_solverInfo;
	hkBool m_enableSolverDynamicScheduling;
	hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;
	hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;
	hkBool m_deactivationEnabled;
	hknpDeactivationManager* m_deactivationManager;
	hkBool m_deleteCachesOnDeactivation;
	hknpWorldSignals m_signals;
	hkPrimaryCommandDispatcher* m_commandDispatcher;
	hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
	unsigned __int64 m_userData;
	hkVector4f m_gravity;
	hkRefPtr<hkReferencedObject> m_defaultModifierSet;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkBitField m_dirtyMaterials;
	hkBitField m_dirtyQualities;
	hknpShapeManager m_shapeManager;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	hknpNullShapeTagCodec* m_nullShapeTagCodec;
	hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
	hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
	hkBool m_consistencyChecksEnabled;
	hknpPostCollideTask* m_postCollideTask;
	hknpPostSolveTask* m_postSolveTask;
	hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;
	hknpSimulationContext* m_simulationContext;
	hknpActionManager* m_actionManager;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hknpThreadSafetyCheck m_threadSafetyCheck;
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
	hknpMotionPropertiesId() {}
	explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
	hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
class hknpMotion
{
public:
	hkVector4f m_centerOfMassAndMassFactor;
	hkQuaternionf m_orientation;
	hkHalf m_inverseInertia[4];
	hknpBodyId m_firstAttachedBodyId;
	hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant> m_solverId;
	hkHalf m_linearVelocityCage[3];
	hkHalf m_integrationFactor;
	hknpMotionPropertiesId m_motionPropertiesId;
	hkHalf m_maxLinearAccelerationDistancePerStep;
	hkHalf m_maxRotationToPreventTunneling;
	unsigned char m_cellIndex;
	unsigned char m_spaceSplitterWeight;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkVector4f m_previousStepLinearVelocity;
	hkVector4f m_previousStepAngularVelocity;
};
struct hknpMotionIdBaseDiscriminant
{
};
class hkpConstraintData : public hkReferencedObject
{
public:
	enum ConstraintType {};
	unsigned __int64 m_userData;
};
class hknpConstraint
{
public:
	enum FlagsEnum {};
	hknpBodyId m_bodyIdA;
	hknpBodyId m_bodyIdB;
	hkRefPtr<hkpConstraintData> m_data;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_id;
	hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> m_immediateId;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
	hkEnum<hkpConstraintData::ConstraintType,unsigned char> m_type;
	const hkpConstraintAtom* m_atoms;
	unsigned short m_sizeOfAtoms;
	unsigned short m_sizeOfSchemas;
	unsigned char m_numSolverResults;
	unsigned char m_numSolverElemTemps;
	unsigned short m_runtimeSize;
	hkpConstraintRuntime* m_runtime;
	unsigned __int64 m_userData;
};
namespace hkBlockStreamBase {
	class Range
	{
	public:
		hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
	};
}
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
class hknpConstraintCinfo
{
public:
	hkRefPtr<hkpConstraintData> m_constraintData;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
};
namespace hkBlockStreamBase {
	class Writer
	{
	public:
		hkBlockStreamBase::Stream* m_blockStream;
		hkBlockStreamBase::Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		hkThreadLocalBlockStreamAllocator* m_tlAllocator;
		hkBool m_finalized;
		int m_accessSize;
	};
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
};
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		unsigned char pad_0018[0x8];
	};
}
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	unsigned char m_solverId;
	unsigned char pad_0021[0xf];
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
public:
};
template<> class hknpGrid<hknpCsAtomJacRange>
{
public:
	hkArray<hknpCsAtomJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
public:
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
	struct SolveStateInfo;
	struct SolveStateInfo
	{
		int totalBytes;
		int maxNumPoints;
	};
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
	unsigned char pad_0048[0x8];
};
template<> class hknpGrid<hknpCsContactJacRange>
{
public:
	hkArray<hknpCsContactJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
public:
};
class hknpSolverData : public hkBaseObject
{
public:
	struct ThreadData;
	unsigned char pad_0008[0x8];
	hknpCsContactJacGrid m_jacMovingGrid;
	hknpCsContactJacGrid m_jacFixedGrid;
	hknpCsAtomJacGrid m_jacConstraintsGrid;
	hkBlockStream<unsigned char> m_contactSolverTempsStream;
	hkArray<hknpSolverData::ThreadData,hkContainerHeapAllocator> m_threadData;
	hknpSimulationContext* m_simulationContext;
	unsigned char pad_0158[0x8];
};
struct hkpVehicleFrictionSolverAxleParams
{
	hkVector4f m_contactPointWs;
	hkVector4f m_constraintNormalWs;
	hkVector4f m_forwardDirWs;
	hkpVelocityAccumulator* m_groundObject;
	hkpVelocityAccumulator* m_groundObjectAtLastIntegration;
	float m_frictionCoefficient;
	float m_viscosityFrictionCoefficient;
	float m_maxFrictionCoefficient;
	float m_wheelDownForce;
	float m_forwardForce;
	float m_slipVelocityFactor;
	unsigned char m_wheelFixed;
};
class hkpVelocityAccumulator
{
public:
	enum hkpAccumulatorContext {};
	enum hkpAccumulatorType {};
	hkEnum<hkpVelocityAccumulator::hkpAccumulatorType,unsigned char> m_type;
	hkEnum<hkpVelocityAccumulator::hkpAccumulatorContext,unsigned char> m_context;
	unsigned int m_deactivationClass;
	float m_gravityFactor;
	hkVector4f m_linearVel;
	hkVector4f m_angularVel;
	hkVector4f m_invMasses;
	hkVector4f m_scratch0;
	hkVector4f m_scratch1;
	hkVector4f m_scratch2;
	hkVector4f m_scratch3;
};
struct hkpVehicleFrictionSolverParams
{
	hkpVehicleFrictionSolverAxleParams m_axleParams[2];
	float m_maxVelocityForPositionalFriction;
	hkpVelocityAccumulator m_chassis;
	hkpVelocityAccumulator m_chassisAtLastIntegration;
};
struct hkl_ReadCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_ReadCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    ~hkl_ReadCheck() throw() { m_check->releaseReadAccess(); }
};

void hknpVehicleInstance::applyAerodynamicDrag(float deltaTime, hknpVehicleAerodynamics::AerodynamicsDragOutput const & aerodynamicsDragInfo, hkpVehicleFrictionSolverParams & frictionParams)
{
    hkSimdFloat32 dt;
    dt.setFromFloat(deltaTime);
    hkVector4f force;
    force.setMul(aerodynamicsDragInfo.m_aerodynamicsForce, dt);
    const hknpBody* body;
    {
        hknpWorld* world = m_world;
        hknpBodyId bid = m_bodyId;
        hkl_ReadCheck rc(&world->m_threadSafetyCheck);
        body = &world->m_bodyManager.m_bodies[bid.value()];
    }
    const hknpMotion* motion;
    {
        hknpWorld* world = m_world;
        hknpMotionId motionId = body->m_motionId;
        hkl_ReadCheck rc(&world->m_threadSafetyCheck);
        motion = &world->m_motionManager.m_motions[motionId.value()];
    }
    hkVector4f massVec;
    massVec.load<4, HK_IO_SIMD_ALIGNED>(motion->m_inverseInertia);
    hkSimdFloat32 invMass = massVec.getComponent<3>();
    frictionParams.m_chassis.m_linearVel.addMul(force, invMass);

    hkVector4f torque;
    torque.setMul(aerodynamicsDragInfo.m_aerodynamicsTorque, dt);
    hkVector4f localTorque;
    localTorque._setRotatedInverseDir(motion->m_orientation, torque);
    hkVector4f invInertia;
    invInertia.load<4, HK_IO_SIMD_ALIGNED>(motion->m_inverseInertia);
    hkVector4f localAng;
    localAng.setMul(invInertia, localTorque);
    hkVector4f worldAng;
    worldAng._setRotatedDir(motion->m_orientation, localAng);
    frictionParams.m_chassis.m_angularVel.add(worldAng);
}
}   // namespace ns_hknpVehicleInstance_applyAerodynamicDrag
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f99ee0  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:811
namespace ns_hknpVehicleInstance_applyVelocityDamping {
class hknpVehicleVelocityDamper : public hkReferencedObject
{};

class hknpVehicleDefaultVelocityDamper : public hknpVehicleVelocityDamper
{
public:
    hkReal m_normalSpinDamping;
    hkReal m_collisionSpinDamping;
    hkReal m_collisionThreshold;
};

class hkpVelocityAccumulator
{
public:
    hkUint8 m_accumulatorState[0x10];
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
};

struct hkpVehicleFrictionSolverParams
{
    hkUint8 m_axlesAndState[0xd0];
    hkpVelocityAccumulator m_chassis;
};

class hknpVehicleInstance : public hkReferencedObject
{
protected:
    void applyVelocityDamping(hkReal deltaTime, hkpVehicleFrictionSolverParams& params,
                              const hknpVehicleVelocityDamper* velocityDamper);
};

// src: PC_PDB_2019 0x141f99ee0
void hknpVehicleInstance::applyVelocityDamping(hkReal deltaTime, hkpVehicleFrictionSolverParams& params,
                                               const hknpVehicleVelocityDamper* velocityDamper)
{
    const hknpVehicleDefaultVelocityDamper* damper = static_cast<const hknpVehicleDefaultVelocityDamper*>(velocityDamper);
    hkVector4f& angularVelocity = params.m_chassis.m_angularVel;
    const hkReal spinSquared = angularVelocity.lengthSquared<3>().getReal();
    const hkReal threshold = damper->m_collisionThreshold;
    hkReal damping;
    if (spinSquared > threshold * threshold)
        damping = hkMath::max2(0.0f, 1.0f - deltaTime * damper->m_collisionSpinDamping);
    else
        damping = hkMath::max2(0.0f, 1.0f - deltaTime * damper->m_normalSpinDamping);

    hkSimdFloat32 dampingFactor;
    dampingFactor.setFromFloat(damping);
    angularVelocity.mul(dampingFactor);
}
}   // namespace ns_hknpVehicleInstance_applyVelocityDamping

// @f4 0x141f99f90  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:380
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hknpVehicleInstance_applySuspensionForces {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

struct hknpMotion {
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkHalf m_inverseInertia[4];
  __forceinline hkVector4f getInverseInertiaAndMass() const {
    hkVector4f inverse;
    inverse.load<4>(m_inverseInertia);
    return inverse;
  }
  __forceinline hkSimdFloat32 getInverseMass() const {
    return getInverseInertiaAndMass().getComponent<3>();
  }
  hknpBodyId m_firstAttachedBodyId;
  unsigned m_solverId;
  hkUint16 m_linearVelocityCage[3], m_integrationFactor, m_motionPropertiesId;
  hkUint16 m_maxLinearAccelerationDistancePerStep, m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
      m_previousStepAngularVelocity;
};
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
struct hknpBodyManager {
  hknpWorld* m_world;
  void *m_motionManager;
  hkArray<hknpBody> m_bodies;
  char m_state[168];
};
struct hknpMotionManager {
  hknpBodyManager *m_bodyManager;
  hkArray<hknpMotion> m_motions;
};
struct hknpWorld : hkReferencedObject {
  hknpBodyManager m_bodyManager;
  hknpMotionManager m_motionManager;
  char m_simulationState[1248];
  char m_worldSettings[192];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

  __forceinline const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return m_bodyManager.m_bodies[int(id.m_value)];
  }
  __forceinline const hknpMotion &getMotion(hknpMotionId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return m_motionManager.m_motions[int(id.m_value)];
  }
  __forceinline const hknpMotion &getBodyMotion(hknpBodyId id) const {
    return getMotion(getBody(id).m_motionId);
  }
};

struct hkpVelocityAccumulator {
  char m_contextData[16];
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
  hkRotationf m_coreFromWorld;
  hkVector4f m_scratch3;
};
struct hkpVehicleFrictionSolverAxleParams {
  hkVector4f m_contactPointWs, m_constraintNormalWs, m_forwardDirWs;
  hkpVelocityAccumulator *m_groundObject;
  hkpVelocityAccumulator *m_groundObjectAtLastIntegration;
  float m_frictionCoefficient, m_viscosityFrictionCoefficient, m_maxFrictionCoefficient;
  float m_wheelDownForce, m_forwardForce, m_slipVelocityFactor;
  hkBool m_wheelFixed;
};
struct hkpVehicleFrictionSolverParams {
  hkpVehicleFrictionSolverAxleParams m_axleParams[2];
  float m_maxVelocityForPositionalFriction;
  hkpVelocityAccumulator m_chassis, m_chassisAtLastIntegration;
};
struct hknpVehicleData : hkReferencedObject {
  struct WheelComponentParams {
    float m_radius, m_mass, m_width, m_friction, m_viscosityFriction, m_maxFriction, m_slipAngle,
        m_forceFeedbackMultiplier, m_maxContactBodyAcceleration;
    signed char m_axle;
  };
  hkVector4f m_gravity;
  unsigned char m_numWheels;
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
class hknpAction : public hkReferencedObject {
  hkUlong m_userData;
};
class hknpUnaryAction : public hknpAction {
protected:
  hknpBodyId m_bodyId;
};
class hknpVehicleInstance : public hknpUnaryAction {
  hknpWorld *m_world;
  hknpVehicleData *m_data;
  void *m_driverInput, *m_steering, *m_engine, *m_transmission, *m_brake;
  void *m_suspension, *m_aerodynamics, *m_wheelCollide, *m_tyreMarks, *m_velocityDamper;
  struct WheelInfo {
    hkContactPoint m_contactPoint;
    float m_contactFriction;
    hknpBodyId m_contactBodyId;
    unsigned m_contactShapeKey;
    hkVector4f m_hardPointWs, m_rayEndPointWs;
    float m_currentSuspensionLength;
    hkVector4f m_suspensionDirectionWs, m_spinAxisChassisSpace, m_spinAxisWs;
    hkQuaternionf m_steeringOrientationChassisSpace;
    float m_spinVelocity, m_noSlipIdealSpinVelocity, m_spinAngle, m_skidEnergyDensity,
        m_sideForce, m_forwardSlipVelocity, m_sideSlipVelocity;
  };
  hkArray<WheelInfo> m_wheelsInfo;

protected:
  void applySuspensionForces(float, const hkArray<float> &, hknpBodyId *const,
                             hkpVehicleFrictionSolverParams &, hkVector4f *);
};

static __forceinline hkVector4f rotateTorque(const hkRotationf &rotation,
                                             const hkVector4f &scaledTorque) {
  hkVector4f angularChange;
  hkVector4f axisX;
  axisX.setBroadcast<0>(scaledTorque);
  axisX.mul(rotation.getColumn<0>());
  hkVector4f axisY;
  axisY.setBroadcast<1>(scaledTorque);
  axisY.mul(rotation.getColumn<1>());
  hkVector4f axisZ;
  axisZ.setBroadcast<2>(scaledTorque);
  axisZ.mul(rotation.getColumn<2>());
  angularChange.setAdd(axisX, axisY);
  angularChange.add(axisZ);
  return angularChange;
}

// src: PC_PDB_2019 0x141f99f90
void hknpVehicleInstance::applySuspensionForces(float deltaTime,
                                                const hkArray<float> &suspensionForceAtWheel,
                                                hknpBodyId *const groundBody,
                                                hkpVehicleFrictionSolverParams &frictionParams,
                                                hkVector4f *suspensionForcesOnGround) {
  const hknpBody &chassis = m_world->getBody(m_bodyId);
  const hknpBody &chassisBody = m_world->getBody(m_bodyId);
  const hknpMotion &chassisMotion = m_world->getMotion(chassisBody.m_motionId);
  for (int i = 0; i < m_data->m_numWheels; ++i) {
    const WheelInfo &wheel = m_wheelsInfo[i];
    const hknpBodyId contact = wheel.m_contactBodyId;
    float force = suspensionForceAtWheel[i];
    hkSimdFloat32 strength;
    strength.setFromFloat(force * deltaTime);
    hkVector4f impulse;
    impulse.setMul(strength, wheel.m_contactPoint.m_separatingNormal);
    if (force > 0.0f) {
      frictionParams.m_chassis.m_linearVel.addMul(
          chassisMotion.getInverseMass(), impulse);
      hkVector4f arm, torque, localTorque, angularChange;
      arm.setSub(wheel.m_hardPointWs, chassisMotion.m_centerOfMassAndMassFactor);
      torque.setCross(arm, impulse);
      localTorque._setRotatedInverseDir(chassis.m_transform.getRotation(), torque);
      hkVector4f scaledTorque;
      scaledTorque.setMul(chassisMotion.getInverseInertiaAndMass(), localTorque);
      const hkRotationf &rotation = chassis.m_transform.getRotation();
      angularChange = rotateTorque(rotation, scaledTorque);
      frictionParams.m_chassis.m_angularVel.setAdd(angularChange,
                                                   frictionParams.m_chassis.m_angularVel);
    }
    if (contact.isValid()) {
      const hknpMotion &motion = m_world->getBodyMotion(contact);
      if (motion.m_solverId == 0)
        continue;
      const hkArray<hknpVehicleData::WheelComponentParams> &wheelParams = m_data->m_wheelParams;
      int axle = wheelParams[i].m_axle;
      const hkSimdFloat32 feedback =
          hkSimdFloat32::fromFloat(wheelParams[i].m_forceFeedbackMultiplier);
      impulse.mul(-feedback);
      hkSimdFloat32 invMass = motion.getInverseMass();
      hkSimdFloat32 mass;
      mass.setReciprocal<HK_ACC_MID, HK_DIV_SET_ZERO>(invMass);
      float limit = mass.getReal() * wheelParams[i].m_maxContactBodyAcceleration * deltaTime;
      const hkSimdFloat32 maxImpulse = hkSimdFloat32::fromFloat(limit);
      const hkSimdFloat32 lengthSq = impulse.lengthSquared<3>();
      if (!(maxImpulse * maxImpulse >= lengthSq))
        impulse.mul(maxImpulse * lengthSq.sqrtInverse());
      if (contact == groundBody[axle]) {
        hkpVelocityAccumulator *ground = frictionParams.m_axleParams[axle].m_groundObject;
        ground->m_linearVel.addMul(motion.getInverseMass(), impulse);
        hkVector4f arm, torque, localTorque, angularChange;
        arm.setSub(wheel.m_hardPointWs, motion.m_centerOfMassAndMassFactor);
        torque.setCross(arm, impulse);
        localTorque._setRotatedInverseDir(m_world->getBody(contact).m_transform.getRotation(),
                                          torque);
        hkVector4f scaledTorque;
        scaledTorque.setMul(motion.getInverseInertiaAndMass(), localTorque);
        const hkRotationf &rotation = m_world->getBody(contact).m_transform.getRotation();
        angularChange = rotateTorque(rotation, scaledTorque);
        hkVector4f &velocity = frictionParams.m_axleParams[axle].m_groundObject->m_angularVel;
        velocity.setAdd(angularChange, velocity);
        suspensionForcesOnGround[i].setZero();
      } else {
        suspensionForcesOnGround[i] = impulse;
      }
    } else {
      suspensionForcesOnGround[i].setZero();
    }
  }
}
}   // namespace ns_hknpVehicleInstance_applySuspensionForces
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f9a520  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:836
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpVehicleInstance_applyDampingToAxleAccumulators {
#define g_vectorfConstants g_vectorfConstants_2

class hknpShape;
struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint16 m_aabb[8];
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned m_broadPhaseId;
    unsigned char m_collisionProperties[24];
    hkUlong m_userData;
};
struct hknpMotion {
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkUint16 m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned m_solverId;
    hkUint16 m_linearVelocityCage[3], m_integrationFactor, m_motionPropertiesId;
    hkUint16 m_maxLinearAccelerationDistancePerStep, m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex, m_spaceSplitterWeight;
    hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
        m_previousStepAngularVelocity;
};
struct hknpMotionPropertiesLibrary {
    char m_signals[40];
    hkArray<hknpMotionProperties> m_entries;
};
class hknpThreadSafetyCheck {
  public:
    template <int Mode> struct Accessor;
    void acquireReadAccess();
    void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
    hknpThreadSafetyCheck& m_owner;
    Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
    ~Accessor() { m_owner.releaseReadAccess(); }
};
struct hknpBodyManager {
    hknpWorld* m_world;
    void* m_motionManager;
    hkArray<hknpBody> m_bodies;
    char m_state[168];
    const hknpBody& getBody(hknpBodyId id) const { return m_bodies[int(id.value())]; }
};
struct hknpMotionManager {
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
    const hknpMotion& getMotion(hknpMotionId id) const { return m_motions[int(id.value())]; }
};
struct hknpWorld {
    char m_referenceObject[16];
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    char m_simulationState[1248];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;
    char m_worldSettings[184];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId id) const {
        hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
        const hknpBody& body = m_bodyManager.getBody(id);
        return body;
    }
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const {
        hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
        const hknpMotion& motion = m_motionManager.getMotion(id);
        return motion;
    }
    __forceinline const hknpMotion& getBodyMotion(hknpBodyId id) const {
        return getMotion(getBody(id).m_motionId);
    }
    __forceinline const hknpMotionPropertiesLibrary& getMotionPropertiesLibrary() const {
        hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
        const hknpMotionPropertiesLibrary& props = *m_motionPropertiesLibrary;
        return props;
    }
};

struct hkpVelocityAccumulator {
    char m_contextData[16];
    hkVector4f m_linearVel, m_angularVel, m_invMasses;
    hkRotationf m_coreFromWorld;
    hkVector4f m_scratch3;
};
struct hkpVehicleFrictionSolverAxleParams {
    hkVector4f m_contactPointWs, m_constraintNormalWs, m_forwardDirWs;
    hkpVelocityAccumulator* m_groundObject;
    hkpVelocityAccumulator* m_groundObjectAtLastIntegration;
    float m_frictionCoefficient, m_viscosityFrictionCoefficient, m_maxFrictionCoefficient;
    float m_wheelDownForce, m_forwardForce, m_slipVelocityFactor;
    hkBool m_wheelFixed;
};
struct hkpVehicleFrictionSolverParams {
    hkpVehicleFrictionSolverAxleParams m_axleParams[2];
};
class hknpVehicleInstance {
    char m_action[32];
    hknpWorld* m_world;

  protected:
    void applyDampingToAxleAccumulators(float, hknpBodyId*, hkpVehicleFrictionSolverParams&, hkVector4f*,
                                        hkVector4f*);
};

// src: PC_PDB_2019 0x141f9a520
void hknpVehicleInstance::applyDampingToAxleAccumulators(float dt, hknpBodyId* groundBodyIds,
                                                         hkpVehicleFrictionSolverParams& frictionParams,
                                                         hkVector4f* originalLinearVels,
                                                         hkVector4f* originalAngularVels) {
    hkSimdFloat32 zero;
    zero.setZero();
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    const hkSimdFloat32 time = hkSimdFloat32::fromFloat(dt);
    if (groundBodyIds[0].isValid() && m_world->getBodyMotion(groundBodyIds[0]).m_solverId) {
        const hknpMotion& motion = m_world->getBodyMotion(groundBodyIds[0]);
        const hknpMotionProperties& props =
            m_world->getMotionPropertiesLibrary().m_entries[motion.m_motionPropertiesId];
        hkSimdFloat32 linear, angular;
        linear.setMax(zero, one - time * hkSimdFloat32::fromFloat(props.m_linearDamping));
        angular.setMax(zero, one - time * hkSimdFloat32::fromFloat(props.m_angularDamping));
        hkpVelocityAccumulator* acc = frictionParams.m_axleParams[0].m_groundObject;
        acc->m_linearVel.mul(linear);
        acc->m_angularVel.mul(angular);
        originalLinearVels[0] = acc->m_linearVel;
        originalAngularVels[0] = acc->m_angularVel;
        acc->m_angularVel._setRotatedDir(acc->m_coreFromWorld, acc->m_angularVel);
    }
    if (groundBodyIds[1].isValid() && !(m_world->getBody(groundBodyIds[1]).m_flags & 1) &&
        groundBodyIds[1] != groundBodyIds[0]) {
        const hknpMotion& motion = m_world->getBodyMotion(groundBodyIds[1]);
        const hknpMotionProperties& props =
            m_world->getMotionPropertiesLibrary().m_entries[motion.m_motionPropertiesId];
        hkSimdFloat32 linear, angular;
        linear.setMax(zero, one - time * hkSimdFloat32::fromFloat(props.m_linearDamping));
        angular.setMax(zero, one - time * hkSimdFloat32::fromFloat(props.m_angularDamping));
        hkpVelocityAccumulator* acc = frictionParams.m_axleParams[1].m_groundObject;
        acc->m_linearVel.mul(linear);
        acc->m_angularVel.mul(angular);
        originalLinearVels[1] = acc->m_linearVel;
        originalAngularVels[1] = acc->m_angularVel;
        acc->m_angularVel._setRotatedDir(acc->m_coreFromWorld, acc->m_angularVel);
    }
}
}   // namespace ns_hknpVehicleInstance_applyDampingToAxleAccumulators
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f9a870  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:895
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpVehicleInstance_applyDampingToChassisAccumulator {
#define g_vectorfConstants g_vectorfConstants_2

struct hknpMotionPropertiesIdBaseDiscriminant;



class hknpMotionPropertiesLibrary : public hkReferencedObject {
public:
    const hknpMotionProperties& getEntry(hknpMotionPropertiesId id) const { return m_entries[id.value()]; }

private:
    unsigned char m_entrySignals[0x18];
    hkArray<hknpMotionProperties> m_entries;
};


class hknpWorld : public hkReferencedObject {
public:
    const hknpMotionPropertiesLibrary* getMotionPropertiesLibrary() const
    {
        const ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_motionPropertiesLibrary;
    }

private:
    class ScopedReadAccess {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

    unsigned char m_stateBeforeMotionProperties[0x5c0];
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    unsigned char m_stateBeforeThreadSafety[0xb8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hkpVelocityAccumulator {
public:
    unsigned char m_header[0x10];
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_invMasses;
    hkMatrix3f m_coreFromWorld;
};

class hknpVehicleInstance : public hkReferencedObject {
protected:
    void applyDampingToChassisAccumulator(float deltaTime, hkpVelocityAccumulator& accumulator,
                                          const hknpMotion& motion);

private:
    unsigned char m_stateBeforeWorld[0x10];
    hknpWorld* m_world;
};

// src: PC_PDB_2019 0x141f9a870
void hknpVehicleInstance::applyDampingToChassisAccumulator(float deltaTime,
                                                          hkpVelocityAccumulator& accumulator,
                                                          const hknpMotion& motion)
{
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    hkSimdFloat32 zero;
    zero.setZero();
    const hkSimdFloat32 dt = hkSimdFloat32::fromFloat(deltaTime);
    const hknpMotionProperties& properties = m_world->getMotionPropertiesLibrary()->getEntry(motion.m_motionPropertiesId);
    const hkSimdFloat32 linearDamping = hkSimdFloat32::fromFloat(properties.m_linearDamping);
    const hkSimdFloat32 angularDamping = hkSimdFloat32::fromFloat(properties.m_angularDamping);
    hkSimdFloat32 linearScale, angularScale;
    linearScale.setMax(zero, one - linearDamping * dt);
    angularScale.setMax(zero, one - angularDamping * dt);
    accumulator.m_linearVel.mul(linearScale);
    accumulator.m_angularVel.mul(angularScale);
    accumulator.m_angularVel._setRotatedDir(accumulator.m_coreFromWorld, accumulator.m_angularVel);
}
}   // namespace ns_hknpVehicleInstance_applyDampingToChassisAccumulator
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f9a9d0  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:612
namespace ns_hknpVehicleInstance_applyFrictionSolver {
extern const float real_3f800000;
struct hkpVehicleStepInfo { float m_deltaTime; float m_invDeltaTime; };
struct hkpVehicleFrictionDescription { char unk[8]; };
struct hkpVehicleFrictionSolverParams { char unk[8]; };
struct hknpVehicleData { char unk00[0xb0]; hkpVehicleFrictionDescription m_frictionDescription; };
void hkVehicleFrictionApplyVehicleFriction(const hkpVehicleStepInfo&, const hkpVehicleFrictionDescription&, hkpVehicleFrictionSolverParams&, hkpVehicleFrictionStatus&);
class hknpWorld;
class hknpVehicleInstance
{
public:
    virtual void v0();
    char unk08[0x18];
    hknpWorld* m_world;
    hknpVehicleData* m_data;
    char unk30[0x60];
    hkpVehicleFrictionStatus m_frictionStatus;
    void applyFrictionSolver(float deltaTime, hkpVehicleFrictionSolverParams& frictionParams);
};
// src: PC_PDB_2019 0x141f9a9d0
void hknpVehicleInstance::applyFrictionSolver(float deltaTime, hkpVehicleFrictionSolverParams& frictionParams)
{
    hkpVehicleStepInfo vehStepInfo;
    vehStepInfo.m_deltaTime = deltaTime;
    vehStepInfo.m_invDeltaTime = real_3f800000 / deltaTime;
    hkVehicleFrictionApplyVehicleFriction(vehStepInfo, m_data->m_frictionDescription, frictionParams, m_frictionStatus);
}
}   // namespace ns_hknpVehicleInstance_applyFrictionSolver

// @f4 0x141f9aa20  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:635
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpVehicleInstance_calcChassisVelocities {
#define g_vectorfConstants g_vectorfConstants_2

struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdDiscriminant;



class hknpBodyManager {
public:
    hkUint8 m_bodyOwnership[0x10];
    hkArray<hknpBody> m_bodies;
    hkUint8 m_remainingBodyManagementState[0xa8];
};

class hknpMotionManager {
public:
    hkUint8 m_motionOwnership[8];
    hkArray<hknpMotion> m_motions;
    hkUint8 m_remainingMotionManagementState[0x30];
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    class ScopedReadAccess {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

private:
    hkUint8 m_accessState[0x40];
};

class hknpWorld : public hkReferencedObject {
public:
    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_motionManager.m_motions[motionId.value()];
    }

private:
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hkUint8 m_simulationState[0x570];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hkpVelocityAccumulator {
public:
    hkUint8 m_accumulatorState[0x10];
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
};

class hknpVehicleInstance : public hkReferencedObject {
public:
    struct StepResults {
        hkVector4f m_chassisLinearVel;
        hkVector4f m_chassisAngularVel;
    };

protected:
    void calcChassisVelocities(hkpVelocityAccumulator& chassisAccum, StepResults& stepResults);

private:
    hkUint8 m_actionState[8];
    hknpBodyId m_chassisBodyId;
    hknpWorld* m_world;
};

// src: PC_PDB_2019 0x141f9aa20
void hknpVehicleInstance::calcChassisVelocities(hkpVelocityAccumulator& accumulatorForChassis, StepResults& vehicleResults)
{
    const hknpBody& chassisBody = m_world->getBody(m_chassisBodyId);
    const hknpMotion& chassisMotion = m_world->getMotion(chassisBody.m_motionId);
    const hkQuaternionf chassisOrientation = chassisMotion.m_orientation;
    vehicleResults.m_chassisLinearVel = accumulatorForChassis.m_linearVel;
    vehicleResults.m_chassisAngularVel._setRotatedDir(chassisOrientation, accumulatorForChassis.m_angularVel);
}
}   // namespace ns_hknpVehicleInstance_calcChassisVelocities
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f9ae20  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:697
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hknpVehicleInstance_applyResultsToWheelInfo {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

struct hknpBodyIdBaseDiscriminant {};
struct hknpMotionIdBaseDiscriminant {};

class hknpBody
{
public:
	hkTransformf m_transform;
	int m_flags;
	unsigned int m_collisionFilterInfo;
	hknpShape* m_shape;
	unsigned char unknown050[0x10];
	unsigned int m_id;
	unsigned int m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned char unknown06c[0x24];
};
class hknpMotion
{
public:
	unsigned char unknown000[0x2c];
	unsigned int m_solverId;
	unsigned char unknown030[0x50];
};
class hknpThreadSafetyCheck
{
public:
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	void acquireReadAccess();
	void releaseReadAccess();
	template <int ACCESS>
	struct Accessor
	{
		Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
		~Accessor() { m_owner.releaseReadAccess(); }
		hknpThreadSafetyCheck& m_owner;
	};
	State m_state;
	unsigned char unknown004[4];
	unsigned char unknown008[0x28];
	hkBool m_enabled;
	unsigned char unknown031[7];
};
class hknpWorld
{
public:
	unsigned char unknown000[0x20];
	hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
	unsigned char unknown030[0xb0];
	hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
	unsigned char unknown0f0[0x5a0];
	mutable hknpThreadSafetyCheck m_threadSafetyCheck;
	const hknpBody& getBody(hknpBodyId bodyId) const
	{
		hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
		return m_bodies[(int)bodyId.valueUnchecked()];
	}
	const hknpMotion& getMotion(hknpMotionId motionId) const
	{
		hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
		return m_motions[(int)motionId.valueUnchecked()];
	}
};

struct hkContactPoint
{
	hkVector4f m_position;
	hkVector4f m_separatingNormal;
};
class hkpVelocityAccumulator
{
public:
	enum hkpAccumulatorType { HK_RIGID_BODY, HK_KEYFRAMED_RIGID_BODY, HK_NO_GRAVITY_RIGID_BODY, HK_END };
	enum hkpAccumulatorContext { ACCUMULATOR_CONTEXT_BUILD_JACOBIANS, ACCUMULATOR_CONTEXT_SOLVER };
	hkEnum<hkpAccumulatorType, hkUint8> m_type;
	hkEnum<hkpAccumulatorContext, hkUint8> m_context;
	hkUint32 m_deactivationClass;
	hkReal m_gravityFactor;
	hkVector4f m_linearVel;
	hkVector4f m_angularVel;
	hkVector4f m_invMasses;
	hkVector4f m_scratch0;
	hkVector4f m_scratch1;
	hkVector4f m_scratch2;
	hkVector4f m_scratch3;
	const hkMatrix3f& getCoreFromWorldMatrix() const { return *reinterpret_cast<const hkMatrix3f*>(&m_scratch0); }
};
struct hkpVehicleFrictionSolverAxleParams
{
	hkVector4f m_contactPointWs;
	hkVector4f m_constraintNormalWs;
	hkVector4f m_forwardDirWs;
	hkpVelocityAccumulator* m_groundObject;
	hkpVelocityAccumulator* m_groundObjectAtLastIntegration;
	float m_frictionCoefficient;
	float m_viscosityFrictionCoefficient;
	float m_maxFrictionCoefficient;
	float m_wheelDownForce;
	float m_forwardForce;
	float m_slipVelocityFactor;
	hkUint8 m_wheelFixed;
};
struct hkpVehicleFrictionSolverParams
{
	hkpVehicleFrictionSolverAxleParams m_axleParams[2];
	float m_maxVelocityForPositionalFriction;
	hkpVelocityAccumulator m_chassis;
	hkpVelocityAccumulator m_chassisAtLastIntegration;
};
class hknpVehicleData
{
public:
	struct WheelComponentParams
	{
		float m_radius;
		float m_mass;
		float m_width;
		float m_friction;
		float m_viscosityFriction;
		float m_maxFriction;
		float m_slipAngle;
		float m_forceFeedbackMultiplier;
		float m_maxContactBodyAcceleration;
		signed char m_axle;
		unsigned char unknown025[3];
	};
	unsigned char unknown000[0x10];
	hkVector4f m_gravity;
	signed char m_numWheels;
	unsigned char unknown021[0xf];
	hkMatrix3f m_chassisOrientation;
	unsigned char unknown060[0x30];
	hkArray<WheelComponentParams, hkContainerHeapAllocator> m_wheelParams;
	hkArray<signed char, hkContainerHeapAllocator> m_numWheelsPerAxle;
	unsigned char unknown0b0[0x100];
};
class hknpUnaryAction
{
public:
	unsigned char unknown000[0x18];
	hknpBodyId m_bodyId;
};
class hknpVehicleDriverInput;
class hknpVehicleSteering;
class hknpVehicleEngine;
class hknpVehicleTransmission;
class hknpVehicleBrake;
class hknpVehicleSuspension;
class hknpVehicleAerodynamics;
class hknpVehicleWheelCollide;
class hknpTyremarksInfo;
class hknpVehicleVelocityDamper;
class hknpVehicleDriverInputStatus;
class hknpVehicleInstance : public hknpUnaryAction
{
public:
	struct WheelInfo
	{
		hkContactPoint m_contactPoint;
		float m_contactFriction;
		hknpBodyId m_contactBodyId;
		unsigned int m_contactShapeKey;
		unsigned char unknown02c[4];
		hkVector4f m_hardPointWs;
		hkVector4f m_rayEndPointWs;
		float m_currentSuspensionLength;
		unsigned char unknown054[0xc];
		hkVector4f m_suspensionDirectionWs;
		hkVector4f m_spinAxisChassisSpace;
		hkVector4f m_spinAxisWs;
		hkQuaternionf m_steeringOrientationChassisSpace;
		float m_spinVelocity;
		float m_noSlipIdealSpinVelocity;
		float m_spinAngle;
		float m_skidEnergyDensity;
		float m_sideForce;
		float m_forwardSlipVelocity;
		float m_sideSlipVelocity;
	};
	hknpWorld* const m_world;
	hknpVehicleData* m_data;
	hknpVehicleDriverInput* m_driverInput;
	hknpVehicleSteering* m_steering;
	hknpVehicleEngine* m_engine;
	hknpVehicleTransmission* m_transmission;
	hknpVehicleBrake* m_brake;
	hknpVehicleSuspension* m_suspension;
	hknpVehicleAerodynamics* m_aerodynamics;
	hknpVehicleWheelCollide* m_wheelCollide;
	hknpTyremarksInfo* m_tyreMarks;
	hknpVehicleVelocityDamper* m_velocityDamper;
	hkArray<WheelInfo, hkContainerHeapAllocator> m_wheelsInfo;
	hkpVehicleFrictionStatus m_frictionStatus;
	hknpVehicleDriverInputStatus* m_deviceStatus;
	hkArray<hkBool, hkContainerHeapAllocator> m_isFixed;
protected:
	void applyResultsToWheelInfo(float deltaTime, hknpBodyId* const groundBodyIds, const hkpVehicleFrictionSolverParams& frictionParams);
};

// Q14: Multiply the velocity by the direction first, then sum the three lanes.
static __forceinline float dot3(const __m128& direction, const hkVector4f& velocity)
{
    __m128 v = _mm_mul_ps(velocity.m_quad, direction);
    __m128 x = _mm_shuffle_ps(v, v, 0);
    __m128 y = _mm_shuffle_ps(v, v, 85);
    __m128 z = _mm_shuffle_ps(v, v, 170);
    return _mm_cvtss_f32(_mm_add_ps(_mm_add_ps(x, y), z));
}

// src: PC_PDB_2019 0x141f9ae20
void hknpVehicleInstance::applyResultsToWheelInfo(float deltaTime, hknpBodyId* const groundBodyIds, const hkpVehicleFrictionSolverParams& frictionParams)
{
    hkVector4f forward_ws;
    for (int w_it = 0; w_it < m_data->m_numWheels; ++w_it)
    {
        WheelInfo& wheelInfo = m_wheelsInfo[w_it];
        // Q14: Extend the signed axle once and narrow it for both array lookups.
        const hkLong axle = m_data->m_wheelParams[w_it].m_axle;
        const hkpVehicleFrictionStatus::AxisStatus& axisStatus = m_frictionStatus.m_axis[axle];
        // L0475: bind the axle entry before the world queries, but read it only for a free wheel.
        const hknpBodyId& groundId = groundBodyIds[static_cast<int>(axle)];
        const hknpBodyId groundBody = wheelInfo.m_contactBodyId;
        bool groundIsStatic = false;
        if (groundBody.isValid())
        {
            const hknpWorld* world = m_world;
            if (world->getMotion(world->getBody(groundBody).m_motionId).m_solverId == 0)
            {
                groundIsStatic = true;
            }
        }

        wheelInfo.m_skidEnergyDensity = groundIsStatic ? axisStatus.m_skid_energy_density : 0.0f;
        wheelInfo.m_sideForce = axisStatus.m_side_force;
        wheelInfo.m_sideSlipVelocity = axisStatus.m_side_slip_velocity;
        wheelInfo.m_forwardSlipVelocity = axisStatus.m_forward_slip_velocity;

        forward_ws.setRotatedDir(m_world->getBody(m_bodyId).m_transform.getRotation(),
                              m_data->m_chassisOrientation.getColumn<1>());
        // L0434: use the aligned load for the rotated direction shared by both projections.
        __m128 direction = _mm_load_ps(reinterpret_cast<const float*>(&forward_ws));
        hkReal chassisVel = dot3(direction, frictionParams.m_chassis.m_linearVel);

        if (!m_isFixed[w_it])
        {
            if (groundId.isValid())
            {
                const hkpVelocityAccumulator* ground = frictionParams.m_axleParams[static_cast<int>(axle)].m_groundObject;
                direction = _mm_mul_ps(direction, ground->m_linearVel.m_quad);
                const __m128 x = _mm_shuffle_ps(direction, direction, 0);
                const __m128 y = _mm_shuffle_ps(direction, direction, 85);
                const __m128 z = _mm_shuffle_ps(direction, direction, 170);
                chassisVel -= _mm_cvtss_f32(_mm_add_ps(_mm_add_ps(x, y), z));
            }
            wheelInfo.m_noSlipIdealSpinVelocity = chassisVel / m_data->m_wheelParams[w_it].m_radius;
            wheelInfo.m_spinVelocity = (chassisVel + wheelInfo.m_forwardSlipVelocity) / m_data->m_wheelParams[w_it].m_radius;
            wheelInfo.m_spinAngle += wheelInfo.m_spinVelocity * deltaTime;
        }
        else
        {
            wheelInfo.m_spinVelocity = 0.0f;
            wheelInfo.m_noSlipIdealSpinVelocity = 0.0f;
        }
    }
}
}   // namespace ns_hknpVehicleInstance_applyResultsToWheelInfo
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x141f9b100  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:1123
namespace ns_hknpVehicleInstance_buildAccumulator {
class hknpMotion
{
public:
    void getAngularVelocity(hkVector4f& angularVelocityOut) const;

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    unsigned int m_firstAttachedBodyId;
    unsigned int m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    unsigned short m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
};

class hkpVelocityAccumulator
{
public:
    enum hkpAccumulatorType
    {
        HK_RIGID_BODY,
        HK_KEYFRAMED_RIGID_BODY,
        HK_NO_GRAVITY_RIGID_BODY
    };

    enum hkpAccumulatorContext
    {
        ACCUMULATOR_CONTEXT_BUILD_JACOBIANS,
        ACCUMULATOR_CONTEXT_SOLVER
    };

    unsigned char m_type;
    unsigned char m_context;
    unsigned short m_pad02;
    unsigned int m_deactivationClass;
    float m_gravityFactor;
    unsigned int m_pad0c;
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_invMasses;
    hkVector4f m_scratch0;
    hkVector4f m_scratch1;
    hkVector4f m_scratch2;
    hkVector4f m_scratch3;
};

class hknpVehicleInstance
{
protected:
    void buildAccumulator(hknpMotion const& motion, hkTransformf const& transform, hkpVelocityAccumulator& accumulatorOut);
};

// src: PC_PDB_2019 0x141f9b100
void hknpVehicleInstance::buildAccumulator(hknpMotion const& motion, hkTransformf const& transform, hkpVelocityAccumulator& accumulatorOut)
{
    accumulatorOut.m_type = hkpVelocityAccumulator::HK_RIGID_BODY;
    accumulatorOut.m_context = hkpVelocityAccumulator::ACCUMULATOR_CONTEXT_BUILD_JACOBIANS;

    hkMatrix3f invRot;
    invRot._setTranspose(transform.getRotation());
    accumulatorOut.m_scratch0 = invRot.getColumn<0>();
    accumulatorOut.m_scratch1 = invRot.getColumn<1>();
    accumulatorOut.m_scratch2 = invRot.getColumn<2>();

    accumulatorOut.m_invMasses.load<4>(motion.m_inverseInertia);
    accumulatorOut.m_linearVel = motion.m_linearVelocity;
    accumulatorOut.m_scratch3 = motion.m_centerOfMassAndMassFactor;

    motion.getAngularVelocity(accumulatorOut.m_angularVel);

    accumulatorOut.m_gravityFactor = 1.0f;
    accumulatorOut.m_deactivationClass = 0;
}
}   // namespace ns_hknpVehicleInstance_buildAccumulator

// @f4 0x141f9b190  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:39
namespace ns_getMotion_hknpVehicleInstance {

// scoped read access on the world's thread-safety check (stand-in name)
struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct hknpBodyId { int m_serialAndIndex; };
struct hknpMotionId { int m_value; };

struct hknpBody
{
    char pad00[0x68];
    hknpMotionId m_motionId;    // 0x68
    char pad6c[0x90 - 0x6c];
};


class hknpWorld
{
public:
    const hknpBody& getBody(hknpBodyId id) const
    {
        ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return m_bodies[id.m_serialAndIndex];
    }

    const hknpMotion& getMotion(hknpMotionId id) const
    {
        ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return m_motions[id.m_value];
    }

    char pad0[0x20];
    hknpBody* m_bodies;                         // 0x20 (m_bodyManager.m_bodies)
    char pad28[0xe0 - 0x28];
    hknpMotion* m_motions;                      // 0xe0 (m_motionManager.m_motions)
    char padE8[0x690 - 0xe8];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 0x141f9b190
const hknpMotion* getMotion_hknpVehicleInstance(const hknpWorld* world, hknpBodyId bodyId)
{
//@@BODY
    const hknpBody& body = world->getBody(bodyId);
    return &world->getMotion(body.m_motionId);
}
}   // namespace ns_getMotion_hknpVehicleInstance

// @f4 0x141f9b230  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hknpVehicleWheelCollide_CollisionDetectionWheelOutput {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_hknpVehicleWheelCollide_CollisionDetectionWheelOutput(int n)
{
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(n * 64);
}
}   // namespace ns_hkAllocateStack_hknpVehicleWheelCollide_CollisionDetectionWheelOutput

// @f4 0x141f9b280  Havok/common/base/memory/router/hkMemoryRouter.h:385
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int numBytes);


void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int numBytes);  // src: reasoned

extern DWORD hkMemoryRouter_s_memoryRouter;  // src: reasoned


// src: PC_PDB_2019 0x141f9b280
void hkDeallocateStack_hknpVehicleWheelCollide_CollisionDetectionWheelOutput(hkbGeneratorOutput* ptr, int n) {
    int bytes = (n * 64 + 127) & ~127;
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    stack->fastBlockFree(ptr, bytes);
}

// @f4 0x141f9b3f0  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hknpVehicleWheelCollide_CollisionDetectionWheelOutput_ctor {
namespace hknpVehicleWheelCollide
{
// src: PC_PDB_2019 0x141f9b3f0
struct CollisionDetectionWheelOutput
{
    float m_values[16];
};
}

template <class T> class hkLocalArray;

// src: PC_PDB_2019 0x141f9b3f0
class hkLifoAllocator
{
    template <class T> friend class hkLocalArray;

public:
    char m_reserved[0x10];
    int m_slabSize;     // +0x10
    char* m_cursor;     // +0x18
    char* m_slabEnd;    // +0x20

protected:
    void* allocateFromNewSlab(int size);
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

// src: PC_PDB_2019 0x141f9b3f0
template <class T>
class hkLocalArray
{
public:
    hkLocalArray(int capacity);

    T* m_data;              // +0x00
    int m_size;             // +0x08
    int m_capacity;         // +0x0c
    T* m_localMemory;       // +0x10
    int m_initialCapacity;  // +0x18
};

// src: PC_PDB_2019 0x141f9b3f0
template <>
hkLocalArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>::hkLocalArray(int capacity)
{
    typedef hknpVehicleWheelCollide::CollisionDetectionWheelOutput T;
    m_capacity = 0x80000000;
    m_initialCapacity = capacity;
    m_data = 0;
    m_size = 0;

    void* memory = 0;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int size = (capacity * (int)sizeof(T) + 0x7f) & ~0x7f;
        char* cursor = allocator->m_cursor;
        char* next = cursor + size;
        if (size > allocator->m_slabSize || next > allocator->m_slabEnd)
            cursor = (char*)allocator->allocateFromNewSlab(size);
        else
            allocator->m_cursor = next;
        memory = cursor;
    }

    m_data = (T*)memory;
    m_localMemory = (T*)memory;
    m_capacity = capacity | 0x80000000;
}
}   // namespace ns_hkLocalArray_hknpVehicleWheelCollide_CollisionDetectionWheelOutput_ctor

// @f4 0x141f9b550  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpVehicleWheelCollide {
// src: PC_PDB_2019 0x140060630 (twin 0x141f9b550)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hknpVehicleWheelCollide

// @f4 0x141f9b5c0  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_float_32_hkContainerHeapAllocator_dtor_hknpVehicleInstance {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkInplaceArray_float_32_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_float_32_hkContainerHeapAllocator_dtor_hknpVehicleInstance

// @f4 0x141f9b620  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_hkBool_32_hkContainerHeapAllocator_dtor {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkInplaceArray_hkBool_32_hkContainerHeapAllocator_dtor(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_hkBool_32_hkContainerHeapAllocator_dtor

// @f4 0x141f9b680  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hknpVehicleWheelCollide_CollisionDetectionWheelOutput_dtor {
// src: placeholder name for hkLocalArray destructor hkLocalArray_hknpVehicleWheelCollide_CollisionDetectionWheelOutput_dtor (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocator {
    virtual void v0(); virtual void blockAlloc(); virtual void blockFree(); virtual void bufAlloc();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocator { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub();
};
hkLocalArrayStub::~hkLocalArrayStub()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (1 << 6) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocator &>(hkContainerHeapAllocator_s_alloc).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (1 << 6));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkLocalArray_hknpVehicleWheelCollide_CollisionDetectionWheelOutput_dtor

// @f4 0x141f9b740
namespace ns_hknpVehicleSteering_SteeringAnglesOutput_dtor {
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

struct SteeringAnglesOutput {
    void* unk00;
    void* m_wheelsSteeringAngle_m_data;
    uint32_t m_wheelsSteeringAngle_m_size;
    int32_t m_wheelsSteeringAngle_m_capacityAndFlags;
};

void hknpVehicleSteering_SteeringAnglesOutput_dtor(SteeringAnglesOutput* buffer)
{
    int32_t count = buffer->m_wheelsSteeringAngle_m_capacityAndFlags;
    buffer->m_wheelsSteeringAngle_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->Deallocate(buffer->m_wheelsSteeringAngle_m_data, bytes);
    }
    buffer->m_wheelsSteeringAngle_m_data = 0;
    buffer->m_wheelsSteeringAngle_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hknpVehicleSteering_SteeringAnglesOutput_dtor

// @f4 0x141f9b7b0
namespace ns_hknpVehicleBrake_WheelBreakingOutput_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];


template <typename T>
struct hkInplaceArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    uint8_t pad10[0x90 - sizeof(T*) - 2 * sizeof(int)];

    void clearAndDeallocate()
    {
        int capacityAndFlags = m_capacityAndFlags;
        m_size = 0;
        if (capacityAndFlags >= 0)
        {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufFree(m_data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

namespace hknpVehicleBrake
{

struct WheelBreakingOutput
{
    hkInplaceArray<float> m_brakingTorque;
    hkInplaceArray<bool> m_isFixed;
    float m_wheelsTimeSinceMaxPedalInput;

    ~WheelBreakingOutput();
};

// src: PC_PDB_2019 0x141f9b7b0
WheelBreakingOutput::~WheelBreakingOutput()
{
    m_isFixed.clearAndDeallocate();
    m_brakingTorque.clearAndDeallocate();
}

}
}   // namespace ns_hknpVehicleBrake_WheelBreakingOutput_dtor

// @f4 0x141f9b8e0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hknpVehicleWheelCollide {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f9b8e0)


struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpVehicleWheelCollide

// @f4 0x141f9b940  Havok/common/base/container/array/hkarray.inl:76
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hknpVehicleInstance_WheelInfo_reserve(LocalHashTable* table, LocalHashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, key, (HashTable*)table, capacity, 0xC0);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x141f9b990  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hknpVehicleInstance_WheelInfo_setSize {
struct Elem {
    uint8_t unk00[192];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f9b990
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hknpVehicleInstance_WheelInfo_setSize

// @f4 0x141f9b9f0  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.inl:21
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpVehicleInstance_accessChassisMotion {
#define g_vectorfConstants g_vectorfConstants_2



struct hkPackedUnitVector3 {
    unsigned short m_values[3];
};




struct hknpMotionId {unsigned value;};
class hknpThreadSafetyCheck {public:void acquireReadAccess();void releaseReadAccess();void acquireWriteAccess();void releaseWriteAccess();};
struct ReadAccess { hknpThreadSafetyCheck& check; ReadAccess(hknpThreadSafetyCheck& c):check(c){check.acquireReadAccess();} ~ReadAccess(){check.releaseReadAccess();} };
struct WriteAccess {hknpThreadSafetyCheck& check; WriteAccess(hknpThreadSafetyCheck& c):check(c){check.acquireWriteAccess();} ~WriteAccess(){check.releaseWriteAccess();}};
struct hknpBody { unsigned __int64 field00; unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; hknpMotionId motionId; unsigned field6c; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; };
class hknpWorld { public:  unsigned __int64 field00; unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; hknpBody* bodies;  unsigned __int64 field028; unsigned __int64 field030; unsigned __int64 field038; unsigned __int64 field040; unsigned __int64 field048; unsigned __int64 field050; unsigned __int64 field058; unsigned __int64 field060; unsigned __int64 field068; unsigned __int64 field070; unsigned __int64 field078; unsigned __int64 field080; unsigned __int64 field088; unsigned __int64 field090; unsigned __int64 field098; unsigned __int64 field0a0; unsigned __int64 field0a8; unsigned __int64 field0b0; unsigned __int64 field0b8; unsigned __int64 field0c0; unsigned __int64 field0c8; unsigned __int64 field0d0; unsigned __int64 field0d8; hknpMotion* motions; unsigned __int64 field0e8; unsigned __int64 field0f0; unsigned __int64 field0f8; unsigned __int64 field100; unsigned __int64 field108; unsigned __int64 field110; unsigned __int64 field118; unsigned __int64 field120; unsigned __int64 field128; unsigned __int64 field130; unsigned __int64 field138; unsigned __int64 field140; unsigned __int64 field148; unsigned __int64 field150; unsigned __int64 field158; unsigned __int64 field160; unsigned __int64 field168; unsigned __int64 field170; unsigned __int64 field178; unsigned __int64 field180; unsigned __int64 field188; unsigned __int64 field190; unsigned __int64 field198; unsigned __int64 field1a0; unsigned __int64 field1a8; unsigned __int64 field1b0; unsigned __int64 field1b8; unsigned __int64 field1c0; unsigned __int64 field1c8; unsigned __int64 field1d0; unsigned __int64 field1d8; unsigned __int64 field1e0; unsigned __int64 field1e8; unsigned __int64 field1f0; unsigned __int64 field1f8; unsigned __int64 field200; unsigned __int64 field208; unsigned __int64 field210; unsigned __int64 field218; unsigned __int64 field220; unsigned __int64 field228; unsigned __int64 field230; unsigned __int64 field238; unsigned __int64 field240; unsigned __int64 field248; unsigned __int64 field250; unsigned __int64 field258; unsigned __int64 field260; unsigned __int64 field268; unsigned __int64 field270; unsigned __int64 field278; unsigned __int64 field280; unsigned __int64 field288; unsigned __int64 field290; unsigned __int64 field298; unsigned __int64 field2a0; unsigned __int64 field2a8; unsigned __int64 field2b0; unsigned __int64 field2b8; unsigned __int64 field2c0; unsigned __int64 field2c8; unsigned __int64 field2d0; unsigned __int64 field2d8; unsigned __int64 field2e0; unsigned __int64 field2e8; unsigned __int64 field2f0; unsigned __int64 field2f8; unsigned __int64 field300; unsigned __int64 field308; unsigned __int64 field310; unsigned __int64 field318; unsigned __int64 field320; unsigned __int64 field328; unsigned __int64 field330; unsigned __int64 field338; unsigned __int64 field340; unsigned __int64 field348; unsigned __int64 field350; unsigned __int64 field358; unsigned __int64 field360; unsigned __int64 field368; unsigned __int64 field370; unsigned __int64 field378; unsigned __int64 field380; unsigned __int64 field388; unsigned __int64 field390; unsigned __int64 field398; unsigned __int64 field3a0; unsigned __int64 field3a8; unsigned __int64 field3b0; unsigned __int64 field3b8; unsigned __int64 field3c0; unsigned __int64 field3c8; unsigned __int64 field3d0; unsigned __int64 field3d8; unsigned __int64 field3e0; unsigned __int64 field3e8; unsigned __int64 field3f0; unsigned __int64 field3f8; unsigned __int64 field400; unsigned __int64 field408; unsigned __int64 field410; unsigned __int64 field418; unsigned __int64 field420; unsigned __int64 field428; unsigned __int64 field430; unsigned __int64 field438; unsigned __int64 field440; unsigned __int64 field448; unsigned __int64 field450; unsigned __int64 field458; unsigned __int64 field460; unsigned __int64 field468; unsigned __int64 field470; unsigned __int64 field478; unsigned __int64 field480; unsigned __int64 field488; unsigned __int64 field490; unsigned __int64 field498; unsigned __int64 field4a0; unsigned __int64 field4a8; unsigned __int64 field4b0; unsigned __int64 field4b8; unsigned __int64 field4c0; unsigned __int64 field4c8; unsigned __int64 field4d0; unsigned __int64 field4d8; unsigned __int64 field4e0; unsigned __int64 field4e8; unsigned __int64 field4f0; unsigned __int64 field4f8; unsigned __int64 field500; unsigned __int64 field508; unsigned __int64 field510; unsigned __int64 field518; unsigned __int64 field520; unsigned __int64 field528; unsigned __int64 field530; unsigned __int64 field538; unsigned __int64 field540; unsigned __int64 field548; unsigned __int64 field550; unsigned __int64 field558; unsigned __int64 field560; unsigned __int64 field568; unsigned __int64 field570; unsigned __int64 field578; unsigned __int64 field580; unsigned __int64 field588; unsigned __int64 field590; unsigned __int64 field598; unsigned __int64 field5a0; unsigned __int64 field5a8; unsigned __int64 field5b0; unsigned __int64 field5b8; unsigned __int64 field5c0; unsigned __int64 field5c8; unsigned __int64 field5d0; unsigned __int64 field5d8; unsigned __int64 field5e0; unsigned __int64 field5e8; unsigned __int64 field5f0; unsigned __int64 field5f8; unsigned __int64 field600; unsigned __int64 field608; unsigned __int64 field610; unsigned __int64 field618; unsigned __int64 field620; unsigned __int64 field628; unsigned __int64 field630; unsigned __int64 field638; unsigned __int64 field640; unsigned __int64 field648; unsigned __int64 field650; unsigned __int64 field658; unsigned __int64 field660; unsigned __int64 field668; unsigned __int64 field670; unsigned __int64 field678; unsigned __int64 field680; unsigned __int64 field688; mutable hknpThreadSafetyCheck threadSafety; hknpMotion& accessMotion(hknpMotionId id) { WriteAccess access(threadSafety); return motions[static_cast<int>(id.value)]; } const hknpBody& getBody(hknpBodyId id) const { ReadAccess access(threadSafety); return bodies[static_cast<int>(id.m_value)]; } };

struct hknpVehicleInstance:hkReferencedObject {unsigned __int64 field10;hknpBodyId chassisId;unsigned field1c;hknpWorld* world; hknpMotion& accessChassisMotion();};
// src: PC_PDB_2019 0x141f9b9f0
hknpMotion& hknpVehicleInstance::accessChassisMotion() {return world->accessMotion(world->getBody(chassisId).motionId);}
}   // namespace ns_hknpVehicleInstance_accessChassisMotion
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f9baa0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpVehicleWheelCollide {
// src: PC_PDB_2019 0x140060630 (twin 0x141f9baa0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpVehicleWheelCollide

// @f4 0x141f9bc30  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hknpVehicleInstance_WheelInfo_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[192];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f9bc30
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hknpVehicleInstance_WheelInfo_hkContainerHeapAllocator_setSize
