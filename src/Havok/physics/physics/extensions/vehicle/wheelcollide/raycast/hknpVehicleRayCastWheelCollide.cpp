// Functions of Havok/physics/physics/extensions/vehicle/wheelcollide/raycast/hknpVehicleRayCastWheelCollide in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>
#include "havok_base.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpSimulation.h"
#include "shared/hkpVehicleFrictionStatus.h"
#include "shared/hkSignal2.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkBitFieldBase.h"
#include "hkAabb16.h"
#include "shared/hkSignal.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpDeactivationState.h"
#include "shared/hknpThreadSafetyCheck.h"

// @f4 0x141f9d2e0  Havok/physics/physics/extensions/vehicle/wheelcollide/raycast/hknpVehicleRayCastWheelCollide.cpp:34
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpVehicleRayCastWheelCollide_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}

// @f4 0x141f9d300  Havok/physics/physics/extensions/vehicle/wheelcollide/raycast/hknpVehicleRayCastWheelCollide.cpp:29
// Empty stub: returns immediately without touching any state.
void hknpVehicleRayCastWheelCollide_init() {
}

// @f4 0x141f9d310  Havok/physics/physics/extensions/vehicle/wheelcollide/raycast/hknpVehicleRayCastWheelCollide.cpp:54
// Empty stub: returns immediately without touching any state.
void hknpVehicleRayCastWheelCollide_updateBeforeCollisionDetection() {
}

// @f4 0x141f9d320  Havok/physics/physics/extensions/vehicle/wheelcollide/raycast/hknpVehicleRayCastWheelCollide.cpp:159
// Empty stub: returns immediately without touching any state.
void hknpVehicleRayCastWheelCollide_addToWorld() {
}

// @f4 0x141f9d330  Havok/physics/physics/extensions/vehicle/wheelcollide/raycast/hknpVehicleRayCastWheelCollide.cpp:164
// Empty stub: returns immediately without touching any state.
void hknpVehicleRayCastWheelCollide_removeFromWorld() {
}

// @f4 0x141f9d340  Havok/physics/physics/extensions/vehicle/wheelcollide/raycast/hknpVehicleRayCastWheelCollide.cpp:169
namespace ns_hknpVehicleRayCastWheelCollide_setCollisionFilterInfo {
// src: PC_PDB_2019 0x141f9d340
class hknpVehicleRayCastWheelCollide {
public:
    virtual void setCollisionFilterInfo(unsigned int);
};

void hknpVehicleRayCastWheelCollide::setCollisionFilterInfo(unsigned int filterInfo)
{
    *reinterpret_cast<unsigned int*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x14) = filterInfo;
}
}   // namespace ns_hknpVehicleRayCastWheelCollide_setCollisionFilterInfo

// @f4 0x141f9d500  Havok/physics/physics/extensions/vehicle/wheelcollide/raycast/hknpVehicleRayCastWheelCollide.cpp:39
namespace ns_hknpVehicleRayCastWheelCollide_calcWheelsAABB {
struct hknpVehicleData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    signed char m_numWheels;   // 20
};
struct WheelInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    hkVector4f m_hardPointWs;     // 30
    hkVector4f m_rayEndPointWs;   // 40
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
};
class hknpVehicleInstance {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_userData;
    uint64_t unk18;
    uint64_t m_world;
    hknpVehicleData* m_data;      // 28
    uint64_t m_driverInput;
    uint64_t m_steering;
    uint64_t m_engine;
    uint64_t m_transmission;
    uint64_t m_brake;
    uint64_t m_suspension;
    uint64_t m_aerodynamics;
    uint64_t m_wheelCollide;
    uint64_t m_tyreMarks;
    uint64_t m_velocityDamper;
    WheelInfo* m_wheelsInfo;   // 80 (hkArray data)
};
class hknpVehicleRayCastWheelCollide {
public:
    virtual void calcWheelsAABB(const hknpVehicleInstance* vehicle, hkAabb& aabbOut) const;
};

// src: PC_PDB_2019 0x141f9d500
void hknpVehicleRayCastWheelCollide::calcWheelsAABB(const hknpVehicleInstance* vehicle, hkAabb& aabbOut) const {
    aabbOut.m_min.setMin(vehicle->m_wheelsInfo[0].m_hardPointWs, vehicle->m_wheelsInfo[0].m_rayEndPointWs);
    aabbOut.m_max.setMax(vehicle->m_wheelsInfo[0].m_hardPointWs, vehicle->m_wheelsInfo[0].m_rayEndPointWs);
    for (int i = 1; i < vehicle->m_data->m_numWheels; i++) {
        const WheelInfo& wi = vehicle->m_wheelsInfo[i];
        aabbOut.m_min.setMin(aabbOut.m_min, wi.m_rayEndPointWs);
        aabbOut.m_min.setMin(aabbOut.m_min, wi.m_hardPointWs);
        aabbOut.m_max.setMax(aabbOut.m_max, wi.m_rayEndPointWs);
        aabbOut.m_max.setMax(aabbOut.m_max, wi.m_hardPointWs);
    }
}
}   // namespace ns_hknpVehicleRayCastWheelCollide_calcWheelsAABB

// @f4 0x141f9d5a0  Havok/physics/physics/extensions/vehicle/wheelcollide/raycast/hknpVehicleRayCastWheelCollide.cpp:58
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hknpVehicleRayCastWheelCollide_castSingleWheel {
// 141f9d5a0 hknpVehicleRayCastWheelCollide::castSingleWheel (F4 PC 1.10.163)
// unit: -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -GR -TP (no /EHsc)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#define hkSse_floatTwo hkMath_hkSse_floatTwo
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
class hkBlockStreamAllocator;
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
struct hknpBodyCinfo;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhaseConfig;
struct hknpClosestPointsQuery;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
class hknpCollisionDetector;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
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
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
class hknpMaterial;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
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
struct hknpRayCastQuery;
class hknpShape;
struct hknpShapeCastQuery;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
struct hknpSolverInfo;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
struct hknpStepInput;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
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
class hknpVehicleRayCastWheelCollide;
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
class hkContactPoint
{
public:
	hkVector4f m_position;
	hkVector4f m_separatingNormal;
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
	struct WheelInfo
	{
		hkContactPoint m_contactPoint;
		float m_contactFriction;
		hknpBodyId m_contactBodyId;
		unsigned int m_contactShapeKey;
		hkVector4f m_hardPointWs;
		hkVector4f m_rayEndPointWs;
		float m_currentSuspensionLength;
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
class hknpVehicleWheelCollide : public hkReferencedObject
{
public:
	enum WheelCollideType {};
	hkBool m_alreadyUsed;
	hkEnum<hknpVehicleWheelCollide::WheelCollideType,unsigned char> m_type;
	unsigned int m_wheelCollisionFilterInfo;
};
class hknpVehicleRayCastWheelCollide : public hknpVehicleWheelCollide
{
public:
	virtual void castSingleWheel(hknpVehicleInstance::WheelInfo const & wheelInfo, hknpWorld * const world, hknpCollisionQueryCollector * collector) const;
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
	struct PropertyBuffer
	{
		int m_bufferSize;
		int m_propertySize;
		hkBitField m_occupancy;
		void* m_properties;
	};
	struct ScheduledBodyChange
	{
		hknpBodyId m_bodyId;
		hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum,unsigned short> m_scheduledBodyFlags;
		unsigned int m_pendingAddIndex;
	};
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
	struct CellData
	{
		hkArray<hknpMotionId,hkContainerHeapAllocator> m_solverIdToMotionId;
	};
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
struct hkSignal0 : public hkSignal
{
};
template<> struct hkSignal1<unsigned char> : public hkSignal
{
};
class hknpShapeSignals
{
public:
	struct ShapeDestroyedSignal;
	struct ShapeMutatedSignal;
	enum MutationFlagsEnum {};
	struct ShapeMutatedSignal : public hkSignal1<unsigned char>
	{
	};
	struct ShapeDestroyedSignal : public hkSignal0
	{
	};
	hknpShapeSignals::ShapeMutatedSignal m_shapeMutated;
	hknpShapeSignals::ShapeDestroyedSignal m_shapeDestroyed;
};
class hknpShapeManager
{
public:
	struct MutableShapeInfo;
	struct MutableShapeInfo
	{
		hknpShapeManager* m_shapeManager;
		const hknpShape* m_shape;
		hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodyIds;
		hkFlags<hknpShapeSignals::MutationFlagsEnum,unsigned char> m_mutations;
	};
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;
	hkBool m_isAnyShapeMutated;
};
struct hknpSolverInfo
{
	float m_tau;
	float m_frictionTau;
	hkSimdFloat32 m_damping;
	hkSimdFloat32 m_deltaTime;
	hkSimdFloat32 m_invDeltaTime;
	hkSimdFloat32 m_subStepDeltaTime;
	hkSimdFloat32 m_subStepInvDeltaTime;
	hkSimdFloat32 m_distanceToLinearTim;
	hkSimdFloat32 m_linearTimToDistance;
	hkSimdFloat32 m_collisionTolerance;
	hkSimdFloat32 m_unitScale;
	hkSimdFloat32 m_collisionAccuracy;
	float m_maxApproachSpeedForHighQualitySolver;
	int m_numSteps;
	float m_invNumSteps;
	int m_numMicroSteps;
	float m_invNumMicroSteps;
	float m_nominalGravityLength;
	float m_expectedDeltaTime;
	unsigned int m_stepSolveCount;
	hkVector4f m_globalAccelerationPerSubStep;
	hkVector4f m_globalAccelerationPerStep;
	hkVector4f m_integrateVelocityFactor;
	hkVector4f m_invIntegrateVelocityFactor;
	hkSimdFloat32 m_rhsFactor;
	hkSimdFloat32 m_frictionRhsFactor;
	float m_dampDivTau;
	float m_tauDivDamp;
	float m_dampDivFrictionTau;
	float m_frictionTauDivDamp;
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
	virtual ~hknpWorld();
	void castRay(hknpRayCastQuery const & query, hknpCollisionQueryCollector * collector) const;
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
class hknpVehicleDriverInput : public hkReferencedObject
{
public:
};
class hknpVehicleSteering : public hkReferencedObject
{
public:
};
class hknpVehicleEngine : public hkReferencedObject
{
public:
};
class hknpVehicleTransmission : public hkReferencedObject
{
public:
};
class hknpVehicleBrake : public hkReferencedObject
{
public:
};
class hknpVehicleSuspension : public hkReferencedObject
{
public:
	struct SuspensionWheelParameters;
	hkArray<hknpVehicleSuspension::SuspensionWheelParameters,hkContainerHeapAllocator> m_wheelParams;
};
class hknpVehicleAerodynamics : public hkReferencedObject
{
public:
};
class hknpTyremarksInfo : public hkReferencedObject
{
public:
	float m_minTyremarkEnergy;
	float m_maxTyremarkEnergy;
	hkArray<hknpTyremarksWheel *,hkContainerHeapAllocator> m_tyremarksWheel;
};
class hknpVehicleVelocityDamper : public hkReferencedObject
{
public:
};
class hknpVehicleDriverInputStatus : public hkReferencedObject
{
public:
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
class hknpModifierManager
{
public:
	struct ModifierEntries;
	struct ModifierEntry;
	struct ModifierEntry
	{
		hknpCollisionFlags m_enablingFlags;
		hknpModifier* m_modifier;
	};
	struct ModifierEntries
	{
		int m_allEnablingFlags;
		int m_numModifiers;
		hknpModifierManager::ModifierEntry m_entries[8];
	};
	hknpModifierManager::ModifierEntries m_modifiersPerFunction[10];
	hknpWeldingModifier* m_neighborWeldingModifier;
	hknpWeldingModifier* m_motionWeldingModifier;
	hknpWeldingModifier* m_triangleWeldingModifier;
	hknpConstraintSolver* m_constraintSolvers[8];
	hknpCollisionDetector* m_collisionDetectors[8];
	hkRefPtr<hknpCollisionFilter> m_collisionFilter;
	hknpCollisionFlags m_globalBodyFlags;
	unsigned char m_globalBodyFlagCounts[32];
};
class hkBlockStreamAllocator : public hkReferencedObject
{
public:
};
class hknpSpaceSplitter : public hkBaseObject
{
public:
	struct Link;
	hkArray<hknpSpaceSplitter::Link,hkContainerHeapAllocator> m_linksSortedForMultithreadedSolving;
	hkPadSpu<unsigned int> m_type;
	hkPadSpu<int> m_numGridCells;
	hkPadSpu<int> m_numLinks;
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
template<> class hkBlockStream<hknpCollisionCache> : public hkBlockStreamBase::Stream
{
public:
};
class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache>
{
public:
};
template<> class hknpGrid<hkBlockStreamBase::Range>
{
public:
	hkArray<hkBlockStreamBase::Range,hkContainerHeapAllocator> m_entries;
};
class hknpCollisionCacheManager
{
public:
	hknpCollisionCacheStream m_cacheStream;
	hknpCollisionCacheStream m_childCacheStream;
	hknpCollisionCacheStream m_mergeCacheStream;
	hknpCollisionCacheStream m_mergeChildCacheStream;
	hknpCollisionCacheStream m_newCacheStream;
	hknpCollisionCacheStream m_newChildCacheStream;
	hknpCollisionCacheStream m_inactiveCacheStream;
	hknpCollisionCacheStream m_inactiveChildCacheStream;
	hknpCollisionCacheStream m_newUserCacheStream;
	hknpCollisionCacheStream m_newUserChildCacheStream;
	hknpCollisionCacheStream m_crossGridCacheStream;
	hknpCollisionCacheStream m_crossGridChildCacheStream;
	hkArray<hknpBodyIdPair,hkContainerHeapAllocator> m_forcedNewBodyPairs;
	hknpGrid<hkBlockStreamBase::Range> m_cacheGrid;
	hknpGrid<hkBlockStreamBase::Range> m_mergeCacheGrid;
	hknpGrid<hkBlockStreamBase::Range> m_inactiveCacheGrid;
};
class hknpCollisionDispatcher
{
public:
	hknpCollisionFlags m_keyframeCacheCreationMask;
	void* m_dispatchTable[5][5];
};
class hknpCollisionQueryDispatcherBase
{
public:
	enum BaseType {};
	template<class T0> struct DispatchTable
	{
		void* m_dispatchTable[11][11];
	};
	hknpCollisionQueryDispatcherBase::BaseType m_baseTypeMap[20];
	hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpClosestPointsQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *)> m_closestPointsDispatchTable;
	hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpShapeCastQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *,hknpCollisionQueryCollector *)> m_shapeCastDispatchTable;
};
namespace hkBlockStreamBase {
	struct Block
	{
		unsigned int m_numElementsAndBytesUsed;
		int m_blockIndexInStream;
		hkBlockStreamBase::Block* m_next;
		hkBlockStreamAllocator* m_allocator;
		hkBlockStreamBase::Stream* m_blockStream;
		unsigned char m_data[4064];
	};
}
class hknpConstraintSolver : public hkReferencedObject
{
public:
};
class hknpContactConstraintSolver : public hknpConstraintSolver
{
public:
};
class hknpConstraintAtomSolver : public hknpConstraintSolver
{
public:
};
class hknpSolverVelocity
{
public:
	float m_linearVelocity[3];
	float m_angularVelocity[3];
	hkHalf m_invInertiaTensor[3];
	hkHalf m_invMassIntertia;
};
class hknpSolverSumVelocity
{
public:
	float m_linearVelocity[3];
	float m_angularVelocity[3];
	hknpMotionId m_originalMotionId;
	hknpMotionPropertiesId m_motionPropertiesId;
	hkHalf m_angularSpeedLimit;
};
class hknpDeactivationManager
{
public:
	hknpWorld* m_world;
	hkArray<hknpDeactivationState,hkContainerHeapAllocator> m_deactivationStates;
	hkArray<hknpDeactivatedIsland *,hkContainerHeapAllocator> m_deactivatedIslands;
	hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_freeIslandIds;
	hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator> m_bodyLinks;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;
	hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_islandsMarkedForActivation;
	hkArray<hknpDeactivatedIsland *,hkContainerHeapAllocator> m_newlyDeactivatedIslands;
	hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_inactiveIslands;
	int m_totalGarbage;
	int m_garbageIterator;
	int m_garbageIteratorEnd;
	int m_largeIslandSize;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_newActivatedBodyIds;
	hkArray<hknpBodyIdPair,hkContainerHeapAllocator> m_activatedBodyPairsWithoutCache;
	hkArray<hknpCollisionCacheRange,hkContainerHeapAllocator> m_newActivatedCacheRanges;
};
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
struct hknpStepInput
{
	float m_deltaTime;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	int m_numCpuThreads;
	int m_numSpuThreads;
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
class hkPrimaryCommandDispatcher
{
public:
	hkRefPtr<hkSecondaryCommandDispatcher> m_commandDispatcher[7];
};
class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
};
class hknpMaterial
{
public:
	struct FreeListArrayOperations;
	enum CombinePolicy {};
	enum MassChangerCategory {};
	enum TriggerType {};
	struct FreeListArrayOperations
	{
	};
	hkStringPtr m_name;
	unsigned int m_isExclusive;
	hknpCollisionFlags m_flags;
	hkEnum<hknpMaterial::TriggerType,unsigned char> m_triggerType;
	hkUFloat8 m_triggerManifoldTolerance;
	hkHalf m_dynamicFriction;
	hkHalf m_staticFriction;
	hkHalf m_restitution;
	hkEnum<hknpMaterial::CombinePolicy,unsigned char> m_frictionCombinePolicy;
	hkEnum<hknpMaterial::CombinePolicy,unsigned char> m_restitutionCombinePolicy;
	hkHalf m_weldingTolerance;
	float m_maxContactImpulse;
	float m_fractionOfClippedImpulseToApply;
	hkEnum<hknpMaterial::MassChangerCategory,unsigned char> m_massChangerCategory;
	hkHalf m_massChangerHeavyObjectFactor;
	hkHalf m_softContactForceFactor;
	hkHalf m_softContactDampFactor;
	hkUFloat8 m_softContactSeperationVelocity;
	hknpSurfaceVelocity* m_surfaceVelocity;
	hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
	unsigned __int64 m_userData;
	hkBool m_isShared;
};
template<> struct hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations>
{
	hkArray<hkFreeListArrayElement<hknpMaterial>,hkContainerHeapAllocator> m_elements;
	int m_firstFree;
};
template<> struct hkSignal1<hknpMaterialId> : public hkSignal
{
};
class hknpMaterialLibrary : public hkReferencedObject
{
public:
	struct MaterialAddedSignal;
	struct MaterialModifiedSignal;
	struct MaterialRemovedSignal;
	struct MaterialAddedSignal : public hkSignal1<hknpMaterialId>
	{
	};
	struct MaterialModifiedSignal : public hkSignal1<hknpMaterialId>
	{
	};
	struct MaterialRemovedSignal : public hkSignal1<hknpMaterialId>
	{
	};
	hknpMaterialLibrary::MaterialAddedSignal m_materialAddedSignal;
	hknpMaterialLibrary::MaterialModifiedSignal m_materialModifiedSignal;
	hknpMaterialLibrary::MaterialRemovedSignal m_materialRemovedSignal;
	hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations> m_entries;
};
class hknpMotionProperties
{
public:
	struct FreeListArrayOperations;
	enum FlagsEnum {};
	struct FreeListArrayOperations
	{
	};
	unsigned int m_isExclusive;
	hkFlags<hknpMotionProperties::FlagsEnum,unsigned int> m_flags;
	float m_gravityFactor;
	float m_timeFactor;
	float m_maxLinearSpeed;
	float m_maxAngularSpeed;
	float m_linearDamping;
	float m_angularDamping;
	float m_solverStabilizationSpeedThreshold;
	float m_solverStabilizationSpeedReduction;
	float m_maxDistSqrd;
	float m_maxRotSqrd;
	float m_invBlockSize;
	short m_pathingUpperThreshold;
	short m_pathingLowerThreshold;
	unsigned char m_numDeactivationFrequencyPasses;
	unsigned char m_deactivationVelocityScaleSquare;
	unsigned char m_minimumPathingVelocityScaleSquare;
	unsigned char m_spikingVelocityScaleThresholdSquared;
	unsigned char m_minimumSpikingVelocityScaleSquared;
};
template<> struct hkFreeListArray<hknpMotionProperties,hknpMotionPropertiesId,8,hknpMotionProperties::FreeListArrayOperations>
{
	hkArray<hkFreeListArrayElement<hknpMotionProperties>,hkContainerHeapAllocator> m_elements;
	int m_firstFree;
};
template<> struct hkSignal1<hknpMotionPropertiesId> : public hkSignal
{
};
class hknpMotionPropertiesLibrary : public hkReferencedObject
{
public:
	struct MotionPropertiesAddedSignal;
	struct MotionPropertiesModifiedSignal;
	struct MotionPropertiesRemovedSignal;
	struct MotionPropertiesAddedSignal : public hkSignal1<hknpMotionPropertiesId>
	{
	};
	struct MotionPropertiesModifiedSignal : public hkSignal1<hknpMotionPropertiesId>
	{
	};
	struct MotionPropertiesRemovedSignal : public hkSignal1<hknpMotionPropertiesId>
	{
	};
	hknpMotionPropertiesLibrary::MotionPropertiesAddedSignal m_entryAddedSignal;
	hknpMotionPropertiesLibrary::MotionPropertiesModifiedSignal m_entryModifiedSignal;
	hknpMotionPropertiesLibrary::MotionPropertiesRemovedSignal m_entryRemovedSignal;
	hkFreeListArray<hknpMotionProperties,hknpMotionPropertiesId,8,hknpMotionProperties::FreeListArrayOperations> m_entries;
};
template<> struct hkSignal1<hknpBodyQualityId> : public hkSignal
{
};
class hknpBodyQualityLibrary : public hkReferencedObject
{
public:
	struct QualityModifiedSignal;
	struct QualityModifiedSignal : public hkSignal1<hknpBodyQualityId>
	{
	};
	hknpBodyQualityLibrary::QualityModifiedSignal m_qualityModifiedSignal;
	unsigned char pad_0018[0x8];
	hknpBodyQuality m_qualities[32];
};
class hknpShapeTagCodec : public hkReferencedObject
{
public:
	enum Type {};
	hkEnum<hknpShapeTagCodec::Type,unsigned char> m_type;
};
class hknpNullShapeTagCodec : public hknpShapeTagCodec
{
public:
};
template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
};
class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
public:
	struct Entry;
	hknpWorld* m_world;
	hknpSolverData* m_solverData;
	hkBlockStream<hkCommand>::Writer* m_commandWriter;
	hknpSimulationThreadContext* m_simulationThreadContext;
	unsigned short m_firstFreeElement;
	hkArray<hknpEventDispatcher::Entry,hkContainerHeapAllocator> m_entryPool;
	hkArray<unsigned short,hkContainerHeapAllocator> m_bodyToEntryMap;
};
class hknpInternalCommandProcessor : public hkSecondaryCommandDispatcher
{
public:
	hknpWorld* m_world;
	hknpSolverData* m_solverData;
	hknpSimulationThreadContext* m_simulationThreadContext;
};
class hkTask : public hkReferencedObject
{
public:
};
class hknpPostCollideTask : public hkTask
{
public:
	const hknpWorld* m_world;
	hknpSolverData* m_solverData;
};
class hknpPostSolveTask : public hkTask
{
public:
	const hknpWorld* m_world;
	hknpSolverData* m_solverData;
};
class hkCommand
{
public:
	enum PrimaryType {};
	unsigned short m_sizePaddedTo16;
	unsigned char m_filterBits;
	hkEnum<hkCommand::PrimaryType,unsigned char> m_primaryType;
	unsigned short m_secondaryType;
};
template<> class hknpGrid<hkBlockStreamBase::LinkedRange>
{
public:
	hkArray<hkBlockStreamBase::LinkedRange,hkContainerHeapAllocator> m_entries;
};
class hknpCommandGrid : public hknpGrid<hkBlockStreamBase::LinkedRange>
{
public:
};
class hknpSimulationThreadContext
{
public:
	hkPadSpu<hknpWorld *> m_world;
	hkPadSpu<hknpBodyQuality const *> m_qualities;
	hkPadSpu<unsigned int> m_numQualities;
	hkPadSpu<hknpMaterial const *> m_materials;
	hkPadSpu<unsigned int> m_numMaterials;
	hkPadSpu<hknpMotionProperties const *> m_motionProperties;
	hkPadSpu<hknpModifierManager *> m_modifierManager;
	hkPadSpu<hknpShapeTagCodec const *> m_shapeTagCodec;
	hknpContactSolverType::Enum m_contactSolverType;
	unsigned char pad_0044[0xc];
	hknpInplaceTriangleShape m_triangleShapePrototype0;
	hknpInplaceTriangleShape m_triangleShapePrototype1;
	hkPadSpu<hknpTriangleShape *> m_triangleShapePrototypes[2];
	hkPadSpu<hknpDeactivationThreadData *> m_deactivationData;
	hkPadSpu<hknpSolverStepInfo *> m_solverStepInfo;
	hkPadSpu<hknpDeactivationStepInfo *> m_deactivationStepInfo;
	hkPadSpu<hknpGrid<hknpIdxRange> *> m_cellIdxToGlobalSolverId;
	hkPadSpu<hknpSpaceSplitterData *> m_spaceSplitterData;
	hkPadSpu<bool> m_useHeapMemoryForJacobians;
	hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_tempAllocator;
	hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_heapAllocator;
	hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_jacobianAllocator;
	hknpCsContactJacInjector* m_jacInjectors[3];
	hkBlockStream<hkCommand> m_commandBlockStream;
	hkPadSpu<hkBlockStreamCommandWriter *> m_commandWriter;
	hkPadSpu<hknpCommandGrid *> m_commandGrid;
	hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
	int m_currentGridEntryDebug;
	unsigned char pad_03d4[0xc];
};
class hknpSimulationContext
{
public:
	hkTaskGraph* m_taskGraph;
	int m_numCpuThreads;
	int m_numSpuThreads;
	hknpSimulationThreadContext m_threadContexts[12];
	hknpCommandGrid m_commandGrid;
	hkBlockStream<hkCommand> m_deferredCommandStream;
	hkThreadLocalBlockStreamAllocator* m_deferredCommandStreamAllocator;
	unsigned char pad_2fa8[0x8];
};
template<> struct hkSignal1<hknpAction *> : public hkSignal
{
};
class hknpActionManager : public hkReferencedObject
{
public:
	struct ActionAddedSignal;
	struct ActionRemovedSignal;
	struct Signals;
	struct ActionAddedSignal : public hkSignal1<hknpAction *>
	{
	};
	struct ActionRemovedSignal : public hkSignal1<hknpAction *>
	{
	};
	struct Signals
	{
		hknpActionManager::ActionAddedSignal m_actionAdded;
		hknpActionManager::ActionRemovedSignal m_actionRemoved;
	};
	hknpWorld* m_world;
	hkArray<hkRefPtr<hknpAction>,hkContainerHeapAllocator> m_actions;
	hkBitField m_bodies;
	hknpActionManager::Signals m_signals;
};
class hknpBroadPhaseConfig : public hkReferencedObject
{
public:
};
class hknpCollisionFilter : public hkReferencedObject
{
public:
	enum Type {};
	hkEnum<hknpCollisionFilter::Type,unsigned char> m_type;
};
struct _LIST_ENTRY
{
	_LIST_ENTRY* Flink;
	_LIST_ENTRY* Blink;
};
struct _RTL_CRITICAL_SECTION_DEBUG
{
	unsigned short Type;
	unsigned short CreatorBackTraceIndex;
	_RTL_CRITICAL_SECTION* CriticalSection;
	_LIST_ENTRY ProcessLocksList;
	unsigned long EntryCount;
	unsigned long ContentionCount;
	unsigned long Flags;
	unsigned short CreatorBackTraceIndexHigh;
	unsigned short SpareWORD;
};
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};
// src: rebuilt from the listing and PDB layouts; ray helpers copied from Havok 2014.1 SDK (owner-approved full source)
extern const hkSimdFloat32 g_vectorfConstants_3_m128_f32_0;

struct hknpQueryFilterData
{
	hknpMaterialId m_materialId;
	hkPadSpu<unsigned int> m_collisionFilterInfo;
	hkPadSpu<unsigned __int64> m_userData;
	hknpQueryFilterData() : m_materialId(0xffff), m_userData(0) {}
};
struct hknpCollisionQuery
{
	hkPadSpu<hknpCollisionFilter *> m_filter;
	hknpQueryFilterData m_filterData;
	unsigned char m_levelOfDetail;
	hknpCollisionQuery() { m_filter = 0; m_levelOfDetail = 0; }
};
// src: Havok 2014.1 Geometry/Internal/Types/hkcdRay.inl:10-20 hkcdRay_setDirection (HK_FORCE_INLINE there)
__forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdRealParameter fraction, struct hkcdRay* __restrict ray);
struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;
	// src: Havok 2014.1 Geometry/Internal/Types/hkcdRay.inl:23-28 hkcdRay::setEndPoints (HK_FORCE_INLINE there)
	__forceinline void setEndPoints(hkVector4fParameter start, hkVector4fParameter end, hkSimdRealParameter fraction)
	{
		hkVector4f direction; direction.setSub(end, start);
		hkcdRay_setDirection(direction, fraction, this);
		m_origin  = start;
	}
};
__forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdRealParameter fraction, struct hkcdRay* __restrict ray)
{
	hkVector4f directionV;
	directionV.setXYZ_W(direction, fraction);
	directionV.zeroIfTrue( directionV.equalZero() ); // Avoid negative zeros to ensure that the reciprocals of zeros are positive.
	hkVector4f invDirection; invDirection.setReciprocal<HK_ACC_23_BIT,HK_DIV_SET_MAX>(directionV);
	invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()) );
	ray->m_direction    = directionV;
	ray->m_invDirection = invDirection;
}
struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;
	unsigned int m_flags;
	unsigned char pad_0054[0xc];
	hknpRayCastQuery() {}
};

struct hkl_ReadCheck
{
	hknpThreadSafetyCheck* m_check;
	hkl_ReadCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
	~hkl_ReadCheck() throw() { m_check->releaseReadAccess(); }
};

typedef void (*hkl_CodecFn)(hknpShapeTagCodec*, int, const hknpBody*, const hknpShape*, hknpQueryFilterData*);

// src: PC_PDB_2019 0x141f9d5a0
void hknpVehicleRayCastWheelCollide::castSingleWheel(const hknpVehicleInstance::WheelInfo& wheelInfo, hknpWorld* world, hknpCollisionQueryCollector* collector) const
{
	hknpRayCastQuery input;
	input.m_ray.setEndPoints(wheelInfo.m_hardPointWs, wheelInfo.m_rayEndPointWs, g_vectorfConstants_3_m128_f32_0);
	input.m_flags = 0;
	input.m_filterData.m_collisionFilterInfo = m_wheelCollisionFilterInfo;
	hknpCollisionFilter* filter;
	{
		hkl_ReadCheck rc(&world->m_threadSafetyCheck);
		filter = world->m_modifierManager->m_collisionFilter;
	}
	input.m_filter = filter;
	hknpShapeTagCodec* codec;
	{
		hkl_ReadCheck rc(&world->m_threadSafetyCheck);
		codec = world->m_shapeTagCodec;
	}
	(*(hkl_CodecFn**)codec)[4](codec, 1, 0, 0, &input.m_filterData);
	world->castRay(input, collector);
}
}   // namespace ns_hknpVehicleRayCastWheelCollide_castSingleWheel
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f9d710  Havok/physics/physics/extensions/vehicle/wheelcollide/raycast/hknpVehicleRayCastWheelCollide.cpp:92
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hknpVehicleRayCastWheelCollide_getCollisionOutputFromCastResult {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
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
  hkUint16 m_materialId;
  unsigned char m_qualityAndMotionProperties[22];
  hkUlong m_userData;
};
struct hknpMotion {
  void getPointVelocity(const hkVector4f &, hkVector4f &) const;
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkUint16 m_inverseInertia[4];
  hknpBodyId m_firstAttachedBodyId;
  unsigned m_solverId;
  hkUint16 m_linearVelocityCage[3], m_integrationFactor, m_motionPropertiesId;
  hkUint16 m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
      m_previousStepAngularVelocity;
};
struct hknpMaterialLibrary {
  char m_signals[40];
  hkArray<hknpMaterial> m_entries;
};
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
    const hknpMotion &motion = m_motionManager.getMotion(id);
    return motion;
  }
  __forceinline const hknpMotion &getBodyMotion(hknpBodyId id) const {
    return getMotion(getBody(id).m_motionId);
  }
  __forceinline const hknpMaterialLibrary &getMaterialLibrary() const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpMaterialLibrary &props = *m_materialLibrary;
    return props;
  }
};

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
    float m_spinVelocity, m_noSlipIdealSpinVelocity, m_spinAngle,
        m_skidEnergyDensity;
    float m_sideForce, m_forwardSlipVelocity, m_sideSlipVelocity;
  };

  hknpWorld *m_world;
  hknpVehicleData *m_data;
  void *m_driverInput, *m_steering, *m_engine, *m_transmission, *m_brake;
  hknpVehicleSuspension *m_suspension;
  void *m_aerodynamics, *m_wheelCollide, *m_tyreMarks, *m_velocityDamper;
  hkArray<WheelInfo> m_wheelsInfo;
};

struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    unsigned short m_shapeMaterialId;
    unsigned m_shapeKey, m_shapeCollisionFilterInfo;
    hkUlong m_shapeUserData;
  };
  hkVector4f m_position, m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo, m_hitBodyInfo;
};
class hknpVehicleWheelCollide : public hkReferencedObject {
public:
  struct CollisionDetectionWheelOutput {
    hkContactPoint m_contactPoint;
    float m_contactFriction;
    hknpBodyId m_contactBodyId;
    unsigned m_contactShapeKey;
    float m_currentSuspensionLength, m_suspensionClosingSpeed,
        m_suspensionScalingFactor;
  };
};
class hknpClosestHitCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &);
  virtual bool hasHit() const;
  virtual int getNumHits() const;
  virtual const hknpCollisionResult *getHits() const;
};
class hknpVehicleRayCastWheelCollide : public hknpVehicleWheelCollide {
public:
  virtual void getCollisionOutputFromCastResult(
      const hknpVehicleInstance *vehicle, unsigned char wheelInfoNum,
      const hknpClosestHitCollector &rayCastOutput,
      CollisionDetectionWheelOutput &cdInfo, hknpWorld *world) const;
};

// src: PC_PDB_2019 0x141f9d710
void hknpVehicleRayCastWheelCollide::getCollisionOutputFromCastResult(
    const hknpVehicleInstance *vehicle, unsigned char wheelInfoNum,
    const hknpClosestHitCollector &rayCastOutput,
    CollisionDetectionWheelOutput &cdInfo, hknpWorld *world) const {

  const hknpVehicleInstance::WheelInfo &wheel =
      vehicle->m_wheelsInfo[wheelInfoNum];
  float length = vehicle->m_suspension->m_wheelParams[wheelInfoNum].m_length;
  cdInfo.m_contactPoint.m_separatingNormal.setXYZ(
      rayCastOutput.getHits()->m_normal);
  const unsigned &shapeKey = rayCastOutput.getHits()->m_hitBodyInfo.m_shapeKey;
  cdInfo.m_contactShapeKey = shapeKey;
  cdInfo.m_contactBodyId = rayCastOutput.getHits()->m_hitBodyInfo.m_bodyId;

  float radius = vehicle->m_data->m_wheelParams[wheelInfoNum].m_radius;
  float hitDistance = rayCastOutput.getHits()->m_fraction * (radius + length);
  cdInfo.m_currentSuspensionLength = hitDistance - radius;
  cdInfo.m_contactPoint.m_position.setAddMul(
      wheel.m_hardPointWs, wheel.m_suspensionDirectionWs,
      hkSimdFloat32::fromFloat(hitDistance));
  cdInfo.m_contactPoint.m_separatingNormal(3) =
      cdInfo.m_currentSuspensionLength;

  const hknpBody &groundBody = world->getBody(cdInfo.m_contactBodyId);
  const hknpMaterial &material =
      world->getMaterialLibrary().m_entries[groundBody.m_materialId];
  cdInfo.m_contactFriction = material.m_dynamicFriction.getReal();

  hkSimdFloat32 cosAngle = wheel.m_suspensionDirectionWs.dot<3>(
      cdInfo.m_contactPoint.m_separatingNormal);
  if (cosAngle <
      -hkSimdFloat32::fromFloat(vehicle->m_data->m_normalClippingAngleCos)) {
    hkVector4f chassis_velocity_at_contactPoint, groundVelocityAtContactPoint;
    const hknpBody &chassis = vehicle->m_world->getBody(vehicle->m_bodyId);
    vehicle->m_world->getMotion(chassis.m_motionId)
        .getPointVelocity(cdInfo.m_contactPoint.m_position,
                          chassis_velocity_at_contactPoint);
    world->getBodyMotion(cdInfo.m_contactBodyId)
        .getPointVelocity(cdInfo.m_contactPoint.m_position,
                          groundVelocityAtContactPoint);
    hkVector4f relativeVelocity;
    relativeVelocity.setSub(chassis_velocity_at_contactPoint,
                            groundVelocityAtContactPoint);
    hkSimdFloat32 projected =
        relativeVelocity.dot<3>(cdInfo.m_contactPoint.m_separatingNormal);
    hkSimdFloat32 inverse = -cosAngle.reciprocal();

    cdInfo.m_suspensionClosingSpeed = (projected * inverse).getReal();
    cdInfo.m_suspensionScalingFactor = inverse.getReal();
  } else {
    cdInfo.m_suspensionClosingSpeed = 0.0f;
    cdInfo.m_suspensionScalingFactor =
        1.0f / vehicle->m_data->m_normalClippingAngleCos;
  }
}
}   // namespace ns_hknpVehicleRayCastWheelCollide_getCollisionOutputFromCastResult
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f9da10  Havok/physics/physics/extensions/vehicle/wheelcollide/raycast/hknpVehicleRayCastWheelCollide.cpp:142
struct FloatEntry
{
    uint8_t unk00[0x20];
    float unk20;
    uint8_t unk24[0x0c];
};

struct TableHolder
{
    uint8_t unk00[0x10];
    FloatEntry* unk10;
};

struct BoneRecord
{
    uint8_t unk00[0x40];
    __m128 unk40;
    uint8_t unk50[0x10];
    __m128 unk60;
    uint8_t unk70[0x50];
};

struct Input
{
    uint8_t unk00[0x58];
    TableHolder* unk58;
    uint8_t unk60[0x20];
    BoneRecord* unk80;
};

struct Output
{
    __m128 unk00;
    __m128 unk10;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    float unk2c;
    uint32_t unk30;
    float unk34;
};

void hknpVehicleRayCastWheelCollide_getCollisionOutputWithoutHit(void* unused, Input* input, uint8_t index, Output* out)
{
    float value = input->unk58->unk10[index].unk20;
    BoneRecord* bone = &input->unk80[index];

    out->unk24 = 0x7fffffff;
    out->unk2c = value;
    out->unk30 = 0;
    out->unk00 = bone->unk40;

    __m128 zero = _mm_setzero_ps();
    __m128i bits = _mm_insert_epi16(_mm_castps_si128(zero), 0x8000, 1);
    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(bits, 0));
    __m128 negated = _mm_xor_ps(signMask, bone->unk60);
    __m128 swapped = _mm_unpackhi_ps(negated, (&out->unk10)[0]);
    out->unk10 = _mm_shuffle_ps(negated, swapped, 0xC4);

    out->unk20 = 0;
    out->unk34 = 1.0f;
    out->unk10.m128_f32[3] = value;
}

// @f4 0x141f9daa0  Havok/physics/physics/extensions/vehicle/wheelcollide/raycast/hknpVehicleRayCastWheelCollide.cpp:16
namespace ns_getMotion_hknpVehicleRayCastWheelCollide {

// scoped read access on the world's thread-safety check (stand-in name)
struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

// src: PC_PDB_2019 hknpBodyId
struct hknpBodyId { int m_serialAndIndex; };
// src: PC_PDB_2019 hknpMotionId
struct hknpMotionId { int m_value; };

struct hknpBody
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t m_shape;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    hknpMotionId m_motionId;    // 0x68
    uint32_t m_broadPhaseId;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t m_motionToBodyRotation_m_vec;
    uint64_t m_userData;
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

    uint64_t unk000;
    uint64_t unk008;
    uint64_t m_bodyManager_m_world;
    uint64_t m_bodyManager_m_motionManager;
    hknpBody* m_bodies;                         // 0x20 (m_bodyManager.m_bodies)
    uint64_t unk028;
    uint64_t unk030;
    uint64_t m_bodyManager_m_previousAabbs_m_data;
    uint64_t unk040;
    uint64_t m_bodyManager_m_bodyNames_m_data;
    uint64_t unk050;
    uint64_t m_bodyManager_m_propertyMap_m_elem;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t m_bodyManager_m_activeBodyIds_m_data;
    uint64_t unk080;
    uint64_t m_bodyManager_m_bodyIdToCellIndexMap_m_data;
    uint64_t unk090;
    uint64_t m_bodyManager_m_scheduledBodyChanges_m_data;
    uint64_t unk0A0;
    uint64_t m_bodyManager_m_scheduledBodyChangeIndices_m_data;
    uint64_t unk0B0;
    uint64_t m_bodyManager_m_bodiesToAddAsActive_m_data;
    uint64_t unk0C0;
    uint64_t m_bodyManager_m_bodiesToAddAsInactive_m_data;
    uint64_t unk0D0;
    uint64_t m_motionManager_m_bodyManager;
    hknpMotion* m_motions;                      // 0xe0 (m_motionManager.m_motions)
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t m_motionManager_m_activeMotionGrid_m_data;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t m_constraintManager_m_world;
    uint64_t m_constraintManager_m_constraintBuffer;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t m_modifierManager;
    uint64_t m_persistentStreamAllocator_m_pntr;
    uint64_t m_stepLocalStreamAllocator;
    uint64_t m_simulation;
    uint64_t m_spaceSplitter;
    uint64_t m_broadPhase;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t m_collisionCacheManager;
    uint64_t m_collisionDispatcher;
    uint64_t m_collisionQueryDispatcher;
    uint64_t unk208;
    uint64_t m_lastFrameContactData_m_allocator;
    uint64_t unk218;
    uint64_t m_lastFrameContactData_m_blockStreamPpu;
    uint64_t unk228;
    uint64_t m_lastFrameContactData_m_blocks_m_data;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t m_contactSolver;
    uint64_t m_constraintAtomSolver;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t m_solverVelocities_m_data;
    uint64_t unk480;
    uint64_t m_solverSumVelocities_m_data;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t m_deactivationManager;
    uint64_t unk4A8;
    uint64_t m_signals_m_worldDestroyed_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_worldShifted_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyBufferFull_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyBufferChanged_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyCreated_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyAdded_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyRemoved_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyDestroyed_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_motionBufferFull_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_motionBufferChanged_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_motionCreated_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_motionDestroyed_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_staticBodyMoved_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodySwitchStaticDynamic_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyAttached_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyDetached_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyShapeChanged_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyChanged_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_constraintBufferFull_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_constraintBufferChanged_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_constraintCreated_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_constraintDestroyed_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_constraintEnabled_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_constraintDisabled_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_immediateConstraintAdded_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_preCollide_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_postCollide_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_preSolve_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_postSolve_m_slots_m_ptrAndInt;
    uint64_t m_commandDispatcher;
    uint64_t m_traceDispatcher_m_pntr;
    uint64_t m_userData;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t m_defaultModifierSet_m_pntr;
    uint64_t m_materialLibrary_m_pntr;
    uint64_t m_motionPropertiesLibrary_m_pntr;
    uint64_t m_qualityLibrary_m_pntr;
    uint64_t m_dirtyMaterials_m_storage_m_words_m_data;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t m_dirtyQualities_m_storage_m_words_m_data;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t m_shapeManager_m_mutableShapeInfos_m_data;
    uint64_t unk618;
    uint64_t m_shapeManager_m_freeMutableShapeInfos_m_data;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t m_shapeTagCodec_m_pntr;
    uint64_t m_nullShapeTagCodec;
    uint64_t m_eventDispatcher_m_pntr;
    uint64_t m_internalPhysicsCommandDispatcher_m_pntr;
    uint64_t unk658;
    uint64_t m_postCollideTask;
    uint64_t m_postSolveTask;
    uint64_t unk670;
    uint64_t m_simulationContext;
    uint64_t m_actionManager;
    uint64_t unk688;
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 0x141f9daa0
const hknpMotion* _getMotion(const hknpWorld* world, hknpBodyId bodyId)
{
    const hknpBody& body = world->getBody(bodyId);
    return &world->getMotion(body.m_motionId);
}
}   // namespace ns_getMotion_hknpVehicleRayCastWheelCollide
