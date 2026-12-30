// Functions of Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Manifold in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpStepInput.h"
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
#include "havok_base.h"
#include "types/_LIST_ENTRY.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/hkBlockStreamCommandWriter.h"

// @f4 0x141a8ae50  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Manifold.cpp:82
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCharacterProxyInternals_validateManifold {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// body: rebuilt from the listing and PDB layouts (no SDK source for hknp, and the SDK ships no hkpCharacterProxy::validateManifold twin to cite); hkArray::removeAt idiom as in the Havok 2014 hkArray.inl:195 (not HK_FORCE_INLINE-copied); throw() on declarations drops the EH frame
// target: ?validateManifold@hknpCharacterProxyInternals@@QEAAXXZ
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/CharacterControl/Proxy/hknpCharacterProxy_Manifold.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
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
class hkCommand;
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
class hknpCharacterProxy;
class hknpCharacterProxyInternals;
class hknpCharacterProxyListener;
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
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
class hknpCharacterProxy : public hkReferencedObject
{
public:
	struct Contact;
	struct TriggerShape;
	struct Contact
	{
		hkVector4f m_position;
		hkVector4f m_normal;
		float m_distance;
		float m_fraction;
		hknpBodyId m_bodyB;
		unsigned int m_shapeKeyB;
		unsigned int m_shapeKeyA;
		unsigned int m_collisionFilterInfoB;
		hkDebugOnlyMember<hkBool> m_debugWasBodyBRemoved;
	};
	hkArray<hknpCharacterProxy::Contact,hkContainerHeapAllocator> m_manifold;
	const hknpShape* m_shape;
	unsigned __int64 m_userData;
	hknpBodyId m_bodyId;
	unsigned int m_collisionFilterInfo;
	hknpWorld* m_world;
	hkTransformf m_transform;
	hkAabb m_aabb;
	hkVector4f m_velocity;
	hkVector4f m_lastDisplacement;
	float m_dynamicFriction;
	float m_staticFriction;
	hkVector4f m_up;
	float m_keepDistance;
	float m_keepContactTolerance;
	float m_contactAngleSensitivity;
	int m_userPlanes;
	float m_maxCharacterSpeedForSolver;
	float m_characterStrength;
	float m_characterMass;
	hkArray<hknpCharacterProxyListener *,hkContainerHeapAllocator> m_listeners;
	hkArray<hknpCharacterProxy::TriggerShape,hkContainerHeapAllocator> m_overlappingTriggers;
	float m_maxSlopeCosine;
	float m_penetrationRecoverySpeed;
	int m_maxCastIterations;
	hkBool m_refreshManifoldInCheckSupport;
};
class hknpCharacterProxyInternals : public hknpCharacterProxy
{
public:
	void validateManifold() throw();
	void fireContactRemoved(hknpCharacterProxy::Contact const & contact) const;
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
	void acquireReadAccess() throw();
	void releaseReadAccess() throw();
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
struct hkl_ReadCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_ReadCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    ~hkl_ReadCheck() throw() { m_check->releaseReadAccess(); }
};

void hknpCharacterProxyInternals::validateManifold() throw()
{
    for (int i = m_manifold.getSize() - 1; i >= 0; --i)
    {
        hknpBodyId bodyId = m_manifold[i].m_bodyB;
        int keep = 0;
        if (bodyId.isValid())
        {
            int valid;
            {
                hknpWorld* world = m_world;
                hkl_ReadCheck rc(&world->m_threadSafetyCheck);
                valid = (unsigned int)bodyId.value() < (unsigned int)world->m_bodyManager.m_bodies.getCapacity()
                    && world->m_bodyManager.m_bodies[(int)bodyId.value()].m_flags.anyIsSet(3);
            }
            if (valid)
            {
                hknpWorld* world = m_world;
                hkl_ReadCheck rc(&world->m_threadSafetyCheck);
                int valid2;
                {
                    hkl_ReadCheck rc2(&world->m_threadSafetyCheck);
                    valid2 = (unsigned int)bodyId.value() < (unsigned int)world->m_bodyManager.m_bodies.getCapacity()
                        && world->m_bodyManager.m_bodies[(int)bodyId.value()].m_flags.anyIsSet(3);
                }
                keep = valid2 && world->m_bodyManager.m_bodies[(int)bodyId.value()].m_broadPhaseId + 1 != 0;
            }
        }
        if (!keep)
        {
            fireContactRemoved(m_manifold[i]);
            m_manifold.removeAt(i);
        }
    }
}
}   // namespace ns_hknpCharacterProxyInternals_validateManifold
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a8b000  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Manifold.cpp:269
namespace ns_hknpCharacterProxyInternals_createConstraintsFromManifold {
struct hknpCharacterProxyInternals;
struct Object2;
struct StackObj60;

struct hknpCharacterProxyInternals
{
    uint8_t pad0[0x10];
    void* m_manifold_m_data;
    int m_manifold_m_size;
    uint8_t pad1c[0xb4];
    unsigned char md0;
    uint8_t padd1[0x1b];
    int m_userPlanes;
    uint8_t padf0[0x30];
    float m_maxSlopeCosine;
    void createConstraintsFromManifold(float apArg2, Object2* apArg3);
};

struct Object2
{
    void* m0;
    int m8;
    int mc;
};

struct StackObj60
{
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(void*, void*, void*, int, int);
void hknpCharacterProxyInternals_createSurfaceConstraint(hknpCharacterProxyInternals*, void*, float, void*);
void hknpCharacterProxyInternals_addMaxSlopePlane(void*, float, void*, int, Object2*);

void hknpCharacterProxyInternals::createConstraintsFromManifold(float timeTravelled, Object2* constraints)
{
    StackObj60 tmp;
    int value = m_manifold_m_size;
    int count = 0;
    __int64 offset = 0;
    (&constraints->m8)[0] = value;
    (&constraints->m8)[0] = value;
    if (value > 0)
    {
        __int64 r14v = 0;
        do
        {
            hknpCharacterProxyInternals_createSurfaceConstraint(this, (uint8_t*)m_manifold_m_data + r14v, timeTravelled, (uint8_t*)constraints->m0 + r14v);
            hknpCharacterProxyInternals_addMaxSlopePlane(&tmp, m_maxSlopeCosine, &md0, count, constraints);
            count = count + 1;
            r14v = r14v + 0x40;
        } while (count < value);
        offset = r14v;
    }
    if (((int)((constraints->mc & 0x3fffffff) - constraints->m8)) < m_userPlanes && ((int)(constraints->mc & 0x3fffffff)) < ((int)(m_userPlanes + constraints->m8)))
    {
        hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, constraints, (((int)(m_userPlanes + constraints->m8)) < ((int)((constraints->mc & 0x3fffffff) + (constraints->mc & 0x3fffffff))) ? (constraints->mc & 0x3fffffff) + (constraints->mc & 0x3fffffff) : m_userPlanes + constraints->m8), 0x40);
    }
}
}   // namespace ns_hknpCharacterProxyInternals_createConstraintsFromManifold

// @f4 0x141a8b100  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Manifold.cpp:288
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCharacterProxyInternals_createSurfaceConstraint {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PDB 1.10.155 (class hknpThreadSafetyCheck: the read access calls; the scoped ReadAccess type is the text's own)
class hknpThreadSafetyCheck
{
public:
	void acquireReadAccess();
	void releaseReadAccess();

	struct ReadAccess
	{
		explicit ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
		~ReadAccess() { m_check.releaseReadAccess(); }
		hknpThreadSafetyCheck& m_check;
	};
};

struct hknpBodyId
{
	int m_value;                   // 0x00

	bool isValid() const { return m_value != 0x7fffffff; }
	int value() const { return m_value; }
};

struct hknpMotionId
{
	int m_value;                   // 0x00

	int value() const { return m_value; }
};


// src: PDB 1.10.155 (struct hknpBody: the transform, the flags, the motion id and the material id; untouched ranges are gaps named by their offset)
struct hknpBody
{
	enum Flags
	{
		IS_STATIC = 1 << 0,
		IS_DYNAMIC = 1 << 1,
		IS_KEYFRAMED = 1 << 2,
		IS_ACTIVE = 1 << 3
	};

	hkTransform m_transform;                // 0x00
	hkUint32 m_flags;                       // 0x40
	hkUint8 unknown044[0x24];                  // 0x44
	hknpMotionId m_motionId;               // 0x68
	hkUint8 unknown06C[0x4];                   // 0x6c
	hknpMaterialId m_materialId;           // 0x70
	hkUint8 unknown072[0x1e];                  // 0x72

	const hkTransform& getTransform() const { return m_transform; }
};

// src: PDB 1.10.155 (struct hknpMotion: the centre of mass, the previous step velocities and the point velocity member; untouched ranges are gaps)
struct hknpMotion
{
	hkVector4 m_centerOfMassAndMassFactor;  // 0x00
	hkUint8 unknown010[0x50];               // 0x10
	hkVector4 m_previousStepLinearVelocity;   // 0x60
	hkVector4 m_previousStepAngularVelocity;  // 0x70

	void getPointVelocity(const hkVector4& position, hkVector4& velOut) const;
};

// src: PDB 1.10.155 (class hknpSurfaceVelocity: the surface velocity virtual)
class hknpSurfaceVelocity : public hkReferencedObject
{
public:
	virtual void calcSurfaceVelocity(hkVector4Parameter positionWorld, hkVector4Parameter normalWorld,
		const hkTransform& shapeTransform, hkVector4* linearSurfaceVelocityWorldOut,
		hkVector4* angularSurfaceVelocityWorldOut) const = 0;
};

// src: PDB 1.10.155 (struct hknpMaterial: the surface velocity pointer; untouched ranges are gaps named by their offset)
struct hknpMaterial
{
	hkUint8 unknown000[0x30];                  // 0x00
	hknpSurfaceVelocity* m_surfaceVelocity; // 0x30
	hkUint8 unknown038[0x18];                  // 0x38
};

// src: PDB 1.10.155 (struct hknpMaterialLibrary: the entry array and the entry lookup)
struct hknpMaterialLibrary
{
	hkUint8 unknown000[0x28];                  // 0x00
	hknpMaterial* m_entries;                // 0x28

	const hknpMaterial& getEntry(hknpMaterialId materialId) const { return m_entries[materialId.value()]; }
};

// src: PDB 1.10.155 (class hknpWorld: the bodies, motions, material library and thread safety check; the three accessors are the text's own readers)
class hknpWorld
{
public:
	hkUint8 unknown000[0x20];                  // 0x00
	hknpBody* m_bodies;                     // 0x20
	hkUint8 unknown028[0xb8];                  // 0x28
	hknpMotion* m_motions;                  // 0xe0
	hkUint8 unknown0E8[0x4e0];                 // 0xe8
	hknpMaterialLibrary* m_materialLibrary; // 0x5c8
	hkUint8 unknown5D0[0xc0];                 // 0x5d0
	mutable hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690

	const hknpBody& getBody(hknpBodyId bodyId) const
	{
		hknpThreadSafetyCheck::ReadAccess readAccess(m_threadSafetyCheck);
		return m_bodies[bodyId.value()];
	}

	const hknpMotion& getMotion(hknpMotionId motionId) const
	{
		hknpThreadSafetyCheck::ReadAccess readAccess(m_threadSafetyCheck);
		return m_motions[motionId.value()];
	}

	const hknpMaterialLibrary* getMaterialLibrary() const
	{
		hknpThreadSafetyCheck::ReadAccess readAccess(m_threadSafetyCheck);
		return m_materialLibrary;
	}
};

// src: PDB 1.10.155 (class hknpCharacterProxy: the world, the friction values, the keep distance and the recovery speed, and the contact struct; untouched ranges are gaps)
class hknpCharacterProxy
{
public:
	struct Contact
	{
		hkVector4 m_position;               // 0x00
		hkVector4 m_normal;                 // 0x10
		hkReal m_distance;                  // 0x20
		hkReal m_fraction;                  // 0x24
		hknpBodyId m_bodyB;                 // 0x28
		hkUint32 m_shapeKeyB;               // 0x2c
		hkUint32 m_shapeKeyA;               // 0x30
		hkUint32 m_collisionFilterInfoB;    // 0x34
		hkUint8 m_debugWasBodyBRemoved;     // 0x38
	};

	hkUint8 unknown000[0x38];                  // 0x00
	hknpWorld* m_world;                     // 0x38
	hkUint8 unknown040[0x80];                  // 0x40
	hkReal m_dynamicFriction;               // 0xc0
	hkReal m_staticFriction;                // 0xc4
	hkUint8 unknown0C8[0x18];                  // 0xc8
	hkReal m_keepDistance;                  // 0xe0
	hkUint8 unknown0E4[0x40];                  // 0xe4
	hkReal m_penetrationRecoverySpeed;      // 0x124
	hkUint8 unknown128[0x8];                  // 0x128
};

// src: PDB 1.10.155 (struct hkSurfaceConstraintInfo: the plane, the velocity, the friction values and the priority, size 0x40)
struct hkSurfaceConstraintInfo
{
	hkVector4 m_plane;                      // 0x00
	hkVector4 m_velocity;                   // 0x10
	hkReal m_staticFriction;                // 0x20
	hkReal m_extraUpStaticFriction;         // 0x24
	hkReal m_extraDownStaticFriction;       // 0x28
	hkReal m_dynamicFriction;               // 0x2c
	int m_priority;                         // 0x30
};

// src: PDB 1.10.155 (class hknpCharacterProxyInternals: the base and the surface constraint member)
class hknpCharacterProxyInternals : public hknpCharacterProxy
{
public:
	void createSurfaceConstraint(const hknpCharacterProxy::Contact& contact, float timeTravelled,
		hkSurfaceConstraintInfo& constraint) const;
};

// src: PC_PDB_2019 0x141a8b100
void hknpCharacterProxyInternals::createSurfaceConstraint(const hknpCharacterProxy::Contact& contact, float timeTravelled,
	hkSurfaceConstraintInfo& constraint) const
{
	// The contact distance is kept relative to the keep distance.
	hkSimdReal distance; distance.setFromFloat(contact.m_distance - m_keepDistance);
	constraint.m_plane.setXYZ_W(contact.m_normal, distance);
	constraint.m_staticFriction = m_staticFriction;
	constraint.m_dynamicFriction = m_dynamicFriction;
	constraint.m_extraUpStaticFriction = 0.0f;
	constraint.m_extraDownStaticFriction = 0.0f;
	constraint.m_priority = 0;
	constraint.m_velocity.setZero();

	if (contact.m_bodyB.isValid())
	{
		const hknpBody& body = m_world->getBody(contact.m_bodyB);
		const hknpMotion& motion = m_world->getMotion(body.m_motionId);
		if (body.m_flags & (hknpBody::IS_STATIC | hknpBody::IS_KEYFRAMED))
		{
			motion.getPointVelocity(contact.m_position, constraint.m_velocity);
		}
		else
		{
			hkVector4 relPos; relPos.setSub(contact.m_position, motion.m_centerOfMassAndMassFactor);
			constraint.m_velocity.setCross(motion.m_previousStepAngularVelocity, relPos);
			constraint.m_velocity.add(motion.m_previousStepLinearVelocity);
		}

		const hknpMaterial& material = m_world->getMaterialLibrary()->getEntry(body.m_materialId);
		if (material.m_surfaceVelocity)
		{
			hkVector4 surfLinVel = hkVector4::getZero();
			hkVector4 surfAngVel = hkVector4::getZero();
			material.m_surfaceVelocity->calcSurfaceVelocity(contact.m_position, contact.m_normal, body.getTransform(),
				&surfLinVel, &surfAngVel);
			constraint.m_velocity.setAdd(surfLinVel, constraint.m_velocity);
		}

		// Move the plane by the distance its body travels in the given time.
		hkSimdReal time; time.setFromFloat(timeTravelled);
		const hkSimdReal planeVel = constraint.m_plane.dot<3>(constraint.m_velocity);
		constraint.m_plane.setW(constraint.m_plane.getW() - planeVel * time);

		const hkUint32 bodyFlags = body.m_flags;
		if (bodyFlags & hknpBody::IS_STATIC)
		{
			constraint.m_priority = 2;
		}
		else if (bodyFlags & hknpBody::IS_KEYFRAMED)
		{
			constraint.m_priority = 1;
		}
	}

	// Push the character out of penetrating contacts.
	const hkSimdReal planeDistance = constraint.m_plane.getW();
	const hkVector4fComparison penetrating = planeDistance.less(-hkSimdReal::getConstant<HK_QUADREAL_EPS>());
	hkSimdReal recoverySpeed; recoverySpeed.setFromFloat(m_penetrationRecoverySpeed);
	hkVector4 recoveryVel; recoveryVel.setSubMul(constraint.m_velocity, contact.m_normal, recoverySpeed * planeDistance);
	constraint.m_velocity.setSelect(penetrating, recoveryVel, constraint.m_velocity);
	hkSimdReal newDistance; newDistance.setSelect(penetrating, hkSimdReal::getConstant<HK_QUADREAL_0>(), planeDistance);
	hkVector4 plane = constraint.m_plane;
	plane.setW(newDistance);
	constraint.m_plane = plane;
}
}   // namespace ns_hknpCharacterProxyInternals_createSurfaceConstraint
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a8b3d0  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Manifold.cpp:386
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpCharacterProxyInternals_addMaxSlopePlane {
// src: Havok reciprocal square root constants
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree

// src: Havok surface constraint layout and member roles
struct hkSurfaceConstraintInfo
{
    hkVector4f m_plane;
    hkVector4f m_velocity;
    float m_staticFriction;
    float m_dynamicFriction;
    float m_extraUpStaticFriction;
    float m_extraDownStaticFriction;
    int m_priority;
};

class hknpCharacterProxyInternals
{
public:
    static hkBool addMaxSlopePlane(float maxSlopeCos, const hkVector4f& up, int index,
                                  hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator>& constraints);
};

// src: PC_PDB_2019 0x141a8b3d0
hkBool hknpCharacterProxyInternals::addMaxSlopePlane(
    float maxSlopeCos, const hkVector4f& up, int index,
    hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator>& constraints)
{
    const hkSimdFloat32 slopeCos = constraints[index].m_plane.dot<3>(up);
    const hkSimdFloat32 maxCos = hkSimdFloat32::fromFloat(maxSlopeCos);
    const hkSimdFloat32 minCos = hkSimdFloat32::fromFloat(0.01f);
    const hkVector4fComparison belowMax = slopeCos.less(maxCos);
    const hkVector4fComparison aboveMin = slopeCos.greater(minCos);
    hkVector4fComparison needsSlopePlane;
    needsSlopePlane.setAnd(aboveMin, belowMax);
    if (needsSlopePlane.anyIsSet())
    {
        hkSurfaceConstraintInfo& slopeConstraint = constraints.expandOne();
        slopeConstraint = constraints[index];
        slopeConstraint.m_plane.subMul(up, slopeCos);
        slopeConstraint.m_plane.normalize<3>();
        return true;
    }

    return false;
}
}   // namespace ns_hknpCharacterProxyInternals_addMaxSlopePlane
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141a8b930  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hknpCharacterProxy_Contact {
// src: PC_PDB_2019 0x141a8b930

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern int hkMemoryRouter_s_memoryRouter;

class Contact {
public:
    char m_pad[64];
};

class hkLifoAllocator {
public:
    char m_pad[0x10];
    int m_maxSize;
    char* m_current;
    char* m_end;

protected:
    void* allocateFromNewSlab(int nbytes);

    friend Contact* hkAllocateStack_hknpCharacterProxy_Contact(int n, char const* what);
};

Contact* hkAllocateStack_hknpCharacterProxy_Contact(int n, char const* what) {
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = n * static_cast<int>(sizeof(Contact));
    int aligned = (bytes + 0x7f) & ~0x7f;
    char* pointer = allocator->m_current;
    char* newPointer = pointer + aligned;
    if (aligned > allocator->m_maxSize || newPointer > allocator->m_end)
        return static_cast<Contact*>(allocator->allocateFromNewSlab(aligned));
    allocator->m_current = newPointer;
    return reinterpret_cast<Contact*>(pointer);
}
}   // namespace ns_hkAllocateStack_hknpCharacterProxy_Contact

// @f4 0x141a8b980  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hknpCharacterProxy_Contact {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree


struct Contact {
    char bytes[0x40];
};

// src: PC_PDB_2019 0x141a8b980 (hkDeallocateStack<hknpCharacterProxy::Contact>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_hknpCharacterProxy_Contact(Contact* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Contact) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace ns_hkDeallocateStack_hknpCharacterProxy_Contact

// @f4 0x141a8ba70  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hknpCharacterProxy_Contact_dtor {
// src: placeholder name for hkLocalArray destructor hkLocalArray_hknpCharacterProxy_Contact_dtor (hkLifoAllocator inline blockFree; shape from local disassembly)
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
}   // namespace ns_hkLocalArray_hknpCharacterProxy_Contact_dtor

// @f4 0x141a8bbb0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpCharacterProxy_Contact_reserve {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a8bbb0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hknpCharacterProxy_Contact_reserve

// @f4 0x141a8bc00  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hknpCharacterProxy_Contact_setSize {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a8bc00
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
}   // namespace ns_hkArrayBase_hknpCharacterProxy_Contact_setSize

// @f4 0x141a8bcc0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkSurfaceConstraintInfo_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141a8bcc0
template <>
hkResult hkArray<Elem, LocalAlloc>::reserve(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        return hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hkSurfaceConstraintInfo_hkContainerHeapAllocator_reserve

// @f4 0x141a8bd60  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hknpCharacterProxy_Contact_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141a8bd60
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
}   // namespace ns_hkArray_hknpCharacterProxy_Contact_hkContainerHeapAllocator_setSize
