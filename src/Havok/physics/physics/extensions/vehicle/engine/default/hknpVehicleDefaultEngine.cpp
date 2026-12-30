// Functions of Havok/physics/physics/extensions/vehicle/engine/default/hknpVehicleDefaultEngine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include "shared/hkpVehicleFrictionStatus.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSignal2.h"
#include "hkAabb16.h"
#include "shared/hkSignal.h"
#include "shared/hkSlot.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpSimulation.h"
#include "hknpSolverInfo.h"
#include "shared/hknpStepInput.h"
#include "shared/hknpThreadSafetyCheck.h"

// @f4 0x141f964f0  Havok/physics/physics/extensions/vehicle/engine/default/hknpVehicleDefaultEngine.cpp:29
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?calcEngineInfo@hknpVehicleDefaultEngine@@UEAAXMPEBVhknpVehicleInstance@@AEBUFilteredDriverInputOutput@hknpVehicleDriverInput@@AEBUTransmissionOutput@hknpVehicleTransmission@@AEAUEngineOutput@hknpVehicleEngine@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/Vehicle/Engine/Default/hknpVehicleDefaultEngine.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, class T2> struct hkSignal3;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class Stream;
}
class hkContactPoint;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
class hknpAction;
class hknpActionManager;
struct hknpBodyCinfo;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyManager;
class hknpBodyQualityLibrary;
class hknpBroadPhaseConfig;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpContactConstraintSolver;
class hknpDeactivationManager;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpMaterialLibrary;
struct hknpMotionCinfo;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpShapeManager;
class hknpShapeTagCodec;
class hknpSimulationContext;
class hknpSolverData;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
class hknpTyremarksInfo;
class hknpTyremarksWheel;
class hknpUnaryAction;
class hknpVehicleAerodynamics;
class hknpVehicleBrake;
class hknpVehicleData;
class hknpVehicleDefaultEngine;
class hknpVehicleDriverInput;
class hknpVehicleDriverInputStatus;
class hknpVehicleEngine;
class hknpVehicleInstance;
class hknpVehicleSteering;
class hknpVehicleSuspension;
class hknpVehicleTransmission;
class hknpVehicleVelocityDamper;
class hknpVehicleWheelCollide;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
class hkpVehicleFrictionDescription;
class hknpVehicleDriverInput : public hkReferencedObject
{
public:
	struct FilteredDriverInputOutput;
	struct FilteredDriverInputOutput
	{
		float m_acceleratorPedalInput;
		float m_brakePedalInput;
		float m_steeringWheelInput;
		hkBool m_handbrakeOn;
		hkBool m_tryingToReverse;
	};
};
class hknpVehicleEngine : public hkReferencedObject
{
public:
	struct EngineOutput;
	struct EngineOutput
	{
		float m_torque;
		float m_rpm;
	};
};
class hknpVehicleTransmission : public hkReferencedObject
{
public:
	struct TransmissionOutput;
	struct TransmissionOutput
	{
		float m_transmissionRPM;
		float m_mainTransmittedTorque;
		float* m_wheelsTransmittedTorque;
		char m_numWheelsTramsmittedTorque;
		hkBool m_isReversing;
		char m_currentGear;
		hkBool m_delayed;
		float m_clutchDelayCountdown;
	};
};
class hknpVehicleDefaultEngine : public hknpVehicleEngine
{
public:
	virtual void calcEngineInfo(float deltaTime, hknpVehicleInstance const * vehicle, hknpVehicleDriverInput::FilteredDriverInputOutput const & filteredDriverInputInfo, hknpVehicleTransmission::TransmissionOutput const & transmissionInfo, hknpVehicleEngine::EngineOutput & engineOutput);
	float m_minRPM;
	float m_optRPM;
	float m_maxRPM;
	float m_maxTorque;
	float m_torqueFactorAtMinRPM;
	float m_torqueFactorAtMaxRPM;
	float m_resistanceFactorAtMinRPM;
	float m_resistanceFactorAtOptRPM;
	float m_resistanceFactorAtMaxRPM;
	float m_clutchSlipRPM;
};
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
// ref: Havok vehicle default engine, the game's flow (hkpVehicleDefaultEngine::calcEngineInfo)
extern const float real_3f000000;
extern const float real_3f800000;

void hknpVehicleDefaultEngine::calcEngineInfo(float deltaTime, hknpVehicleInstance const * vehicle, hknpVehicleDriverInput::FilteredDriverInputOutput const & filteredDriverInputInfo, hknpVehicleTransmission::TransmissionOutput const & transmissionInfo, hknpVehicleEngine::EngineOutput & engineOutput)
{
    float rpm0 = transmissionInfo.m_transmissionRPM;
    engineOutput.m_rpm = rpm0;
    float throttle = filteredDriverInputInfo.m_acceleratorPedalInput;
    if (rpm0 < m_minRPM)
    {
        float slipStart = m_minRPM * real_3f000000;
        float slip = throttle * m_clutchSlipRPM;
        if (rpm0 < slipStart)
            engineOutput.m_rpm = m_minRPM + slip;
        else
            engineOutput.m_rpm = (rpm0 - slipStart) * slip / (m_minRPM - slipStart) + m_minRPM;
    }
    float rpm = engineOutput.m_rpm;
    float diff = rpm - m_optRPM;
    float torque;
    float resistance;
    if (diff < 0.0f)
    {
        float inv = real_3f800000 / (m_minRPM - m_optRPM);
        resistance = (((m_resistanceFactorAtMinRPM - m_resistanceFactorAtOptRPM) * inv * diff) + m_resistanceFactorAtOptRPM) * m_maxTorque;
        torque = ((m_torqueFactorAtMinRPM - real_3f800000) * inv * inv * (diff * diff) + real_3f800000) * m_maxTorque;
        if (transmissionInfo.m_transmissionRPM < m_minRPM)
            resistance *= transmissionInfo.m_transmissionRPM / m_minRPM;
    }
    else if (rpm < m_maxRPM)
    {
        float inv = real_3f800000 / (m_maxRPM - m_optRPM);
        resistance = (((m_resistanceFactorAtMaxRPM - m_resistanceFactorAtOptRPM) * inv * diff) + m_resistanceFactorAtOptRPM) * m_maxTorque;
        torque = ((m_torqueFactorAtMaxRPM - real_3f800000) * inv * inv * (diff * diff) + real_3f800000) * m_maxTorque;
    }
    else
    {
        engineOutput.m_rpm = m_maxRPM;
        resistance = m_resistanceFactorAtMaxRPM * m_maxTorque;
        torque = 0.0f;
    }
    engineOutput.m_torque = torque * throttle - resistance;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
