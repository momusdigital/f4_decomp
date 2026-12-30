// Functions of Havok/physics/physics/extensions/vehicle/hknpVehicleInstance in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpStepInput.h"
#include "shared/hkpVehicleFrictionStatus.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkSignal2.h"
#include "hkAabb16.h"
#include "shared/hkSignal.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpDeactivationState.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeQueryInfo.h"
#include "shared/hknpSimulation.h"

// @f4 0x141f97170  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:94
namespace ns_hknpVehicleInstance_dtor {
extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}


struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};



template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hknpAction : public hkReferencedObject {
public:
    uint64_t m_userData;
};

class hknpUnaryAction : public hknpAction {
public:
    uint32_t m_bodyId;
};

class hknpWorld;
class hknpVehicleData : public hkReferencedObject {};
class hknpVehicleDriverInput : public hkReferencedObject {};
class hknpVehicleSteering : public hkReferencedObject {};
class hknpVehicleEngine : public hkReferencedObject {};
class hknpVehicleTransmission : public hkReferencedObject {};
class hknpVehicleBrake : public hkReferencedObject {};
class hknpVehicleSuspension : public hkReferencedObject {};
class hknpVehicleAerodynamics : public hkReferencedObject {};
class hknpVehicleWheelCollide : public hkReferencedObject {};
class hknpTyremarksInfo : public hkReferencedObject {};
class hknpVehicleVelocityDamper : public hkReferencedObject {};
class hknpVehicleDriverInputStatus : public hkReferencedObject {};


// src: PC_PDB_2019 0x141f97170
class hknpVehicleInstance : public hknpUnaryAction {
public:
    struct WheelInfo {
        uint8_t m_data[0xc0];
    };

    virtual ~hknpVehicleInstance();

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
    hkPodArray<WheelInfo> m_wheelsInfo;
    hkpVehicleFrictionStatus m_frictionStatus;
    hknpVehicleDriverInputStatus* m_deviceStatus;
    hkPodArray<uint8_t> m_isFixed;
    float m_wheelsTimeSinceMaxPedalInput;
    uint8_t m_tryingToReverse;
    float m_torque;
    float m_rpm;
    float m_mainSteeringAngle;
    float m_mainSteeringAngleAssumingNoReduction;
    hkPodArray<float> m_wheelsSteeringAngle;
    uint8_t m_isReversing;
    char m_currentGear;
    uint8_t m_delayed;
    float m_clutchDelayCountdown;
};

// src: PC_PDB_2019 0x141f97170
hknpVehicleInstance::~hknpVehicleInstance() {
    if (m_data) {
        m_data->removeReference();
    }
    if (m_driverInput) {
        m_driverInput->removeReference();
    }
    if (m_steering) {
        m_steering->removeReference();
    }
    if (m_engine) {
        m_engine->removeReference();
    }
    if (m_transmission) {
        m_transmission->removeReference();
    }
    if (m_brake) {
        m_brake->removeReference();
    }
    if (m_suspension) {
        m_suspension->removeReference();
    }
    if (m_aerodynamics) {
        m_aerodynamics->removeReference();
    }
    if (m_wheelCollide) {
        m_wheelCollide->removeReference();
    }
    if (m_velocityDamper) {
        m_velocityDamper->removeReference();
    }
    if (m_deviceStatus) {
        m_deviceStatus->removeReference();
    }
    if (m_tyreMarks) {
        m_tyreMarks->removeReference();
    }
}
}   // namespace ns_hknpVehicleInstance_dtor

// @f4 0x141f97980  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:1028
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpVehicleInstance_applyAction {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?applyAction@hknpVehicleInstance@@UEAA?AW4Result@hknpAction@@PEAVhknpWorld@@M@Z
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
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
struct hknpMotionCinfo;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpShapeCastQuery;
class hknpShapeManager;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulationContext;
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
class hknpAction : public hkReferencedObject
{
public:
	enum Result {};
	unsigned __int64 m_userData;
};
class hknpUnaryAction : public hknpAction
{
public:
	hknpBodyId m_bodyId;
};
class hknpVehicleWheelCollide : public hkReferencedObject
{
public:
	struct CollisionDetectionWheelOutput;
	enum WheelCollideType {};
	hkBool m_alreadyUsed;
	hkEnum<hknpVehicleWheelCollide::WheelCollideType,unsigned char> m_type;
	unsigned int m_wheelCollisionFilterInfo;
	virtual void init(const hknpVehicleInstance* instance);
	virtual void collideWheels(const float deltaTime, const hknpVehicleInstance* instance, hknpVehicleWheelCollide::CollisionDetectionWheelOutput* cdInfo, hknpWorld* world);
};
class hknpVehicleInstance : public hknpUnaryAction
{
public:
	struct StepResults;
	struct WheelInfo;
	virtual hknpAction::Result applyAction(hknpWorld * world, float deltaTime);
	void updateBeforeCollisionDetection();
	void stepVehicleUsingWheelCollideOutput(float deltaTime, hknpVehicleWheelCollide::CollisionDetectionWheelOutput const * cdInfo, hknpVehicleInstance::StepResults & vehicleResults);
	void applyForcesFromStep(hknpVehicleInstance::StepResults & vehicleResults);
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
class hkContactPoint
{
public:
	hkVector4f m_position;
	hkVector4f m_separatingNormal;
};
// src: rebuilt from the listing and PDB layouts; hkLocalArray ported from Havok 2014.1 SDK Common/Base/Container/LocalArray/hkLocalArray.h:21-64 (__forceinline only where the SDK has HK_FORCE_INLINE: ctor :33, wasReallocated :47, dtor :53)
struct hknpVehicleWheelCollide::CollisionDetectionWheelOutput
{
    hkContactPoint m_contactPoint;
    float m_contactFriction;
    hknpBodyId m_contactBodyId;
    unsigned int m_contactShapeKey;
    float m_currentSuspensionLength;
    float m_suspensionClosingSpeed;
    float m_suspensionScalingFactor;
};

struct hknpVehicleInstance::StepResults
{
    hkVector4f m_chassisLinearVel;
    hkVector4f m_chassisAngularVel;
    hkVector4f m_groundBodyLinearVel[2];
    hkVector4f m_groundBodyAngularVel[2];
    hknpBodyId m_groundBodyPtr[2];
    hkVector4f m_groundBodyImpulses[32];
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T, hkContainerHeapAllocator>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T, hkContainerHeapAllocator>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }
    T* m_localMemory;
    int m_initialCapacity;
};

struct hkl_ReadCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_ReadCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    ~hkl_ReadCheck() throw() { m_check->releaseReadAccess(); }
};

hknpAction::Result hknpVehicleInstance::applyAction(hknpWorld* world, float deltaTime)
{
    int valid;
    {
        hknpBodyId bid = m_bodyId;
        hkl_ReadCheck rc(&world->m_threadSafetyCheck);
        valid = (int)bid.value();
        if (valid != 0x7fffffff && (unsigned int)valid < (unsigned int)world->m_bodyManager.m_bodies.getCapacity())
        {
            const unsigned int flags = world->m_bodyManager.m_bodies[valid].m_flags.get();
            valid = 1;
            if (!(flags & 3)) valid = 0;
        }
        else
        {
            valid = 0;
        }
    }
    if (valid)
    {
        hknpBody* body;
        {
            hknpBodyId bid = m_bodyId;
            hkl_ReadCheck rc(&world->m_threadSafetyCheck);
            body = &world->m_bodyManager.m_bodies[(int)bid.value()];
        }
        if ((int)(body->m_broadPhaseId + 1) != 0 && (body->m_flags.get() & 8))
        {
            updateBeforeCollisionDetection();
            const int numWheels = m_data->m_numWheels;
            hkLocalArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput> wheelOutput(numWheels);
            m_wheelCollide->collideWheels(deltaTime, this, wheelOutput.begin(), m_world);
            hknpVehicleInstance::StepResults vehicleResults;
            stepVehicleUsingWheelCollideOutput(deltaTime, wheelOutput.begin(), vehicleResults);
            applyForcesFromStep(vehicleResults);
        }
        return (hknpAction::Result)0;
    }
    return (hknpAction::Result)1;
}
}   // namespace ns_hknpVehicleInstance_applyAction
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f97da0  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:1013
namespace ns_hknpVehicleInstance_stepVehicleUsingWheelCollideOutput {
struct hknpVehicleData
{
	char m_previousFields[0x20];
	signed char m_numWheels;
};

struct hknpVehicleWheelCollide
{
	struct CollisionDetectionWheelOutput;
};

struct hknpVehicleAerodynamics
{
	struct AerodynamicsDragOutput
	{
		char m_storage[0x20];
	};
};

struct hknpVehicleInstance
{
	struct StepResults;
	char m_previousFields[0x28];
	hknpVehicleData* m_data;

	void stepVehicleUsingWheelCollideOutput(
		float deltaTime,
		const hknpVehicleWheelCollide::CollisionDetectionWheelOutput* cdInfo,
		StepResults& vehicleResults);
};

struct MonitorStream
{
	char* m_start;
	char* m_end;
	char* m_capacity;
	char* m_capacityMinus16;
};

struct MonitorStreamCommand
{
	const char* m_command;
	unsigned m_timestamp;
	unsigned m_padding;
};

extern const char str_Et[];
extern const char str_TtDoVehicle[];
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
extern unsigned hkMonitorStream_m_instance;

extern "C" void hknpVehicleInstance_updateComponents(
	hknpVehicleInstance* vehicle,
	float deltaTime,
	const hknpVehicleWheelCollide::CollisionDetectionWheelOutput* cdInfo,
	hknpVehicleAerodynamics::AerodynamicsDragOutput* aerodynamicsDragInfo,
	hkInplaceArray<float, 16, hkContainerHeapAllocator>* suspensionForceAtWheel,
	hkInplaceArray<float, 16, hkContainerHeapAllocator>* totalLinearForceAtWheel);
extern "C" void hknpVehicleInstance_simulateVehicle(
	hknpVehicleInstance* vehicle,
	float deltaTime,
	hknpVehicleAerodynamics::AerodynamicsDragOutput* aerodynamicsDragInfo,
	hkInplaceArray<float, 16, hkContainerHeapAllocator>* suspensionForceAtWheel,
	hkInplaceArray<float, 16, hkContainerHeapAllocator>* totalLinearForceAtWheel,
	hknpVehicleInstance::StepResults* vehicleResults);

void hknpVehicleInstance::stepVehicleUsingWheelCollideOutput(
	float deltaTime,
	const hknpVehicleWheelCollide::CollisionDetectionWheelOutput* cdInfo,
	StepResults& vehicleResults) // src: PC_PDB_2019 0x141f97da0
{
	MonitorStream* monitor = static_cast<MonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	char* streamEnd = monitor->m_end;
	if (streamEnd < monitor->m_capacityMinus16)
	{
		MonitorStreamCommand* command = reinterpret_cast<MonitorStreamCommand*>(streamEnd);
		command->m_command = str_TtDoVehicle;
		unsigned __int64 timestamp = __rdtsc();
		char* nextEnd = streamEnd + sizeof(MonitorStreamCommand);
		*reinterpret_cast<unsigned*>(nextEnd - 8) = static_cast<unsigned>(timestamp);
		monitor->m_end = nextEnd;
	}

	hkInplaceArray<float, 16, hkContainerHeapAllocator> suspensionForceAtWheel(this->m_data->m_numWheels);
	hkInplaceArray<float, 16, hkContainerHeapAllocator> totalLinearForceAtWheel(this->m_data->m_numWheels);
	hknpVehicleAerodynamics::AerodynamicsDragOutput aerodynamicsDragInfo;
	hknpVehicleInstance_updateComponents(
		this,
		deltaTime,
		cdInfo,
		&aerodynamicsDragInfo,
		&suspensionForceAtWheel,
		&totalLinearForceAtWheel);
	hknpVehicleInstance_simulateVehicle(
		this,
		deltaTime,
		&aerodynamicsDragInfo,
		&suspensionForceAtWheel,
		&totalLinearForceAtWheel,
		&vehicleResults);

	monitor = static_cast<MonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	streamEnd = monitor->m_end;
	if (streamEnd < monitor->m_capacityMinus16)
	{
		MonitorStreamCommand* command = reinterpret_cast<MonitorStreamCommand*>(streamEnd);
		command->m_command = str_Et;
		unsigned __int64 timestamp = __rdtsc();
		char* nextEnd = streamEnd + sizeof(MonitorStreamCommand);
		*reinterpret_cast<unsigned*>(nextEnd - 8) = static_cast<unsigned>(timestamp);
		monitor->m_end = nextEnd;
	}
}
}   // namespace ns_hknpVehicleInstance_stepVehicleUsingWheelCollideOutput

// @f4 0x141f98580  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:755
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpVehicleInstance_updateComponents {
#define g_vectorfConstants g_vectorfConstants_2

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

struct hknpVehicleWheelCollide { struct CollisionDetectionWheelOutput; };
struct hknpVehicleAerodynamics { struct AerodynamicsDragOutput; };
struct hknpVehicleDriverInput {
    struct FilteredDriverInputOutput { float acceleration, brake, steering; bool handbrake, reverse; };
};
struct hknpVehicleTransmission {
    struct TransmissionOutput { float transmissionRPM, mainTransmittedTorque; float* m_wheelsTransmittedTorque;
        signed char wheelCount; bool reversing; signed char gear; bool delayed; float clutchDelay; };
};
struct hknpVehicleBrake {
    struct WheelBreakingOutput {
        hkInplaceArray<float, 32> m_brakingTorque;
        hkInplaceArray<hkBool, 32> m_isFixed;
        float wheelsTimeSinceMaxPedalInput;
    };
};
struct hknpVehicleData {
    struct WheelComponentParams { float m_radius, m_mass, m_width, m_friction, m_viscosityFriction, m_maxFriction, m_slipAngle, m_forceFeedbackMultiplier, m_maxContactBodyAcceleration; char m_axle; };
    char vehicleHeader[0x20];
    signed char m_numWheels;
    char axleData[0x6f];
    hkArray<WheelComponentParams> m_wheelParams;
};
class hknpVehicleInstance {
    char vehicleComponents[0x28];
    hknpVehicleData* m_data;
    typedef hknpVehicleWheelCollide::CollisionDetectionWheelOutput Collision;
    typedef hknpVehicleDriverInput::FilteredDriverInputOutput Driver;
    typedef hknpVehicleTransmission::TransmissionOutput Transmission;
    typedef hknpVehicleBrake::WheelBreakingOutput Brakes;
    typedef hknpVehicleAerodynamics::AerodynamicsDragOutput Aerodynamics;
protected:
    void updateWheels(float, const Collision*);
    void updateDriverInput(float, Driver&);
    void updateSteering(float, const Driver&);
    void updateTransmission(float, Transmission&);
    void updateEngine(float, const Driver&, const Transmission&);
    void updateBrake(float, const Driver&, Brakes&);
    void updateSuspension(float, const Collision*, hkArray<float>&);
    void updateAerodynamics(float, Aerodynamics&);
public:
    void updateComponents(float, const Collision*, Aerodynamics&, hkArray<float>&, hkArray<float>&);
};

// src: PC_PDB_2019 0x141f98580
void hknpVehicleInstance::updateComponents(float deltaTime, const Collision* cdInfo, Aerodynamics& aerodynamicsDragInfo,
                                            hkArray<float>& suspensionForceAtWheel, hkArray<float>& totalLinearForceAtWheel) {
    hkMonitorStream::getInstance().timer("TtUpdateComponents");
    Driver filteredDriverInputInfo;
    Transmission transmissionInfo;
    Brakes wheelBreakingInfo;
    transmissionInfo.m_wheelsTransmittedTorque = hkAllocateStack<float>(m_data->m_numWheels);
    updateWheels(deltaTime, cdInfo);
    updateDriverInput(deltaTime, filteredDriverInputInfo);
    updateSteering(deltaTime, filteredDriverInputInfo);
    updateTransmission(deltaTime, transmissionInfo);
    updateEngine(deltaTime, filteredDriverInputInfo, transmissionInfo);
    updateBrake(deltaTime, filteredDriverInputInfo, wheelBreakingInfo);
    updateSuspension(deltaTime, cdInfo, suspensionForceAtWheel);
    updateAerodynamics(deltaTime, aerodynamicsDragInfo);
    const hkArray<hknpVehicleData::WheelComponentParams>& wheels=m_data->m_wheelParams;
    for (int i=0; i<m_data->m_numWheels; ++i)
        totalLinearForceAtWheel[i] = (transmissionInfo.m_wheelsTransmittedTorque[i] + wheelBreakingInfo.m_brakingTorque[i]) / wheels[i].m_radius;
    hkDeallocateStack(transmissionInfo.m_wheelsTransmittedTorque, m_data->m_numWheels);
    hkMonitorStream::getInstance().timer(str_Et);
}
}   // namespace ns_hknpVehicleInstance_updateComponents
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f98d90  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.cpp:279
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpVehicleInstance_updateSteering {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpExternMeshShape
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hknpExternMeshShape[16*4]; }

class hknpVehicleInstance;
class hknpVehicleDriverInput {
public:
    struct FilteredDriverInputOutput {
        float m_acceleratorPedalInput;
        float m_brakePedalInput;
        float m_steeringWheelInput;
        hkBool m_handbrakeOn;
        hkBool m_tryingToReverse;
    };
};

class hknpVehicleSteering {
public:
    struct SteeringAnglesOutput {
        float m_mainSteeringAngle;
        float m_mainSteeringAngleAssumingNoReduction;
        hkInplaceArray<float, 32> m_wheelsSteeringAngle;
    };
    virtual ~hknpVehicleSteering();
    virtual void slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void calcMainSteeringAngle(float deltaTime, const hknpVehicleInstance* vehicle,
        const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredDriverInputInfo,
        SteeringAnglesOutput& steeringOut);
};

class hknpVehicleInstance {
public:
    char m_base[0x38];
    hknpVehicleSteering* m_steering;
    char m_pad[0x100 - 0x40];
    float m_mainSteeringAngle;
    float m_mainSteeringAngleAssumingNoReduction;
    hkArray<float> m_wheelsSteeringAngle;
protected:
    void updateSteering(float deltaTime, const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredDriverInputInfo);
};

// src: PC_PDB_2019 0x141f98d90
void hknpVehicleInstance::updateSteering(float deltaTime, const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredDriverInputInfo)
{
    hknpVehicleSteering::SteeringAnglesOutput steeringInfo;
    steeringInfo.m_mainSteeringAngle = m_mainSteeringAngle;
    steeringInfo.m_mainSteeringAngleAssumingNoReduction = m_mainSteeringAngleAssumingNoReduction;
    int numWheels = m_wheelsSteeringAngle.getSize();
    steeringInfo.m_wheelsSteeringAngle.reserve(numWheels);
    steeringInfo.m_wheelsSteeringAngle.setSizeUnchecked(numWheels);
    for (int i = 0; i < m_wheelsSteeringAngle.getSize(); i++)
        steeringInfo.m_wheelsSteeringAngle[i] = m_wheelsSteeringAngle[i];

    m_steering->calcMainSteeringAngle(deltaTime, this, filteredDriverInputInfo, steeringInfo);

    m_mainSteeringAngle = steeringInfo.m_mainSteeringAngle;
    m_mainSteeringAngleAssumingNoReduction = steeringInfo.m_mainSteeringAngleAssumingNoReduction;
    for (int i = 0; i < m_wheelsSteeringAngle.getSize(); i++)
        m_wheelsSteeringAngle[i] = steeringInfo.m_wheelsSteeringAngle[i];
}
}   // namespace ns_hknpVehicleInstance_updateSteering
#pragma pop_macro("HK_MASKTOCMP_F")
