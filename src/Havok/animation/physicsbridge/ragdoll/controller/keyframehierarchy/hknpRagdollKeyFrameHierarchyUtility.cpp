// Functions of Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyUtility in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSignal2.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkBitFieldBase.h"
#include "hkAabb16.h"
#include "shared/hkSignal.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpSimulation.h"
#include "hknpSolverInfo.h"
#include "shared/hknpStepInput.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "fields/hknpWorld.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkCriticalSection.h"

// @f4 0x141a75410  Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyUtility.cpp:100
namespace ns_hknpRagdollKeyFrameHierarchyUtility_initialize_hknpWorld {
struct hknpBodyId
{
    uint32_t value;
};

class hknpBody;
struct hknpWorld
{
    char pad00[0x20];
    hknpBody* bodyManager;
    char pad28[0xb8];
    hknpMotion* bodyData;
};

struct hknpRagdollKeyFrameHierarchyUtility
{
    struct WorkElem
    {
        hkVector4f m_prevPosition;
        hkQuaternionf m_prevRotation;
        hkVector4f m_prevLinearVelocity;
        hkVector4f m_prevAngularVelocity;
    };

    static void initialize(const hknpWorld* npWorld, hknpBodyId bodyId, WorkElem& workElem);
};

extern const hkVector4f& hknpWorld_getBodyLinearVelocity(const hknpWorld* npWorld, hknpBodyId bodyId);
extern void hknpWorld_getBodyAngularVelocity(const hknpWorld* npWorld, hknpBodyId bodyId, hkVector4f& velocity);
extern void hkQuaternionf_set(hkQuaternionf& rotation, const hkRotationf& source);

// src: PC_PDB_2019 0x141a75410
void hknpRagdollKeyFrameHierarchyUtility::initialize(const hknpWorld* npWorld, hknpBodyId bodyId, WorkElem& workElem)
{
    const hkVector4f& linearVelocity = hknpWorld_getBodyLinearVelocity(npWorld, bodyId);
    workElem.m_prevLinearVelocity = linearVelocity;
    hknpWorld_getBodyAngularVelocity(npWorld, bodyId, workElem.m_prevAngularVelocity);

    int64_t index = (int64_t)(int32_t)bodyId.value;
    int64_t byteOffset = index * 144;
    int32_t rotationIndex = *(int32_t*)((uint8_t*)*(void* *)&((fields::hknpWorld *)npWorld)->m_bodyManager_m_bodies_m_data + byteOffset + 0x68);
    __m128 rotation = *( __m128*)((uint8_t*)*(void* *)&((fields::hknpWorld *)npWorld)->m_motionManager_m_motions_m_data + (int64_t)rotationIndex * 128);
    *( __m128*)&workElem.m_prevPosition = rotation;
    hkQuaternionf_set(workElem.m_prevRotation, *(const hkRotationf*)((uint8_t*)*(void* *)&((fields::hknpWorld *)npWorld)->m_bodyManager_m_bodies_m_data + byteOffset));
}
}   // namespace ns_hknpRagdollKeyFrameHierarchyUtility_initialize_hknpWorld

// @f4 0x141a75490  Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyUtility.cpp:108
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpRagdollKeyFrameHierarchyUtility_initialize_RagdollControl {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?initialize@hknpRagdollKeyFrameHierarchyUtility@@YAXAEBURagdollControl@1@PEAUWorkElem@1@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuAnimation/PhysicsBridge/hkaPhysicsBridge.h -Gd -TP
// source: Havok/Animation/PhysicsBridge/Ragdoll/Controller/KeyFrameHierarchy/hknpRagdollKeyFrameHierarchyUtility.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, class T2> struct hkSignal3;
class hkBitField;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class Stream;
}
class hkIntSpaceUtil;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
struct hkSlot;
class hkaSkeleton;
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
class hknpPhysicsSystem;
class hknpPhysicsSystemData;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpRagdoll;
namespace hknpRagdollKeyFrameHierarchyUtility {
	struct RagdollControl;
}
namespace hknpRagdollKeyFrameHierarchyUtility {
	struct WorkElem;
}
class hknpShapeManager;
class hknpShapeTagCodec;
class hknpSimulationContext;
class hknpSolverData;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
namespace hknpRagdollKeyFrameHierarchyUtility {
	struct RagdollControl
	{
		hknpRagdoll* m_ragdoll;
		hknpWorld* m_rwWorld;
		float m_deltaTime;
		const int* m_boneIndexToDataIndexMap;
		const float* m_boneWeights;
	};
}
class hknpPhysicsSystem : public hkReferencedObject
{
public:
	hkRefPtr<hknpPhysicsSystemData const > m_data;
	hkRefPtr<hknpWorld> m_world;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodyIds;
	hkArray<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>,hkContainerHeapAllocator> m_constraintIds;
};
class hknpRagdoll : public hknpPhysicsSystem
{
public:
	hkRefPtr<hkaSkeleton const > m_skeleton;
	hkArray<uint32_t,hkContainerHeapAllocator> m_boneToBodyMap;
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
	uint32_t m_numMarkedMotions;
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
struct hknpWorldCinfo
{
	enum LeavingBroadPhaseBehavior {};
	enum SimulationType {};
	int m_bodyBufferCapacity;
	hknpBody* m_userBodyBuffer;
	int m_motionBufferCapacity;
	hknpMotion* m_userMotionBuffer;
	uint32_t m_constraintBufferCapacity;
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
	int m_solverMicrosteps;
	int m_solverIterations;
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
	hknpDeactivationManager* __restrict m_deactivationManager;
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
namespace hknpRagdollKeyFrameHierarchyUtility {
	struct WorkElem
	{
		hkVector4f m_prevPosition;
		hkQuaternionf m_prevRotation;
		hkVector4f m_prevLinearVelocity;
		hkVector4f m_prevAngularVelocity;
	};
}
namespace hknpRagdollKeyFrameHierarchyUtility {
	void initialize(hknpRagdollKeyFrameHierarchyUtility::RagdollControl const & control, hknpRagdollKeyFrameHierarchyUtility::WorkElem * workElements);
}
namespace hknpRagdollKeyFrameHierarchyUtility {
	void initialize(hknpWorld const * npWorld, hknpBodyId bodyId, hknpRagdollKeyFrameHierarchyUtility::WorkElem & workElem);
}
class hkaSkeleton : public hkReferencedObject
{
public:
    char m_pad[0x18];
    hkArray<int,hkContainerHeapAllocator> m_bones;   // 0x28
};
namespace hknpRagdollKeyFrameHierarchyUtility {
void initialize(const RagdollControl& control, WorkElem* workElements)
{
    for (int i = 0; i < control.m_ragdoll->m_skeleton->m_bones.getSize(); ++i)
    {
        hknpBodyId bodyId;
        bodyId = control.m_ragdoll->m_boneToBodyMap[i] != -1 ? control.m_ragdoll->m_bodyIds[control.m_ragdoll->m_boneToBodyMap[i]] : hknpBodyId::invalid();
        if (bodyId.value() != 0x7fffffff)
            initialize(control.m_ragdoll->m_world, bodyId, workElements[i]);
    }
}
}
}   // namespace ns_hknpRagdollKeyFrameHierarchyUtility_initialize_RagdollControl
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a75530  Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyUtility.cpp:121
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hknpRagdollKeyFrameHierarchyUtility_applyKeyFrame {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE


struct hknpBody;

class hknpWorld
{
public:
    const hkVector4f& getBodyLinearVelocity(hknpBodyId bodyId) const;
    void getBodyAngularVelocity(hknpBodyId bodyId, hkVector4f& angularVelocity) const;
    void setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity);
    void setBodyAngularVelocity(hknpBodyId bodyId, const hkVector4f& angularVelocity);

    uint8_t unknown000[0x20];
    hknpBody* m_bodies;
    uint8_t unknown028[0xb8];
    hknpMotion* m_motions;
};

struct hknpBody
{
    hkTransformf m_transform;
    uint8_t unknown040[0x28];
    uint32_t m_motionId;
    uint8_t unknown06c[0x24];
};


struct hkaSkeleton
{
    uint8_t unknown000[0x30];
    int m_boneCount;
};

struct hknpRagdoll
{
    uint8_t unknown000[0x18];
    hknpWorld* m_world;
    const hknpBodyId* m_bodyIds;
    uint8_t unknown028[0x18];
    const hkaSkeleton* m_skeleton;
    const int* m_boneToBody;
};

namespace hknpRagdollKeyFrameHierarchyUtility
{
    struct WorkElem
    {
        hkVector4f m_previousPosition;
        hkQuaternionf m_previousRotation;
        hkVector4f m_previousLinearVelocity;
        hkVector4f m_previousAngularVelocity;
    };

    struct PoseData
    {
        hkQsTransformf m_worldFromRoot;
        const hkQsTransformf* m_desiredPoseLocalSpace;
        WorkElem* m_workElements;
    };

    struct RagdollControl
    {
        hknpRagdoll* m_ragdoll;
        hknpWorld* m_rwWorld;
        float m_deltaTime;
        uint8_t unknown014[4];
        const int* m_boneIndexToDataIndexMap;
        const float* m_boneWeights;
    };

    struct ControlData
    {
        float m_hierarchyGain;
        float m_velocityDamping;
        float m_accelerationGain;
        float m_velocityGain;
        float m_positionGain;
        float m_positionMaxLinearVelocity;
        float m_positionMaxAngularVelocity;
        float m_snapGain;
        float m_snapMaxLinearVelocity;
        float m_snapMaxAngularVelocity;
        float m_snapMaxLinearDistance;
        float m_snapMaxAngularDistance;
    };

    struct Output
    {
        float m_stressSquared;
    };

    namespace
    {
        struct MatrixCache
        {
            hkQsTransformf m_desiredPose;
            hkQsTransformf m_optimalPose;
        };

        // calcComPoseUsingHierarchy (src: PC_PDB_2019 0x141a75e70)
        void calcComPoseUsingHierarchy(const hkQsTransformf* desiredPoseLocalSpace, const RagdollControl& ragdollControl, const ControlData* controlPalette, const hkQsTransformf& worldFromRoot, MatrixCache* matrixCache);
    }

    // src: PC_PDB_2019 0x141a75530
    void applyKeyFrame(const PoseData& pose, const RagdollControl& ragdollControl, const ControlData* controlPalette, Output* output)
    {
        hknpWorld* world = ragdollControl.m_ragdoll->m_world;
        const int numBodies = ragdollControl.m_ragdoll->m_skeleton->m_boneCount;
        MatrixCache* matrixCache = hkAllocateStack<MatrixCache>(numBodies);
        calcComPoseUsingHierarchy(pose.m_desiredPoseLocalSpace, ragdollControl, controlPalette, pose.m_worldFromRoot, matrixCache);

        {
            // Q14: Scope the velocity temporaries to the controller loop.
            hkVector4f currentLinearVelocity;
            hkVector4f currentAngularVelocity;
            hkQuaternionf bodyRotation;
            hkVector4f comLocal;
            hkVector4f localAngularVelocity;
            hkSimdFloat32 invDeltaTime = hkSimdFloat32::fromFloat(ragdollControl.m_deltaTime).reciprocal();

            for (int i = 0; i < ragdollControl.m_ragdoll->m_skeleton->m_boneCount; ++i)
            {
                int dataIndex = ragdollControl.m_boneIndexToDataIndexMap ? ragdollControl.m_boneIndexToDataIndexMap[i] : 0;
                int boneBodyIndex = ragdollControl.m_ragdoll->m_boneToBody[i];
                hknpBodyId bodyId = boneBodyIndex != -1 ? ragdollControl.m_ragdoll->m_bodyIds[boneBodyIndex] : hknpBodyId(0x7fffffff);
                int bodyIndex = (int)bodyId.m_value;

                if (dataIndex == -1 || bodyIndex == 0x7fffffff)
                {
                    if (output)
                        output[i].m_stressSquared = 0.0f;
                    continue;
                }

                const ControlData* control = &controlPalette[dataIndex];
                hkSimdFloat32 accelerationGain = hkSimdFloat32::fromFloat(control->m_accelerationGain);
                hkSimdFloat32 velocityGain = hkSimdFloat32::fromFloat(control->m_velocityGain);
                hkSimdFloat32 positionGain = hkSimdFloat32::fromFloat(control->m_positionGain);
                hkSimdFloat32 snapGain = hkSimdFloat32::fromFloat(control->m_snapGain);
                if (ragdollControl.m_boneWeights)
                {
                    hkSimdFloat32 boneWeight = hkSimdFloat32::fromFloat(ragdollControl.m_boneWeights[i]);
                    accelerationGain.mul(boneWeight);
                    velocityGain.mul(boneWeight);
                    positionGain.mul(boneWeight);
                    snapGain.mul(boneWeight);
                }
                hkSimdFloat32 velocityDampingFactor;
                velocityDampingFactor.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), hkSimdFloat32::fromFloat(control->m_velocityDamping));

                const MatrixCache& cache = matrixCache[i];
                WorkElem& work = pose.m_workElements[i];
                const hknpBody* bodies = world->m_bodies;
                // Q14: Widen the body index once for the motion and transform lookups.
                const hkLong bodySlot = bodyIndex;
                const int motionIndex = (int)bodies[bodySlot].m_motionId;
                const hknpMotion& motion = world->m_motions[motionIndex];
                const hkQsTransformf& desiredPose = cache.m_desiredPose;
                // Q14: Keep the target position by value while updating the previous frame.
                const hkVector4f desiredPosition = desiredPose.getTranslation();

                hkVector4f desiredLinearVelocity;
                desiredLinearVelocity.setSub(desiredPosition, work.m_previousPosition);
                desiredLinearVelocity.mul(invDeltaTime);
                hkVector4f accelerationDelta;
                hkVector4f positionDeltaVelocity;
                positionDeltaVelocity.setSub(desiredPosition, motion.m_centerOfMassAndMassFactor);
                positionDeltaVelocity.mul(invDeltaTime);

                accelerationDelta.setSub(desiredLinearVelocity, work.m_previousLinearVelocity);
                work.m_previousLinearVelocity = desiredLinearVelocity;
                work.m_previousPosition = desiredPosition;

                currentLinearVelocity.setMul(world->getBodyLinearVelocity(bodyId), velocityDampingFactor);
                accelerationDelta.m_quad = _mm_mul_ps(
                    _mm_load_ps(reinterpret_cast<const float*>(&accelerationDelta)),
                    _mm_load_ps(reinterpret_cast<const float*>(&accelerationGain)));
                currentLinearVelocity.setAdd(currentLinearVelocity, accelerationDelta);
                desiredLinearVelocity.sub(currentLinearVelocity);
                desiredLinearVelocity.mul(velocityGain);
                currentLinearVelocity.setAdd(currentLinearVelocity, desiredLinearVelocity);

                positionDeltaVelocity.sub(currentLinearVelocity);
                positionDeltaVelocity.mul(positionGain);
                hkSimdFloat32 positionMaxLinearVelocity = hkSimdFloat32::fromFloat(control->m_positionMaxLinearVelocity);
                hkSimdFloat32 positionDeltaVelocityLenSq = positionDeltaVelocity.lengthSquared3();
                if (positionDeltaVelocityLenSq.isGreater(positionMaxLinearVelocity * positionMaxLinearVelocity))
                    positionDeltaVelocity.mul(positionMaxLinearVelocity * positionDeltaVelocityLenSq.sqrtInverse());
                currentLinearVelocity.add(positionDeltaVelocity);

                if (snapGain.isGreaterZero())
                {
                    // Q14: The optimal position is local to the linear snap correction.
                    hkVector4f optimalCenterOfMassPosition;
                    const hkRotationf& rotation = world->m_bodies[bodySlot].m_transform.getRotation();
                    const hkSimdFloat32 z = rotation.getColumn<2>().getW();
                    // The W components of the rotation columns hold the local center of mass.
                    comLocal.m_quad = _mm_movelh_ps(
                        _mm_unpacklo_ps(rotation.getColumn<0>().getW().m_real, rotation.getColumn<1>().getW().m_real),
                        _mm_unpacklo_ps(z.m_real, z.m_real));
                    // Q14: Compute the snap limits before applying the center-of-mass translation.
                    optimalCenterOfMassPosition.setRotatedDir(cache.m_optimalPose.getRotation(), comLocal);
                    hkSimdFloat32 snapLimitVelocity;
                    snapLimitVelocity = hkSimdFloat32::fromFloat(control->m_snapMaxLinearDistance) * invDeltaTime * snapGain;
                    hkSimdFloat32 snapMaxLinearVelocity = hkSimdFloat32::fromFloat(control->m_snapMaxLinearVelocity);
                    hkSimdFloat32 snapMaxLinearVelocitySq;
                    snapMaxLinearVelocitySq = snapMaxLinearVelocity * snapMaxLinearVelocity;
                    optimalCenterOfMassPosition.add(cache.m_optimalPose.getTranslation());
                    hkVector4f snapDeltaVelocity;
                    snapDeltaVelocity.m_quad = _mm_sub_ps(
                        optimalCenterOfMassPosition.m_quad,
                        _mm_load_ps(reinterpret_cast<const float*>(&motion.m_centerOfMassAndMassFactor)));
                    snapDeltaVelocity.mul(invDeltaTime);
                    snapDeltaVelocity.m_quad = _mm_sub_ps(
                        _mm_load_ps(reinterpret_cast<const float*>(&snapDeltaVelocity)),
                        currentLinearVelocity.m_quad);
                    snapDeltaVelocity.mul(snapGain);
                    hkSimdFloat32 snapLinearVelocityLenSq = snapDeltaVelocity.lengthSquared3();
                    const hkSimdFloat32 stressSquared = snapLinearVelocityLenSq / snapMaxLinearVelocitySq;
                    if (snapLinearVelocityLenSq.isGreater(snapMaxLinearVelocitySq))
                    {
                        hkSimdFloat32 scale;
                        // Q14: Apply each linear scale within the branch that computes it.
                        if (snapLinearVelocityLenSq.isGreater(snapLimitVelocity * snapLimitVelocity))
                        {
                            scale = (snapMaxLinearVelocitySq / snapLinearVelocityLenSq).sqrt();
                            snapDeltaVelocity.mul(scale);
                        }
                        else
                        {
                            scale = snapMaxLinearVelocity * snapLimitVelocity * snapLinearVelocityLenSq.reciprocal();
                            snapDeltaVelocity.mul(scale);
                        }
                    }
                    if (output)
                        output[i].m_stressSquared = stressSquared.getReal();
                    currentLinearVelocity.add(snapDeltaVelocity);
                }

                ragdollControl.m_rwWorld->setBodyLinearVelocity(bodyId, currentLinearVelocity);

                bodyRotation.set(world->m_bodies[bodySlot].m_transform.getRotation());

                hkVector4f angleToDesired;
                bodyRotation.estimateAngleTo(desiredPose.getRotation(), angleToDesired);
                hkVector4f desiredAngularVelocity;
                work.m_previousRotation.estimateAngleTo(desiredPose.getRotation(), desiredAngularVelocity);
                work.m_previousRotation = desiredPose.getRotation();
                desiredAngularVelocity.mul(invDeltaTime);

                hkVector4f angularAccelerationDelta;
                angularAccelerationDelta.setSub(desiredAngularVelocity, work.m_previousAngularVelocity);
                work.m_previousAngularVelocity = desiredAngularVelocity;

                // Q14: Keep the damping and acceleration terms separate and align both error reads.
                world->getBodyAngularVelocity(bodyId, localAngularVelocity);
                hkVector4f damped;
                damped.m_quad = _mm_mul_ps(
                    localAngularVelocity.m_quad,
                    velocityDampingFactor.m_real);
                angularAccelerationDelta.m_quad = _mm_mul_ps(
                    angularAccelerationDelta.m_quad,
                    accelerationGain.m_real);
                angularAccelerationDelta.m_quad = _mm_add_ps(
                    angularAccelerationDelta.m_quad,
                    damped.m_quad);
                desiredAngularVelocity.m_quad = _mm_sub_ps(
                    _mm_load_ps(reinterpret_cast<const float*>(&desiredAngularVelocity)),
                    angularAccelerationDelta.m_quad);
                desiredAngularVelocity.m_quad = _mm_mul_ps(
                    desiredAngularVelocity.m_quad,
                    velocityGain.m_real);
                currentAngularVelocity.m_quad = _mm_add_ps(
                    _mm_load_ps(reinterpret_cast<const float*>(&angularAccelerationDelta)),
                    desiredAngularVelocity.m_quad);

                hkVector4f positionDeltaAngularVelocity;
                positionDeltaAngularVelocity.setMul(angleToDesired, invDeltaTime);
                positionDeltaAngularVelocity.sub(currentAngularVelocity);
                positionDeltaAngularVelocity.mul(positionGain);
                hkSimdFloat32 positionMaxAngularVelocity = hkSimdFloat32::fromFloat(control->m_positionMaxAngularVelocity);
                hkSimdFloat32 positionDeltaAngularVelocityLenSq = positionDeltaAngularVelocity.lengthSquared3();
                if (positionDeltaAngularVelocityLenSq.isGreater(positionMaxAngularVelocity * positionMaxAngularVelocity))
                    positionDeltaAngularVelocity.mul(positionMaxAngularVelocity * positionDeltaAngularVelocityLenSq.sqrtInverse());
                currentAngularVelocity.add(positionDeltaAngularVelocity);

                if (snapGain.isGreaterZero())
                {
                    // Q14: Square the speed limit after computing the angular correction.
                    hkVector4f snapAngle;
                    hkSimdFloat32 snapMaxAngularVelocity = hkSimdFloat32::fromFloat(control->m_snapMaxAngularVelocity);
                    bodyRotation.estimateAngleTo(cache.m_optimalPose.getRotation(), snapAngle);
                    hkSimdFloat32 snapLimitAngularVelocity;
                    snapLimitAngularVelocity = hkSimdFloat32::fromFloat(control->m_snapMaxAngularDistance) * invDeltaTime * snapGain;
                    hkVector4f snapDeltaAngularVelocity;
                    snapDeltaAngularVelocity.setMul(snapAngle, invDeltaTime);
                    snapDeltaAngularVelocity.sub(currentAngularVelocity);
                    snapDeltaAngularVelocity.mul(snapGain);
                    hkSimdFloat32 snapMaxAngularVelocitySq;
                    snapMaxAngularVelocitySq = snapMaxAngularVelocity * snapMaxAngularVelocity;
                    hkSimdFloat32 snapAngularVelocityLenSq = snapDeltaAngularVelocity.lengthSquared3();
                    const hkSimdFloat32 stressSquared = snapAngularVelocityLenSq / snapMaxAngularVelocitySq;
                    if (snapAngularVelocityLenSq.isGreater(snapMaxAngularVelocitySq))
                    {
                        hkSimdFloat32 scale;
                        if (snapAngularVelocityLenSq.isGreater(snapLimitAngularVelocity * snapLimitAngularVelocity))
                            scale = (snapMaxAngularVelocitySq / snapAngularVelocityLenSq).sqrt();
                        else
                            scale = snapMaxAngularVelocity * snapLimitAngularVelocity * snapAngularVelocityLenSq.reciprocal();
                        snapDeltaAngularVelocity.mul(scale);
                    }
                    if (output)
                        output[i].m_stressSquared += stressSquared.getReal();
                    currentAngularVelocity.add(snapDeltaAngularVelocity);
                }

                ragdollControl.m_rwWorld->setBodyAngularVelocity(bodyId, currentAngularVelocity);
            }
        }
        hkDeallocateStack(matrixCache, numBodies);
    }
}
}   // namespace ns_hknpRagdollKeyFrameHierarchyUtility_applyKeyFrame
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x141a75e70  Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyUtility.cpp:357
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpRagdollKeyFrameHierarchyUtility_calcComPoseUsingHierarchy {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2

typedef hkHandle<unsigned, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
struct hknpBody {
    hkTransformf m_transform;
    char m_collisionAndMotionState[80];

    // Each rotation column carries one center-of-mass coordinate in its fourth lane.
    void getCenterOfMassLocal(hkVector4f &out) const {
        const hkRotationf &r = m_transform.getRotation();
        const hkVector4f colZ = r.getColumn<2>();
        out.set(r.getColumn<0>().getComponent<3>(), r.getColumn<1>().getComponent<3>(), colZ.getComponent<3>(),
                colZ.getComponent<3>());
    }
};

class hknpWorld;
class hknpMotionManager;
class hknpBodyManager {
  public:
    hknpWorld *m_world;
    hknpMotionManager *m_motionManager;
    hkArray<hknpBody> m_bodies;
};

class hknpWorld : public hkReferencedObject {
  public:
    hknpBodyManager m_bodyManager;
};

class hkaBone;
class hkaSkeleton : public hkReferencedObject {
  public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hknpPhysicsSystemData;
class hknpPhysicsSystem : public hkReferencedObject {
  public:
    hknpPhysicsSystemData* m_data;
    hknpWorld *m_world;
    hkArray<hknpBodyId> m_bodyIds;
    hkArray<unsigned> m_constraintIds;
};

class hknpRagdoll : public hknpPhysicsSystem {
  public:
    const hkaSkeleton *m_skeleton;
    hkArray<int> m_boneToBodyMap;

    hknpBodyId getBodyId(int bone) const {
        int index = m_boneToBodyMap[bone];
        return index != -1 ? m_bodyIds[index] : hknpBodyId::invalid();
    }
};

namespace hknpRagdollKeyFrameHierarchyUtility {
struct RagdollControl {
    hknpRagdoll *m_ragdoll;
    hknpWorld *m_rwWorld;
    float m_deltaTime;
    const int *m_boneIndexToDataIndexMap;
    const float *m_boneWeights;
};

struct ControlData {
    float m_hierarchyGain, m_velocityDamping, m_accelerationGain, m_velocityGain;
    float m_positionGain, m_positionMaxLinearVelocity, m_positionMaxAngularVelocity;
    float m_snapGain, m_snapMaxLinearVelocity, m_snapMaxAngularVelocity, m_snapMaxLinearDistance,
        m_snapMaxAngularDistance;
};

struct MatrixCache {
    hkQsTransformf m_desiredPose, m_zeroHierarchyGainPose;
};

// External linkage retains the separately compiled hierarchy calculation.
// src: PC_PDB_2019 0x141a75e70
void calcComPoseUsingHierarchy(const hkQsTransformf *desiredPoseLocalSpace, const RagdollControl &bodydata,
                               const ControlData *controlPalette, const hkQsTransformf &worldFromPose,
                               MatrixCache *mc) {
    const hknpWorld *world = bodydata.m_ragdoll->m_world;
    for (int i = 0; i < bodydata.m_ragdoll->m_skeleton->m_bones.getSize(); ++i) {
        const hknpBodyId id = bodydata.m_ragdoll->getBodyId(i);
        if (!id.isValid())
            continue;
        const int parent = bodydata.m_ragdoll->m_skeleton->m_parentIndices[i];
        const hkQsTransformf &parentWorldPose = parent >= 0 ? mc[parent].m_zeroHierarchyGainPose : worldFromPose;
        mc[i].m_zeroHierarchyGainPose.setMul(parentWorldPose, desiredPoseLocalSpace[i]);
        const hkQsTransformf &zeroPose = mc[i].m_zeroHierarchyGainPose;
        hkQuaternionf poseOrientation = zeroPose.getRotation();
        hkVector4f position = zeroPose.getTranslation();
        const int control = bodydata.m_boneIndexToDataIndexMap ? bodydata.m_boneIndexToDataIndexMap[i] : 0;
        if (control == -1)
            continue;
        hkSimdFloat32 hierarchyGain = hkSimdFloat32::fromFloat(controlPalette[control].m_hierarchyGain);
        if (bodydata.m_boneWeights)
            hierarchyGain.mul(hkSimdFloat32::fromFloat(bodydata.m_boneWeights[i]));
        if (hierarchyGain.isGreaterZero() && parent >= 0) {
            const hknpBodyId parentId = bodydata.m_ragdoll->getBodyId(parent);
            hkQsTransformf parentT;
            if (parentId.isValid())
                parentT.setFromTransformNoScale(world->m_bodyManager.m_bodies[int(parentId.value())].m_transform);
            else
                parentT = desiredPoseLocalSpace[parent];
            hkQsTransformf desiredBasedOnParent;
            desiredBasedOnParent.setMul(parentT, desiredPoseLocalSpace[i]);
            poseOrientation.setSlerp(poseOrientation, desiredBasedOnParent.getRotation(), hierarchyGain);
            position.setInterpolate(position, desiredBasedOnParent.getTranslation(), hierarchyGain);
        }
        hkVector4f comLocal, newCenterOfMassPosition;
        world->m_bodyManager.m_bodies[int(id.value())].getCenterOfMassLocal(comLocal);
        newCenterOfMassPosition.setRotatedDir(poseOrientation, comLocal);
        mc[i].m_desiredPose.m_translation.setAdd(newCenterOfMassPosition, position);
        mc[i].m_desiredPose.m_rotation = poseOrientation;
        mc[i].m_desiredPose.m_scale = hkVector4f::getConstant<HK_QUADREAL_0>();
    }
}
} // namespace hknpRagdollKeyFrameHierarchyUtility
}   // namespace ns_hknpRagdollKeyFrameHierarchyUtility_calcComPoseUsingHierarchy
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141a76380  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hknpRagdollKeyFrameHierarchyUtility_MatrixCache {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct MatrixCache { uint64_t d[12]; };

MatrixCache* hkAllocateStack_hknpRagdollKeyFrameHierarchyUtility_MatrixCache(int n) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((n * (int)sizeof(MatrixCache)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (MatrixCache*)cur;
    }
    return (MatrixCache*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hknpRagdollKeyFrameHierarchyUtility_MatrixCache

// @f4 0x141a763d0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hknpRagdollKeyFrameHierarchyUtility_MatrixCache {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct LifoAllocator
{
    void* vtable;
    uint64_t unk08;
    int slabSize;
    uint32_t unk14;
    char* cur;
    char* end;
    char* firstNonLifoEnd;
};

void hkLifoAllocator_slowBlockFree(LifoAllocator* allocator, void* p, int numBytes);

void hkDeallocateStack_hknpRagdollKeyFrameHierarchyUtility_MatrixCache(void* ptr, int n)
{
    int numBytes = (n * 96 + 127) & ~127;
    LifoAllocator* allocator = static_cast<LifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedSize = (numBytes + 15) & ~15;
    if (numBytes <= allocator->slabSize && static_cast<char*>(ptr) + alignedSize == allocator->cur &&
        allocator->firstNonLifoEnd != ptr)
    {
        allocator->cur = static_cast<char*>(ptr);
    }
    else
    {
        hkLifoAllocator_slowBlockFree(allocator, ptr, alignedSize);
    }
}
}   // namespace ns_hkDeallocateStack_hknpRagdollKeyFrameHierarchyUtility_MatrixCache

// @f4 0x141a76450  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hknpRagdollKeyFrameHierarchyUtility_MatrixCache_ctor {
// src: PC_PDB_2019 0x141a76450
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkLifoAllocator {
public:
  char pad[0x10];
  int m_slabSize;
  char* m_cur;
  char* m_end;
  void* callSlab(int size) { return allocateFromNewSlab(size); }
protected:
  void* allocateFromNewSlab(int size);
};
struct hkLocalBuffer { void* m_data; int m_size; };
hkLocalBuffer* hkLocalBuffer_hknpRagdollKeyFrameHierarchyUtility_MatrixCache_ctor(hkLocalBuffer* self, int capacity, const char* what)
{
  hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  int sz = (capacity * 96 + 0x7f) & 0xffffff80;
  char* cur = a->m_cur;
  char* next = cur + sz;
  void* p;
  if (sz > a->m_slabSize || next > a->m_end)
    p = a->callSlab(sz);
  else {
    a->m_cur = next;
    p = cur;
  }
  self->m_data = p;
  self->m_size = capacity;
  return self;
}
}   // namespace ns_hkLocalBuffer_hknpRagdollKeyFrameHierarchyUtility_MatrixCache_ctor

// @f4 0x141a764d0  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_hknpRagdollKeyFrameHierarchyUtility_MatrixCache_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

// The thread's scrap heap: a stack of blocks; the newest block can be handed back by moving the top down.
struct ScrapHeapa764d0
{
	void*  unk00;    // 00
	void*  unk08;    // 08
	int    m_limit;  // 10: largest block served from the stack
	int    unk14;    // 14
	char*  m_top;    // 18: end of the newest block
	void*  unk20;    // 20
	void*  m_floor;  // 28
};

// The TLS slot that holds the thread's scrap heap.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// The scrap heap's general free (block and its 16-byte aligned size).
void hkLifoAllocator_slowBlockFree(ScrapHeapa764d0* a_heap, void* a_block, int a_size);

// A block of 96-byte elements taken from the scrap heap: data at +0, element count at +8.
struct ScrapBlocka764d0
{
	void*  m_data;   // 00
	int    m_count;  // 08

	void hkLocalBuffer_hknpRagdollKeyFrameHierarchyUtility_MatrixCache_dtor();
};

// Gives the block back: when it is the newest block on the thread's scrap stack, the top just moves back down to it;
// otherwise the heap's general free takes it.
void ScrapBlocka764d0::hkLocalBuffer_hknpRagdollKeyFrameHierarchyUtility_MatrixCache_dtor()
{
	void* block = m_data;
	int size = (m_count * 96 + 0x7f) & ~0x7f;
	ScrapHeapa764d0* heap = static_cast<ScrapHeapa764d0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	int aligned = (size + 0xf) & ~0xf;
	if (size <= heap->m_limit && static_cast<char*>(block) + aligned == heap->m_top && heap->m_floor != block) {
		heap->m_top = static_cast<char*>(block);
		return;
	}
	hkLifoAllocator_slowBlockFree(heap, block, aligned);
}
}   // namespace ns_hkLocalBuffer_hknpRagdollKeyFrameHierarchyUtility_MatrixCache_dtor

// @f4 0x141a76650  Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyUtility.cpp:431
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpRagdollKeyFrameHierarchyUtility_clipVector {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?clipVector@?A0xaba01f8b@hknpRagdollKeyFrameHierarchyUtility@@YAXAEBVhkSimdFloat32@@AEAVhkVector4f@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuAnimation/PhysicsBridge/hkaPhysicsBridge.h -Gd -TP
// source: Havok/Animation/PhysicsBridge/Ragdoll/Controller/KeyFrameHierarchy/hknpRagdollKeyFrameHierarchyUtility.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
namespace hknpRagdollKeyFrameHierarchyUtility
{
namespace
{
void clipVector(const hkSimdFloat32& maxLen, hkVector4f& vec)
{
	hkSimdFloat32 lenSq = vec.lengthSquared<3>();
	if (lenSq.isGreater(maxLen * maxLen))
	{
		hkSimdFloat32 inv = lenSq.sqrtInverse();
		vec.mul(inv * maxLen);
	}
}
}
}
}   // namespace ns_hknpRagdollKeyFrameHierarchyUtility_clipVector
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
