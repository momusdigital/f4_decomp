// Functions of Havok/physics/physics/dynamics/world/hknpWorld in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <type_traits>
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "hknpCollisionTypes.h"
#include <atomic>
#include <utility>
#include <new>
#include "hkcdRay.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <windows.h>
#include <string.h>
#include <algorithm>
#include "shared/ChildBounds.h"
#include "shared/ChildCollection.h"
#include "shared/ChildData.h"
#include "shared/ChildListener.h"
#include "shared/ChildShape.h"
#include "shared/CollisionDetector.h"
#include "shared/CollisionQuery.h"
#include "shared/DispatchField.h"
#include "shared/DispatchSource.h"
#include "shared/Filter.h"
#include "shared/Member10_Object.h"
#include "shared/Member18_Object.h"
#include "shared/Member20_Object.h"
#include "shared/Member28_Object.h"
#include "shared/Member38_Object.h"
#include "shared/Member40_Object.h"
#include "shared/Member8_Object.h"
#include "shared/MessageData.h"
#include "shared/QueryFilterData.h"
#include "shared/Shape.h"
#include "shared/SharedObject.h"
#include "shared/ValueBuffer.h"
#include "shared/Walker.h"
#include "shared/hkObj.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "shared/hknpShapeKeyPath.h"
#include "shared/hknpStepInput.h"
#include "shared/ThreadData.h"
#include "shared/HkReferencedObject.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/hkDiagonalizedMassProperties.h"
#include "shared/Alloc.h"
#include "shared/AllocatorVtable.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSignal2.h"
#include "shared/hkFixedArray.h"
#include "shared/hkSignal.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpDeactivationState.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeQueryInfo.h"
#include "shared/hknpSimulation.h"
#include "shared/hkSlot.h"
#include "fields/hknpModifierManager.h"
#include "fields/hknpMotion.h"
#include "types/hkCommand.h"
#include "types/hkSecondaryCommandDispatcher.h"
#include "types/hknpWorldSignals.h"
#include "types/hknpConstraint.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpIslandIdDiscriminant.h"
#include "types/hknpSolverIdDiscriminant.h"
#include "types/hkPrimaryCommandDispatcher.h"
#include "types/hkTaskGraph.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hknpCollisionQueryDispatcherBase.h"
#include "types/hkClass.h"
#include "types/hkpConstraintData.h"
#include "types/hknpCollisionDetector.h"
#include "types/hknpConstraintForceExceededEventCreator.h"
#include "types/hkGeometry.h"
#include "types/hknpShapeCastQuery.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpRestitutionModifier.h"
#include "types/hknpMassChangerModifier.h"
#include "types/hknpTriggerModifier.h"
#include "types/hknpShapeKeyMask.h"
#include "enums/hknpConstraintSolverType.h"

// @f4 0x1414bc8c0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:902
extern "C" void hknpThreadSafetyCheck_acquireWriteAccess(void* self);
extern "C" void hknpThreadSafetyCheck_releaseWriteAccess(void* self);

extern "C" void hknpWorld_setGravity(void* self, const void* src)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    hknpThreadSafetyCheck_acquireWriteAccess(p + 0x690);
    __m128 value = _mm_load_ps(reinterpret_cast<const float*>(src));
    _mm_store_ps(reinterpret_cast<float*>(p + 0x5B0), value);
    hknpThreadSafetyCheck_releaseWriteAccess(p + 0x690);
}

// @f4 0x1414bc910  Havok/physics/physics/dynamics/world/hknpWorld.cpp:911
namespace ns_hknpWorld_setCollisionFilter {
class hknpCollisionFilter;
// hknpWorld_setCollisionFilter: under the object's lock, forwards the argument to its graph.

struct hknpThreadSafetyCheck
{
    void hknpThreadSafetyCheck_acquireWriteAccess() throw();
    void hknpThreadSafetyCheck_releaseWriteAccess() throw();
};

struct ObjectLockGuard
{
    explicit ObjectLockGuard(hknpThreadSafetyCheck& a_lock) throw() : lock(a_lock) { lock.hknpThreadSafetyCheck_acquireWriteAccess(); }
    ~ObjectLockGuard() throw() { lock.hknpThreadSafetyCheck_releaseWriteAccess(); }

    hknpThreadSafetyCheck& lock;
};

struct hknpModifierManager
{
    void hknpModifierManager_setCollisionFilter(void* a_argument) throw();
};

struct hknpWorld
{
    void hknpWorld_setCollisionFilter(hknpCollisionFilter* a_argument);

    unsigned char pad000[0x150];
    hknpModifierManager* graph;
    unsigned char pad158[0x538];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

void hknpWorld::hknpWorld_setCollisionFilter(hknpCollisionFilter* collisionFilter)
{
    ObjectLockGuard guard(m_threadSafetyCheck);
    graph->hknpModifierManager_setCollisionFilter(collisionFilter);
}
}   // namespace ns_hknpWorld_setCollisionFilter

// @f4 0x1414bd7f0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:1597
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpWorld_createAttachedBodies {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x1414bd7f0, hknpWorld.cpp); layouts via Geiger-1 hklayout (PDB facts, Mathisto); RAII write/read check scopes as in 0x1414b4880
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?createAttachedBodies@hknpWorld@@QEAA?AUhknpBodyId@@PEBUhknpBodyCinfo@@HAEBUhknpMotionCinfo@@W4AdditionMode@1@V?$hkFlags@W4AdditionFlagsEnum@hknpWorld@@E@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/World/hknpWorld.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<int V0> struct hknpMxContactJacobianBase;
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
class hkCriticalSection;
struct hkGeometry;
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
class hkUnionFind;
namespace hkcdGsk {
	struct Cache;
}
struct hknpAabbQuery;
class hknpAction;
class hknpActionManager;
struct hknpBodyCinfo;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhaseConfig;
class hknpCdPairStream;
struct hknpClosestPointsQuery;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
class hknpCollisionDetector;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionPair;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
class hknpCollisionQueryDispatcherBase;
struct hknpCollisionQueryType;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactJacobian;
class hknpCsAbstractJacGrid;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpCsUint8Writer;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
struct hknpEvent;
class hknpEventDispatcher;
struct hknpEventHandlerInput;
struct hknpEventSignal;
struct hknpEventType;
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
struct hknpPointQuery;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpRayCastQuery;
struct hknpShapeCastQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
class hknpShapeManager;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulationContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
struct hknpSolverStep;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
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
	void acquireWriteAccess();
	void acquireReadAccess();
	void releaseReadAccess();
	void releaseWriteAccess();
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
	enum AdditionFlagsEnum {};
	enum AdditionMode {};
	enum SimulationStage {};
	hknpBodyId createAttachedBodies(hknpBodyCinfo const * bodyCinfos, int numBodies, hknpMotionCinfo const & motionCinfo, hknpWorld::AdditionMode additionMode, hkFlags<hknpWorld::AdditionFlagsEnum,unsigned char> additionFlags);
	hknpMotionId createMotion(hknpMotionCinfo const & motionCinfo);
	hknpBodyId createBody(hknpBodyCinfo const & bodyCinfo, hknpWorld::AdditionMode additionMode, hkFlags<hknpWorld::AdditionFlagsEnum,unsigned char> additionFlags);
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
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpBodyQualityIdBaseDiscriminant
{
};
struct hknpMotionPropertiesIdBaseDiscriminant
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
class hkLocalFrame : public hkReferencedObject
{
public:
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
	struct SimpleMaterial;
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
typedef hkLocalFrame hkl_lf;
struct hkl_WriteCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_WriteCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireWriteAccess(); }
    ~hkl_WriteCheck() throw() { m_check->releaseWriteAccess(); }
};
struct hkl_ReadCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_ReadCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    ~hkl_ReadCheck() throw() { m_check->releaseReadAccess(); }
};

hknpBodyId hknpWorld::createAttachedBodies(hknpBodyCinfo const * bodyCinfos, int numBodies, hknpMotionCinfo const & motionCinfo, hknpWorld::AdditionMode additionMode, hkFlags<hknpWorld::AdditionFlagsEnum,unsigned char> additionFlags) throw()
{
    hkl_WriteCheck writeCheck(&m_threadSafetyCheck);
    hknpMotionId motionId = createMotion(motionCinfo);
    for (int i = 0; i < numBodies; i++)
    {
        hknpBodyCinfo bodyCinfoCopy = bodyCinfos[i];
        bodyCinfoCopy.m_motionId = motionId;
        createBody(bodyCinfoCopy, additionMode, additionFlags);
    }
    const hknpMotionId mid = motionId;
    hknpMotion* motion;
    {
        hkl_ReadCheck readCheck(&m_threadSafetyCheck);
        motion = &m_motionManager.m_motions[(int)mid.value()];
    }
    return motion->m_firstAttachedBodyId;
}
}   // namespace ns_hknpWorld_createAttachedBodies
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414bfd30  Havok/physics/physics/dynamics/world/hknpWorld.cpp:1157
namespace ns_hknpWorld_createMotion {
class hknpWorld;
class hknpSpaceSplitter;
class hknpThreadSafetyCheck {
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpMotionCinfo {
    unsigned short m_motionPropertiesId;
    hkBool m_enableDeactivation;
};
class hknpMotionManager {
public:
    class hknpBodyManager *m_bodyManager;
    hkArray<hknpMotion> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    int deleteMarkedMotions();
    hknpMotionId allocateMotion();
    void initializeMotion(hknpMotion *__restrict motion, const hknpMotionCinfo &info, const hknpSpaceSplitter &splitter) const;
};
struct hknpDeactivationState {
    unsigned m_referencePosition, m_referenceOrientation;
    short m_accumVelocityDiff;
    unsigned char m_frameCounter, m_numDeactivationChecks, m_velocityScaleSquared[2];
    void initDeactivationState(int random, bool enableDeactivation);
};
class hknpDeactivationManager {
public:
    hknpWorld *m_world;
    hkArray<hknpDeactivationState> m_deactivationStates;
};
extern void hkSignal2_hknpWorld_hknpMotionManager_fire_2(void *, hknpWorld *, hknpMotionManager *);
extern void hkSignal3_hknpWorld_hknpMotionCinfo_hknpMotionId_fire_2(void *, hknpWorld *, const hknpMotionCinfo *, hknpMotionId);
class hknpWorld : public hkReferencedObject {
public:
    char m_bodyManager[200];
    hknpMotionManager m_motionManager;
    char managerState[368-216-sizeof(hknpMotionManager)];
    hknpSpaceSplitter *m_spaceSplitter;
    char solverState[1184-376];
    hknpDeactivationManager *m_deactivationManager;
    char deactivationOptions[8];
    hknpWorldSignals m_signals;
    char worldState[1680-1200-sizeof(hknpWorldSignals)];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    hknpMotion &accessMotion(hknpMotionId id) {
        m_threadSafetyCheck.acquireWriteAccess();
        hknpMotion &motion = m_motionManager.m_motions[id.m_value];
        m_threadSafetyCheck.releaseWriteAccess();
        return motion;
    }
    hknpMotionId createMotion(const hknpMotionCinfo &motionCinfo);
};

struct WorldReadAccess {
    hknpThreadSafetyCheck &check;
    explicit WorldReadAccess(hknpThreadSafetyCheck &owner) : check(owner) { check.acquireReadAccess(); }
    ~WorldReadAccess() { check.releaseReadAccess(); }
};

// src: PC_PDB_2019 0x1414bfd30
hknpMotionId hknpWorld::createMotion(const hknpMotionCinfo &motionCinfo) {
    m_threadSafetyCheck.acquireWriteAccess();
    { WorldReadAccess read(m_threadSafetyCheck); }
    if (m_motionManager.m_firstFreeMotionId.m_value == hknpMotionId::InvalidValue &&
        !m_motionManager.deleteMarkedMotions()) {
        hkSignal2_hknpWorld_hknpMotionManager_fire_2(&m_signals.m_motionBufferFull, this, &m_motionManager);
        m_motionManager.deleteMarkedMotions();
    }

    hknpMotionId id = m_motionManager.allocateMotion();
    hknpMotion *motion = &accessMotion(id);
    m_motionManager.initializeMotion(motion, motionCinfo, *m_spaceSplitter);

    int count = id.m_value + 1;
    hkArray<hknpDeactivationState> &states = m_deactivationManager->m_deactivationStates;
    if (count > states.getSize())
        states.setSize(count);
    m_deactivationManager->m_deactivationStates[id.m_value].initDeactivationState(id.m_value, motionCinfo.m_enableDeactivation);
    hkSignal3_hknpWorld_hknpMotionCinfo_hknpMotionId_fire_2(&m_signals.m_motionCreated, this, &motionCinfo, id);
    m_threadSafetyCheck.releaseWriteAccess();
    return id;
}
}   // namespace ns_hknpWorld_createMotion

// @f4 0x1414c0640  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2526
namespace ns_hknpWorld_disableConstraint {
struct hknpThreadSafetyCheck
{
	char data[8];
};

void hknpThreadSafetyCheck_acquireWriteAccess(hknpThreadSafetyCheck* lock) throw();
void hknpThreadSafetyCheck_acquireReadAccess(hknpThreadSafetyCheck* lock) throw();
void hknpThreadSafetyCheck_releaseReadAccess(hknpThreadSafetyCheck* lock) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(hknpThreadSafetyCheck* lock) throw();

struct hknpConstraint
{
	char pad0[0x16];
	uint8_t m_flags;      // 0x16
	char pad17[0x38 - 0x17];
};

struct Handle { uint32_t id; };

struct Guard
{
	explicit Guard(hknpThreadSafetyCheck* l) throw() : lock(l) { hknpThreadSafetyCheck_releaseWriteAccess(l); }
	~Guard() throw() { hknpThreadSafetyCheck_releaseWriteAccess(lock); }
	hknpThreadSafetyCheck* lock;
};

struct hknpWorld
{
	char pad0[0x128];
	hknpConstraint* m_constraintManager_m_constraintBuffer;   // 0x128
	char pad130[0x568 - 0x130];
	char queue[0x690 - 0x568];  // 0x568
	hknpThreadSafetyCheck m_threadSafetyCheck;        // 0x690

	void hknpWorld_disableConstraint(Handle h);
};

void hkSignal2_fire_hknpWorld_2(void* queue, hknpWorld* world, uint32_t id) throw();

void hknpWorld::hknpWorld_disableConstraint(Handle constraintId)
{
	hknpThreadSafetyCheck* l = &m_threadSafetyCheck;
	hknpThreadSafetyCheck_acquireWriteAccess(l);
	hknpThreadSafetyCheck_acquireReadAccess(l);
	hknpThreadSafetyCheck_releaseReadAccess(l);
	hknpThreadSafetyCheck_acquireWriteAccess(l);
	hknpThreadSafetyCheck_acquireReadAccess(l);
	hknpThreadSafetyCheck_releaseReadAccess(l);
	hknpConstraint* entry = &m_constraintManager_m_constraintBuffer[constraintId.id];
	Guard guard(l);
	if (!(entry->m_flags & 4)) {
		entry->m_flags |= 4;
		hkSignal2_fire_hknpWorld_2(queue, this, constraintId.id);
	}
}
}   // namespace ns_hknpWorld_disableConstraint

// @f4 0x1414c06f0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2508
namespace ns_hknpWorld_enableConstraint {
struct hknpWorld;
struct WorldAccess;
struct EntityListeners;

struct EntityIndex
{
    uint32_t value;
    EntityIndex() {}
};

struct hknpConstraint
{
    std::aligned_storage<0x16, 1>::type entityState;
    uint8_t m_flags;
    std::aligned_storage<0x21, 1>::type broadphaseState;
};

void hknpThreadSafetyCheck_acquireWriteAccess(WorldAccess* access);
void hknpThreadSafetyCheck_acquireReadAccess(WorldAccess* access);
void hknpThreadSafetyCheck_releaseReadAccess(WorldAccess* access);
void hknpThreadSafetyCheck_releaseWriteAccess(WorldAccess* access);
void hknpWorldEx_handleConstraintActivationMode(hknpWorld* world, hknpConstraint* slot, uint32_t reason);
void hkSignal2_fire_hknpWorld_2(EntityListeners** listeners, hknpWorld* world, EntityIndex index);

inline void EnterWorldWrite(WorldAccess* access)
{
    hknpThreadSafetyCheck_acquireWriteAccess(access);
    hknpThreadSafetyCheck_acquireReadAccess(access);
    hknpThreadSafetyCheck_releaseReadAccess(access);
}

struct hknpWorld
{
    std::aligned_storage<0x128, 8>::type worldState;
    hknpConstraint* m_constraintManager_m_constraintBuffer;
    std::aligned_storage<0x430, 8>::type simulationState;
    EntityListeners* m_signals_m_constraintEnabled;
    std::aligned_storage<0x128, 8>::type listenerState;
    WorldAccess& Access()
    {
        return *reinterpret_cast<WorldAccess*>(reinterpret_cast<uint8_t*>(this) + 0x690);
    }

    hknpConstraint* GetSlot(EntityIndex index)
    {
        WorldAccess* access = &Access();
        EnterWorldWrite(access);
        hknpConstraint* slot = &m_constraintManager_m_constraintBuffer[index.value];
        hknpThreadSafetyCheck_releaseWriteAccess(access);
        return slot;
    }

    void hknpWorld_enableConstraint(EntityIndex index, uint32_t reason);
};

void hknpWorld::hknpWorld_enableConstraint(EntityIndex constraintId, uint32_t activationMode)
{
    WorldAccess* access = &Access();
    EnterWorldWrite(access);
    hknpConstraint* slot = GetSlot(constraintId);

    const uint8_t flags = slot->m_flags;
    if (flags & 4)
    {
        slot->m_flags = flags & ~4;
        hknpWorldEx_handleConstraintActivationMode(this, slot, activationMode);
        hkSignal2_fire_hknpWorld_2(&m_signals_m_constraintEnabled, this, constraintId);
    }
    hknpThreadSafetyCheck_releaseWriteAccess(access);
}
}   // namespace ns_hknpWorld_enableConstraint

// @f4 0x1414c07b0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:3349
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpWorld_findBodyConstraints {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyIdBaseDiscriminant;


typedef hkHandle<hkUint32, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;



class hknpConstraintManager
{
public:
    class Iterator
    {
    public:
        Iterator(const hknpConstraintManager& manager);

        bool isValid() const { return m_id.isValid(); }
        hknpConstraintId getConstraintId() const { return m_id; }
        const hknpConstraint& getConstraint() const { return m_constraints[m_id.value()]; }
        bool increment()
        {
            const hkUint32 nextIndex = m_id.value() + 1;
            m_id = hknpConstraintId(nextIndex);
            return nextIndex < m_numConstraints;
        }

        void next()
        {
            if (increment())
            {
                do
                {
                    if (m_constraints[m_id.value()].m_bodyIdA.isValid())
                    {
                        return;
                    }
                } while (increment());
            }
            m_id = hknpConstraintId::invalid();
        }

        const hknpConstraint* m_constraints;
        hkUint32 m_numConstraints;
        hknpConstraintId m_id;
    };

    char pad00[0x30];
};

class hknpWorld : public hkReferencedObject
{
public:
    void findBodyConstraints(hknpBodyId bodyId, hkArray<hknpConstraintId>& constraintIdsOut) const;

    char pad10[0x120 - 0x10];
    hknpConstraintManager m_constraintManager;
    char pad150[0x690 - 0x150];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x1414c07b0
void hknpWorld::findBodyConstraints(hknpBodyId bodyId, hkArray<hknpConstraintId>& constraintIdsOut) const
{
    constraintIdsOut.clear();
    m_threadSafetyCheck.acquireReadAccess();
    hknpConstraintManager::Iterator it(m_constraintManager);
    m_threadSafetyCheck.releaseReadAccess();
    for (; it.isValid(); it.next())
    {
        const hknpConstraint& constraint = it.getConstraint();
        if (constraint.m_bodyIdA == bodyId || constraint.m_bodyIdB == bodyId)
        {
            constraintIdsOut.pushBack(it.getConstraintId());
        }
    }
}
}   // namespace ns_hknpWorld_findBodyConstraints
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414c0dd0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:1934
namespace ns_hknpWorld_invalidateInactiveCachesForBodies {
struct hknpThreadSafetyCheck {
    uint32_t m_state;
    void hknpThreadSafetyCheck_acquireWriteAccess();
    void hknpThreadSafetyCheck_releaseWriteAccess();
};

struct CheckLockScope {
    hknpThreadSafetyCheck* lock;
    CheckLockScope(hknpThreadSafetyCheck* l) : lock(l) { lock->hknpThreadSafetyCheck_acquireWriteAccess(); }
    ~CheckLockScope() { lock->hknpThreadSafetyCheck_releaseWriteAccess(); }
};

struct hkAabb16 {
    uint16_t key;           // 0x00
    uint16_t first;         // 0x02
    uint16_t second;        // 0x04
    uint16_t value[4];      // 0x06
    uint16_t m_key1;          // 0x0e
};

struct hknpDeactivatedIsland {
    uint8_t unk00[0x59];
    uint8_t disabled;       // 0x59
};

struct hknpDeactivationManager {
    uint8_t unk00[0x18];
    hknpDeactivatedIsland** items;       // 0x18
};

struct hknpBody {
    uint8_t unk00[0x40];
    uint32_t m_flags;         // 0x40
    uint8_t unk44[0x34];
    int32_t material;       // 0x78
    uint8_t unk7c[0x14];
};

struct IndexList {
    int32_t* data;
    int32_t count;
};

struct hknpWorld {
    uint8_t unk00[0x20];
    hknpBody* m_bodyManager_m_bodies_m_data;             // 0x20
    uint8_t unk28[0x10];
    hkAabb16* m_bodyManager_m_previousAabbs_m_data;            // 0x38
    uint8_t unk40[0x460];
    hknpDeactivationManager* m_deactivationManager;   // 0x4a0
    uint8_t unk4a8[0x1e8];
    hknpThreadSafetyCheck m_threadSafetyCheck;             // 0x690

    void hknpWorld_invalidateInactiveCachesForBodies(IndexList* list);
};

void hknpWorld::hknpWorld_invalidateInactiveCachesForBodies(IndexList* bodyIds)
{
    CheckLockScope scope(&m_threadSafetyCheck);
    for (int32_t i = 0; i < bodyIds->count; ++i) {
        int32_t id = bodyIds->data[i];
        hknpBody* entry = &m_bodyManager_m_bodies_m_data[id];
        uint32_t flags = entry->m_flags;
        if ((flags & 2) && !(flags & 8) && m_deactivationManager->items[entry->material]->disabled == 0) {
            entry->m_flags = flags | 0x400;
            hkAabb16* record = &m_bodyManager_m_previousAabbs_m_data[id];
            record->first = 0xffff;
            record->second = 0xffff;
            record->key = 0xffff;
            record->value[0] = 0;
            record->value[1] = 0;
            record->value[2] = 0;
            record->value[3] = 0;
            record->m_key1 = 0;
        }
    }
}
}   // namespace ns_hknpWorld_invalidateInactiveCachesForBodies

// @f4 0x1414c0f90  Havok/physics/physics/dynamics/world/hknpWorld.cpp:1967
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpWorld_rebuildDynamicBodyCollisionCachesInAabb {
// src: rebuilt from the listing and PDB layouts (PDB facts via Geiger-1 hklayout); convertAabb ported from SDK Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.inl (HK_FORCE_INLINE at hkIntSpaceUtil.h:25); hknpBroadPhase virtual slots named from the PDB; hknpBroadPhase::AabbQuery declared __declspec(align(16)): alignment inferred from the game's code (PDB gives size 0x30 only)
// target: ?rebuildDynamicBodyCollisionCachesInAabb@hknpWorld@@QEAAXAEBVhkAabb@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/World/hknpWorld.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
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
template<int V0> struct hknpMxContactJacobianBase;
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
class hkCriticalSection;
struct hkGeometry;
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
class hkUnionFind;
namespace hkcdGsk {
	struct Cache;
}
struct hknpAabbQuery;
class hknpAction;
class hknpActionManager;
struct hknpBodyCinfo;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
class hknpCdPairStream;
struct hknpClosestPointsQuery;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
class hknpCollisionDetector;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionPair;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
class hknpCollisionQueryDispatcherBase;
struct hknpCollisionQueryType;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactJacobian;
class hknpCsAbstractJacGrid;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpCsUint8Writer;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
struct hknpEvent;
class hknpEventDispatcher;
struct hknpEventHandlerInput;
struct hknpEventSignal;
struct hknpEventType;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
struct hknpMotionCinfo;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
struct hknpPointQuery;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
struct hknpShapeType;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
struct hknpSolverStep;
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
	void acquireWriteAccess();
	void acquireReadAccess();
	void releaseReadAccess();
	void releaseWriteAccess();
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
	void rebuildDynamicBodyCollisionCachesInAabb(hkAabb const & aabb);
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
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
class hknpShape : public hkReferencedObject
{
public:
	struct BuildSurfaceGeometryConfig;
	struct GetShapeKeysConfig;
	struct MassConfig;
	struct SdfContactPoint;
	struct SdfQuery;
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpBodyQualityIdBaseDiscriminant
{
};
struct hknpMotionPropertiesIdBaseDiscriminant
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
class hknpCollisionFilter : public hkReferencedObject
{
public:
	enum Type {};
	hkEnum<hknpCollisionFilter::Type,unsigned char> m_type;
};
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
};
class hknpBroadPhase
{
public:
    struct __declspec(align(16)) AabbQuery
    {
        hkAabb16 m_aabb16;
        const hknpCollisionFilter* m_collisionFilter;
        hknpQueryFilterData m_filterData;
        const hknpBody* m_bodies;
    };
    virtual ~hknpBroadPhase();
    virtual void addBodies(const hknpBodyId*, int, hknpBody*) = 0;
    virtual void removeBodies(const hknpBodyId*, int, hknpBody*) = 0;
    virtual void markBodiesDirty(hknpBodyId*, int) = 0;
    virtual void update(hknpBody*, int) = 0;
    virtual void optimize(hknpBody*);
    virtual void buildTaskGraph() = 0;
    virtual void getExtents(hkAabb16&) = 0;
    virtual void findAllPairs() = 0;
    virtual void findNewPairs() = 0;
    virtual void queryAabb(const hknpBroadPhase::AabbQuery&, hkArray<hknpBodyId,hkContainerHeapAllocator>&) = 0;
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
struct hknpIslandIdDiscriminant
{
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
	struct SimpleMaterial;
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
extern void hknpWorld_rebuildBodyCollisionCaches(hknpWorld* world, hknpBodyId bodyId) throw();
extern void hknpDeactivationManager_markBodyForActivation(hknpDeactivationManager* mgr, hknpBodyId bodyId) throw();
extern const hkQuadFloat32 hkIntSpaceUtil_s_aabb16Max;
struct hkl_WriteCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_WriteCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireWriteAccess(); }
    ~hkl_WriteCheck() throw() { m_check->releaseWriteAccess(); }
};
struct hkl_ReadCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_ReadCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    ~hkl_ReadCheck() throw() { m_check->releaseReadAccess(); }
};
// src: Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.h:25 (HK_FORCE_INLINE convertAabb), hkIntSpaceUtil.inl convertAabb body
static __forceinline void hkl_convertAabb(const hkIntSpaceUtil& u, const hkAabb& aabbF, hkAabb16& aabbOut)
{
    hkVector4 mi;  mi.setAdd( u.m_bitOffsetLow,  aabbF.m_min );
    hkVector4 ma;  ma.setAdd( u.m_bitOffsetHigh, aabbF.m_max );
    mi.mul( u.m_bitScale );
    ma.mul( u.m_bitScale );
    hkVector4 minVal; minVal.setZero();
    hkVector4 maxVal; maxVal.m_quad = hkIntSpaceUtil_s_aabb16Max;
    mi.setMax( minVal, mi );
    ma.setMax( minVal, ma );
    mi.setMin( maxVal, mi );
    ma.setMin( maxVal, ma );
    hkIntVector imi; imi.setConvertF32toS32( mi );
    hkIntVector ima; ima.setConvertF32toS32( ma );
    ((hkIntVector&)aabbOut).setConvertU32ToU16( imi, ima );
}

void hknpWorld::rebuildDynamicBodyCollisionCachesInAabb(hkAabb const & aabb) throw()
{
    hkl_WriteCheck writeCheck(&m_threadSafetyCheck);
    {
        hkl_ReadCheck readCheck(&m_threadSafetyCheck);
    }
    hkInplaceArray<hknpBodyId,512,hkContainerHeapAllocator> bodyIds;
    hknpBroadPhase::AabbQuery query;
    hkl_convertAabb(m_intSpaceUtil, aabb, query.m_aabb16);
    query.m_filterData.m_collisionFilterInfo = 0;
    query.m_filterData.m_userData = 0;
    query.m_collisionFilter = 0;
    query.m_bodies = m_bodyManager.m_bodies.begin();
    query.m_filterData.m_materialId = hknpMaterialId(0xffff);
    m_broadPhase->queryAabb(query, bodyIds);
    for (int i = 0; i < bodyIds.getSize(); i++)
    {
        hknpBodyId id = bodyIds[i];
        hknpBody& body = m_bodyManager.m_bodies[(int)id.value()];
        if (0 == (body.m_flags.get() & 9) && hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>(body.m_indexIntoActiveListOrDeactivatedIslandId) != hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>::invalid())
        {
            hknpDeactivationManager_markBodyForActivation(m_deactivationManager, id);
        }
        if (!(body.m_flags.get() & 1))
        {
            hknpWorld_rebuildBodyCollisionCaches(this, id);
        }
    }
}
}   // namespace ns_hknpWorld_rebuildDynamicBodyCollisionCachesInAabb
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414c1f00  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2708
// Does nothing (an empty override or callback).
void hknpWorld_checkConsistency()
{
}

// @f4 0x1414c2060  Havok/physics/physics/dynamics/world/hknpWorld.cpp:3384
namespace ns_hknpWorld_setThreadSafetyAccessChecksEnabled {
struct hknpWorld;

struct hknpWorld
{
    uint8_t pad0[0x690];
    unsigned char m690; // +0x690
    void setThreadSafetyAccessChecksEnabled();
};

void hknpThreadSafetyCheck_setEnabled(void*);

void hknpWorld::setThreadSafetyAccessChecksEnabled()
{
    hknpThreadSafetyCheck_setEnabled(&m690);
}
}   // namespace ns_hknpWorld_setThreadSafetyAccessChecksEnabled

// @f4 0x1414c2080  Havok/physics/physics/dynamics/world/hknpWorld.cpp:1011
namespace ns_hknpWorld_addBodyToMotion {
// Havok physics world body commands (Dynamics/World).

class hknpWorld;

// Callees of the target, declared by the names the pack gives them.
int hkString_memCmp(const void* a, const void* b, int n);  // hkString::memCmp
void hknpMotionUtil_calcSweptBodyAabb(void* body, const void* motion, const void* quality,
                   const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
                   void* intSpaceUtil);                 // hknpMotionUtil::calcSweptBodyAabb

// src: PC_PDB_2019 0x1414c2080
struct hknpBodyId
{
	int m_value;
};


class hknpMotion;

// src: PDB 1.10.155
class __declspec(align(16)) hknpShape
{
public:
    virtual void reserved00();
    virtual void reserved01();
    virtual void reserved02();
    virtual void reserved03();
    virtual void reserved04();
    virtual void reserved05();
    virtual void reserved06();
    virtual void reserved07();
    virtual void reserved08();
    virtual void reserved09();
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual float calcMinAngleBetweenFaces() const;        // +0x80

    unsigned char m_unknown008[8];
    unsigned char m_flags;                                 // 0x10
};

// src: PDB 1.10.155
struct hknpBodyQuality
{
    int m_priority;                                        // 0x00
    unsigned int m_supportedFlags;                         // 0x04
    unsigned int m_requestedFlags;                         // 0x08
    float m_contactCachingRelativeMovementThreshold;        // 0x0c
};

struct hknpBodyQualityLibrary
{
    hknpBodyQuality m_qualities[1];                         // two reserved entries precede the first real quality
};

// src: PDB 1.10.155
class __declspec(align(16)) hknpBody
{
public:
    void updateMotionToBodyTransform(const hknpMotion& motion, const hkQuaternionf* q);
    void updateComCenteredBoundingRadius(const hknpMotion& motion);

    hkTransformf m_transform;                              // 0x00
    unsigned int m_flags;                                  // 0x40
    unsigned int m_collisionFilterInfo;                     // 0x44
    const hknpShape* m_shape;                               // 0x48
    hkAabb16 m_aabb;                                       // 0x50
    unsigned int m_id;                                     // 0x60
    hknpBodyId m_nextAttachedBodyId;                        // 0x64
    hknpMotionId m_motionId;                                // 0x68
    int m_broadPhaseId;                                    // 0x6c
    unsigned short m_materialId;                            // 0x70
    unsigned char m_qualityId;                              // 0x72
    unsigned char m_timAngle;                               // 0x73
    unsigned short m_maxTimDistance;                        // 0x74
    unsigned short m_maxContactDistance;                    // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId; // 0x78
    unsigned short m_radiusOfComCenteredBoundingSphere;     // 0x7c
    unsigned char m_spuFlags;                              // 0x7e
    unsigned char m_shapeSizeDiv16;                         // 0x7f
    unsigned long long m_motionToBodyRotation;              // 0x80
    unsigned long long m_userData;                         // 0x88
};

// src: PDB 1.10.155
class __declspec(align(16)) hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;                 // 0x00
    hkQuaternionf m_orientation;                            // 0x10
    hkHalf m_inverseInertia[4];                             // 0x20
    hknpBodyId m_firstAttachedBodyId;                       // 0x28
    unsigned int m_solverId;                                // 0x2c
    unsigned char m_unknown030[0x0a];
    hkHalf m_maxLinearAccelerationDistancePerStep;          // 0x3a
    hkHalf m_maxRotationToPreventTunneling;                 // 0x3c
    unsigned char m_unknown03e[2];
    hkVector4f m_linearVelocity;                            // 0x40
    unsigned char m_unknown050[0x30];
};

// src: PDB 1.10.155
struct hkIntSpaceUtil
{
    hkVector4f m_bitOffsetLow;                              // 0x00
    hkVector4f m_bitOffsetHigh;                             // 0x10
    hkVector4f m_bitScale;                                  // 0x20
    hkVector4f m_bitScaleInv;                               // 0x30
    hkAabb m_aabb;                                         // 0x40
    hkIntSpaceUtil(const hkIntSpaceUtil& rhs_) : m_bitOffsetLow(rhs_.m_bitOffsetLow), m_bitOffsetHigh(rhs_.m_bitOffsetHigh), m_bitScale(rhs_.m_bitScale), m_bitScaleInv(rhs_.m_bitScaleInv), m_aabb(rhs_.m_aabb) {  }
    hkIntSpaceUtil() {}
};

// src: PC_PDB_2019 0x1414c2080
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_unknown000[0x40];
};

// src: PC_PDB_2019 0x1414c2080
struct hknpBodyManager
{
    unsigned char m_unknown000[0x10];
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;   // 0x10
    unsigned char m_unknown020[0xa8];
};

// src: PC_PDB_2019 0x1414c2080
struct hknpMotionManager
{
    unsigned char m_unknown000[8];
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions; // 0x08
    unsigned char m_unknown018[0x30];
};

// src: PC_PDB_2019 0x1414c2080
struct hknpWorldSignals
{
    unsigned char m_unknown000[0x88];
    unsigned char m_bodyChanged[0x60];
};

// src: PDB 1.10.155
class hknpWorld
{
protected:
    void addBodyToMotion(hknpBodyId bodyId, hknpMotionId motionId, const hkQuaternionf* __restrict worldQbody);

public:
    unsigned char m_unknown000[0x10];
    hknpBodyManager m_bodyManager;                         // 0x10
    hknpMotionManager m_motionManager;                     // 0xd8
    unsigned char m_unknown120[0x60];
    hkIntSpaceUtil m_intSpaceUtil;                         // 0x180
    hkSimdFloat32 m_collisionTolerance;                     // 0x1e0
    unsigned char m_unknown1f0[0x140];
    hknpSolverInfo m_solverInfo;                            // 0x330
    unsigned char m_unknown470[0x40];
    hknpWorldSignals m_signals;                             // 0x4b0
    unsigned char m_unknown598[0x40];
    hknpBodyQualityLibrary* m_qualityLibrary;               // 0x5d8
    unsigned char m_unknown5e0[0xb0];
    hknpThreadSafetyCheck m_threadSafetyCheck;              // 0x690
};

struct CheckSlot { hknpThreadSafetyCheck* p; };

struct QualitySlot { hknpBodyQualityLibrary* p; };

// src: PC_PDB_2019 0x1414c2080
void hknpWorld::addBodyToMotion(hknpBodyId bodyId, hknpMotionId motionId, const hkQuaternionf* worldQbody)
{
    CheckSlot checkSlot = { &m_threadSafetyCheck };

    checkSlot.p->acquireReadAccess();
    checkSlot.p->releaseReadAccess();

    hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
    const int motionIndex = motionId.m_value;

    checkSlot.p->acquireWriteAccess();
    hknpMotion& motion = m_motionManager.m_motions[motionIndex];
    checkSlot.p->releaseWriteAccess();

    const int firstIdx = motion.m_firstAttachedBodyId.m_value;
    int finalMotionId = motionId.m_value;
    body.m_motionId.m_value = finalMotionId;
    if (firstIdx == 0x7fffffff)
    {
        hknpBodyId nextBodyId = bodyId;
        motion.m_firstAttachedBodyId = nextBodyId;
        body.m_nextAttachedBodyId = nextBodyId;
    }
    else
    {
        hknpBody& firstBody = m_bodyManager.m_bodies[firstIdx];
        body.m_nextAttachedBodyId = firstBody.m_nextAttachedBodyId;
        firstBody.m_nextAttachedBodyId = bodyId;
        finalMotionId = motionId.m_value;
    }
    body.m_motionId.m_value = finalMotionId;

    int inertiaCmp;
    {
        hkUint32 zeroInertia[2] = { 0, 0 };
        inertiaCmp = hkString_memCmp(motion.m_inverseInertia, zeroInertia, 8);
    }
    if (inertiaCmp != 0 || motion.m_solverId == 0)
    {
        body.m_flags &= ~4u;
    }
    else
    {
        body.m_flags |= 4u;
    }

    checkSlot.p->acquireReadAccess();
    QualitySlot qualitySlot = { m_qualityLibrary };
    checkSlot.p->releaseReadAccess();

    hknpBodyQuality& quality = qualitySlot.p->m_qualities[(unsigned __int64)body.m_qualityId + 2];
    if ((quality.m_requestedFlags & 0x10000) != 0)
    {
        const hknpShape* shape = body.m_shape;
        if ((shape->m_flags & 1) != 0)
        {
            float maxAng = motion.m_maxRotationToPreventTunneling;
            float current = motion.m_maxRotationToPreventTunneling;
            float minAngle = shape->calcMinAngleBetweenFaces();
            current = hkMath::min2(current, hkMath::min2(maxAng, hkMath::max2(minAngle * 0.5f, 0.05f)));
            motion.m_maxRotationToPreventTunneling = current;
        }
    }

    const float zero = 0.0f;
    if (!(body.m_transform.getTranslation()(3) <= zero))
    {
        hkSimdFloat32 maxLinearAcceleration;
        maxLinearAcceleration.load<1>(&motion.m_maxLinearAccelerationDistancePerStep);
        hkSimdFloat32 limit;
        limit.setFromFloat(body.m_transform.getTranslation()(3));
        maxLinearAcceleration.setMin(maxLinearAcceleration, limit);
        maxLinearAcceleration.store<1>(&motion.m_maxLinearAccelerationDistancePerStep);
    }

    hkQuaternionf q;
    if (worldQbody != nullptr)
        q = *worldQbody;
    else
        q.set(body.m_transform.getRotation());

    body.updateMotionToBodyTransform(motion, &q);

    if (body.m_broadPhaseId + 1 != 0)
        hknpMotionUtil_calcSweptBodyAabb(&body, &motion, &quality, m_collisionTolerance, m_solverInfo, &m_intSpaceUtil);

    body.updateComCenteredBoundingRadius(motion);

    hkSimdFloat32 speed = motion.m_linearVelocity.length<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    hkSimdFloat32 timDistance;
    timDistance.setMul(m_solverInfo.m_distanceToLinearTim, m_solverInfo.m_deltaTime);
    timDistance.mul(speed);
    timDistance.storeSaturateUint16(&body.m_maxTimDistance);
}
}   // namespace ns_hknpWorld_addBodyToMotion

// @f4 0x1414c2320  Havok/physics/physics/dynamics/world/hknpWorld.cpp:1094
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpWorld_removeBodyFromMotion {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpMotionIdDiscriminant;



class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
    char m_data[0x10];
};

struct ReadGuard
{
    __forceinline ReadGuard(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireReadAccess(); }
    __forceinline ~ReadGuard() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct WriteGuard
{
    __forceinline WriteGuard(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireWriteAccess(); }
    __forceinline ~WriteGuard() { m_check.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpBody
{
public:
    __forceinline bool isAddedToWorld() const { return m_broadPhaseId + 1 != 0; }

    char m_pad0[0x60];
    hknpBodyId m_id;                        // +0x60
    hknpBodyId m_nextAttachedBodyId;        // +0x64
    hknpMotionId m_motionId;                // +0x68
    unsigned int m_broadPhaseId;            // +0x6c
    char m_pad70[0x90 - 0x70];
};


class hknpMotionManager
{
public:
    void markMotionForDeletion(hknpMotionId id);

    char m_pad0[0x8];
    hkArray<hknpMotion> m_motions;          // +0x08
};

class hknpWorld;

template <class P0, class P1>
class hkSignal2
{
public:
    void fire(P0 p0, P1 p1);
    char m_data[0x8];
};

class hknpWorld
{
public:
    void removeBodyFromMotion(hknpBody* body);

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        ReadGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return m_bodies[bodyId.value()];
    }
    __forceinline hknpMotion& accessMotion(hknpMotionId motionId)
    {
        WriteGuard guard(m_threadSafetyCheck);
        return m_motionManager.m_motions[motionId.value()];
    }

    char m_pad0[0x20];
    hkArray<hknpBody> m_bodies;             // +0x20
    char m_pad30[0xd8 - 0x30];
    hknpMotionManager m_motionManager;      // +0xd8
    char m_padf0[0x508 - 0xf0];
    hkSignal2<hknpWorld*, hknpMotionId> m_motionDestroyedSignal;   // +0x508
    char m_pad510[0x690 - 0x510];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // +0x690
};

class hknpWorldEx : public hknpWorld
{
public:
    void removeActiveMotionIfNoAddedBodies(hknpMotionId motionId);
};

// src: PC_PDB_2019 0x1414c2320
void hknpWorld::removeBodyFromMotion(hknpBody* body)
{
    if (body->isAddedToWorld())
        getBody(body->m_id);

    const hknpBodyId bodyId = body->m_id;
    const hknpMotionId motionId = body->m_motionId;
    hknpMotion& motion = accessMotion(motionId);

    if (body->m_nextAttachedBodyId.value() == bodyId.value())
    {
        m_motionDestroyedSignal.fire(this, motionId);
        m_motionManager.markMotionForDeletion(motionId);
    }
    else
    {
        hknpBodyId prevId = body->m_nextAttachedBodyId;
        while (m_bodies[prevId.value()].m_nextAttachedBodyId.value() != bodyId.value())
            prevId = m_bodies[prevId.value()].m_nextAttachedBodyId;

        hknpBody* prev = &m_bodies[prevId.value()];
        if (prev == body)
        {
            motion.m_firstAttachedBodyId.m_value = 0x7fffffff;
        }
        else
        {
            prev->m_nextAttachedBodyId = body->m_nextAttachedBodyId;
            motion.m_firstAttachedBodyId = prevId;
        }
        body->m_nextAttachedBodyId = bodyId;
        static_cast<hknpWorldEx*>(this)->removeActiveMotionIfNoAddedBodies(body->m_motionId);
    }
    body->m_motionId.m_value = 0x7fffffff;
}
}   // namespace ns_hknpWorld_removeBodyFromMotion
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414c2440  Havok/physics/physics/dynamics/world/hknpWorld.cpp:1121
namespace ns_hknpWorld_registerBodyAtActiveList {
// The number of a body.
struct hknpMotionId {
    int value() const { return m_value; }

    int m_value;
};


// A body of the world; 128 bytes.
struct Body {
    enum { InvalidId = 0x7FFFFFFF };

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    int32_t unk2C;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

// The bodies of the world.
struct BodyManager {
    void hknpMotionManager_addActiveMotion(Body* body, hknpMotionId id);

    uint64_t unk00;
    Body* m_bodies;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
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
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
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
    uint64_t unk318;
    uint64_t unk320;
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
};


// The table of the records.
struct hknpDeactivationManager {
    uint64_t m_world;
    hknpDeactivationState* m_records;
};

// The part of the world that is told about a changed setting.
struct hknpBodyManager {
    void hknpBodyManager_addSingleBodyToActiveGroup(hknpBodyId setting);

    uint64_t m_world;
    uint64_t m_motionManager;
    uint64_t m_bodies_m_data;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t m_previousAabbs_m_data;
    uint64_t unk30;
    uint64_t m_bodyNames_m_data;
    uint64_t unk40;
    uint64_t m_propertyMap_m_elem;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t m_activeBodyIds_m_data;
    uint64_t unk70;
    uint64_t m_bodyIdToCellIndexMap_m_data;
    uint64_t unk80;
    uint64_t m_scheduledBodyChanges_m_data;
    uint64_t unk90;
    uint64_t m_scheduledBodyChangeIndices_m_data;
    uint64_t unkA0;
    uint64_t m_bodiesToAddAsActive_m_data;
    uint64_t unkB0;
    uint64_t m_bodiesToAddAsInactive_m_data;
    uint64_t unkC0;
};

// A guard entered and left around the change.
struct hknpThreadSafetyCheck {
    void hknpThreadSafetyCheck_acquireWriteAccess();
    void hknpThreadSafetyCheck_releaseWriteAccess();
};

// The simulation world.
struct hknpWorld {
    void hknpWorld_registerBodyAtActiveList(hknpBodyId setting, hknpMotionId id);

    uint64_t unk00;
    uint64_t unk08;
    hknpBodyManager m_listener;
    BodyManager m_bodyManager;
    hknpDeactivationManager* m_deactivationManager;
    uint64_t unk4A8;
    uint64_t m_signals_m_worldDestroyed;
    uint64_t m_signals_m_worldShifted;
    uint64_t m_signals_m_bodyBufferFull;
    uint64_t m_signals_m_bodyBufferChanged;
    uint64_t m_signals_m_bodyCreated;
    uint64_t m_signals_m_bodyAdded;
    uint64_t m_signals_m_bodyRemoved;
    uint64_t m_signals_m_bodyDestroyed;
    uint64_t m_signals_m_motionBufferFull;
    uint64_t m_signals_m_motionBufferChanged;
    uint64_t m_signals_m_motionCreated;
    uint64_t m_signals_m_motionDestroyed;
    uint64_t m_signals_m_staticBodyMoved;
    uint64_t m_signals_m_bodySwitchStaticDynamic;
    uint64_t m_signals_m_bodyAttached;
    uint64_t m_signals_m_bodyDetached;
    uint64_t m_signals_m_bodyShapeChanged;
    uint64_t m_signals_m_bodyChanged;
    uint64_t m_signals_m_constraintBufferFull;
    uint64_t m_signals_m_constraintBufferChanged;
    uint64_t m_signals_m_constraintCreated;
    uint64_t m_signals_m_constraintDestroyed;
    uint64_t m_signals_m_constraintEnabled;
    uint64_t m_signals_m_constraintDisabled;
    uint64_t m_signals_m_immediateConstraintAdded;
    uint64_t m_signals_m_preCollide;
    uint64_t m_signals_m_postCollide;
    uint64_t m_signals_m_preSolve;
    uint64_t m_signals_m_postSolve;
    uint64_t m_commandDispatcher;
    uint64_t m_traceDispatcher;
    uint64_t m_userData;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t m_defaultModifierSet;
    uint64_t m_materialLibrary;
    uint64_t m_motionPropertiesLibrary;
    uint64_t m_qualityLibrary;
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
    uint64_t m_shapeTagCodec;
    uint64_t m_nullShapeTagCodec;
    uint64_t m_eventDispatcher;
    uint64_t m_internalPhysicsCommandDispatcher;
    uint64_t unk658;
    uint64_t m_postCollideTask;
    uint64_t m_postSolveTask;
    uint64_t unk670;
    uint64_t m_simulationContext;
    uint64_t m_actionManager;
    uint64_t unk688;
    hknpThreadSafetyCheck m_guard;
};

// Gives a body a new setting: stores it in the body's record, resets the record's state unless it is unset, and
// tells the body manager and the listener.
void hknpWorld::hknpWorld_registerBodyAtActiveList(hknpBodyId bodyId, hknpMotionId motionId)
{
    hknpDeactivationState& record = m_deactivationManager->m_records[motionId.value()];
    record.m_frameCounter = static_cast<uint8_t>(bodyId.value() & 3);
    if (record.m_numDeactivationChecks != 0xFF) {
        record.m_numDeactivationChecks = 0;
    }

    int index = motionId.value();
    m_guard.hknpThreadSafetyCheck_acquireWriteAccess();
    Body* body = &m_bodyManager.m_bodies[index];
    m_guard.hknpThreadSafetyCheck_releaseWriteAccess();
    if (body->unk2C == Body::InvalidId) {
        m_bodyManager.hknpMotionManager_addActiveMotion(body, motionId);
    }
    m_listener.hknpBodyManager_addSingleBodyToActiveGroup(bodyId);
}
}   // namespace ns_hknpWorld_registerBodyAtActiveList

// @f4 0x1414c24f0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:1137
uint64_t hknpThreadSafetyCheck_acquireReadAccess(uint64_t);
uint64_t hknpThreadSafetyCheck_releaseReadAccess(uint64_t);
uint64_t hknpBodyManager_removeSingleBodyFromActiveList(uint64_t, uint32_t);
uint64_t hknpBodyManager_removeActiveBodyGroup(uint64_t, uint32_t);

void hknpWorld_unregisterBodyAtActiveList(uint64_t self, uint64_t body)
{
    hknpThreadSafetyCheck_acquireReadAccess((self + 0x690));
    hknpThreadSafetyCheck_releaseReadAccess(self + 0x690);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(body + 0x40);
    const int32_t value4 = *reinterpret_cast<const int32_t*>(body + 0x60);
    if (!((value3 & 8) == 0)) {
        const uint32_t value5 = *reinterpret_cast<const uint32_t*>(body + 0x64);
        if (!(value5 != static_cast<uint32_t>(static_cast<int64_t>(value4)))) {
            hknpBodyManager_removeActiveBodyGroup(self + 0x10, static_cast<uint32_t>(static_cast<int64_t>(value4)));
            return;
        }
        hknpBodyManager_removeSingleBodyFromActiveList(self + 0x10, static_cast<uint32_t>(static_cast<int64_t>(value4)));
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(self + 0x20);
        *reinterpret_cast<uint32_t*>(value7 + ((static_cast<uint64_t>(static_cast<int64_t>(value4)) + (static_cast<uint64_t>(static_cast<int64_t>(value4)) * 8) + static_cast<uint64_t>(static_cast<int64_t>(value4)) + (static_cast<uint64_t>(static_cast<int64_t>(value4)) * 8)) * 8) + 0x78) = 0x7fffffff;
        return;
    }
    return;
}

// @f4 0x1414c2590  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:151
// Same code as 0x140043a30 (matched). Original name unknown.

void notImplementedClosestPoints_hknpWorld()
{
}

// @f4 0x1414c25a0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:162
// Same code as 0x140043a30 (matched). Original name unknown.

void nopClosestPoints_hknpWorld()
{
}

// @f4 0x1414c25b0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:173
// Same code as 0x140043a30 (matched). Original name unknown.

void notImplementedShapeCast_hknpWorld()
{
}

// @f4 0x1414c25c0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:184
// Same code as 0x140043a30 (matched). Original name unknown.

void nopShapeCast_hknpWorld()
{
}

// @f4 0x1414c2f30  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:467
void hknpCompressedMeshShapeUtil_getClosestPointsToConvex(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_convexVsCompressedMesh_hknpWorld(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	hknpCompressedMeshShapeUtil_getClosestPointsToConvex(apA, apB, apC, apD, apE, apF, apG, abH);
}

// @f4 0x1414c2f50  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:482
void hknpExternMeshShapeUtil_getClosestPointsToConvex(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_convexVsExternMesh_hknpWorld(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	hknpExternMeshShapeUtil_getClosestPointsToConvex(apA, apB, apC, apD, apE, apF, apG, abH);
}

// @f4 0x1414c2f70  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:497
void hknpHeightFieldShape_getClosestPointsImpl(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_convexVsHeightField_hknpWorld(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	hknpHeightFieldShape_getClosestPointsImpl(apA, apB, apC, apD, apE, apF, apG, abH);
}

// @f4 0x1414c2f90  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:512
void hknpStaticCompoundShape_getClosestPointsImpl(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_convexVsStaticCompound_hknpWorld(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	hknpStaticCompoundShape_getClosestPointsImpl(apA, apB, apC, apD, apE, apF, apG, abH);
}

// @f4 0x1414c2fb0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:527
void hknpDynamicCompoundShape_getClosestPointsImpl(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_convexVsDynamicCompound_hknpWorld(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	hknpDynamicCompoundShape_getClosestPointsImpl(apA, apB, apC, apD, apE, apF, apG, abH);
}

// @f4 0x1414c2fd0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:542
void hknpCompressedMeshShapeUtil_getClosestPointsToCompressedMesh(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_compressedMeshVsCompressedMesh_hknpWorld(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	hknpCompressedMeshShapeUtil_getClosestPointsToCompressedMesh(apA, apB, apC, apD, apE, apF, apG, abH);
}

// @f4 0x1414c2ff0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:557
void hknpCompressedMeshShapeUtil_getClosestPointsToHeightfield(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_heightFieldVsCompressedMesh_hknpWorld(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	hknpCompressedMeshShapeUtil_getClosestPointsToHeightfield(apA, apB, apC, apD, apE, apF, apG, abH);
}

// @f4 0x1414c3010  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:572
void hknpHeightFieldShape_getClosestPointsToHeightfieldImpl(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void hknpClosestPointFuncs_heightFieldVsHeightfield_hknpWorld(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	hknpHeightFieldShape_getClosestPointsToHeightfieldImpl(apA, apB, apC, apD, apE, apF, apG, abH);
}

// @f4 0x1414c3030  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:588
namespace ns_hknpClosestPointFuncs_externMeshVsShape_hknpWorld {
class hknpCollisionQueryCollector;
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct hknpShapeKeyPath
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// The query being run (0x38 bytes).
struct hknpClosestPointsQuery
{
    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    void* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
class hkTransformf;
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    hknpBody* unk00;                // 0x00
    hknpShape* unk08;                // 0x08
    hknpShape* unk10;                // 0x10
    hknpShapeKeyPath path;     // 0x18
    hkTransformf* unk20;                // 0x20
    hknpShapeKeyMask* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

void hknpTriangleShape_setVertices(ChildShape* child, ChildData* data, ChildData* out0,
                   ChildData* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker* walker, hknpClosestPointsQuery* query, hknpShapeQueryInfo* context,
                   const Filter* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape_hknpWorld(Walker* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
                   const Filter* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    Shape* shape = (Shape*)query.shape;
    ChildCollection* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData triangleVertices;
        children->GetChild(i, &triangleVertices);
        ChildShape* child = queryContext->childShape;
        ChildBounds bounds;
        hknpTriangleShape_setVertices(child, &triangleVertices, &bounds.lower, &bounds.upper);
        child->filterInfo = targetShape->filterInfo;

        hknpShapeQueryInfo triangleShapeInfo(queryShapeInfo);
        triangleShapeInfo.path.Append(i, shape->keyBits);

        hknpClosestPointsQuery childQuery = query;
        childQuery.shape = child;

        if (queryContext->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            queryContext->listener->OnChild(childKey, 4, queryShapeInfo.unk00, queryShapeInfo.unk08, shape, triangleShapeInfo.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext->dispatcher, queryContext, &childQuery, &triangleShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_externMeshVsShape_hknpWorld

// @f4 0x1414c3270  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:635
namespace ns_hknpClosestPointFuncs_compoundVsShape_hknpWorld {
class hknpCollisionQueryCollector;
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransformf {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransformf& a, const hkTransformf& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransformf& out, const hkTransformf& aTb, const hkTransformf& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)
extern const hkVector4 g_vectorfConstants_35_m128_f32_0;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransformf m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const uint8_t newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};


// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransformf*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
};


struct hknpClosestPointsQuery {
    uint64_t q00;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t q30;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void overrideInitialFilterData();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransformf& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape_hknpWorld(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const void* targetShapeFilterData, const void* targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)query.m_shape;
    for (hknpStaticCompoundShape::Iterator iter(*shape); iter.isValid(); iter.next()) {
        const hknpShapeInstance& instance = shape->m_instances[iter.getIndex()];

        hkTransformf queryChildToTarget;
        queryChildToTarget.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransformf queryChildToWorld;
        SetMul(queryChildToWorld, *queryShapeInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceShapeInfo = queryShapeInfo;
        instanceShapeInfo.m_shapeKeyPath.appendSubKey(iter.getIndex(), shape->m_numShapeKeyBits);
        instanceShapeInfo.m_shapeToWorld = &queryChildToWorld;
        instanceShapeInfo.m_shapeAabb = 0;
        instanceShapeInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 diff = _mm_sub_ps(instance.m_scale.m_quad, g_vectorfConstants_3_m128_f32_0.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        __m128 scale = instance.m_scale.m_quad;
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, g_vectorfConstants_35_m128_f32_0.m_quad)) & 7) != 7) {
            instanceShapeInfo.m_shapeIsScaled = 1;
            instanceShapeInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceShapeInfo.m_shapeScale.m_quad = scale;
            instanceShapeInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        hknpClosestPointsQuery childQuery = query;
        childQuery.m_shape = childShape;
        if (queryContext->m_shapeTagCodec)
            queryContext->m_shapeTagCodec->decode(instance.m_shapeTag, 4, queryShapeInfo.m_body, queryShapeInfo.m_rootShape, shape,
                instanceShapeInfo.m_shapeKeyPath.m_key, childShape, &childQuery.m_filterData);

        queryContext->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext, childQuery, instanceShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
            queryChildToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_hknpWorld

// @f4 0x1414c35b0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:694
void hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_hknpWorld(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_hknpWorld(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_hknpWorld(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_hknpWorld(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape_hknpWorld(object, source, count, context, value, index, flags, mode, data);
}

// @f4 0x1414c3620  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:785
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCastShapeFuncs_castShapeConvex_hknpWorld {
#define HK_DISABLE_MATH_CONSTRUCTORS

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;             // 0x00
    hkUint16 m_pad02;                        // 0x02
    hkUint32 m_collisionFilterInfo;          // 0x04
    hkUint64 m_userData;                     // 0x08
};

struct hknpCollisionQuery {
    const class hknpCollisionFilter* m_filter; // 0x00
    hknpQueryFilterData m_filterData;          // 0x08
    hkUint8 m_levelOfDetail;                   // 0x18
    hkUint8 m_pad19[7];                        // 0x19
};


class hknpBody {
public:
    hkTransformf m_transform;                 // 0x00
    hkUint32 m_flags;                         // 0x40
    hkUint32 m_collisionFilterInfo;           // 0x44
    const class hknpShape* m_shape;           // 0x48
    hkUint8 m_aabb[16];                       // 0x50
    hknpBodyId m_id;                          // 0x60
    __forceinline hknpBodyId getId() const { return m_id; }
    hkUint8 m_pad64[0x2c];                    // 0x64
};


struct hkRelArrayHeader {
    hkUint16 m_size;
    hkUint16 m_offset;
    __forceinline const hkcdVertex* begin() const {
        return reinterpret_cast<const hkcdVertex*>(
            reinterpret_cast<const char*>(this) + m_offset);
    }
};

class hknpConvexShape {
public:
    hkUint8 m_pad00[0x14];                    // 0x00
    hkFloat32 m_convexRadius;                 // 0x14
    hkUint8 m_pad18[0x18];                    // 0x18
    union {
        struct {
            hkUint16 m_numVertices;                   // 0x30
            hkUint16 m_verticesOffset;                // 0x32
        };
        hkRelArrayHeader m_vertices;
    };

    __forceinline const hkcdVertex* getVertices() const {
        return m_vertices.begin();
    }
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    const hknpConvexShape* m_shape;           // 0x20
    hkUint8 m_pad28[0x18];                    // 0x28
    hkVector4f m_ray;                         // 0x40
    hkUint8 m_pad50[0x10];                    // 0x50
    hkFloat32 m_maxExtraPenetration;          // 0x60
    hkFloat32 m_startFraction;                // 0x64
    hkFloat32 m_accuracy;                     // 0x68
};

class hknpShapeKeyMask;
struct hknpShapeQueryInfo {
    const hknpBody* m_body;                   // 0x00
    const class hknpShape* m_rootShape;       // 0x08
    const class hknpShape* m_parentShape;     // 0x10
    hknpShapeKeyPath m_shapeKeyPath;          // 0x18
    const hkTransformf* m_shapeToWorld;       // 0x20
    const hknpShapeKeyMask* m_scalingInternals;           // 0x28
    hkFloat32 m_scaledRadius;                 // 0x30
    hkBool32 m_isScaled;                      // 0x34
    hkUint64 m_pad38;                         // 0x38
    hkVector4f m_scale;                       // 0x40
    hkVector4f m_offset;                      // 0x50
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;                  // 0x00
        hknpMaterialId m_shapeMaterialId;     // 0x04
        hkUint16 m_pad06;                     // 0x06
        hkUint32 m_shapeKey;                  // 0x08
        hkUint32 m_shapeCollisionFilterInfo;  // 0x0c
        hkUint64 m_shapeUserData;             // 0x10

        __forceinline BodyInfo()
            : m_bodyId(0x7fffffff)
            , m_shapeKey(0xffffffffU)
        {
            m_shapeMaterialId = hknpMaterialId(0xffff);
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;                    // 0x00
    hkVector4f m_normal;                      // 0x10
    hkFloat32 m_fraction;                     // 0x20
    hkUint32 m_pad24;                         // 0x24
    BodyInfo m_queryBodyInfo;                 // 0x28
    BodyInfo m_hitBodyInfo;                   // 0x40
    hkUint64 m_queryType;                     // 0x58

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.402820018375656e38f;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;                                  // 0x10
    virtual void addHit(const hknpCollisionResult& hit) = 0;   // 0x18
    virtual bool hasHit() const = 0;                           // 0x20
    virtual int getNumHits() const = 0;                        // 0x28
    virtual const hknpCollisionResult* getHits() const = 0;    // 0x30

    hkInt32 m_numHits;                        // 0x08
    hkSimdFloat32 m_earlyOutThreshold;        // 0x10
};

namespace hkcdGsk {
    enum GetClosestPointStatus {
        GET_CLOSEST_POINT_STATUS_OK = 0
    };

    struct GetClosestPointInput {
        hkTransformf m_aTb;                   // 0x00
        hkUint32 m_enableGjk;                 // 0x40
        hkUint32 m_pad44[3];                  // 0x44
        hkSimdFloat32 m_maxDistance;          // 0x50
        hkFloat32 m_tolerance;                // 0x60
        hkUint32 m_pad64[3];                  // 0x64
    };

    struct Cache {
        hkUint8 m_data[4];                    // 0x00
        hkUint8 m_gskFlags;                   // 0x04
    };

    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;             // 0x00
        hkVector4f m_normalInA;               // 0x10
        hkVector4f m_closestPointOnA;         // 0x20
    };

    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA,
        int numVertsA,
        const hkcdVertex* vertsB,
        int numVertsB,
        const GetClosestPointInput& input,
        Cache* __restrict cache,
        GetClosestPointOutput& output);
}


extern "C" {
    extern const __m128 hkMath_hkSse_floatThree;
    extern const __m128 hkMath_hkSse_floatHalf;
}
static __forceinline __m128 quadRsqrt23(const __m128& r)
{
    const __m128 e = _mm_rsqrt_ps(r);
    const __m128 he = _mm_mul_ps(_mm_load_ps(reinterpret_cast<const float*>(&hkMath_hkSse_floatHalf)), e);
    const __m128 ree = _mm_mul_ps(_mm_mul_ps(r, e), e);
    return _mm_mul_ps(he, _mm_sub_ps(_mm_load_ps(reinterpret_cast<const float*>(&hkMath_hkSse_floatThree)), ree));
}

static __forceinline hkSimdFloat32 rsqrt23SetZero(const hkSimdFloat32& r)
{
    const __m128 equalsZero = _mm_cmple_ps(r.m_real, _mm_setzero_ps());
    hkSimdFloat32 rNonZero = r;
    const __m128 e = quadRsqrt23(rNonZero.m_real);
    hkSimdFloat32 out; out.m_real = _mm_andnot_ps(equalsZero, e);
    return out;
}

static __forceinline void setDiv12ZeroP_B(hkSimdFloat32& self, hkSimdFloat32Parameter a, hkSimdFloat32Parameter b, hkSimdFloat32Parameter z) {
    hkSimdFloat32 bNonZero = b;
    const hkSingleFloat32 equalsZero = _mm_cmpeq_ps(bNonZero.m_real, z.m_real);
    hkSingleFloat32 e;
    hkSimdReal_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_real = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP_B(hkVector4f& self, hkVector4fParameter a, hkVector4fParameter b, hkSimdFloat32Parameter z) {
    hkVector4f bNonZero = b;
    const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(bNonZero.m_quad, z.m_real);
    hkQuadFloat32 e;
    hkVector4_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_quad = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP(hkSimdFloat32& self, hkSimdFloat32Parameter a, hkSimdFloat32Parameter b, hkSimdFloat32Parameter z) {
    const hkSingleFloat32 equalsZero = _mm_cmpeq_ps(b.m_real, z.m_real);
    hkSimdFloat32 bNonZero = b;
    hkSingleFloat32 e;
    hkSimdReal_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_real = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP(hkVector4f& self, hkVector4fParameter a, hkVector4fParameter b, hkSimdFloat32Parameter z) {
    const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(b.m_quad, z.m_real);
    hkVector4f bNonZero = b;
    hkQuadFloat32 e;
    hkVector4_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_quad = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void closestPointOnTriangleRef(
    const hkVector4f& p,
    const hkcdVertex* targetVerts,
    hkVector4f& closestPoint,
    hkSimdFloat32Parameter zeroParam)
{
    hkVector4f zeroVec;
    zeroVec.setXYZ_W(
        hkVector4f::getConstant<HK_QUADREAL_0>(),
        hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
    hkVector4f oneVec;
    oneVec.setXYZ_W(
        hkVector4f::getConstant<HK_QUADREAL_1>(),
        hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

    const hkVector4f v0 = targetVerts[0];
    const hkVector4f v1 = targetVerts[1];
    const hkVector4f v2 = targetVerts[2];

    hkVector4f e01; e01.setSub(v1, v0);
    hkVector4f e12; e12.setSub(v2, v1);
    hkVector4f e20; e20.setSub(v0, v2);
    hkVector4f p0; p0.setSub(p, v0);
    hkVector4f p2; p2.setSub(p, v2);
    hkVector4f p1; p1.setSub(p, v1);

    hkVector4f n; n.setCross(e01, e12);
    hkVector4f c0; c0.setCross(e01, p0);
    hkVector4f c1; c1.setCross(e12, p1);
    hkVector4f c2; c2.setCross(e20, p2);

    hkVector4f dots;
    hkVector4fUtil::dot3_3vs3(c0, n, c1, n, c2, n, dots);

    if (dots.greater(zeroVec).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        const hkSimdFloat32 nLenSq = n.lengthSquared<3>();
        const hkSimdFloat32 nDotP0 = n.dot<3>(p0);
        hkSimdFloat32 d;
        setDiv12ZeroP_B(d, nDotP0, nLenSq, zeroParam);
        closestPoint.setSubMul(p, n, d);
    } else {
        hkVector4f edgeLenSq;
        hkVector4fUtil::dot3_3vs3(e01, e01, e12, e12, e20, e20, edgeLenSq);
        hkVector4f edgeDots;
        hkVector4fUtil::dot3_3vs3(p0, e01, p1, e12, p2, e20, edgeDots);

        hkVector4f t;
        setDiv12ZeroP_B(t, edgeDots, edgeLenSq, zeroParam);
        hkVector4fComparison cmp = t.less(oneVec);
        t.setSelect(cmp, t, oneVec);
        t.setMax(zeroVec, t);

        hkVector4f d0; d0.setSubMul(p0, e01, t.getComponent<0>());
        hkVector4f d1; d1.setSubMul(p1, e12, t.getComponent<1>());
        hkVector4f d2; d2.setSubMul(p2, e20, t.getComponent<2>());

        const hkSimdFloat32 len0 = d0.lengthSquared<3>();
        const hkSimdFloat32 len1 = d1.lengthSquared<3>();
        hkVector4fComparison cmp01 = len0.less(len1);
        hkVector4f bestD;
        bestD.setSelect(cmp01, d0, d1);
        const hkSimdFloat32 lenBest = bestD.lengthSquared<3>();
        const hkSimdFloat32 len2 = d2.lengthSquared<3>();
        hkVector4fComparison cmp2 = lenBest.less(len2);
        bestD.setSelect(cmp2, bestD, d2);
        closestPoint.setSub(p, bestD);
    }
}

static __forceinline bool sphereVsTriangleStep(
    const hkTransformf& curBToA,
    const hkcdVertex* queryVerts,
    const hkcdVertex* targetVerts,
    const hkSimdFloat32& zero,
    const hkSimdFloat32& combinedRadius,
    const hkSimdFloat32& radB,
    hkSimdFloat32& bestFrac,
    hkVector4f& hitPos,
    hkVector4f& hitNormal)
{
    hkVector4f p;
    const hkVector4f qv0 = queryVerts[0];
    p.setMul(curBToA.getColumn<0>(), qv0.getComponent<0>());
    p.addMul(curBToA.getColumn<1>(), qv0.getComponent<1>());
    p.addMul(curBToA.getColumn<2>(), qv0.getComponent<2>());
    p.add(curBToA.getTranslation());
    hkVector4f closestPoint;
    closestPointOnTriangleRef(p, targetVerts, closestPoint, zero);
    hkVector4f normalInA;
    normalInA.setSub(p, closestPoint);
    const hkSimdFloat32 len2 = normalInA.lengthSquared<3>();
    const hkSimdFloat32 lenInv = rsqrt23SetZero(len2);
    normalInA.mul(lenInv);
    const hkSimdFloat32 rawDist = len2 * lenInv;
    hkSimdFloat32 dist;
    dist.setSub(rawDist, combinedRadius);
    if (dist >= bestFrac) {
        return false;
    }
    hitPos.setAddMul(closestPoint, normalInA, radB);
    hitNormal = normalInA;
    bestFrac = dist;
    return true;
}

static __forceinline void loadBothRadiiSwapOrder(
    hkFloat32 t, hkFloat32 q,
    hkSimdFloat32& combined, hkSimdFloat32& radB)
{
    __m128 tb = _mm_load_ss(&t);
    __m128 qa = _mm_load_ss(&q);
    qa = _mm_shuffle_ps(qa, qa, 0);
    tb = _mm_shuffle_ps(tb, tb, 0);
    radB.m_real = tb;
    combined.m_real = _mm_add_ps(qa, tb);
}

static __forceinline hkSimdFloat32 byvalFromFloat(hkFloat32 val)
{
    return hkSimdFloat32::fromFloat(val);
}

static __forceinline hkSimdFloat32 simdFromFloatVal(hkFloat32 val)
{
    hkSimdFloat32 r;
    r.m_real = _mm_set1_ps(val);
    return r;
}

static __forceinline const hkcdVertex* scaleVerticesPtr(
    const hkcdVertex* srcVerts,
    int numVerts,
    const hknpShapeQueryInfo& info)
{
    hkcdVertex* dst = hkAllocateStack<hkcdVertex>(numVerts);
    const hkcdVertex* src = srcVerts;
    hkInt64 n = numVerts;
    if (numVerts > 0) {
        hkInt64 diff = reinterpret_cast<const char*>(dst) - reinterpret_cast<const char*>(src);
        do {
            hkVector4f v;
            v.setMul(*src, info.m_scale);
            v.add(info.m_offset);
            reinterpret_cast<hkcdVertex*>(const_cast<char*>(reinterpret_cast<const char*>(src) + diff))->setXYZ_W(v, *src);
            ++src;
            --n;
        } while (n != 0);
    }
    return dst;
}

static __forceinline void freeScaledVertices(
    const hkcdVertex* verts,
    int numVerts,
    const hknpShapeQueryInfo& info)
{
    if (info.m_isScaled) {
        hkDeallocateStack<hkcdVertex>(const_cast<hkcdVertex*>(verts), numVerts);
    }
}

static __forceinline void fillCollisionResult(
    hknpCollisionResult& hit,
    const hkVector4f& posLocal,
    const hkVector4f& normalLocal,
    hkSimdFloat32Parameter fraction,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpConvexShape* targetShape,
    const hknpQueryFilterData& targetFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hkUint64 queryType)
{
    (void)targetShape;
    hit.m_queryType = queryType;
    hit.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, posLocal);
    hit.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normalLocal);
    hit.m_fraction = fraction.getReal();
    {
        const hknpBodyId& qBodyId = queryShapeInfo.m_body ? queryShapeInfo.m_body->getId() : hknpBodyId(0x7fffffff);
        hit.m_queryBodyInfo.m_bodyId = qBodyId;
    }
    hit.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
    hit.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
    hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
    hit.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;
    {
        const hknpBodyId& tBodyId = targetShapeInfo.m_body ? targetShapeInfo.m_body->getId() : hknpBodyId(0x7fffffff);
        hit.m_hitBodyInfo.m_bodyId = tBodyId;
    }
    hit.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
    hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
    hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
    hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
}

// src: PC_PDB_2019 0x141544ed0
void hknpCastShapeFuncs_castShapeConvex_hknpStaticCompoundShape(
    hknpCollisionQueryContext* /*queryContext*/,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpConvexShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool /*queryAndTargetSwapped*/,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    bool hitFound = false;
    const hknpConvexShape* queryShape = query.m_shape;
    hkTransformf curBToA = queryToTarget;
    hkSimdFloat32 bestFrac = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    const hkcdVertex* queryVerts = queryShape->getVertices();
    int numTargetVerts = targetShape->m_numVertices;
    hkSimdFloat32 frac; frac.setZero();
    hkSimdFloat32 maxPen = byvalFromFloat(query.m_maxExtraPenetration);
    hkFloat32 targetRadius = targetShape->m_convexRadius;
    int numQueryVerts = queryShape->m_numVertices;
    hkVector4f hitNormal; hitNormal.setZero();
    hkSimdFloat32 zero; zero.setZero();
    hkFloat32 queryRadius = queryShape->m_convexRadius;
    hkVector4f hitPos; hitPos.setZero();
    const hkcdVertex* targetVerts = targetShape->getVertices();
    hkSimdFloat32 startThresh = byvalFromFloat(query.m_startFraction);
    if (queryShapeInfo.m_isScaled) {
        queryVerts = scaleVerticesPtr(queryVerts, numQueryVerts, queryShapeInfo);
        queryRadius = queryShapeInfo.m_scaledRadius;
    }
    if (targetShapeInfo.m_isScaled) {
        targetVerts = scaleVerticesPtr(targetVerts, numTargetVerts, targetShapeInfo);
        targetRadius = targetShapeInfo.m_scaledRadius;
    }

    int iter = 0;
    hkSimdFloat32 radB, combinedRadius;
    loadBothRadiiSwapOrder(targetRadius, queryRadius, combinedRadius, radB);

    do {
        if (numQueryVerts == 1 && numTargetVerts == 3) {
            if (!sphereVsTriangleStep(curBToA, queryVerts, targetVerts, zero, combinedRadius, radB, bestFrac, hitPos, hitNormal)) {
                break;
            }
        } else {
            hkcdGsk::GetClosestPointInput input;
            input.m_maxDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            input.m_aTb = curBToA;
            input.m_enableGjk = 1;
            input.m_tolerance = 1.4f;

            hkcdGsk::Cache cache;
            *reinterpret_cast<hkUint32*>(cache.m_data) = 0;
            cache.m_gskFlags = 0x41;

            hkcdGsk::GetClosestPointOutput result;
            hkcdGsk::GetClosestPointStatus st = hkcdGsk::getClosestPoint(
                targetVerts, numTargetVerts,
                queryVerts, numQueryVerts,
                input, &cache, result);
            hkSimdFloat32 dist;
            dist.setSub(result.m_distance, combinedRadius);
            if (st > 4 || dist >= bestFrac) {
                break;
            }
            hitPos.setSubMul(result.m_closestPointOnA, result.m_normalInA, radB);
            hitNormal.setNeg<4>(result.m_normalInA);
            bestFrac = dist;
        }

        hkSimdFloat32 accuracy = byvalFromFloat(query.m_accuracy);
        hkSimdFloat32 distWithAcc;
        distWithAcc.setAdd(bestFrac, accuracy);

        if (iter == 0 && startCollector != 0 && bestFrac <= startThresh) {
            hknpCollisionResult hit;
            fillCollisionResult(
                hit, hitPos, hitNormal, bestFrac,
                query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, 4);
            startCollector->addHit(hit);
        }

        if (distWithAcc <= maxPen) {
            hitFound = true;
            break;
        }
        curBToA.getTranslation() = query.m_ray;
        hkSimdFloat32 proj = curBToA.getTranslation().dot<3>(hitNormal);
        if (proj >= zero) {
            break;
        }
        hkSimdFloat32 step;
        step.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distWithAcc, proj);
        hkSimdFloat32 nextFrac;
        nextFrac.setSub(frac, step);
        if (nextFrac > collector->m_earlyOutThreshold) {
            break;
        }
        curBToA.getTranslation().mul(nextFrac);
        curBToA.getTranslation().add(queryToTarget.getTranslation());
        frac = nextFrac;
        ++iter;
    } while (iter < 0x100);

    freeScaledVertices(targetVerts, numTargetVerts, targetShapeInfo);
    freeScaledVertices(queryVerts, numQueryVerts, queryShapeInfo);

    if (hitFound) {
        hknpCollisionResult hit;
        fillCollisionResult(
            hit, hitPos, hitNormal, frac,
            query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, 2);
        collector->addHit(hit);
    }
}
}   // namespace ns_hknpCastShapeFuncs_castShapeConvex_hknpWorld
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414c41f0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2472
namespace ns_hknpWorldEx_handleConstraintActivationMode {
typedef hkHandle<hkUint16, 0xFFFF, hknpIslandIdDiscriminant> hknpIslandId;

struct hknpBodyId
{
    hkInt32 m_serialAndIndex;
};

class hknpConstraint
{
public:
    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
};

struct hknpActivationMode
{
    enum Enum
    {
        ACTIVATE_IF_NECESSARY = 0,
        FORCE_ACTIVATE = 1
    };
};


struct hknpBody
{
    hkUint8 pad0[0x40];
    hkFlags<int, hkUint32> m_flags;
    hkUint8 pad44[0x28];
    hkUint32 m_motionId;
    hkUint8 pad70[8];
    hknpIslandId m_islandId;
    hkUint8 pad7a[0x16];
};

struct hknpIsland
{
    hkUint8 pad0[0x52];
    hknpIslandId m_next;
    hknpIslandId m_root;
    hkUint8 pad56[3];
    bool m_isQueued;
};

class hknpDeactivationManager
{
public:
    void connectDeactivatedIslands(hknpIslandId a, hknpIslandId b);

    hkUint8 pad0[0x18];
    hkArray<hknpIsland*> m_islands;
    hkUint8 pad28[0x30];
    hkArray<hknpIslandId> m_islandsToActivate;

    __forceinline void requestIslandActivation(hknpIslandId id)
    {
        hknpIslandId cur = m_islands[id.valueUnchecked()]->m_root;
        do
        {
            hknpIsland* isl = m_islands[cur.valueUnchecked()];
            if (!isl->m_isQueued)
            {
                isl->m_isQueued = true;
                m_islandsToActivate.pushBack(cur);
            }
            cur = isl->m_next;
        }
        while (cur != hknpIslandId::invalid());
    }
};

class hknpWorld
{
public:
    hkUint8 pad0[0x20];
    hknpBody* m_bodies;
    hkUint8 pad28[0x470];
    hkUint8 m_enableDeactivation;
    hkUint8 pad499[7];
    hknpDeactivationManager* m_deactivationManager;
    hkUint8 pad4a8[0x1e8];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpWorldEx : public hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId id)
    {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpBody& body = m_bodies[id.m_serialAndIndex];
        m_threadSafetyCheck.releaseReadAccess();
        return body;
    }

    // src: PC_PDB_2019 0x1414c41f0
    void handleConstraintActivationMode(hknpConstraint* constraint, hknpActivationMode::Enum activationMode);
};

static __forceinline bool CanActivateBody(const hknpBody& body)
{
    union
    {
        hkUint32 u;
        hkUint8 b[4];
    } maskedFlags;
    maskedFlags.u = body.m_flags.get(9);
    return maskedFlags.b[0] == 0 && (body.m_motionId + 1) != 0;
}

void hknpWorldEx::handleConstraintActivationMode(hknpConstraint* constraint, hknpActivationMode::Enum activationMode)
{
    hknpThreadSafetyCheck& tsc = m_threadSafetyCheck;
    tsc.acquireReadAccess();
    int enabled = m_enableDeactivation != 0;
    tsc.releaseReadAccess();
    if (!enabled)
        return;

    const hknpBody& bodyA = getBody(constraint->m_bodyIdA);
    const hknpBody& bodyB = getBody(constraint->m_bodyIdB);

    bool canA = CanActivateBody(bodyA);
    bool canB = CanActivateBody(bodyB);

    if (activationMode == hknpActivationMode::ACTIVATE_IF_NECESSARY && canA && canB)
    {
        hknpIslandId islandA = bodyA.m_islandId;
        hknpIslandId islandB = bodyB.m_islandId;
        if (islandA != islandB)
        {
            m_deactivationManager->connectDeactivatedIslands(islandA, islandB);
        }
        return;
    }

    if (canA && (bodyB.m_flags.anyIsSet(8) || activationMode == hknpActivationMode::FORCE_ACTIVATE))
    {
        m_deactivationManager->requestIslandActivation(bodyA.m_islandId);
    }

    if (canB && (bodyA.m_flags.anyIsSet(8) || activationMode == hknpActivationMode::FORCE_ACTIVATE))
    {
        m_deactivationManager->requestIslandActivation(bodyB.m_islandId);
    }
}
}   // namespace ns_hknpWorldEx_handleConstraintActivationMode

// @f4 0x1414c4430  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2435
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpWorldEx_removeActiveMotionIfNoAddedBodies {
#define g_vectorfConstants g_vectorfConstants_2



struct hkPackedUnitVector3 {
    unsigned short m_values[3];
};




struct hknpMotionId {unsigned value;};
struct hknpBody {unsigned __int64 field00;unsigned __int64 field08;unsigned __int64 field10;unsigned __int64 field18;unsigned __int64 field20;unsigned __int64 field28;unsigned __int64 field30;unsigned __int64 field38;unsigned __int64 field40;unsigned __int64 field48;unsigned __int64 field50;unsigned __int64 field58;unsigned field60; hknpBodyId nextAttachedBodyId;hknpMotionId motionId; unsigned broadPhaseId;unsigned __int64 field70;unsigned __int64 field78;unsigned __int64 field80;unsigned __int64 field88;};
struct hknpMotionManager {void* field00; hknpMotion* motions; void removeActiveMotion(hknpMotion&,hknpMotionId);};
struct hknpWorldEx {unsigned __int64 field00,field08,field10; hknpMotionManager* motionManager; hknpBody* bodies; void removeActiveMotionIfNoAddedBodies(hknpMotionId);};
// src: PC_PDB_2019 0x1414c4430
void hknpWorldEx::removeActiveMotionIfNoAddedBodies(hknpMotionId motionId){
 if(motionId.value==0) return;
 hknpMotion& motion=motionManager->motions[static_cast<int>(motionId.value)];
 if(motion.m_solverId.value()==0x7fffffff) return;
 hknpBodyId first=motion.m_firstAttachedBodyId;
 hknpBodyId current=first;
 do {
  const hknpBody& body=bodies[static_cast<int>(current.m_value)];
  if(body.broadPhaseId+1) return;
  current=body.nextAttachedBodyId;
 } while(current.m_value!=first.m_value);
 motionManager->removeActiveMotion(motion,motionId);
}
}   // namespace ns_hknpWorldEx_removeActiveMotionIfNoAddedBodies
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414c4a80  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2906
namespace ns_hknpWorldEx_postCollide {
// src: PC_PDB_2019 0x1414c4a80

extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream__m_instance: the thread-local monitor stream slot

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        __forceinline void setTime()
        {
            m_time0 = static_cast<unsigned int>(__rdtsc());
        }

        const char* m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_time1;
    };

    static hkMonitorStream* getInstancePtr()
    {
        return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    __forceinline hkBool memoryAvailable()
    {
        return m_end.val() < m_capacityMinus16.val();
    }

    void timerCommand(const char* command)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end.val());
            h->m_commandAndMonitor = command;
            h->setTime();
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};
// src: Havok 2014.1.0 SDK, hkMonitorStream.h / hkMonitorStream.inl

namespace hkBlockStreamBase
{
    class Block
    {
    public:
        typedef hkUint16 CountType;

        unsigned char m_unknown000[8];
        int m_blockIndexInStream;
    };

    class Stream
    {
    public:
        void* m_allocator;
        int m_numTotalElements;
    };

    class Writer
    {
    public:
        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
    };

    class Range
    {
    public:
        __forceinline void setStartPoint(const Writer* __restrict writer)
        {
            Block* currentBlock = writer->m_currentBlock;
            Block::CountType startByteLocation = Block::CountType(writer->m_currentByteLocation);
            Block::CountType startBlockNumElements = Block::CountType(writer->m_currentBlockNumElems);
            int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);

            m_startBlock = currentBlock;
            m_startByteLocation = startByteLocation;
            m_startBlockNumElements = startBlockNumElements;
            m_numElements = numElements;
        }

        // align(16): without it the function differs on both unit flag sets (measured)
        __declspec(align(16)) Block* m_startBlock;
        Block::CountType m_startByteLocation;
        Block::CountType m_startBlockNumElements;
        int m_numElements;
    };

    class LinkedRange : public Range
    {
    public:
        LinkedRange* m_next;
    };
}
// src: Havok 2014.1.0 SDK, hkBlockStreamBaseRange.h / hkBlockStreamBaseRange.inl


class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher
{
public:
    void exec(const hkCommand& command);

    hkBlockStreamBase::Writer m_writer;
};

class hknpWorld;
class hknpSolverData;
class hknpSimulationThreadContext;
class hknpEventDispatcher;

struct hkSignal
{
    __forceinline bool hasSubscriptions()
    {
        return (m_slots & ~(unsigned __int64)3) != 0;
    }

    unsigned __int64 m_slots;
};

template <typename TArg1, typename TArg2>
class hkSignal2 : public hkSignal
{
public:
    void fire(TArg1 arg1, TArg2 arg2);
};

class hknpWorldSignals
{
public:
    unsigned char m_unknown000[0xd0];
    hkSignal2<hknpWorld*, hknpSolverData*> m_postCollide;
    unsigned char m_unknown0d8[0x10];
};

class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
public:
    void exec(const hkCommand& command);

    void beginDispatch(hknpSolverData* solverData, hknpSimulationThreadContext* tl)
    {
        m_solverData = solverData;
        m_simulationThreadContext = tl;
    }

    void endDispatch()
    {
        m_solverData = 0;
        m_simulationThreadContext = 0;
    }

    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    void* m_commandWriter;
    hknpSimulationThreadContext* m_simulationThreadContext;
};

class hknpInternalCommandProcessor
{
public:
    void beginDispatch(hknpSolverData* solverData, hknpSimulationThreadContext* tl)
    {
        m_solverData = solverData;
        m_simulationThreadContext = tl;
    }

    void endDispatch()
    {
        m_solverData = 0;
        m_simulationThreadContext = 0;
    }

    unsigned char m_unknown000[0x18];
    hknpSolverData* m_solverData;
    hknpSimulationThreadContext* m_simulationThreadContext;
};

class hknpCommandGrid;

class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld*> m_world;
    unsigned char m_unknown008[0x3a0 - 8];
    hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;
    hkPadSpu<hknpCommandGrid*> m_commandGrid;
    hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
    int m_currentGridEntryDebug;
};

class hknpSimulationContext
{
public:
    hknpSimulationThreadContext* getThreadContext();
    void dispatchPostCollideCommands(hkPrimaryCommandDispatcher* primaryDispatcher, hknpEventDispatcher* eventDispatcher);

    hkTaskGraph* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
    hknpSimulationThreadContext m_threadContexts[12];
};

class hknpSolverData
{
public:
    unsigned char m_unknown000[0x150];
    hknpSimulationContext* m_simulationContext;
};

class hknpWorld
{
public:
    unsigned char m_unknown000[0x4b0];
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    unsigned char m_unknown5a0[0x648 - 0x5a0];
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    unsigned char m_unknown658[0x670 - 0x658];
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
};

class hknpWorldEx : public hknpWorld
{
public:
    void postCollide(hknpSolverData* solverData);
};

void hknpWorldEx::postCollide(hknpSolverData* solverData)
{
    if (m_simulationStage != 8)
    {
        return;
    }

    hkMonitorStream* monitorStream = hkMonitorStream::getInstancePtr();   // Q14: the thread monitor stream, kept for the bytes (the PDB lists no such local); 551 B with it (exact), 616 B without
    monitorStream->timerCommand("TtPostCollide");

    hknpSimulationThreadContext* threadContext = m_simulationContext->getThreadContext();

    {
        monitorStream->timerCommand("TtDispatchCommands");
        m_eventDispatcher->beginDispatch(solverData, threadContext);
        m_internalPhysicsCommandDispatcher->beginDispatch(solverData, threadContext);
        m_simulationContext->dispatchPostCollideCommands(threadContext->m_world.val()->m_commandDispatcher, m_eventDispatcher.val());
        m_internalPhysicsCommandDispatcher->endDispatch();
        m_eventDispatcher->endDispatch();
        monitorStream->timerCommand("Et");
    }

    for (int i = 0; i < m_simulationContext->m_numCpuThreads; ++i)
    {
        hknpSimulationThreadContext& context = m_simulationContext->m_threadContexts[i];   // Q14: the current thread context, kept for the bytes (the PDB lists no such local); 551 B with it, 568 B without
        context.m_currentGridEntryRange.setStartPoint(&context.m_commandWriter.val()->m_writer);
    }

    if (m_signals.m_postCollide.hasSubscriptions())
    {
        monitorStream->timerCommand("TtPostCollideSignal");
        m_signals.m_postCollide.fire(this, solverData);
        monitorStream->timerCommand("Et");
    }

    monitorStream->timerCommand("EtPostCollide");
}
}   // namespace ns_hknpWorldEx_postCollide

// @f4 0x1414c4cb0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:3013
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpWorldEx_preSolve {
// src: rebuilt from the listing and PDB layouts; ported from Havok 2014 SDK Common/Base/Container/BlockStream/hkBlockStreamBaseRange.inl (setStartPoint :42, LinkedRange::appendPersistentRange :106), hkBlockStreamBaseIterators.inl (Writer::advance :82, reserveBytes :112), hkBlockStreamBaseBlock.h:38 (block data size), Common/Base/Types/hkSignalSlots.h:74 (hasSubscriptions); out-of-line callees hkBlockStreamBase::Range::setEndPoint bound as member setEndPoint (symbol unresolved)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?preSolve@hknpWorldEx@@QEAAXPEAVhknpSolverData@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/World/hknpWorld.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkBitField;
namespace hkBlockStreamBase {
	struct Block
	{
		unsigned char m_header[32];
		unsigned char m_data[4064];
	};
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
class hkCriticalSection;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hkUnionFind;
struct hkcdRay;
class hkcdVertex;
class hknpAction;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
class hknpCdPairStream;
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
struct hknpCollisionPair;
struct hknpCollisionQuery;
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
class hknpConvexPolytopeShape;
class hknpConvexShape;
class hknpCsAbstractJacGrid;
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
struct hknpEvent;
class hknpEventDispatcher;
struct hknpEventHandlerInput;
struct hknpEventSignal;
struct hknpEventType;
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
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulation;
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
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
class hknpWorldEx;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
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
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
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
struct hkSignal
{
	hkPtrAndInt<hkSlot,unsigned int,3> m_slots;
	bool hasSubscriptions() { return (m_slots.m_ptrAndInt & ~3ull) != 0; }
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
	void fire(hknpWorld* world, hknpSolverData* data);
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
class hknpWorldEx : public hknpWorld
{
public:
	void preSolve(hknpSolverData * solverData);
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
	hknpMotionPropertiesId() {}
	explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
	hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
struct hknpMotionIdBaseDiscriminant
{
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
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpBodyQualityIdBaseDiscriminant
{
};
struct hknpMotionPropertiesIdBaseDiscriminant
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
		__declspec(align(16)) hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
		void setEndPoint(const hkBlockStreamBase::Writer* it);
		void setStartPoint(const hkBlockStreamBase::Writer* it);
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
		void* reserveBytes(int numBytes)
		{
			int nextLocation = m_currentByteLocation + numBytes;
			if (nextLocation <= 4064)
			{
				return m_currentBlock->m_data + m_currentByteLocation;
			}
			return allocateAndAccessNewBlock();
		}
		void advance(int numBytes)
		{
			int nextLocation = m_currentByteLocation + numBytes;
			int numElements = m_currentBlockNumElems + 1;
			m_currentByteLocation = nextLocation;
			m_currentBlockNumElems = numElements;
		}
	protected:
		void* allocateAndAccessNewBlock();
	};
}
inline void hkBlockStreamBase::Range::setStartPoint(const hkBlockStreamBase::Writer* writer)
{
	hkBlockStreamBase::Block* currentBlock = writer->m_currentBlock;
	unsigned short startByteLocation = (unsigned short)writer->m_currentByteLocation;
	unsigned short startBlockNumElements = (unsigned short)writer->m_currentBlockNumElems;
	int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
	m_startBlock = currentBlock;
	m_startByteLocation = startByteLocation;
	m_startBlockNumElements = startBlockNumElements;
	m_numElements = numElements;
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
		void appendPersistentRange(hkBlockStreamBase::LinkedRange* range)
		{
			if (m_numElements == 0)
			{
				*this = *range;
				return;
			}
			range->m_next = m_next;
			m_next = range;
		}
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

class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
	hkBlockStreamBase::Writer m_writer;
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
	unsigned char pad_0000[0x3a0];
	hkBlockStreamCommandWriter* m_commandWriter;
	hknpCommandGrid* m_commandGrid;
	hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
	unsigned char pad_03d0[0x10];
};
class hknpSimulationContext
{
public:
	unsigned char pad_0000[0x8];
	int m_numCpuThreads;
	int m_numSpuThreads;
	hknpSimulationThreadContext m_threadContexts[12];
};
struct hkTimerEntry
{
	const char* m_label;
	unsigned int m_ticks;
};
struct hkMonitorStreamHolder
{
	unsigned __int64 m_start;
	hkTimerEntry* m_cursor;
	unsigned __int64 m_pad;
	hkTimerEntry* m_end;
};
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
inline void hkTimerRecord(hkMonitorStreamHolder* stream, const char* label)
{
	if (stream->m_cursor < stream->m_end)
	{
		hkTimerEntry* entry = stream->m_cursor;
		entry->m_label = label;
		entry->m_ticks = (unsigned int)__rdtsc();
		stream->m_cursor = entry + 1;
	}
}

void hknpWorldEx::preSolve(hknpSolverData* solverData)
{
	if (m_simulationStage.val() == 8)
	{
		hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance), "TtPreSolve");
		if (m_signals.m_preSolve.hasSubscriptions())
		{
			hkMonitorStreamHolder* ms = (hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance);
			hkTimerRecord(ms, "TtPreSolveSignal");
			m_signals.m_preSolve.fire(this, solverData);
			hkTimerRecord(ms, str_Et);
		}
		hknpSimulationContext* ctx = m_simulationContext;
		for (int i = 0; i < ctx->m_numCpuThreads; i++)
		{
			hknpSimulationThreadContext& tc = ctx->m_threadContexts[i];
			hkBlockStreamBase::LinkedRange* range = &tc.m_currentGridEntryRange;
			range->setEndPoint(&tc.m_commandWriter->m_writer);
			hkBlockStreamCommandWriter* writer = tc.m_commandWriter;
			if (range->m_numElements != 0)
			{
				hkBlockStreamBase::LinkedRange* entry = &tc.m_commandGrid->m_entries[i];
				if (entry->m_numElements == 0)
				{
					*entry = *range;
				}
				else
				{
					hkBlockStreamBase::LinkedRange* dst = (hkBlockStreamBase::LinkedRange*)writer->m_writer.reserveBytes(32);
					*dst = *range;
					entry->appendPersistentRange(dst);
					writer->m_writer.advance(32);
				}
			}
			range->setStartPoint(&tc.m_commandWriter->m_writer);
			ctx = m_simulationContext;
		}
		hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance), "EtPreSolve");
	}
}
}   // namespace ns_hknpWorldEx_preSolve
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414c4f20  Havok/physics/physics/dynamics/world/hknpWorld.cpp:3134
namespace ns_hknpWorldEx_postSolve {
// src: PC_PDB_2019 0x1414c4f20
// hknpWorldEx::postSolve: after the solver, applies the scheduled body changes, dispatches the commands, fires the
// post-solve signal, keeps the contact caches and deletes the solver data and the simulation context, all inside
// the "PostSolve" timer (Havok/Physics/Physics/Dynamics/World/hknpWorldEx.cpp).

extern unsigned long hkMonitorStream_m_instance;   // thread-local slot of the monitor stream

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        void setTime() { m_time0 = (unsigned int)__rdtsc(); }

        const char* m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_time1;
    };

    static hkMonitorStream& getInstance() { return *(hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance); }
    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    __forceinline void timerCommand(const char* command)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = (TimerCommand*)m_end;
            h->m_commandAndMonitor = command;
            h->setTime();
            m_end = (char*)(h + 1);
        }
    }

    // a timer command that takes the time before advancing the end pointer and stores it after
    __forceinline void timerBegin(const char* command)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = (TimerCommand*)m_end;
            h->m_commandAndMonitor = command;
            unsigned int time = (unsigned int)__rdtsc();
            m_end = (char*)(h + 1);
            h->m_time0 = time;
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};


namespace hkBlockStreamBase
{
    class Stream
    {
    public:
        void clear(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);
        void append(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, Stream* inStream);

        char m_data[0x100];
    };
}

class hknpSimulationThreadContext
{
public:
    char m_pad[0x270];
    hkThreadLocalBlockStreamAllocator* m_tempAllocator_m_storage;
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    hkThreadLocalBlockStreamAllocator* m_jacobianAllocator_m_storage;
};

class hknpSimulationContext
{
public:
    ~hknpSimulationContext();
    void clear();
    hknpSimulationThreadContext* getThreadContext();
    void dispatchCommands(hkPrimaryCommandDispatcher* dispatcher);

    void operator delete(void* p, size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes); }

    char m_data[0x2fb0];
};

class hknpSolverData : public hkBaseObject
{
public:
    struct ThreadData
    {
        char m_pad[0x100];
        hkBlockStreamBase::Stream m_contactCacheStream;
        hkBlockStreamBase::Stream m_childContactCacheStream;
        char m_pad300[0x200];
    };

    virtual void clear(void* a, void* b);

    char m_pad8[0x138];
    ThreadData* m_threadDataData;
    int m_threadDataSize;
    int m_threadDataCapacityAndFlags;
    hknpSimulationContext* m_simulationContext;
    char m_pad158[0x8];
};

class hknpWorld;

template <typename T>
class hkSignal1
{
public:
    bool hasSubscriptions() const { return (m_slots & ~(unsigned __int64)3) != 0; }
    void fire(T t);

    unsigned __int64 m_slots;
};

class hknpBodyManager
{
    friend class hknpWorld;
    friend class hknpWorldEx;
protected:
    void clearAllScheduledBodyChanges();
public:
    char m_data[0xc8];
};

class hknpVirtualA
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
};

class hknpWorld
{
public:
    char m_pad0[0x10];
    hknpBodyManager m_bodyManager;
    char m_padd8[0x160 - 0xd8];
    hknpVirtualA* m_stepLocalStreamAllocator;
    char m_pad168[0x208 - 0x168];
    bool m_keepContactCaches;
    char m_pad209[7];
    hkBlockStreamBase::Stream m_contactCacheStream;
    char m_pad310[0x3fc - 0x310];
    int m_postSolveCount;
    char m_pad400[0x590 - 0x400];
    hkSignal1<hknpWorld*> m_postSolveSignal;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    char m_pad5a0[0x648 - 0x5a0];
    hknpVirtualA* m_eventDispatcher_m_pntr;
    char m_pad650[0x670 - 0x650];
    int m_simulationStage;
};

class hknpWorldEx : public hknpWorld
{
public:
    void postSolve(hknpSolverData* solverData);
};

void hknpWorldEx::postSolve(hknpSolverData* solverData)
{
    if (m_simulationStage != 0x40)
    {
        return;
    }

    hkMonitorStream::getInstance().timerCommand("TtPostSolve");

    hknpSimulationContext* simulationContext = solverData->m_simulationContext;
    hknpSimulationThreadContext* threadContext = simulationContext->getThreadContext();

    {
        hkMonitorStream& timerStream = hkMonitorStream::getInstance();
        timerStream.timerCommand("TtclearAllScheduledBodyChanges");
        m_bodyManager.clearAllScheduledBodyChanges();
        timerStream.timerCommand("Et");
    }

    {
        hkMonitorStream& timerStream = hkMonitorStream::getInstance();
        timerStream.timerCommand("TtDispatchCommands");
        simulationContext->dispatchCommands(m_commandDispatcher);
        m_eventDispatcher_m_pntr->vf6();
        timerStream.timerCommand("Et");
    }

    m_postSolveCount++;

    if (m_postSolveSignal.hasSubscriptions())
    {
        hkMonitorStream::getInstance().timerBegin("TtPostSolveSignal");
        m_postSolveSignal.fire(this);
        hkMonitorStream::getInstance().timerCommand("Et");
    }

    if (m_keepContactCaches)
    {
        hkMonitorStream& timerStream = hkMonitorStream::getInstance();
        timerStream.timerCommand("TtcopyContactCaches");
        m_contactCacheStream.clear(threadContext->m_tempAllocator);
        for (int i = 0, n = solverData->m_threadDataSize; i < n; i++)
        {
            hknpSolverData::ThreadData& threadData = solverData->m_threadDataData[i];
            m_contactCacheStream.append(threadContext->m_tempAllocator, &threadData.m_childContactCacheStream);
            m_contactCacheStream.append(threadContext->m_tempAllocator, &threadData.m_contactCacheStream);
        }
        timerStream.timerCommand("Et");
    }

    {
        hkMonitorStream& timerStream = hkMonitorStream::getInstance();
        timerStream.timerCommand("TtDeleteSimulationContext");
        solverData->clear(threadContext->m_jacobianAllocator_m_storage, threadContext->m_tempAllocator_m_storage);
        delete solverData;
        simulationContext->clear();
        delete simulationContext;
        timerStream.timerCommand("Et");
    }

    m_stepLocalStreamAllocator->vf9();

    hkMonitorStream::getInstance().timerCommand("EtPostSolve");
}
}   // namespace ns_hknpWorldEx_postSolve

// @f4 0x1414c5320  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2563
namespace ns_hknpWorldEx_removeBodiesWhichLeftTheBroadPhase {
struct hknpActivationMode { enum Enum { Activate = 1 }; };
class hknpWorld { public: void removeBodies(const hknpBodyId*, int, hknpActivationMode::Enum); };
struct BodyRecord { unsigned char unknown[8]; hknpBodyId id; };

void hknpWorldEx_removeBodiesWhichLeftTheBroadPhase(hknpWorld* world, void*, const BodyRecord* event)
{
    world->removeBodies(&event->id, 1, hknpActivationMode::Activate);
}
}   // namespace ns_hknpWorldEx_removeBodiesWhichLeftTheBroadPhase

// @f4 0x1414c5340  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2569
// Default transform vector shared by the engine's transform tables.
extern const float g_vectorfConstants_2_m128_f32_0[4];

// Applies a transform to the indexed element using the supplied default vectors.
extern void hknpWorld_setBodyVelocity(void* owner, int index, const float* defaultA, const float* defaultB);
// Stores a 16-bit state tag on the indexed element.
extern void hknpWorld_setBodyMotionProperties(void* owner, int index, uint16_t state);

// A handle carrying the target element index at offset 8.
struct ElementHandle {
    uint32_t unk00;
    uint32_t unk04;
    int32_t index;
};

// src: reasoned name - applies the default transform to the indexed element, then tags it with state 3.
void SetIndexedTransformAndState(void* owner, void* reserved, ElementHandle* handle)
{
    hknpWorld_setBodyVelocity(owner, handle->index, g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_2_m128_f32_0);
    hknpWorld_setBodyMotionProperties(owner, handle->index, 3);
}

// @f4 0x1414c5390  Havok/physics/physics/dynamics/world/hknpWorld.cpp:3293
uint64_t hknpThreadSafetyCheck_acquireReadAccess(uint64_t);
uint64_t hknpThreadSafetyCheck_releaseReadAccess(uint64_t);
uint64_t hkBitFieldBase_setSizeAndFill(uint64_t, uint32_t, uint32_t, uint32_t);

uint64_t hknpWorldEx_onMaterialAddedSignal(uint64_t self)
{
    hknpThreadSafetyCheck_acquireReadAccess((self + 0x690));
    hknpThreadSafetyCheck_releaseReadAccess(self + 0x690);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x5c8);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x30);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(self + 0x5f0);
    if (value5 == value4) {
        return value3;
    }
    const uint64_t callResult3 = hkBitFieldBase_setSizeAndFill(self + 0x5e0, 0, value4, 0);
    return callResult3;
}

// @f4 0x1414c53f0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:3287
namespace ns_hknpWorldEx_onMaterialModifiedSignal {


class hknpWorldEx
{
public:
	void hknpWorldEx_onMaterialModifiedSignal(hknpMaterialId a_id);

	uint8_t               unk000[0x5E0];
	uint32_t*             m_dirtyMaterials_m_storage_m_words_m_data;         // 5E0
	uint8_t               unk5E8[0xA8];
	hknpThreadSafetyCheck threadCheck;  // 690
};

void hknpWorldEx::hknpWorldEx_onMaterialModifiedSignal(hknpMaterialId materialId)
{
	threadCheck.acquireReadAccess();
	threadCheck.releaseReadAccess();
	int32_t index = materialId.m_value;
	m_dirtyMaterials_m_storage_m_words_m_data[index >> 5] |= 1 << (index & 0x1F);
}
}   // namespace ns_hknpWorldEx_onMaterialModifiedSignal

// @f4 0x1414c5450  Havok/physics/physics/dynamics/world/hknpWorld.cpp:3338
namespace ns_hknpWorldEx_onQualityModifiedSignal {
struct UpdateQueue;
void hknpThreadSafetyCheck_acquireReadAccess(UpdateQueue* queue);
void hknpThreadSafetyCheck_releaseReadAccess(UpdateQueue* queue);


struct hknpWorldEx {
    void hknpWorldEx_onQualityModifiedSignal(hknpBodyQualityId bit);

    uint8_t unk000[0x5f8];
    uint32_t* m_dirtyQualities_m_storage_m_words_m_data;
    uint8_t unk600[0x90];
    uint8_t queue[8];
};

// Flushes the queue and marks the bit dirty.
void hknpWorldEx::hknpWorldEx_onQualityModifiedSignal(hknpBodyQualityId qualityId) {
    hknpThreadSafetyCheck_acquireReadAccess(reinterpret_cast<UpdateQueue*>(queue));
    hknpThreadSafetyCheck_releaseReadAccess(reinterpret_cast<UpdateQueue*>(queue));
    int32_t index = qualityId.m_value;
    m_dirtyQualities_m_storage_m_words_m_data[index >> 5] |= 1 << (index & 0x1f);
}
}   // namespace ns_hknpWorldEx_onQualityModifiedSignal

// @f4 0x1414c54b0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:221
namespace ns_setupModifierManager {
typedef uint64_t code_t(...);

void hknpModifierManager_addModifier(uint32_t *a1, uint32_t a2, int64_t *a3, int a4);
void hknpModifierManager_setSolver(int64_t a1, int a2, uint64_t a3);
void hknpModifierManager_setCollisionDetector(int64_t a1, int a2, uint64_t a3);
void hknpModifierManager_setCollisionFilter(int64_t a1, int64_t a2);

void setupModifierManager(int64_t cinfo, int64_t *defaultModifierSet, uint64_t contactSolver, uint64_t constraintAtomSolver, int64_t modifierManager)
{
  uint32_t u1;
  uint32_t u2;

  if (*(short *)((int64_t)defaultModifierSet + 10) != 0) {
    do {
      u1 = *(uint32_t *)(defaultModifierSet + 1);
      u2 = (u1 - 1 ^ u1) & 0xffff ^ u1;
    } while (_InterlockedCompareExchange((long *)(defaultModifierSet + 1), (long)(u2), (long)(u1)) != (long)(u1));
    if ((short)u2 == 0) {
      (**(code_t **)(*defaultModifierSet + 0x18))(defaultModifierSet);
    }
  }
  hknpModifierManager_addModifier((uint32_t *)(modifierManager), 0x60, defaultModifierSet + 2, hknpModifierManager::PRIORITY_LOWER);
  hknpModifierManager_addModifier((uint32_t *)(modifierManager), 0x80, defaultModifierSet + 3, hknpModifierManager::PRIORITY_LOWER);
  hknpModifierManager_addModifier((uint32_t *)(modifierManager), 0x200000, defaultModifierSet + 0xc, hknpModifierManager::PRIORITY_LOWER);
  hknpModifierManager_addModifier((uint32_t *)(modifierManager), 0x100000, defaultModifierSet + 10, hknpModifierManager::PRIORITY_LOWER);
  hknpModifierManager_addModifier((uint32_t *)(modifierManager), 0x400000, defaultModifierSet + 4, hknpModifierManager::PRIORITY_LOWER);
  hknpModifierManager_addModifier((uint32_t *)(modifierManager), 0x800000, defaultModifierSet + 0xe, hknpModifierManager::PRIORITY_LOWER);
  hknpModifierManager_addModifier((uint32_t *)(modifierManager), 0x1000000, defaultModifierSet + 0xb, hknpModifierManager::PRIORITY_LOWER);
  hknpModifierManager_addModifier((uint32_t *)(modifierManager), 0x2000000, defaultModifierSet + 0xd, hknpModifierManager::PRIORITY_LOWER);
  hknpModifierManager_addModifier((uint32_t *)(modifierManager), 0x40, defaultModifierSet + 5, hknpModifierManager::PRIORITY_LOWER);
  hknpModifierManager_addModifier((uint32_t *)(modifierManager), 0x80, defaultModifierSet + 6, hknpModifierManager::PRIORITY_LOWER);
  *(int64_t * *)&((fields::hknpModifierManager *)modifierManager)->m_neighborWeldingModifier = defaultModifierSet + 7;
  *(int64_t * *)&((fields::hknpModifierManager *)modifierManager)->m_motionWeldingModifier = defaultModifierSet + 8;
  *(int64_t * *)&((fields::hknpModifierManager *)modifierManager)->m_triangleWeldingModifier = defaultModifierSet + 9;
  int64_t ref = *(int64_t *)(cinfo + 0xa8);
  if (ref != 0) {
    hknpModifierManager_setCollisionFilter(modifierManager, ref);
  }
  hknpModifierManager_setCollisionDetector(modifierManager, hknpCollisionCacheType::GSK, (uint64_t)(defaultModifierSet + 0x13));
  hknpModifierManager_setCollisionDetector(modifierManager, hknpCollisionCacheType::SET_SHAPE_KEY_A, (uint64_t)(defaultModifierSet + 0x11));
  hknpModifierManager_setCollisionDetector(modifierManager, hknpCollisionCacheType::SHAPE_KEY_ARRAY, (uint64_t)(defaultModifierSet + 0xf));
  hknpModifierManager_setCollisionDetector(modifierManager, hknpCollisionCacheType::COMPOSITE_BASE, (uint64_t)(defaultModifierSet + 0x15));
  hknpModifierManager_setCollisionDetector(modifierManager, hknpCollisionCacheType::COMPOSITE_COMPOSITE, (uint64_t)(defaultModifierSet + 0x17));
  hknpModifierManager_setCollisionDetector(modifierManager, hknpCollisionCacheType::DISTANCE_FIELD, (uint64_t)(defaultModifierSet + 0x19));
  hknpModifierManager_setCollisionDetector(modifierManager, hknpCollisionCacheType::TRIGGER, (uint64_t)(defaultModifierSet + 0x1b));
  hknpModifierManager_setSolver(modifierManager, hknpConstraintSolverType::CONTACT_CONSTRAINT_SOLVER, contactSolver);
  hknpModifierManager_setSolver(modifierManager, hknpConstraintSolverType::ATOM_CONSTRAINT_SOLVER, constraintAtomSolver);
}
}   // namespace ns_setupModifierManager

// @f4 0x1414c57a0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:72
// isCollisionEnabled_2_hknpShapeCastQuery_hknpWorld: sends a pair of messages to the sender's target through its virtual at +0x28 (kind 2): one built from
// the sender's own key and extra value with the given data, the other from the given key, data and extra value; the
// flag goes over inverted. True when there is no target or the target accepts. The sender, the target and the message
// parts are private stand-ins; fields that are only copied are named by their offsets.

struct MessageKey
{
    uint16_t unknown00;
    uint32_t unknown04;
    uint64_t unknown08;
};

struct Message
{
    Message(const MessageKey& key, const MessageData& data, void* extra)
        : key00(key.unknown00), key04(key.unknown04), key08(key.unknown08),
          data00(data.unknown00), data08(data.unknown08), data10(data.unknown10), data18(data.unknown18), extra(extra)
    {
    }

    uint16_t key00;
    uint32_t key04;
    uint64_t key08;
    uint64_t data00;
    uint64_t data08;
    uint64_t data10;
    uint32_t data18;
    void* extra;
};

class Target
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual bool unknown028(int kind, bool flag, Message* first, Message* second);
};

struct Sender
{
    bool isCollisionEnabled_2_hknpShapeCastQuery_hknpWorld(const MessageData& data, void* otherExtra, const MessageKey& otherKey, const MessageData& otherData, bool flag);

    Target* target;
    MessageKey key;
    uint8_t unknown018[0x8];
    void* extra;
};

bool Sender::isCollisionEnabled_2_hknpShapeCastQuery_hknpWorld(const MessageData& data, void* otherExtra, const MessageKey& otherKey, const MessageData& otherData, bool flag)
{
    if (target)
    {
        Message first(key, data, extra);
        Message second(otherKey, otherData, otherExtra);
        if (!target->unknown028(2, !flag, &first, &second))
            return false;
    }
    return true;
}

// @f4 0x1414c5880  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:72
namespace ns_isCollisionEnabled_4_hknpClosestPointsQuery_hknpWorld {
struct Object;
struct Localm78;
struct Arg1;
struct Arg3;
struct Arg4;
class hknpCollisionFilter;

struct Object
{
	hknpCollisionFilter* p0;
	unsigned short u8;
	char pad0a[0x2];
	unsigned int uc;
	unsigned __int64 u10;
	char pad18[0x8];
	unsigned __int64 u20;
};

struct Localm78
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
	unsigned short u38;
	char pad3a[0x2];
	unsigned int u3c;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned int u60;
	char pad64[0x4];
	unsigned __int64 u68;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

struct Arg3
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
};

struct Arg4
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

class hknpCollisionFilter
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual unsigned char V5(unsigned int, unsigned char, void*, void*);
};

unsigned char isCollisionEnabled_4_hknpClosestPointsQuery_hknpWorld(Object* query, Arg1* queryShapeInfo, unsigned __int64 targetShape, Arg3* targetShapeFilterData, Arg4* targetShapeInfo, unsigned char queryAndTargetSwapped)
{
	Localm78 shapeFilterInputB;
	hknpCollisionFilter* v0 = query->p0;
	if (v0)
	{
	shapeFilterInputB.u38 = (unsigned short)query->u8;
	shapeFilterInputB.u3c = query->uc;
	shapeFilterInputB.u40 = query->u10;
	shapeFilterInputB.u48 = queryShapeInfo->u0;
	shapeFilterInputB.u50 = queryShapeInfo->u8;
	shapeFilterInputB.u58 = queryShapeInfo->u10;
	shapeFilterInputB.u60 = queryShapeInfo->u18;
	shapeFilterInputB.u68 = query->u20;
	shapeFilterInputB.u0 = (unsigned short)targetShapeFilterData->u0;
	shapeFilterInputB.u4 = targetShapeFilterData->u4;
	shapeFilterInputB.u8 = targetShapeFilterData->u8;
	shapeFilterInputB.u10 = targetShapeInfo->u0;
	shapeFilterInputB.u18 = targetShapeInfo->u8;
	shapeFilterInputB.u20 = targetShapeInfo->u10;
	shapeFilterInputB.u28 = targetShapeInfo->u18;
	shapeFilterInputB.u30 = targetShape;
	unsigned char r0 = v0->V5(4, !(unsigned char)queryAndTargetSwapped, &shapeFilterInputB.u38, &shapeFilterInputB);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	}
	return 1;
}
}   // namespace ns_isCollisionEnabled_4_hknpClosestPointsQuery_hknpWorld

// @f4 0x1414c5960  Havok/physics/physics/dynamics/world/grid/hknpgrid.inl:85
namespace ns_hknpGrid_addRange_hkBlockStreamBase {
namespace hkBlockStreamBase
{
    struct Range
    {
        void* m_startBlock;
        uint16_t m_startByteLocation;
        uint16_t m_startBlockNumElements;
        int32_t m_numElements;
    };

    __declspec(align(16)) struct LinkedRange : Range
    {
        LinkedRange* m_next;
    };

    struct Writer
    {
        void* m_blockStream;
        void* m_currentBlock;
        int32_t m_currentByteLocation;
        int32_t m_currentBlockNumElems;
        void* m_tlAllocator;
        uint8_t m_finalized;
        uint8_t pad21[0x3];
        int32_t m_accessSize;
    };
}

struct Object;
typedef hkBlockStreamBase::Writer Object3;

void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(Object3*, Object*);

struct Grid
{
    struct Array
    {
        hkBlockStreamBase::LinkedRange* m_data;
        uint8_t pad0[0x8];
        int32_t m_size;
        int32_t m_capacityAndFlags;
    };

    Array m_entries;

    void hknpGrid_addRange_hkBlockStreamBase(hkBlockStreamBase::Writer& writer, int entryIndex,
        const hkBlockStreamBase::LinkedRange& range) const;
};

void Grid::hknpGrid_addRange_hkBlockStreamBase(hkBlockStreamBase::Writer& writer, int entryIndex,
    const hkBlockStreamBase::LinkedRange& range) const
{
    if (range.m_numElements != 0)
    {
        hkBlockStreamBase::LinkedRange* entry = m_entries.m_data + entryIndex;
        if (entry->m_numElements == 0)
        {
            __m128 first = _mm_load_ps(reinterpret_cast<const float*>(&range));
            __m128 second = _mm_load_ps(reinterpret_cast<const float*>(
                reinterpret_cast<const uint8_t*>(&range) + 0x10));
            _mm_store_ps(reinterpret_cast<float*>(entry), first);
            _mm_store_ps(reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(entry) + 0x10), second);
        }
        else
        {
            int32_t currentByteLocation = writer.m_currentByteLocation;
            hkBlockStreamBase::LinkedRange* newRange;
            if (currentByteLocation + 0x20 <= 0xfe0)
            {
                newRange = reinterpret_cast<hkBlockStreamBase::LinkedRange*>(
                    reinterpret_cast<uint8_t*>(writer.m_currentBlock) + 0x20 + currentByteLocation);
            }
            else
            {
                newRange = static_cast<hkBlockStreamBase::LinkedRange*>(
                    hkBlockStreamBase_Writer_allocateAndAccessNewBlock(&writer, reinterpret_cast<Object*>(&writer)));
            }

            __m128 first = _mm_load_ps(reinterpret_cast<const float*>(&range));
            __m128 second = _mm_load_ps(reinterpret_cast<const float*>(
                reinterpret_cast<const uint8_t*>(&range) + 0x10));
            hkBlockStreamBase::LinkedRange* next = entry->m_next;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            writer.m_currentByteLocation += 0x20;
            ++writer.m_currentBlockNumElems;
            entry->m_next = newRange;
            _mm_store_ps(reinterpret_cast<float*>(newRange), first);
            _mm_store_ps(reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(newRange) + 0x10), second);
            newRange->m_next = next;
        }
    }
}
}   // namespace ns_hknpGrid_addRange_hkBlockStreamBase

// @f4 0x1414c5a30  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:771
void hknpCompressedMeshShape_castShapeImpl(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_hknpWorld(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    hknpCompressedMeshShape_castShapeImpl(object, context, source, destination, value, count, flag, result, limit);
}

// @f4 0x1414c5a80  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:771
void hknpDynamicCompoundShape_castShapeImpl(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_hknpWorld(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    hknpDynamicCompoundShape_castShapeImpl(object, context, source, destination, value, count, flag, result, limit);
}

// @f4 0x1414c5ad0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:771
void hknpExternMeshShape_castShapeImpl(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_hknpWorld(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    hknpExternMeshShape_castShapeImpl(object, context, source, destination, value, count, flag, result, limit);
}

// @f4 0x1414c5b20  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:771
void hknpHeightFieldShape_castShapeImpl(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_hknpWorld(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    hknpHeightFieldShape_castShapeImpl(object, context, source, destination, value, count, flag, result, limit);
}

// @f4 0x1414c5b70  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:771
void hknpStaticCompoundShape_castShapeImpl(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_hknpWorld(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    hknpStaticCompoundShape_castShapeImpl(object, context, source, destination, value, count, flag, result, limit);
}

// @f4 0x1414c5d00  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkTaskGraph_TaskInfo {
// hkArrayUtil_destruct_hkTaskGraph_TaskInfo: destroys a run of 16-byte entries that each hold a reference-counted object pointer, from the last
// to the first, releasing each reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for such entries).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;



// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkTaskGraph_TaskInfo(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArrayUtil::hkArrayUtil_destruct_hkTaskGraph_TaskInfo<Entry>(Entry* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkTaskGraph_TaskInfo

// @f4 0x1414c5de0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_hknpWorld {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransformf
{
    hkVector4 m_rotation;
    hkVector4 m_rotation_m_col1;
    hkVector4 m_rotation_m_col2;
    hkVector4 m_translation;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

void hknpClosestPointFuncs_compoundVsShape_hknpWorld(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransformf* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_hknpWorld(CollisionDetector* queryContext, const CollisionQuery* query, void* queryShapeInfo, void* targetShape,
                   const QueryFilterData* targetShapeFilterData, void* targetShapeInfo, const hkTransformf* queryToTarget,
                   bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hkTransformf targetToQuery;
    __m128 c0 = queryToTarget->m_rotation.m_quad;
    __m128 c1 = queryToTarget->m_rotation_m_col1.m_quad;
    __m128 c2 = queryToTarget->m_rotation_m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_rotation.m_quad = c0;
    targetToQuery.m_rotation_m_col1.m_quad = c1;
    targetToQuery.m_rotation_m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShape;
    flippedQuery.filterData.materialId = targetShapeFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetShapeFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetShapeFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(queryContext->shapeA, queryContext->shapeB);

    hknpClosestPointFuncs_compoundVsShape_hknpWorld(queryContext, &flippedQuery, targetShapeInfo, query->shapeInfo, &query->filterData,
                  queryShapeInfo, &targetToQuery, !queryAndTargetSwapped, &flippedCollector);

    std::swap(queryContext->shapeA, queryContext->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_hknpWorld

// @f4 0x1414c5f60  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_hknpWorld {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransformf
{
    hkVector4 m_rotation;
    hkVector4 m_rotation_m_col1;
    hkVector4 m_rotation_m_col2;
    hkVector4 m_translation;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

void hknpClosestPointFuncs_convexVsCompressedMesh_hknpWorld(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransformf* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_hknpWorld(CollisionDetector* queryContext, const CollisionQuery* query, void* queryShapeInfo, void* targetShape,
                   const QueryFilterData* targetShapeFilterData, void* targetShapeInfo, const hkTransformf* queryToTarget,
                   bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hkTransformf targetToQuery;
    __m128 c0 = queryToTarget->m_rotation.m_quad;
    __m128 c1 = queryToTarget->m_rotation_m_col1.m_quad;
    __m128 c2 = queryToTarget->m_rotation_m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_rotation.m_quad = c0;
    targetToQuery.m_rotation_m_col1.m_quad = c1;
    targetToQuery.m_rotation_m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShape;
    flippedQuery.filterData.materialId = targetShapeFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetShapeFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetShapeFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(queryContext->shapeA, queryContext->shapeB);

    hknpClosestPointFuncs_convexVsCompressedMesh_hknpWorld(queryContext, &flippedQuery, targetShapeInfo, query->shapeInfo, &query->filterData,
                  queryShapeInfo, &targetToQuery, !queryAndTargetSwapped, &flippedCollector);

    std::swap(queryContext->shapeA, queryContext->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_hknpWorld

// @f4 0x1414c60e0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_hknpWorld {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransformf
{
    hkVector4 m_rotation;
    hkVector4 m_rotation_m_col1;
    hkVector4 m_rotation_m_col2;
    hkVector4 m_translation;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

void hknpClosestPointFuncs_convexVsDynamicCompound_hknpWorld(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransformf* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_hknpWorld(CollisionDetector* queryContext, const CollisionQuery* query, void* queryShapeInfo, void* targetShape,
                   const QueryFilterData* targetShapeFilterData, void* targetShapeInfo, const hkTransformf* queryToTarget,
                   bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hkTransformf targetToQuery;
    __m128 c0 = queryToTarget->m_rotation.m_quad;
    __m128 c1 = queryToTarget->m_rotation_m_col1.m_quad;
    __m128 c2 = queryToTarget->m_rotation_m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_rotation.m_quad = c0;
    targetToQuery.m_rotation_m_col1.m_quad = c1;
    targetToQuery.m_rotation_m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShape;
    flippedQuery.filterData.materialId = targetShapeFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetShapeFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetShapeFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(queryContext->shapeA, queryContext->shapeB);

    hknpClosestPointFuncs_convexVsDynamicCompound_hknpWorld(queryContext, &flippedQuery, targetShapeInfo, query->shapeInfo, &query->filterData,
                  queryShapeInfo, &targetToQuery, !queryAndTargetSwapped, &flippedCollector);

    std::swap(queryContext->shapeA, queryContext->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_hknpWorld

// @f4 0x1414c6260  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_hknpWorld {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransformf
{
    hkVector4 m_rotation;
    hkVector4 m_rotation_m_col1;
    hkVector4 m_rotation_m_col2;
    hkVector4 m_translation;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

void hknpClosestPointFuncs_convexVsExternMesh_hknpWorld(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransformf* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_hknpWorld(CollisionDetector* queryContext, const CollisionQuery* query, void* queryShapeInfo, void* targetShape,
                   const QueryFilterData* targetShapeFilterData, void* targetShapeInfo, const hkTransformf* queryToTarget,
                   bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hkTransformf targetToQuery;
    __m128 c0 = queryToTarget->m_rotation.m_quad;
    __m128 c1 = queryToTarget->m_rotation_m_col1.m_quad;
    __m128 c2 = queryToTarget->m_rotation_m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_rotation.m_quad = c0;
    targetToQuery.m_rotation_m_col1.m_quad = c1;
    targetToQuery.m_rotation_m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShape;
    flippedQuery.filterData.materialId = targetShapeFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetShapeFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetShapeFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(queryContext->shapeA, queryContext->shapeB);

    hknpClosestPointFuncs_convexVsExternMesh_hknpWorld(queryContext, &flippedQuery, targetShapeInfo, query->shapeInfo, &query->filterData,
                  queryShapeInfo, &targetToQuery, !queryAndTargetSwapped, &flippedCollector);

    std::swap(queryContext->shapeA, queryContext->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_hknpWorld

// @f4 0x1414c63e0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_hknpWorld {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransformf
{
    hkVector4 m_rotation;
    hkVector4 m_rotation_m_col1;
    hkVector4 m_rotation_m_col2;
    hkVector4 m_translation;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

void hknpClosestPointFuncs_convexVsHeightField_hknpWorld(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransformf* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_hknpWorld(CollisionDetector* queryContext, const CollisionQuery* query, void* queryShapeInfo, void* targetShape,
                   const QueryFilterData* targetShapeFilterData, void* targetShapeInfo, const hkTransformf* queryToTarget,
                   bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hkTransformf targetToQuery;
    __m128 c0 = queryToTarget->m_rotation.m_quad;
    __m128 c1 = queryToTarget->m_rotation_m_col1.m_quad;
    __m128 c2 = queryToTarget->m_rotation_m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_rotation.m_quad = c0;
    targetToQuery.m_rotation_m_col1.m_quad = c1;
    targetToQuery.m_rotation_m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShape;
    flippedQuery.filterData.materialId = targetShapeFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetShapeFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetShapeFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(queryContext->shapeA, queryContext->shapeB);

    hknpClosestPointFuncs_convexVsHeightField_hknpWorld(queryContext, &flippedQuery, targetShapeInfo, query->shapeInfo, &query->filterData,
                  queryShapeInfo, &targetToQuery, !queryAndTargetSwapped, &flippedCollector);

    std::swap(queryContext->shapeA, queryContext->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_hknpWorld

// @f4 0x1414c6560  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_hknpWorld {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransformf
{
    hkVector4 m_rotation;
    hkVector4 m_rotation_m_col1;
    hkVector4 m_rotation_m_col2;
    hkVector4 m_translation;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

void hknpClosestPointFuncs_convexVsStaticCompound_hknpWorld(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransformf* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_hknpWorld(CollisionDetector* queryContext, const CollisionQuery* query, void* queryShapeInfo, void* targetShape,
                   const QueryFilterData* targetShapeFilterData, void* targetShapeInfo, const hkTransformf* queryToTarget,
                   bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hkTransformf targetToQuery;
    __m128 c0 = queryToTarget->m_rotation.m_quad;
    __m128 c1 = queryToTarget->m_rotation_m_col1.m_quad;
    __m128 c2 = queryToTarget->m_rotation_m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_rotation.m_quad = c0;
    targetToQuery.m_rotation_m_col1.m_quad = c1;
    targetToQuery.m_rotation_m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShape;
    flippedQuery.filterData.materialId = targetShapeFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetShapeFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetShapeFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(queryContext->shapeA, queryContext->shapeB);

    hknpClosestPointFuncs_convexVsStaticCompound_hknpWorld(queryContext, &flippedQuery, targetShapeInfo, query->shapeInfo, &query->filterData,
                  queryShapeInfo, &targetToQuery, !queryAndTargetSwapped, &flippedCollector);

    std::swap(queryContext->shapeA, queryContext->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_hknpWorld

// @f4 0x1414c66e0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_hknpWorld {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransformf
{
    hkVector4 m_rotation;
    hkVector4 m_rotation_m_col1;
    hkVector4 m_rotation_m_col2;
    hkVector4 m_translation;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

void hknpClosestPointFuncs_externMeshVsShape_hknpWorld(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransformf* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_hknpWorld(CollisionDetector* queryContext, const CollisionQuery* query, void* queryShapeInfo, void* targetShape,
                   const QueryFilterData* targetShapeFilterData, void* targetShapeInfo, const hkTransformf* queryToTarget,
                   bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hkTransformf targetToQuery;
    __m128 c0 = queryToTarget->m_rotation.m_quad;
    __m128 c1 = queryToTarget->m_rotation_m_col1.m_quad;
    __m128 c2 = queryToTarget->m_rotation_m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_rotation.m_quad = c0;
    targetToQuery.m_rotation_m_col1.m_quad = c1;
    targetToQuery.m_rotation_m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShape;
    flippedQuery.filterData.materialId = targetShapeFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetShapeFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetShapeFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(queryContext->shapeA, queryContext->shapeB);

    hknpClosestPointFuncs_externMeshVsShape_hknpWorld(queryContext, &flippedQuery, targetShapeInfo, query->shapeInfo, &query->filterData,
                  queryShapeInfo, &targetToQuery, !queryAndTargetSwapped, &flippedCollector);

    std::swap(queryContext->shapeA, queryContext->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_hknpWorld

// @f4 0x1414c6860  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_hknpWorld {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransformf
{
    hkVector4 m_rotation;
    hkVector4 m_rotation_m_col1;
    hkVector4 m_rotation_m_col2;
    hkVector4 m_translation;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

void hknpClosestPointFuncs_heightFieldVsCompressedMesh_hknpWorld(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransformf* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_hknpWorld(CollisionDetector* queryContext, const CollisionQuery* query, void* queryShapeInfo, void* targetShape,
                   const QueryFilterData* targetShapeFilterData, void* targetShapeInfo, const hkTransformf* queryToTarget,
                   bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hkTransformf targetToQuery;
    __m128 c0 = queryToTarget->m_rotation.m_quad;
    __m128 c1 = queryToTarget->m_rotation_m_col1.m_quad;
    __m128 c2 = queryToTarget->m_rotation_m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_rotation.m_quad = c0;
    targetToQuery.m_rotation_m_col1.m_quad = c1;
    targetToQuery.m_rotation_m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShape;
    flippedQuery.filterData.materialId = targetShapeFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetShapeFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetShapeFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(queryContext->shapeA, queryContext->shapeB);

    hknpClosestPointFuncs_heightFieldVsCompressedMesh_hknpWorld(queryContext, &flippedQuery, targetShapeInfo, query->shapeInfo, &query->filterData,
                  queryShapeInfo, &targetToQuery, !queryAndTargetSwapped, &flippedCollector);

    std::swap(queryContext->shapeA, queryContext->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_hknpWorld

// @f4 0x1414c6a10  Havok/common/base/memory/router/hkMemoryRouter.h:327
namespace ns_hkDeallocateChunk_char {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct TlsBlock {
    uint8_t unk00[0x58];
    void* unk58;
};

extern "C" void hkDeallocateChunk_char(void* ptr, uint32_t numberOfObjects)
{
    TlsBlock* tls = static_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void** obj = static_cast<void**>(tls->unk58);
    void** vtable = static_cast<void**>(*obj);
    typedef void (*Func)(void*, void*, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[2]);
    func(obj, ptr, numberOfObjects);
}
}   // namespace ns_hkDeallocateChunk_char

// @f4 0x1414c6b30  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:723
namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpCompressedMeshShape_hknpWorld {
// src: PC_PDB_2019 0x1414c6b30

inline void* operator new(size_t, void* p) throw() { return p; }



class hkMatrix3f;

class hkVector4f {
public:
    __m128 m_quad;

    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }
    void setRotatedDir(const hkMatrix3f& r, const hkVector4f& v);

    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    template <int N>
    __forceinline void setNeg(const hkVector4f& v);
};

template <>
__forceinline void hkVector4f::setNeg<3>(const hkVector4f& v)
{
    __m128i zero = _mm_setzero_si128();
    __m128i sign16 = _mm_insert_epi16(zero, 0x8000, 1);
    __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(sign16, _MM_SHUFFLE(1, 0, 0, 0)));
    m_quad = _mm_xor_ps(v.m_quad, mask);
}

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    __forceinline void transpose()
    {
        const __m128 tmp0 = _mm_unpacklo_ps(m_col0.m_quad, m_col1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(m_col0.m_quad, m_col1.m_quad);
        m_col2.m_quad = _mm_shuffle_ps(tmp2, m_col2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
        const __m128 c2 = m_col2.m_quad;
        m_col0.m_quad = _mm_movelh_ps(tmp0, c2);
        m_col1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m_col0.m_quad, tmp0), c2, _MM_SHUFFLE(3, 1, 1, 0));
    }
};

static __forceinline void Transpose3(hkVector4f& a, hkVector4f& b, hkVector4f& c)
{
    const __m128 tmp = _mm_unpacklo_ps(a.m_quad, b.m_quad);
    const __m128 tmp2 = _mm_unpackhi_ps(a.m_quad, b.m_quad);
    a.m_quad = _mm_movelh_ps(tmp, c.m_quad);
    b.m_quad = _mm_shuffle_ps(_mm_movehl_ps(a.m_quad, tmp), c.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
    c.m_quad = _mm_shuffle_ps(tmp2, c.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
}

class hkRotationf : public hkMatrix3f {};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hknpShape;
class hknpCollisionFilter;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hknpShapeKeyMask;
struct hknpCollisionResult;


struct hknpQueryFilterData {
    uint16_t m_materialId;
    hkPadSpu<uint32_t> m_collisionFilterInfo;
    hkPadSpu<uint64_t> m_userData;

    __forceinline void operator=(const hknpQueryFilterData& o)
    {
        m_materialId = o.m_materialId;
        m_collisionFilterInfo = o.m_collisionFilterInfo.val();
        m_userData = o.m_userData.val();
    }
};

struct hknpCollisionQuery {
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

extern "C" const hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;


class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;

    __forceinline hknpCollisionQueryCollector() throw()
        : m_hints(0)
    {
        m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void reset() = 0;
    virtual void addHit(const struct hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector {
public:
    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedShapeCastQueryCollector(hknpCollisionQueryCollector* child, const hkVector4f& castDirWS) throw()
    {
        m_castDirectionWS = castDirWS;
        m_childCollector = child;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedShapeCastQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child) throw()
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedGetClosestPointsQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

template <typename T>
static inline void hkSwap_local(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

extern "C" void hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace hknpCastShapeFuncs {

void shapeCastFlipped(
    hknpCollisionQueryContext* queryContext,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f col0 = queryToTarget.m_rotation.m_col0;
    hkVector4f col1 = queryToTarget.m_rotation.m_col1;
    hkVector4f col2 = queryToTarget.m_rotation.m_col2;
    Transpose3(col0, col1, col2);

    hknpShapeCastQuery flippedQuery(query);
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_shape = targetShape;

    const hkVector4f& qDir = query.m_ray.m_direction;
    hkVector4f xb; xb.setBroadcast<0>(qDir);
    hkVector4f yb; yb.setBroadcast<1>(qDir);
    hkVector4f zb; zb.setBroadcast<2>(qDir);
    hkVector4f rotatedDir;
    rotatedDir.setMul(xb, col0);
    rotatedDir.addMul(yb, col1);
    zb.setMul(col2, zb);
    rotatedDir.add(zb);
    flippedQuery.m_ray.m_direction.setNeg<3>(rotatedDir);
    flippedQuery.m_body = targetShapeInfo.m_body;

    hknpQueryFilterData flippedTargetShapeFilterData(query.m_filterData);

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);

    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->m_rotation, qDir);

    hknpFlippedShapeCastQueryCollector flipBackCollector(collector, castDirectionWS);

    if (startCollector) {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_hknpWorld(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    } else {
        hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_hknpWorld(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, 0);
    }

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

} // namespace hknpCastShapeFuncs
}   // namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpCompressedMeshShape_hknpWorld

// @f4 0x1414c6d60  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:723
namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpDynamicCompoundShape_hknpWorld {
// src: PC_PDB_2019 0x1414c6d60

inline void* operator new(size_t, void* p) throw() { return p; }



class hkMatrix3f;

class hkVector4f {
public:
    __m128 m_quad;

    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }
    void setRotatedDir(const hkMatrix3f& r, const hkVector4f& v);

    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    template <int N>
    __forceinline void setNeg(const hkVector4f& v);
};

template <>
__forceinline void hkVector4f::setNeg<3>(const hkVector4f& v)
{
    __m128i zero = _mm_setzero_si128();
    __m128i sign16 = _mm_insert_epi16(zero, 0x8000, 1);
    __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(sign16, _MM_SHUFFLE(1, 0, 0, 0)));
    m_quad = _mm_xor_ps(v.m_quad, mask);
}

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    __forceinline void transpose()
    {
        const __m128 tmp0 = _mm_unpacklo_ps(m_col0.m_quad, m_col1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(m_col0.m_quad, m_col1.m_quad);
        m_col2.m_quad = _mm_shuffle_ps(tmp2, m_col2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
        const __m128 c2 = m_col2.m_quad;
        m_col0.m_quad = _mm_movelh_ps(tmp0, c2);
        m_col1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m_col0.m_quad, tmp0), c2, _MM_SHUFFLE(3, 1, 1, 0));
    }
};

static __forceinline void Transpose3(hkVector4f& a, hkVector4f& b, hkVector4f& c)
{
    const __m128 tmp = _mm_unpacklo_ps(a.m_quad, b.m_quad);
    const __m128 tmp2 = _mm_unpackhi_ps(a.m_quad, b.m_quad);
    a.m_quad = _mm_movelh_ps(tmp, c.m_quad);
    b.m_quad = _mm_shuffle_ps(_mm_movehl_ps(a.m_quad, tmp), c.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
    c.m_quad = _mm_shuffle_ps(tmp2, c.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
}

class hkRotationf : public hkMatrix3f {};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hknpShape;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hknpShapeKeyMask;
struct hknpCollisionResult;

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    hkPadSpu<uint32_t> m_collisionFilterInfo;
    hkPadSpu<uint64_t> m_userData;

    __forceinline void operator=(const hknpQueryFilterData& o)
    {
        m_materialId = o.m_materialId;
        m_collisionFilterInfo = o.m_collisionFilterInfo.val();
        m_userData = o.m_userData.val();
    }
};

struct hknpCollisionQuery {
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

extern "C" const hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;


class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;

    __forceinline hknpCollisionQueryCollector() throw()
        : m_hints(0)
    {
        m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void reset() = 0;
    virtual void addHit(const struct hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector {
public:
    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedShapeCastQueryCollector(hknpCollisionQueryCollector* child, const hkVector4f& castDirWS) throw()
    {
        m_castDirectionWS = castDirWS;
        m_childCollector = child;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedShapeCastQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child) throw()
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedGetClosestPointsQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

template <typename T>
static inline void hkSwap_local(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

extern "C" void hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace hknpCastShapeFuncs {

void shapeCastFlipped(
    hknpCollisionQueryContext* queryContext,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f col0 = queryToTarget.m_rotation.m_col0;
    hkVector4f col1 = queryToTarget.m_rotation.m_col1;
    hkVector4f col2 = queryToTarget.m_rotation.m_col2;
    Transpose3(col0, col1, col2);

    hknpShapeCastQuery flippedQuery(query);
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_shape = targetShape;

    const hkVector4f& qDir = query.m_ray.m_direction;
    hkVector4f xb; xb.setBroadcast<0>(qDir);
    hkVector4f yb; yb.setBroadcast<1>(qDir);
    hkVector4f zb; zb.setBroadcast<2>(qDir);
    hkVector4f rotatedDir;
    rotatedDir.setMul(xb, col0);
    rotatedDir.addMul(yb, col1);
    zb.setMul(col2, zb);
    rotatedDir.add(zb);
    flippedQuery.m_ray.m_direction.setNeg<3>(rotatedDir);
    flippedQuery.m_body = targetShapeInfo.m_body;

    hknpQueryFilterData flippedTargetShapeFilterData(query.m_filterData);

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);

    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->m_rotation, qDir);

    hknpFlippedShapeCastQueryCollector flipBackCollector(collector, castDirectionWS);

    if (startCollector) {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_hknpWorld(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    } else {
        hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_hknpWorld(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, 0);
    }

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

} // namespace hknpCastShapeFuncs
}   // namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpDynamicCompoundShape_hknpWorld

// @f4 0x1414c6f90  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:723
namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpExternMeshShape_hknpWorld {
// src: PC_PDB_2019 0x1414c6f90

inline void* operator new(size_t, void* p) throw() { return p; }



class hkMatrix3f;

class hkVector4f {
public:
    __m128 m_quad;

    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }
    void setRotatedDir(const hkMatrix3f& r, const hkVector4f& v);

    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    template <int N>
    __forceinline void setNeg(const hkVector4f& v);
};

template <>
__forceinline void hkVector4f::setNeg<3>(const hkVector4f& v)
{
    __m128i zero = _mm_setzero_si128();
    __m128i sign16 = _mm_insert_epi16(zero, 0x8000, 1);
    __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(sign16, _MM_SHUFFLE(1, 0, 0, 0)));
    m_quad = _mm_xor_ps(v.m_quad, mask);
}

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    __forceinline void transpose()
    {
        const __m128 tmp0 = _mm_unpacklo_ps(m_col0.m_quad, m_col1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(m_col0.m_quad, m_col1.m_quad);
        m_col2.m_quad = _mm_shuffle_ps(tmp2, m_col2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
        const __m128 c2 = m_col2.m_quad;
        m_col0.m_quad = _mm_movelh_ps(tmp0, c2);
        m_col1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m_col0.m_quad, tmp0), c2, _MM_SHUFFLE(3, 1, 1, 0));
    }
};

static __forceinline void Transpose3(hkVector4f& a, hkVector4f& b, hkVector4f& c)
{
    const __m128 tmp = _mm_unpacklo_ps(a.m_quad, b.m_quad);
    const __m128 tmp2 = _mm_unpackhi_ps(a.m_quad, b.m_quad);
    a.m_quad = _mm_movelh_ps(tmp, c.m_quad);
    b.m_quad = _mm_shuffle_ps(_mm_movehl_ps(a.m_quad, tmp), c.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
    c.m_quad = _mm_shuffle_ps(tmp2, c.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
}

class hkRotationf : public hkMatrix3f {};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hknpShape;
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hknpShapeKeyMask;
struct hknpCollisionResult;

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    hkPadSpu<uint32_t> m_collisionFilterInfo;
    hkPadSpu<uint64_t> m_userData;

    __forceinline void operator=(const hknpQueryFilterData& o)
    {
        m_materialId = o.m_materialId;
        m_collisionFilterInfo = o.m_collisionFilterInfo.val();
        m_userData = o.m_userData.val();
    }
};

struct hknpCollisionQuery {
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

extern "C" const hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;


class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;

    __forceinline hknpCollisionQueryCollector() throw()
        : m_hints(0)
    {
        m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void reset() = 0;
    virtual void addHit(const struct hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector {
public:
    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedShapeCastQueryCollector(hknpCollisionQueryCollector* child, const hkVector4f& castDirWS) throw()
    {
        m_castDirectionWS = castDirWS;
        m_childCollector = child;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedShapeCastQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child) throw()
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedGetClosestPointsQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

template <typename T>
static inline void hkSwap_local(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

extern "C" void hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace hknpCastShapeFuncs {

void shapeCastFlipped(
    hknpCollisionQueryContext* queryContext,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f col0 = queryToTarget.m_rotation.m_col0;
    hkVector4f col1 = queryToTarget.m_rotation.m_col1;
    hkVector4f col2 = queryToTarget.m_rotation.m_col2;
    Transpose3(col0, col1, col2);

    hknpShapeCastQuery flippedQuery(query);
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_shape = targetShape;

    const hkVector4f& qDir = query.m_ray.m_direction;
    hkVector4f xb; xb.setBroadcast<0>(qDir);
    hkVector4f yb; yb.setBroadcast<1>(qDir);
    hkVector4f zb; zb.setBroadcast<2>(qDir);
    hkVector4f rotatedDir;
    rotatedDir.setMul(xb, col0);
    rotatedDir.addMul(yb, col1);
    zb.setMul(col2, zb);
    rotatedDir.add(zb);
    flippedQuery.m_ray.m_direction.setNeg<3>(rotatedDir);
    flippedQuery.m_body = targetShapeInfo.m_body;

    hknpQueryFilterData flippedTargetShapeFilterData(query.m_filterData);

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);

    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->m_rotation, qDir);

    hknpFlippedShapeCastQueryCollector flipBackCollector(collector, castDirectionWS);

    if (startCollector) {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_hknpWorld(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    } else {
        hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_hknpWorld(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, 0);
    }

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

} // namespace hknpCastShapeFuncs
}   // namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpExternMeshShape_hknpWorld

// @f4 0x1414c71c0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:723
namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpHeightFieldShape_hknpWorld {
// src: PC_PDB_2019 0x1414c71c0

inline void* operator new(size_t, void* p) throw() { return p; }



class hkMatrix3f;

class hkVector4f {
public:
    __m128 m_quad;

    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }
    void setRotatedDir(const hkMatrix3f& r, const hkVector4f& v);

    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    template <int N>
    __forceinline void setNeg(const hkVector4f& v);
};

template <>
__forceinline void hkVector4f::setNeg<3>(const hkVector4f& v)
{
    __m128i zero = _mm_setzero_si128();
    __m128i sign16 = _mm_insert_epi16(zero, 0x8000, 1);
    __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(sign16, _MM_SHUFFLE(1, 0, 0, 0)));
    m_quad = _mm_xor_ps(v.m_quad, mask);
}

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    __forceinline void transpose()
    {
        const __m128 tmp0 = _mm_unpacklo_ps(m_col0.m_quad, m_col1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(m_col0.m_quad, m_col1.m_quad);
        m_col2.m_quad = _mm_shuffle_ps(tmp2, m_col2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
        const __m128 c2 = m_col2.m_quad;
        m_col0.m_quad = _mm_movelh_ps(tmp0, c2);
        m_col1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m_col0.m_quad, tmp0), c2, _MM_SHUFFLE(3, 1, 1, 0));
    }
};

static __forceinline void Transpose3(hkVector4f& a, hkVector4f& b, hkVector4f& c)
{
    const __m128 tmp = _mm_unpacklo_ps(a.m_quad, b.m_quad);
    const __m128 tmp2 = _mm_unpackhi_ps(a.m_quad, b.m_quad);
    a.m_quad = _mm_movelh_ps(tmp, c.m_quad);
    b.m_quad = _mm_shuffle_ps(_mm_movehl_ps(a.m_quad, tmp), c.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
    c.m_quad = _mm_shuffle_ps(tmp2, c.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
}

class hkRotationf : public hkMatrix3f {};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hknpShape;
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hknpShapeKeyMask;
struct hknpCollisionResult;

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    hkPadSpu<uint32_t> m_collisionFilterInfo;
    hkPadSpu<uint64_t> m_userData;

    __forceinline void operator=(const hknpQueryFilterData& o)
    {
        m_materialId = o.m_materialId;
        m_collisionFilterInfo = o.m_collisionFilterInfo.val();
        m_userData = o.m_userData.val();
    }
};

struct hknpCollisionQuery {
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

extern "C" const hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;


class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;

    __forceinline hknpCollisionQueryCollector() throw()
        : m_hints(0)
    {
        m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void reset() = 0;
    virtual void addHit(const struct hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector {
public:
    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedShapeCastQueryCollector(hknpCollisionQueryCollector* child, const hkVector4f& castDirWS) throw()
    {
        m_castDirectionWS = castDirWS;
        m_childCollector = child;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedShapeCastQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child) throw()
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedGetClosestPointsQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

template <typename T>
static inline void hkSwap_local(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

extern "C" void hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace hknpCastShapeFuncs {

void shapeCastFlipped(
    hknpCollisionQueryContext* queryContext,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f col0 = queryToTarget.m_rotation.m_col0;
    hkVector4f col1 = queryToTarget.m_rotation.m_col1;
    hkVector4f col2 = queryToTarget.m_rotation.m_col2;
    Transpose3(col0, col1, col2);

    hknpShapeCastQuery flippedQuery(query);
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_shape = targetShape;

    const hkVector4f& qDir = query.m_ray.m_direction;
    hkVector4f xb; xb.setBroadcast<0>(qDir);
    hkVector4f yb; yb.setBroadcast<1>(qDir);
    hkVector4f zb; zb.setBroadcast<2>(qDir);
    hkVector4f rotatedDir;
    rotatedDir.setMul(xb, col0);
    rotatedDir.addMul(yb, col1);
    zb.setMul(col2, zb);
    rotatedDir.add(zb);
    flippedQuery.m_ray.m_direction.setNeg<3>(rotatedDir);
    flippedQuery.m_body = targetShapeInfo.m_body;

    hknpQueryFilterData flippedTargetShapeFilterData(query.m_filterData);

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);

    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->m_rotation, qDir);

    hknpFlippedShapeCastQueryCollector flipBackCollector(collector, castDirectionWS);

    if (startCollector) {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_hknpWorld(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    } else {
        hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_hknpWorld(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, 0);
    }

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

} // namespace hknpCastShapeFuncs
}   // namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpHeightFieldShape_hknpWorld

// @f4 0x1414c73f0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:723
namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpStaticCompoundShape_hknpWorld {
// src: PC_PDB_2019 0x1414c73f0

inline void* operator new(size_t, void* p) throw() { return p; }



class hkMatrix3f;

class hkVector4f {
public:
    __m128 m_quad;

    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }
    void setRotatedDir(const hkMatrix3f& r, const hkVector4f& v);

    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    template <int N>
    __forceinline void setNeg(const hkVector4f& v);
};

template <>
__forceinline void hkVector4f::setNeg<3>(const hkVector4f& v)
{
    __m128i zero = _mm_setzero_si128();
    __m128i sign16 = _mm_insert_epi16(zero, 0x8000, 1);
    __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(sign16, _MM_SHUFFLE(1, 0, 0, 0)));
    m_quad = _mm_xor_ps(v.m_quad, mask);
}

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    __forceinline void transpose()
    {
        const __m128 tmp0 = _mm_unpacklo_ps(m_col0.m_quad, m_col1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(m_col0.m_quad, m_col1.m_quad);
        m_col2.m_quad = _mm_shuffle_ps(tmp2, m_col2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
        const __m128 c2 = m_col2.m_quad;
        m_col0.m_quad = _mm_movelh_ps(tmp0, c2);
        m_col1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m_col0.m_quad, tmp0), c2, _MM_SHUFFLE(3, 1, 1, 0));
    }
};

static __forceinline void Transpose3(hkVector4f& a, hkVector4f& b, hkVector4f& c)
{
    const __m128 tmp = _mm_unpacklo_ps(a.m_quad, b.m_quad);
    const __m128 tmp2 = _mm_unpackhi_ps(a.m_quad, b.m_quad);
    a.m_quad = _mm_movelh_ps(tmp, c.m_quad);
    b.m_quad = _mm_shuffle_ps(_mm_movehl_ps(a.m_quad, tmp), c.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
    c.m_quad = _mm_shuffle_ps(tmp2, c.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
}

class hkRotationf : public hkMatrix3f {};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hknpShape;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hknpShapeKeyMask;
struct hknpCollisionResult;

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    hkPadSpu<uint32_t> m_collisionFilterInfo;
    hkPadSpu<uint64_t> m_userData;

    __forceinline void operator=(const hknpQueryFilterData& o)
    {
        m_materialId = o.m_materialId;
        m_collisionFilterInfo = o.m_collisionFilterInfo.val();
        m_userData = o.m_userData.val();
    }
};

struct hknpCollisionQuery {
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

extern "C" const hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;


class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;

    __forceinline hknpCollisionQueryCollector() throw()
        : m_hints(0)
    {
        m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void reset() = 0;
    virtual void addHit(const struct hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector {
public:
    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedShapeCastQueryCollector(hknpCollisionQueryCollector* child, const hkVector4f& castDirWS) throw()
    {
        m_castDirectionWS = castDirWS;
        m_childCollector = child;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedShapeCastQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child) throw()
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedGetClosestPointsQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

template <typename T>
static inline void hkSwap_local(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

extern "C" void hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace hknpCastShapeFuncs {

void shapeCastFlipped(
    hknpCollisionQueryContext* queryContext,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f col0 = queryToTarget.m_rotation.m_col0;
    hkVector4f col1 = queryToTarget.m_rotation.m_col1;
    hkVector4f col2 = queryToTarget.m_rotation.m_col2;
    Transpose3(col0, col1, col2);

    hknpShapeCastQuery flippedQuery(query);
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_shape = targetShape;

    const hkVector4f& qDir = query.m_ray.m_direction;
    hkVector4f xb; xb.setBroadcast<0>(qDir);
    hkVector4f yb; yb.setBroadcast<1>(qDir);
    hkVector4f zb; zb.setBroadcast<2>(qDir);
    hkVector4f rotatedDir;
    rotatedDir.setMul(xb, col0);
    rotatedDir.addMul(yb, col1);
    zb.setMul(col2, zb);
    rotatedDir.add(zb);
    flippedQuery.m_ray.m_direction.setNeg<3>(rotatedDir);
    flippedQuery.m_body = targetShapeInfo.m_body;

    hknpQueryFilterData flippedTargetShapeFilterData(query.m_filterData);

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);

    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->m_rotation, qDir);

    hknpFlippedShapeCastQueryCollector flipBackCollector(collector, castDirectionWS);

    if (startCollector) {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_hknpWorld(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    } else {
        hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_hknpWorld(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, 0);
    }

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

} // namespace hknpCastShapeFuncs
}   // namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpStaticCompoundShape_hknpWorld

// @f4 0x1414c7680  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_hknpWorldEx {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern const void* hkSlot_vftable[];
extern const void* hkSignal2_MemberSlot_vftable_hknpWorldEx[];

struct hkMemoryAllocator
{
    virtual void Release();
    virtual void* Allocate(size_t bytes);
};

struct ThreadData
{
    void* allocatorSlots[11];
    hkMemoryAllocator* allocator;
};

struct hknpEventHandlerInput;
struct hknpEvent;
class hknpWorldEx {};
typedef void (hknpWorldEx::*EventCallback)(const hknpEventHandlerInput&, const hknpEvent&);

struct EventSignal;

struct EventSlotLink
{
    const void* dispatch;
    EventSlotLink* next;

    EventSlotLink(const uintptr_t& head)
        : dispatch(hkSlot_vftable)
    {
        next = reinterpret_cast<EventSlotLink*>(head & ~uintptr_t(3));
    }
};

struct EventSlot : EventSlotLink
{
    struct Receiver
    {
        hknpWorldEx* target;
        explicit Receiver(hknpWorldEx* target) : target(target) {}
    } receiver;
    EventCallback callback;

    EventSlot(EventSignal& signal, hknpWorldEx* receiver, EventCallback callback);
};

struct EventSignal
{
    uintptr_t taggedHead;

    void Link(EventSlotLink* slot)
    {
        const uint32_t tags = static_cast<uint32_t>(taggedHead) & 3;
        taggedHead = tags | reinterpret_cast<uintptr_t>(slot);
    }

    EventSlot* hkSignal2_subscribe_hknpWorldEx(hknpWorldEx* receiver, EventCallback callback);
};

inline EventSlot::EventSlot(EventSignal& signal, hknpWorldEx* receiver, EventCallback handler)
    : EventSlotLink(signal.taggedHead), receiver(receiver)
{
    signal.Link(this);
    callback = handler;
    dispatch = hkSignal2_MemberSlot_vftable_hknpWorldEx;
}

EventSlot* EventSignal::hkSignal2_subscribe_hknpWorldEx(hknpWorldEx* object, EventCallback method)
{
    ThreadData* thread = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void* storage = thread->allocator->Allocate(sizeof(EventSlot));
    return storage ? new (storage) EventSlot(*this, object, method) : 0;
}
}   // namespace ns_hkSignal2_subscribe_hknpWorldEx

// @f4 0x1414c7710  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal1_subscribe_hknpBodyQualityId {
// G002 (havok): allocate-and-construct, 138 B. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char hkSlot_vftable[]; // hkSlot base-class vftable
extern unsigned char hkSignal1_MemberSlot_vftable_hknpBodyQualityId[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;


struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* hkSignal1_subscribe_hknpBodyQualityId(void* owner, hkUptr object, hkUptr method)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(hkSlot_vftable);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = object;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = method;
        p->m_vft = reinterpret_cast<void**>(hkSignal1_MemberSlot_vftable_hknpBodyQualityId);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace ns_hkSignal1_subscribe_hknpBodyQualityId

// @f4 0x1414c77a0  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal1_subscribe_hknpMaterialId {
// src: PDB 1.10.155 - hkSignal1<hknpMaterialId>::subscribe<hknpWorldEx, void (hknpWorldEx::*)(hknpMaterialId)>
// Registers: rcx = signal, rdx = observer, r8 = method, r9 = debug name (unused).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern const unsigned char hkSlot_vftable[]; // hkSlot::`vftable'
extern const unsigned char hkSignal1_MemberSlot_vftable_hknpMaterialId[]; // member slot `vftable'
extern unsigned hkMemoryRouter_s_memoryRouter;              // hkMemoryRouter::s_memoryRouter.m_slotID

struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
};

struct Allocator
{
    AllocatorVtable* vtable;
};

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    void* observer;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* hkSignal1_subscribe_hknpMaterialId(Signal* signal, void* object, const void* method, const char* name)
{
    (void)name;
    void** router = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = (Allocator*)router[11];
    void* memory = allocator->vtable->allocate(allocator, 32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = hkSlot_vftable;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->observer = object;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = hkSignal1_MemberSlot_vftable_hknpMaterialId;
        return slot;
    }
    return nullptr;
}
}   // namespace ns_hkSignal1_subscribe_hknpMaterialId

// @f4 0x1414c7830  Havok/common/base/types/hkSignalSlots.hxx:110
void hkSignal_unsubscribeInternal(void* object, void* result, void* context, uint64_t* value, int count);

void* hkSignal2_unsubscribe_hknpWorldEx(void* object, void* result, void* context, uint64_t value)
{
    hkSignal_unsubscribeInternal(object, result, context, &value, 8);
    return result;
}

// @f4 0x1414c7860  Havok/common/base/types/hkSignalSlots.hxx:110
namespace ns_hkSignal1_unsubscribe_hknpBodyQualityId {
// Typed convenience wrapper: forwards an 8-byte value (by address and size) to the generic hkSignal_unsubscribeInternal and returns
// its result.

struct WriteResult
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

struct ValueWriter
{
	WriteResult hkSignal_unsubscribeInternal(void* a_key, const void* a_data, uint32_t a_size);
	WriteResult hkSignal1_unsubscribe_hknpBodyQualityId(void* a_key, uint64_t a_value);
};

WriteResult ValueWriter::hkSignal1_unsubscribe_hknpBodyQualityId(void* object, uint64_t method)
{
	return hkSignal_unsubscribeInternal(object, &method, sizeof(method));
}
}   // namespace ns_hkSignal1_unsubscribe_hknpBodyQualityId

// @f4 0x1414c7890  Havok/common/base/types/hkSignalSlots.hxx:110
void hkSignal_unsubscribeInternal(void* object, void* result, void* context, uint64_t* value, int count);

void* hkSignal1_unsubscribe_hknpMaterialId(void* object, void* result, void* context, uint64_t value)
{
    hkSignal_unsubscribeInternal(object, result, context, &value, 8);
    return result;
}

// @f4 0x1414c78c0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:276
namespace ns_unwrapLodShapeClosestPointsFunc_1_hknpWorld {
class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subKey, int subKeySize) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subKey, int subKeySize)
    {
        m_key = makeKey(subKey, subKeySize);
        m_size += subKeySize;
    }

    hkUint32 m_key;
    int m_size;
};

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual int getType() const;

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_pad0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_pad28;
};

class hknpLodShape : public hknpShape
{
public:
    hkUint8 m_compositeData[0x30];
    int m_numLevelsOfDetail;
    hkUint8 m_infos[0x44];
    const hknpShape* m_shapes[8];
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual bool isCollisionEnabled(int queryType, bool queryAndTargetSwapped, const FilterInput& a, const FilterInput& b) const;
    virtual bool isCollisionEnabled(int queryType, const FilterInput& a, const FilterInput& b) const;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
};

// The original name of this function is `anonymous namespace'::unwrapLodShapeClosestPointsFunc<1>.
// src: PC_PDB_2019 0x1414c78c0
static const int UNWRAP = 1;
void unwrapLodShapeClosestPointsFunc_1_hknpWorld(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);

    const hknpLodShape* lodShape = static_cast<const hknpLodShape*>(targetShape);
    int lod = hkMath::min2((int)query.m_levelOfDetail, lodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* lodInfo = UNWRAP ? &updatedTargetShapeInfo : &updatedQueryShapeInfo;
    lodInfo->m_shapeKeyPath.appendSubKey(lod, lodShape->m_numShapeKeyBits);
    const hknpShape* childShape = lodShape->m_shapes[lod];
    const hknpCollisionQueryDispatcherBase* dispatcher = queryContext->m_dispatcher;

    if (updatedQuery.m_filter)
    {
        hknpCollisionFilter::FilterInput queryInput;
        queryInput.m_filterData = updatedQuery.m_filterData;
        queryInput.m_body = updatedQueryShapeInfo.m_body;
        queryInput.m_rootShape = updatedQueryShapeInfo.m_rootShape;
        queryInput.m_parentShape = updatedQueryShapeInfo.m_parentShape;
        queryInput.m_shapeKey = updatedQueryShapeInfo.m_shapeKeyPath.m_key;
        queryInput.m_shape = updatedQuery.m_shape;
        hknpCollisionFilter::FilterInput targetInput;
        targetInput.m_filterData = targetShapeFilterData;
        targetInput.m_body = updatedTargetShapeInfo.m_body;
        targetInput.m_rootShape = updatedTargetShapeInfo.m_rootShape;
        targetInput.m_parentShape = updatedTargetShapeInfo.m_parentShape;
        targetInput.m_shapeKey = updatedTargetShapeInfo.m_shapeKeyPath.m_key;
        targetInput.m_shape = childShape;
        if (!updatedQuery.m_filter->isCollisionEnabled(4, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryType = queryContext->m_dispatcher->m_baseTypeMap[updatedQuery.m_shape->getType()];
    int targetShapeType = childShape->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    dispatcher->m_closestPointsFuncs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        childShape, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace ns_unwrapLodShapeClosestPointsFunc_1_hknpWorld

// @f4 0x1414c7b90  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:276
namespace ns_unwrapLodShapeClosestPointsFunc_2_hknpWorld {
class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subKey, int subKeySize) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subKey, int subKeySize)
    {
        m_key = makeKey(subKey, subKeySize);
        m_size += subKeySize;
    }

    hkUint32 m_key;
    int m_size;
};

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual int getType() const;

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_pad0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_pad28;
};

class hknpLodShape : public hknpShape
{
public:
    hkUint8 m_compositeData[0x30];
    int m_numLevelsOfDetail;
    hkUint8 m_infos[0x44];
    const hknpShape* m_shapes[8];
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual bool isCollisionEnabled(int queryType, bool queryAndTargetSwapped, const FilterInput& a, const FilterInput& b) const;
    virtual bool isCollisionEnabled(int queryType, const FilterInput& a, const FilterInput& b) const;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
};

// The original name of this function is `anonymous namespace'::unwrapLodShapeClosestPointsFunc<2>.
// src: PC_PDB_2019 0x1414c7b90
void unwrapLodShapeClosestPointsFunc_2_hknpWorld(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);

    const hknpLodShape* queryLodShape = static_cast<const hknpLodShape*>(updatedQuery.m_shape.val());
    int queryLod = hkMath::min2((int)updatedQuery.m_levelOfDetail, queryLodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* queryLodInfo = &updatedQueryShapeInfo;
    queryLodInfo->m_shapeKeyPath.appendSubKey(queryLod, queryLodShape->m_numShapeKeyBits);
    const hknpShape* queryChild = queryLodShape->m_shapes[queryLod];
    updatedQuery.m_shape = queryChild;

    const hknpLodShape* targetLodShape = static_cast<const hknpLodShape*>(targetShape);
    int targetLod = hkMath::min2((int)query.m_levelOfDetail, targetLodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* targetLodInfo = &updatedTargetShapeInfo;
    targetLodInfo->m_shapeKeyPath.appendSubKey(targetLod, targetLodShape->m_numShapeKeyBits);
    const hknpShape* targetChild = targetLodShape->m_shapes[targetLod];
    const ClosestPointsFunc (*funcs)[11] = queryContext->m_dispatcher->m_closestPointsFuncs;

    if (updatedQuery.m_filter)
    {
        hknpCollisionFilter::FilterInput queryInput;
        queryInput.m_filterData = updatedQuery.m_filterData;
        queryInput.m_body = updatedQueryShapeInfo.m_body;
        queryInput.m_rootShape = updatedQueryShapeInfo.m_rootShape;
        queryInput.m_parentShape = updatedQueryShapeInfo.m_parentShape;
        queryInput.m_shapeKey = updatedQueryShapeInfo.m_shapeKeyPath.m_key;
        queryInput.m_shape = queryChild;
        hknpCollisionFilter::FilterInput targetInput;
        targetInput.m_filterData = targetShapeFilterData;
        targetInput.m_body = updatedTargetShapeInfo.m_body;
        targetInput.m_rootShape = updatedTargetShapeInfo.m_rootShape;
        targetInput.m_parentShape = updatedTargetShapeInfo.m_parentShape;
        targetInput.m_shapeKey = updatedTargetShapeInfo.m_shapeKeyPath.m_key;
        targetInput.m_shape = targetChild;
        if (!updatedQuery.m_filter->isCollisionEnabled(4, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryShapeType = updatedQuery.m_shape->getType();
    int queryType = queryContext->m_dispatcher->m_baseTypeMap[queryShapeType];
    int targetShapeType = targetChild->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    funcs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        targetChild, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace ns_unwrapLodShapeClosestPointsFunc_2_hknpWorld

// @f4 0x1414c7ec0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:276
namespace ns_unwrapLodShapeClosestPointsFunc_0_hknpWorld {
class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subKey, int subKeySize) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subKey, int subKeySize)
    {
        m_key = makeKey(subKey, subKeySize);
        m_size += subKeySize;
    }

    hkUint32 m_key;
    int m_size;
};

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual int getType() const;

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_pad0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_pad28;
};

class hknpLodShape : public hknpShape
{
public:
    hkUint8 m_compositeData[0x30];
    int m_numLevelsOfDetail;
    hkUint8 m_infos[0x44];
    const hknpShape* m_shapes[8];
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual bool isCollisionEnabled(int queryType, bool queryAndTargetSwapped, const FilterInput& a, const FilterInput& b) const;
    virtual bool isCollisionEnabled(int queryType, const FilterInput& a, const FilterInput& b) const;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
};

// The original name of this function is `anonymous namespace'::unwrapLodShapeClosestPointsFunc<0>.
// src: PC_PDB_2019 0x1414c7ec0
static const int UNWRAP = 0;
void unwrapLodShapeClosestPointsFunc_0_hknpWorld(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);

    const hknpLodShape* lodShape = static_cast<const hknpLodShape*>(updatedQuery.m_shape.val());
    int lod = hkMath::min2((int)updatedQuery.m_levelOfDetail, lodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* lodInfo = UNWRAP ? &updatedTargetShapeInfo : &updatedQueryShapeInfo;
    lodInfo->m_shapeKeyPath.appendSubKey(lod, lodShape->m_numShapeKeyBits);
    const hknpShape* childShape = lodShape->m_shapes[lod];
    updatedQuery.m_shape = childShape;
    const hknpCollisionQueryDispatcherBase* dispatcher = queryContext->m_dispatcher;

    if (updatedQuery.m_filter)
    {
        hknpCollisionFilter::FilterInput queryInput;
        queryInput.m_filterData = updatedQuery.m_filterData;
        queryInput.m_body = updatedQueryShapeInfo.m_body;
        queryInput.m_rootShape = updatedQueryShapeInfo.m_rootShape;
        queryInput.m_parentShape = updatedQueryShapeInfo.m_parentShape;
        queryInput.m_shapeKey = updatedQueryShapeInfo.m_shapeKeyPath.m_key;
        queryInput.m_shape = childShape;
        hknpCollisionFilter::FilterInput targetInput;
        targetInput.m_filterData = targetShapeFilterData;
        targetInput.m_body = updatedTargetShapeInfo.m_body;
        targetInput.m_rootShape = updatedTargetShapeInfo.m_rootShape;
        targetInput.m_parentShape = updatedTargetShapeInfo.m_parentShape;
        targetInput.m_shapeKey = updatedTargetShapeInfo.m_shapeKeyPath.m_key;
        targetInput.m_shape = targetShape;
        if (!updatedQuery.m_filter->isCollisionEnabled(4, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryType = queryContext->m_dispatcher->m_baseTypeMap[updatedQuery.m_shape->getType()];
    int targetShapeType = targetShape->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    dispatcher->m_closestPointsFuncs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        targetShape, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace ns_unwrapLodShapeClosestPointsFunc_0_hknpWorld

// @f4 0x1414c8190  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:308
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_unwrapLodShapeShapeCastFunc_1_hknpWorld {
#define HK_DISABLE_MATH_CONSTRUCTORS


class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

// src: PDB 1.10.155 (struct hknpCollisionQueryContext: m_dispatcher 0x00, m_shapeTagCodec 0x08, m_queryTriangle 0x10, m_targetTriangle 0x18 and m_externallyAllocatedTriangles 0x20, the size 0x28)
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};


// src: PDB 1.10.155 (struct hknpQueryFilterData: m_materialId 0x00, m_collisionFilterInfo 0x04 and m_userData 0x08, the size 0x10)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155 (struct hknpShapeKeyPath: m_key 0x00 and m_size 0x04, the size 0x8, makeKey and appendSubKey with the PDB's parameter names)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subkey, int sizeInBits) const
    {
        return (((subkey + 1) << (sizeof(hkUint32) * 8 - (m_size + sizeInBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subkey, int sizeInBits)
    {
        m_key = makeKey(subkey, sizeInBits);
        m_size += sizeInBits;
    }

    hkUint32 m_key;
    int m_size;
};

// src: PDB 1.10.155 (class hknpShape: m_flags 0x10, m_numShapeKeyBits 0x12, m_dispatchType 0x13, m_convexRadius 0x14, m_userData 0x18 and m_properties 0x20, the size 0x30; the base object's words and virtual slots 0 to 3 are gaps and getType is at slot 4)
class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual int getType() const;

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_pad0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_pad28;
};

// src: PDB 1.10.155 (class hknpLodShape: the base composite shape written as one gap up to 0x60, m_numLevelsOfDetail 0x60, the level infos at 0x64 and m_shapes[8] at 0xa8)
class hknpLodShape : public hknpShape
{
public:
    hkUint8 m_compositeData[0x30];
    int m_numLevelsOfDetail;
    hkUint8 m_infos[0x44];
    const hknpShape* m_shapes[8];
};

// src: PDB 1.10.155 (struct hknpShapeQueryInfo: its eleven members at their offsets, the size 0x60; the PDB's type record declares the copy constructor with the parameter source (checked with pdbinfo --type hknpShapeQueryInfo), whose inline definition here is the original's)
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& source)
    {
        m_body = source.m_body;
        m_rootShape = source.m_rootShape;
        m_parentShape = source.m_parentShape;
        m_shapeKeyPath = source.m_shapeKeyPath;
        m_shapeToWorld = source.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = source.m_shapeIsScaled;
        m_shapeScaleMode = source.m_shapeScaleMode;
        m_shapeScale = source.m_shapeScale;
        m_shapeScaleOffset = source.m_shapeScaleOffset;
        m_shapeConvexRadius = source.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

// src: PDB 1.10.155 (class hknpCollisionFilter: the overload this code calls, isCollisionEnabled(type, swapped flag, FilterInput, FilterInput), is the PDB's virtual slot 5 (+0x28); the other virtuals are placeholders (the PDB's slot 4 is filterBodyPairs, not the second overload declared here))
class hknpCollisionFilter
{
public:
    // src: PDB 1.10.155 (struct hknpCollisionFilter::FilterInput: m_filterData 0x00, m_body 0x10, m_rootShape 0x18, m_parentShape 0x20, m_shapeKey 0x28 and m_shape 0x30, the size 0x38)
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual bool isCollisionEnabled(int queryType, bool queryAndTargetSwapped, const FilterInput& a, const FilterInput& b) const;
    virtual bool isCollisionEnabled(int queryType, const FilterInput& a, const FilterInput& b) const;
};

struct hknpClosestPointsQuery;

// src: PDB 1.10.155 (struct hknpCollisionQuery: m_filter 0x00, m_filterData 0x08 and m_levelOfDetail 0x18, the size 0x20)
struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

// src: PDB 1.10.155 (struct hknpClosestPointsQuery: base hknpCollisionQuery, m_shape 0x20, m_maxDistance 0x28 and m_body 0x30, the size 0x38)
struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

// src: PDB 1.10.155 (struct hknpShapeCastQuery: base hknpCollisionQuery, m_shape 0x20, m_ray 0x30, m_accuracy 0x60, m_startTolerance 0x64, m_hitTolerance 0x68 and m_body 0x70, the size 0x80, the gaps named by their offset)
struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

// src: PDB 1.10.155 (class hknpCollisionQueryDispatcherBase: m_baseTypeMap[20] at 0x00, the closest-points table at 0x50 and the shape-cast table at 0x418 (11 by 11 function pointers each), the size 0x7e0)
struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
    ShapeCastFunc m_shapeCastFuncs[11][11];
};

// The original name of this function is `anonymous namespace'::unwrapLodShapeShapeCastFunc<1>.
// src: PDB 1.10.155 0x1414c8190
static const int UNWRAP = 1;
void unwrapLodShapeShapeCastFunc_1_hknpWorld(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hknpShapeCastQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);

    const hknpLodShape* lodShape = static_cast<const hknpLodShape*>(targetShape);
    int lod = hkMath::min2((int)query.m_levelOfDetail, lodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* lodInfo = UNWRAP ? &updatedTargetShapeInfo : &updatedQueryShapeInfo;
    lodInfo->m_shapeKeyPath.appendSubKey(lod, lodShape->m_numShapeKeyBits);
    const hknpShape* childShape = lodShape->m_shapes[lod];
    const hknpCollisionQueryDispatcherBase* dispatcher = queryContext->m_dispatcher;

    if (updatedQuery.m_filter)
    {
        hknpCollisionFilter::FilterInput queryInput;
        queryInput.m_filterData = updatedQuery.m_filterData;
        queryInput.m_body = updatedQueryShapeInfo.m_body;
        queryInput.m_rootShape = updatedQueryShapeInfo.m_rootShape;
        queryInput.m_parentShape = updatedQueryShapeInfo.m_parentShape;
        queryInput.m_shapeKey = updatedQueryShapeInfo.m_shapeKeyPath.m_key;
        queryInput.m_shape = updatedQuery.m_shape;
        hknpCollisionFilter::FilterInput targetInput;
        targetInput.m_filterData = targetShapeFilterData;
        targetInput.m_body = updatedTargetShapeInfo.m_body;
        targetInput.m_rootShape = updatedTargetShapeInfo.m_rootShape;
        targetInput.m_parentShape = updatedTargetShapeInfo.m_parentShape;
        targetInput.m_shapeKey = updatedTargetShapeInfo.m_shapeKeyPath.m_key;
        targetInput.m_shape = childShape;
        if (!updatedQuery.m_filter->isCollisionEnabled(2, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryType = queryContext->m_dispatcher->m_baseTypeMap[updatedQuery.m_shape->getType()];
    int targetShapeType = childShape->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    dispatcher->m_shapeCastFuncs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        childShape, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector,
        startCollector);
}
}   // namespace ns_unwrapLodShapeShapeCastFunc_1_hknpWorld
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414c8480  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:308
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_unwrapLodShapeShapeCastFunc_2_hknpWorld {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[]; // hknpShapeKeyPath_usedBitsMaskTable

class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

// src: PDB 1.10.155 (struct hknpCollisionQueryContext: m_dispatcher 0x00, m_shapeTagCodec 0x08, m_queryTriangle 0x10, m_targetTriangle 0x18 and m_externallyAllocatedTriangles 0x20, the size 0x28)
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};


// src: PDB 1.10.155 (struct hknpQueryFilterData: m_materialId 0x00, m_collisionFilterInfo 0x04 and m_userData 0x08, the size 0x10)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155 (struct hknpShapeKeyPath: m_key 0x00 and m_size 0x04, the size 0x8, makeKey and appendSubKey with the PDB's parameter names)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subkey, int sizeInBits) const
    {
        return (((subkey + 1) << (sizeof(hkUint32) * 8 - (m_size + sizeInBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subkey, int sizeInBits)
    {
        m_key = makeKey(subkey, sizeInBits);
        m_size += sizeInBits;
    }

    hkUint32 m_key;
    int m_size;
};

// src: PDB 1.10.155 (class hknpShape: m_flags 0x10, m_numShapeKeyBits 0x12, m_dispatchType 0x13, m_convexRadius 0x14, m_userData 0x18 and m_properties 0x20, the size 0x30; the base object's words and virtual slots 0 to 3 are gaps and getType is at slot 4)
class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual int getType() const;

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_pad0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_pad28;
};

// src: PDB 1.10.155 (class hknpLodShape: the base composite shape written as one gap up to 0x60, m_numLevelsOfDetail 0x60, the level infos at 0x64 and m_shapes[8] at 0xa8)
class hknpLodShape : public hknpShape
{
public:
    hkUint8 m_compositeData[0x30];
    int m_numLevelsOfDetail;
    hkUint8 m_infos[0x44];
    const hknpShape* m_shapes[8];
};

// src: PDB 1.10.155 (struct hknpShapeQueryInfo: its eleven members at their offsets, the size 0x60; the PDB's type record declares the copy constructor with the parameter source (checked with pdbinfo --type hknpShapeQueryInfo), whose inline definition here is the original's)
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& source)
    {
        m_body = source.m_body;
        m_rootShape = source.m_rootShape;
        m_parentShape = source.m_parentShape;
        m_shapeKeyPath = source.m_shapeKeyPath;
        m_shapeToWorld = source.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = source.m_shapeIsScaled;
        m_shapeScaleMode = source.m_shapeScaleMode;
        m_shapeScale = source.m_shapeScale;
        m_shapeScaleOffset = source.m_shapeScaleOffset;
        m_shapeConvexRadius = source.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

// src: PDB 1.10.155 (class hknpCollisionFilter: the overload this code calls, isCollisionEnabled(type, swapped flag, FilterInput, FilterInput), is the PDB's virtual slot 5 (+0x28); the other virtuals are placeholders (the PDB's slot 4 is filterBodyPairs, not the second overload declared here))
class hknpCollisionFilter
{
public:
    // src: PDB 1.10.155 (struct hknpCollisionFilter::FilterInput: m_filterData 0x00, m_body 0x10, m_rootShape 0x18, m_parentShape 0x20, m_shapeKey 0x28 and m_shape 0x30, the size 0x38)
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual bool isCollisionEnabled(int queryType, bool queryAndTargetSwapped, const FilterInput& a, const FilterInput& b) const;
    virtual bool isCollisionEnabled(int queryType, const FilterInput& a, const FilterInput& b) const;
};

// src: PDB 1.10.155 (struct hknpCollisionQuery: m_filter 0x00, m_filterData 0x08 and m_levelOfDetail 0x18, the size 0x20)
struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

// src: PDB 1.10.155 (struct hknpShapeCastQuery: base hknpCollisionQuery, m_shape 0x20, m_ray 0x30, m_accuracy 0x60, m_startTolerance 0x64, m_hitTolerance 0x68 and m_body 0x70, the size 0x80, the gaps named by their offset)
struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

// src: PDB 1.10.155 (class hknpCollisionQueryDispatcherBase: m_baseTypeMap[20] at 0x00, the closest-points table at 0x50 and the shape-cast table at 0x418 (11 by 11 function pointers each), the size 0x7e0)
struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
    ClosestPointsFunc m_shapeCastFuncs[11][11];
};

namespace {

template <int kSideIndex>
void unwrapLodShapeShapeCastFunc(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                                 hknpCollisionQueryCollector* startCollector);

// src: PDB 1.10.155 0x1414c8480
template <>
void unwrapLodShapeShapeCastFunc<2>(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                    const hknpQueryFilterData& targetShapeFilterData,
                                    const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                    bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                                    hknpCollisionQueryCollector* startCollector)
{
    hknpShapeCastQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);

    int levelOfDetail = (int)updatedQuery.m_levelOfDetail; // Q14: the query level of detail, kept for the bytes (the PDB lists no such local); 857 B with it and without, where the xmm register assignment of the copied query fields then differs
    const hknpLodShape* queryLodShape = static_cast<const hknpLodShape*>(updatedQuery.m_shape.val());
    int queryLod = hkMath::min2(levelOfDetail, queryLodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* queryLodInfo = &updatedQueryShapeInfo;
    queryLodInfo->m_shapeKeyPath.appendSubKey(queryLod, queryLodShape->m_numShapeKeyBits);
    const hknpShape* queryChild = queryLodShape->m_shapes[queryLod];
    updatedQuery.m_shape = queryChild;

    const hknpLodShape* targetLodShape = static_cast<const hknpLodShape*>(targetShape);
    int targetLod = hkMath::min2((int)query.m_levelOfDetail, targetLodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* targetLodInfo = &updatedTargetShapeInfo;
    targetLodInfo->m_shapeKeyPath.appendSubKey(targetLod, targetLodShape->m_numShapeKeyBits);
    const hknpShape* targetChild = targetLodShape->m_shapes[targetLod];
    const ClosestPointsFunc (*funcs)[11] = queryContext->m_dispatcher->m_shapeCastFuncs;

    if (updatedQuery.m_filter)
    {
        hknpCollisionFilter::FilterInput queryInput;
        queryInput.m_filterData = updatedQuery.m_filterData;
        queryInput.m_body = updatedQueryShapeInfo.m_body;
        queryInput.m_rootShape = updatedQueryShapeInfo.m_rootShape;
        queryInput.m_parentShape = updatedQueryShapeInfo.m_parentShape;
        queryInput.m_shapeKey = updatedQueryShapeInfo.m_shapeKeyPath.m_key;
        queryInput.m_shape = queryChild;
        hknpCollisionFilter::FilterInput targetInput;
        targetInput.m_filterData = targetShapeFilterData;
        targetInput.m_body = updatedTargetShapeInfo.m_body;
        targetInput.m_rootShape = updatedTargetShapeInfo.m_rootShape;
        targetInput.m_parentShape = updatedTargetShapeInfo.m_parentShape;
        targetInput.m_shapeKey = updatedTargetShapeInfo.m_shapeKeyPath.m_key;
        targetInput.m_shape = targetChild;
        if (!updatedQuery.m_filter->isCollisionEnabled(2, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryShapeType = updatedQuery.m_shape->getType();
    int queryType = queryContext->m_dispatcher->m_baseTypeMap[queryShapeType];
    int targetShapeType = targetChild->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    funcs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        targetChild, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}

}
}   // namespace ns_unwrapLodShapeShapeCastFunc_2_hknpWorld
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414c87e0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:308
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_unwrapLodShapeShapeCastFunc_0_hknpWorld {
#define HK_DISABLE_MATH_CONSTRUCTORS


class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[]; // hknpShapeKeyPath_usedBitsMaskTable

// src: PDB 1.10.155 (struct hknpCollisionQueryContext: m_dispatcher 0x00, m_shapeTagCodec 0x08, m_queryTriangle 0x10, m_targetTriangle 0x18 and m_externallyAllocatedTriangles 0x20, the size 0x28)
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};


// src: PDB 1.10.155 (struct hknpQueryFilterData: m_materialId 0x00, m_collisionFilterInfo 0x04 and m_userData 0x08, the size 0x10)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155 (struct hknpShapeKeyPath: m_key 0x00 and m_size 0x04, the size 0x8, makeKey and appendSubKey with the PDB's parameter names)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subkey, int sizeInBits) const
    {
        return (((subkey + 1) << (sizeof(hkUint32) * 8 - (m_size + sizeInBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subkey, int sizeInBits)
    {
        m_key = makeKey(subkey, sizeInBits);
        m_size += sizeInBits;
    }

    hkUint32 m_key;
    int m_size;
};

// src: PDB 1.10.155 (class hknpShape: m_flags 0x10, m_numShapeKeyBits 0x12, m_dispatchType 0x13, m_convexRadius 0x14, m_userData 0x18 and m_properties 0x20, the size 0x30; the base object's words and virtual slots 0 to 3 are gaps and getType is at slot 4)
class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual int getType() const;

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_pad0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_pad28;
};

// src: PDB 1.10.155 (class hknpLodShape: the base composite shape written as one gap up to 0x60, m_numLevelsOfDetail 0x60, the level infos at 0x64 and m_shapes[8] at 0xa8)
class hknpLodShape : public hknpShape
{
public:
    hkUint8 m_compositeData[0x30];
    int m_numLevelsOfDetail;
    hkUint8 m_infos[0x44];
    const hknpShape* m_shapes[8];
};

// src: PDB 1.10.155 (struct hknpShapeQueryInfo: its eleven members at their offsets, the size 0x60; the PDB's type record declares the copy constructor with the parameter source (checked with pdbinfo --type hknpShapeQueryInfo), whose inline definition here is the original's)
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& source)
    {
        m_body = source.m_body;
        m_rootShape = source.m_rootShape;
        m_parentShape = source.m_parentShape;
        m_shapeKeyPath = source.m_shapeKeyPath;
        m_shapeToWorld = source.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = source.m_shapeIsScaled;
        m_shapeScaleMode = source.m_shapeScaleMode;
        m_shapeScale = source.m_shapeScale;
        m_shapeScaleOffset = source.m_shapeScaleOffset;
        m_shapeConvexRadius = source.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

// src: PDB 1.10.155 (class hknpCollisionFilter: the overload this code calls, isCollisionEnabled(type, swapped flag, FilterInput, FilterInput), is the PDB's virtual slot 5 (+0x28); the other virtuals are placeholders (the PDB's slot 4 is filterBodyPairs, not the second overload declared here))
class hknpCollisionFilter
{
public:
    // src: PDB 1.10.155 (struct hknpCollisionFilter::FilterInput: m_filterData 0x00, m_body 0x10, m_rootShape 0x18, m_parentShape 0x20, m_shapeKey 0x28 and m_shape 0x30, the size 0x38)
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual bool isCollisionEnabled(int queryType, bool queryAndTargetSwapped, const FilterInput& a, const FilterInput& b) const;
    virtual bool isCollisionEnabled(int queryType, const FilterInput& a, const FilterInput& b) const;
};

// src: PDB 1.10.155 (struct hknpCollisionQuery: m_filter 0x00, m_filterData 0x08 and m_levelOfDetail 0x18, the size 0x20)
struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

// src: PDB 1.10.155 (struct hknpShapeCastQuery: base hknpCollisionQuery, m_shape 0x20, m_ray 0x30, m_accuracy 0x60, m_startTolerance 0x64, m_hitTolerance 0x68 and m_body 0x70, the size 0x80, the gaps named by their offset)
struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkUint8 m_gap28[8];
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkUint8 m_gap6c[4];
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

// src: PDB 1.10.155 (struct hknpClosestPointsQuery: base hknpCollisionQuery, m_shape 0x20, m_maxDistance 0x28 and m_body 0x30, the size 0x38)
struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PDB 1.10.155 (class hknpCollisionQueryDispatcherBase: m_baseTypeMap[20] at 0x00, the closest-points table at 0x50 and the shape-cast table at 0x418 (11 by 11 function pointers each), the size 0x7e0)
struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
    ShapeCastFunc m_shapeCastFuncs[11][11];
};

// The original name of this function is `anonymous namespace'::unwrapLodShapeShapeCastFunc<0>.
// src: PDB 1.10.155 0x1414c87e0
void unwrapLodShapeShapeCastFunc_0_hknpWorld(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hknpShapeCastQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);

    const hknpLodShape* lodShape = static_cast<const hknpLodShape*>(updatedQuery.m_shape.val());
    int lodLevel = (int)updatedQuery.m_levelOfDetail; // Q14: the requested level of detail, kept for the bytes (the PDB lists no such local); 772 B with it and without, where the two middle vector copies then trade registers
    int lod = hkMath::min2(lodLevel, lodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* lodInfo = &updatedQueryShapeInfo;
    lodInfo->m_shapeKeyPath.appendSubKey(lod, lodShape->m_numShapeKeyBits);
    const hknpShape* childShape = lodShape->m_shapes[lod];
    updatedQuery.m_shape = childShape;
    const hknpCollisionQueryDispatcherBase* dispatcher = queryContext->m_dispatcher;

    if (updatedQuery.m_filter)
    {
        hknpCollisionFilter::FilterInput queryInput;
        queryInput.m_filterData = updatedQuery.m_filterData;
        queryInput.m_body = updatedQueryShapeInfo.m_body;
        queryInput.m_rootShape = updatedQueryShapeInfo.m_rootShape;
        queryInput.m_parentShape = updatedQueryShapeInfo.m_parentShape;
        queryInput.m_shapeKey = updatedQueryShapeInfo.m_shapeKeyPath.m_key;
        queryInput.m_shape = childShape;
        hknpCollisionFilter::FilterInput targetInput;
        targetInput.m_filterData = targetShapeFilterData;
        targetInput.m_body = updatedTargetShapeInfo.m_body;
        targetInput.m_rootShape = updatedTargetShapeInfo.m_rootShape;
        targetInput.m_parentShape = updatedTargetShapeInfo.m_parentShape;
        targetInput.m_shapeKey = updatedTargetShapeInfo.m_shapeKeyPath.m_key;
        targetInput.m_shape = targetShape;
        if (!updatedQuery.m_filter->isCollisionEnabled(2, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryType = queryContext->m_dispatcher->m_baseTypeMap[updatedQuery.m_shape->getType()];
    int targetShapeType = targetShape->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    dispatcher->m_shapeCastFuncs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        targetShape, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}
}   // namespace ns_unwrapLodShapeShapeCastFunc_0_hknpWorld
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414c8af0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:212
namespace ns_unwrapMaskedShapeClosestPointsFunc_1_hknpWorld {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase;

class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}

template <int MASKED_SIDE>
void unwrapMaskedShapeClosestPointsFunc(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                        const hknpQueryFilterData& targetShapeFilterData,
                                        const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PC_PDB_2019 0x1414c8af0
template <>
void unwrapMaskedShapeClosestPointsFunc<1>(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                           const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                           const hknpQueryFilterData& targetShapeFilterData,
                                           const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                           bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    const hknpMaskedShape* maskedShape = static_cast<const hknpMaskedShape*>(targetShape);
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);
    updatedTargetShapeInfo.m_shapeKeyMask = maskedShape->m_mask;
    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, updatedQuery,
                                updatedQueryShapeInfo, maskedShape->m_shape, targetShapeFilterData, updatedTargetShapeInfo,
                                queryToTarget, queryAndTargetSwapped, collector);
}
}
}   // namespace ns_unwrapMaskedShapeClosestPointsFunc_1_hknpWorld

// @f4 0x1414c8d80  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:212
namespace ns_unwrapMaskedShapeClosestPointsFunc_2_hknpWorld {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase;

class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}

template <int MASKED_SIDE>
void unwrapMaskedShapeClosestPointsFunc(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                        const hknpQueryFilterData& targetShapeFilterData,
                                        const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PC_PDB_2019 0x1414c8d80
template <>
void unwrapMaskedShapeClosestPointsFunc<2>(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                           const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                           const hknpQueryFilterData& targetShapeFilterData,
                                           const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                           bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    const hknpMaskedShape* maskedQueryShape = static_cast<const hknpMaskedShape*>(query.m_shape.val());
    const hknpMaskedShape* maskedTargetShape = static_cast<const hknpMaskedShape*>(targetShape);
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);
    updatedQueryShapeInfo.m_shapeKeyMask = maskedQueryShape->m_mask;
    updatedQuery.m_shape = maskedQueryShape->m_shape;
    updatedTargetShapeInfo.m_shapeKeyMask = maskedTargetShape->m_mask;
    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, updatedQuery,
                                updatedQueryShapeInfo, maskedTargetShape->m_shape, targetShapeFilterData, updatedTargetShapeInfo,
                                queryToTarget, queryAndTargetSwapped, collector);
}
}
}   // namespace ns_unwrapMaskedShapeClosestPointsFunc_2_hknpWorld

// @f4 0x1414c9290  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:244
namespace ns_unwrapMaskedShapeShapeCastFunc_1_hknpWorld {
// src: PC_PDB_2019 0x1414c9290
class hknpCollisionQueryCollector;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hknpShapeKeyMask;
class hkRefCountedProperties;

struct hknpShapeType
{
    enum Enum { NUM_SHAPE_TYPES = 20 };
};

struct hknpCollisionDispatchType
{
    enum Enum { NUM_DISPATCH_TYPES = 11 };
};

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum {};

    virtual hknpShapeType::Enum getType() const;

    __declspec(align(8)) hkFlags<FlagsEnum, hkUint16> m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

// src: RTTI hknpMaskedShape. Member names describe the wrapped shape and its mask.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_childShape;
    hknpShapeKeyMask* m_childShapeKeyMask;
    const hknpShapeKeyMask* m_shapeKeyMask;
};


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;

    hknpQueryFilterData() {}
    hknpQueryFilterData(const hknpQueryFilterData& other)
    {
        m_materialId = other.m_materialId;
        m_collisionFilterInfo = other.m_collisionFilterInfo;
        m_userData = other.m_userData;
    }
};

// src: reasoned names for the key and its bit count.
struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_numKeyBits;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
        : m_body(other.m_body), m_rootShape(other.m_rootShape), m_parentShape(other.m_parentShape),
          m_shapeKeyPath(other.m_shapeKeyPath), m_shapeToWorld(other.m_shapeToWorld),
          m_shapeKeyMask(other.m_shapeKeyMask)
    {
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }
};

struct hknpCollisionQueryType
{
    enum Enum { SHAPE_CAST = 2 };
};

// src: PDB 1.10.155
class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;

        FilterInput(const hknpQueryFilterData& filterData, const hknpShapeQueryInfo& shapeInfo,
                    const hknpShape* shape)
            : m_filterData(filterData), m_body(shapeInfo.m_body), m_rootShape(shapeInfo.m_rootShape),
              m_parentShape(shapeInfo.m_parentShape), m_shapeKey(shapeInfo.m_shapeKeyPath.m_key),
              m_shape(shape)
        {}
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool queryIsA,
                                    const FilterInput& query, const FilterInput& target) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hkUint8 layer) const = 0;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<int> m_levelOfDetail;
};


struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpClosestPointsQuery;

// src: reasoned names for the shape type map and query dispatch tables.
class hknpCollisionQueryDispatcherBase
{
public:
    typedef void (*ClosestPointsFunc)(
        hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
        const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&,
        bool, hknpCollisionQueryCollector*);
    typedef void (*ShapeCastFunc)(
        hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
        const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&,
        bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

    hknpCollisionDispatchType::Enum m_shapeTypeToDispatchType[hknpShapeType::NUM_SHAPE_TYPES];
    ClosestPointsFunc m_closestPointsFuncs[hknpCollisionDispatchType::NUM_DISPATCH_TYPES]
                                        [hknpCollisionDispatchType::NUM_DISPATCH_TYPES];
    ShapeCastFunc m_shapeCastFuncs[hknpCollisionDispatchType::NUM_DISPATCH_TYPES]
                                 [hknpCollisionDispatchType::NUM_DISPATCH_TYPES];
};

namespace
{
template <int MaskedShapes>
void unwrapMaskedShapeShapeCastFunc(
    hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector);

template <>
// src: PC_PDB_2019 0x1414c9290
void unwrapMaskedShapeShapeCastFunc<1>(
    hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
    hknpShapeCastQuery updatedQuery;
    hkString::memCpy16<sizeof(updatedQuery)>(&updatedQuery, &query);
    hknpShapeQueryInfo updatedQueryShapeInfo = queryShapeInfo;
    updatedQueryShapeInfo.m_shapeKeyMask = nullptr;
    hknpShapeQueryInfo updatedTargetShapeInfo = targetShapeInfo;

    const hknpMaskedShape* maskedTargetShape = static_cast<const hknpMaskedShape*>(targetShape);
    updatedTargetShapeInfo.m_shapeKeyMask = maskedTargetShape->m_shapeKeyMask;
    targetShape = maskedTargetShape->m_childShape;

    const hknpCollisionQueryDispatcherBase* dispatcher = queryContext->m_dispatcher;
    if (updatedQuery.m_filter)
    {
        const hknpCollisionFilter::FilterInput queryInput(updatedQuery.m_filterData,
                                                         updatedQueryShapeInfo, updatedQuery.m_shape);
        const hknpCollisionFilter::FilterInput targetInput(targetShapeFilterData,
                                                          updatedTargetShapeInfo, targetShape);
        if (!updatedQuery.m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST,
                                                       !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    const hknpShapeType::Enum queryType = updatedQuery.m_shape->getType();
    const hknpCollisionDispatchType::Enum queryDispatchType =
        queryContext->m_dispatcher->m_shapeTypeToDispatchType[queryType];
    const hknpShapeType::Enum targetType = targetShape->getType();
    const hknpCollisionDispatchType::Enum targetDispatchType =
        queryContext->m_dispatcher->m_shapeTypeToDispatchType[targetType];
    dispatcher->m_shapeCastFuncs[queryDispatchType][targetDispatchType](
        queryContext, updatedQuery, updatedQueryShapeInfo, targetShape, targetShapeFilterData,
        updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}
}
}   // namespace ns_unwrapMaskedShapeShapeCastFunc_1_hknpWorld

// @f4 0x1414c9540  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:244
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_unwrapMaskedShapeShapeCastFunc_2_hknpWorld {
#define HK_DISABLE_MATH_CONSTRUCTORS


class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

// src: PDB 1.10.155 (struct hknpCollisionQueryContext: m_dispatcher 0x00, m_shapeTagCodec 0x08, m_queryTriangle 0x10, m_targetTriangle 0x18 and m_externallyAllocatedTriangles 0x20, the size 0x28)
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};


// src: PDB 1.10.155 (struct hknpQueryFilterData: m_materialId 0x00, m_collisionFilterInfo 0x04 and m_userData 0x08, the size 0x10)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155 (struct hknpShapeKeyPath: m_key 0x00 and m_size 0x04, the size 0x8, makeKey and appendSubKey with the PDB's parameter names)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subkey, int sizeInBits) const
    {
        return (((subkey + 1) << (sizeof(hkUint32) * 8 - (m_size + sizeInBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subkey, int sizeInBits)
    {
        m_key = makeKey(subkey, sizeInBits);
        m_size += sizeInBits;
    }

    hkUint32 m_key;
    int m_size;
};

// src: PDB 1.10.155 (class hknpShape: m_flags 0x10, m_numShapeKeyBits 0x12, m_dispatchType 0x13, m_convexRadius 0x14, m_userData 0x18 and m_properties 0x20, the size 0x30; the base object's words and virtual slots 0 to 3 are gaps and getType is at slot 4)
class hkRefCountedProperties;
class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual int getType() const;

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_pad0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_pad28;
};

class hknpMaskedShape : public hknpShape
{
public:
    const hknpShape* m_childShape;
    hkUint8 unknown038[8];
    const hknpShapeKeyMask* m_mask;
};

// src: PDB 1.10.155 (struct hknpShapeQueryInfo: its eleven members at their offsets, the size 0x60; the PDB's type record declares the copy constructor with the parameter source (checked with pdbinfo --type hknpShapeQueryInfo), whose inline definition here is the original's)
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& source)
    {
        m_body = source.m_body;
        m_rootShape = source.m_rootShape;
        m_parentShape = source.m_parentShape;
        m_shapeKeyPath = source.m_shapeKeyPath;
        m_shapeToWorld = source.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = source.m_shapeIsScaled;
        m_shapeScaleMode = source.m_shapeScaleMode;
        m_shapeScale = source.m_shapeScale;
        m_shapeScaleOffset = source.m_shapeScaleOffset;
        m_shapeConvexRadius = source.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

// src: PDB 1.10.155 (class hknpCollisionFilter: the overload this code calls, isCollisionEnabled(type, swapped flag, FilterInput, FilterInput), is the PDB's virtual slot 5 (+0x28); the other virtuals are placeholders (the PDB's slot 4 is filterBodyPairs, not the second overload declared here))
class hknpCollisionFilter
{
public:
    // src: PDB 1.10.155 (struct hknpCollisionFilter::FilterInput: m_filterData 0x00, m_body 0x10, m_rootShape 0x18, m_parentShape 0x20, m_shapeKey 0x28 and m_shape 0x30, the size 0x38)
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual bool isCollisionEnabled(int queryType, bool queryAndTargetSwapped, const FilterInput& a, const FilterInput& b) const;
    virtual bool isCollisionEnabled(int queryType, const FilterInput& a, const FilterInput& b) const;
};

// src: PDB 1.10.155 (struct hknpCollisionQuery: m_filter 0x00, m_filterData 0x08 and m_levelOfDetail 0x18, the size 0x20)
struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

// src: PDB 1.10.155 (struct hknpShapeCastQuery: base hknpCollisionQuery, m_shape 0x20, m_ray 0x30, m_accuracy 0x60, m_startTolerance 0x64, m_hitTolerance 0x68 and m_body 0x70, the size 0x80, the gaps named by their offset)
struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const struct hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PDB 1.10.155 (class hknpCollisionQueryDispatcherBase: m_baseTypeMap[20] at 0x00, the closest-points table at 0x50 and the shape-cast table at 0x418 (11 by 11 function pointers each), the size 0x7e0)
struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
    ShapeCastFunc m_shapeCastFuncs[11][11];
};

// The original name of this function is `anonymous namespace'::unwrapMaskedShapeShapeCastFunc<2>.
// src: PDB 1.10.155 0x1414c9540
void unwrapMaskedShapeShapeCastFunc_2_hknpWorld(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hknpShapeCastQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);

    updatedQueryShapeInfo.m_shapeKeyMask = static_cast<const hknpMaskedShape*>(updatedQuery.m_shape.val())->m_mask;
    updatedQuery.m_shape = static_cast<const hknpMaskedShape*>(updatedQuery.m_shape.val())->m_childShape;
    updatedTargetShapeInfo.m_shapeKeyMask = static_cast<const hknpMaskedShape*>(targetShape)->m_mask;
    targetShape = static_cast<const hknpMaskedShape*>(targetShape)->m_childShape;
    const hknpCollisionQueryDispatcherBase* dispatcher = queryContext->m_dispatcher;

    if (updatedQuery.m_filter)
    {
        hknpCollisionFilter::FilterInput queryInput;
        queryInput.m_filterData = updatedQuery.m_filterData;
        queryInput.m_body = updatedQueryShapeInfo.m_body;
        queryInput.m_rootShape = updatedQueryShapeInfo.m_rootShape;
        queryInput.m_parentShape = updatedQueryShapeInfo.m_parentShape;
        queryInput.m_shapeKey = updatedQueryShapeInfo.m_shapeKeyPath.m_key;
        queryInput.m_shape = updatedQuery.m_shape;
        hknpCollisionFilter::FilterInput targetInput;
        targetInput.m_filterData = targetShapeFilterData;
        targetInput.m_body = updatedTargetShapeInfo.m_body;
        targetInput.m_rootShape = updatedTargetShapeInfo.m_rootShape;
        targetInput.m_parentShape = updatedTargetShapeInfo.m_parentShape;
        targetInput.m_shapeKey = updatedTargetShapeInfo.m_shapeKeyPath.m_key;
        targetInput.m_shape = targetShape;
        if (!updatedQuery.m_filter->isCollisionEnabled(2, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryShapeType = updatedQuery.m_shape->getType();
    int queryType = queryContext->m_dispatcher->m_baseTypeMap[queryShapeType];
    int targetShapeType = targetShape->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    dispatcher->m_shapeCastFuncs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        targetShape, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped,
        collector, startCollector);
}
}   // namespace ns_unwrapMaskedShapeShapeCastFunc_2_hknpWorld
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414c9ad0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:354
namespace ns_unwrapScaledConvexShapeClosestPointsFunc_1_hknpWorld {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };


class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_SHAPE_CAST = 2, QUERY_GET_CLOSEST_POINTS = 4 }; }


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};


struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase;

class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
    DispatchTable<ShapeCastFunc> m_shapeCastDispatchTable;
};

// A convex shape drawn with a non-uniform scale and an offset.
class hknpScaledConvexShapeBase : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_childShape;
    int m_childShapeSize;
    hkVector4f m_scale;
    hkVector4f m_translation;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}

__forceinline void _dispatchShapeCastQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                             hknpCollisionQueryCollector* startCollector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_SHAPE_CAST,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}

template <int SCALED_SIDE>
void unwrapScaledConvexShapeClosestPointsFunc(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PC_PDB_2019 0x1414c9ad0
template <>
void unwrapScaledConvexShapeClosestPointsFunc<1>(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    const hknpScaledConvexShapeBase* scaledShape = static_cast<const hknpScaledConvexShapeBase*>(targetShape);
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo queryShapeInfoWithScale(queryShapeInfo);
    hknpShapeQueryInfo targetShapeInfoWithScale(targetShapeInfo);
    targetShapeInfoWithScale.m_shapeConvexRadius = scaledShape->m_convexRadius;
    if (!scaledShape->m_scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
    {
        targetShapeInfoWithScale.m_shapeIsScaled = 1;
        targetShapeInfoWithScale.m_shapeScale = scaledShape->m_scale;
        targetShapeInfoWithScale.m_shapeScaleOffset = scaledShape->m_translation;
    }
    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, updatedQuery, queryShapeInfoWithScale,
        scaledShape->m_childShape, targetShapeFilterData, targetShapeInfoWithScale, queryToTarget,
        queryAndTargetSwapped, collector);
}
}
}   // namespace ns_unwrapScaledConvexShapeClosestPointsFunc_1_hknpWorld

// @f4 0x1414c9d90  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:354
namespace ns_unwrapScaledConvexShapeClosestPointsFunc_2_hknpWorld {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };


class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_SHAPE_CAST = 2, QUERY_GET_CLOSEST_POINTS = 4 }; }


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};


struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase;

class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
    DispatchTable<ShapeCastFunc> m_shapeCastDispatchTable;
};

// A convex shape drawn with a non-uniform scale and an offset.
class hknpScaledConvexShapeBase : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_childShape;
    int m_childShapeSize;
    hkVector4f m_scale;
    hkVector4f m_translation;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}

__forceinline void _dispatchShapeCastQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                             hknpCollisionQueryCollector* startCollector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_SHAPE_CAST,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}

template <int SCALED_SIDE>
void unwrapScaledConvexShapeClosestPointsFunc(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PC_PDB_2019 0x1414c9d90
template <>
void unwrapScaledConvexShapeClosestPointsFunc<2>(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    const hknpScaledConvexShapeBase* scaledTargetShape = static_cast<const hknpScaledConvexShapeBase*>(targetShape);
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo queryShapeInfoWithScale(queryShapeInfo);
    hknpShapeQueryInfo targetShapeInfoWithScale(targetShapeInfo);
    const hknpScaledConvexShapeBase* scaledQueryShape = static_cast<const hknpScaledConvexShapeBase*>(updatedQuery.m_shape.val());
    queryShapeInfoWithScale.m_shapeConvexRadius = scaledQueryShape->m_convexRadius;
    if (!scaledQueryShape->m_scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
    {
        queryShapeInfoWithScale.m_shapeIsScaled = 1;
        queryShapeInfoWithScale.m_shapeScale = scaledQueryShape->m_scale;
        queryShapeInfoWithScale.m_shapeScaleOffset = scaledQueryShape->m_translation;
    }
    updatedQuery.m_shape = scaledQueryShape->m_childShape;
    targetShapeInfoWithScale.m_shapeConvexRadius = scaledTargetShape->m_convexRadius;
    if (!scaledTargetShape->m_scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
    {
        targetShapeInfoWithScale.m_shapeIsScaled = 1;
        targetShapeInfoWithScale.m_shapeScale = scaledTargetShape->m_scale;
        targetShapeInfoWithScale.m_shapeScaleOffset = scaledTargetShape->m_translation;
    }
    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, updatedQuery, queryShapeInfoWithScale,
        scaledTargetShape->m_childShape, targetShapeFilterData, targetShapeInfoWithScale, queryToTarget,
        queryAndTargetSwapped, collector);
}
}
}   // namespace ns_unwrapScaledConvexShapeClosestPointsFunc_2_hknpWorld

// @f4 0x1414ca370  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:389
namespace ns_unwrapScaledConvexShapeShapeCastFunc_1_hknpWorld {
typedef __m128 hkQuadFloat32;

// Havok's vector constants (one and epsilon).
extern const hkQuadFloat32 g_vectorfConstants_3_m128_f32_0;
extern const hkQuadFloat32 g_vectorfConstants_35_m128_f32_0;


class hkVector4f {
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& arOther) { m_quad = arOther.m_quad; }
    void operator=(const hkVector4f& arOther) { m_quad = arOther.m_quad; }

    // True when the first three components equal those of the other vector within the tolerance.
    bool allEqual3(const hkVector4f& arOther, const hkQuadFloat32& arEpsilon) const {
        const hkQuadFloat32 kDiff = _mm_sub_ps(m_quad, arOther.m_quad);
        const hkQuadFloat32 kAbs = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(kDiff), 1), 1));
        const int iMask = _mm_movemask_ps(_mm_cmple_ps(kAbs, arEpsilon));
        return (iMask & 7) == 7;
    }

    hkQuadFloat32 m_quad;
};


class hknpScaledConvexShapeBase : public hknpShape {
public:
    const hknpShape* m_childShape;
    int m_childShapeSize;
    hkVector4f m_scale;
    hkVector4f m_translation;
};

struct hknpQueryFilterData {
    void operator=(const hknpQueryFilterData& arOther) {
        m_materialId = arOther.m_materialId;
        m_collisionFilterInfo = arOther.m_collisionFilterInfo;
        m_userData = arOther.m_userData;
    }

    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};


struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& arOther) {
        m_body = arOther.m_body;
        m_rootShape = arOther.m_rootShape;
        m_parentShape = arOther.m_parentShape;
        m_shapeKeyPath = arOther.m_shapeKeyPath;
        m_shapeToWorld = arOther.m_shapeToWorld;
        m_shapeKeyMask = NULL;
        m_shapeIsScaled = arOther.m_shapeIsScaled;
        m_shapeScaleMode = arOther.m_shapeScaleMode;
        m_shapeScale = arOther.m_shapeScale;
        m_shapeScaleOffset = arOther.m_shapeScaleOffset;
        m_shapeConvexRadius = arOther.m_shapeConvexRadius;
    }

    hkPadSpu<const void*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const void*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<int> m_shapeIsScaled;
    hkPadSpu<int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const void* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        uint32_t m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual void dummy4();
    virtual bool isCollisionEnabled(int aeQueryType, bool abTargetShapeIsB, const FilterInput& arShapeInputA, const FilterInput& arShapeInputB) const;
};

__declspec(align(16)) struct hknpClosestPointsQuery {
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    uint64_t m_reserved18;
    const hknpShape* m_shape;
    uint64_t m_reserved28;
    uint64_t m_reserved30;
    uint64_t m_reserved38;
    hkQuadFloat32 m_data40;
    hkQuadFloat32 m_data50;
    hkQuadFloat32 m_data60;
    hkQuadFloat32 m_data70;
};

struct hknpCollisionQueryContext;

typedef void (*ClosestPointsFunc)(const hknpCollisionQueryContext& arQueryContext, const hknpClosestPointsQuery& arQuery,
                                  const hknpShapeQueryInfo& arQueryShapeInfo, const hknpShape& arTargetShape,
                                  const hknpQueryFilterData& arTargetShapeFilterData, const hknpShapeQueryInfo& arTargetShapeInfo,
                                  const void* apQueryToTarget, bool abQueryAndTargetSwapped, void* apCollector, void* apUnknown);

struct hknpCollisionQueryDispatcher {
    int m_dispatchTypes[0x106];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;
};

// Closest points against a scaled convex shape: applies the scale to the target info and dispatches to the child shape.
void unwrapScaledConvexShapeShapeCastFunc_1_hknpWorld(const hknpCollisionQueryContext& queryContext, const hknpClosestPointsQuery& query,
                   const hknpShapeQueryInfo& queryShapeInfo, const hknpShape& targetShape,
                   const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
                   const void* queryToTarget, bool queryAndTargetSwapped, void* collector, void* startCollector) {
    const hknpScaledConvexShapeBase& kScaled = static_cast<const hknpScaledConvexShapeBase&>(targetShape);
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo queryShapeInfoWithScale(queryShapeInfo);
    hknpShapeQueryInfo targetShapeInfoWithScale(targetShapeInfo);
    targetShapeInfoWithScale.m_shapeConvexRadius = targetShape.m_convexRadius;
    hkVector4f kOne;
    kOne.m_quad = g_vectorfConstants_3_m128_f32_0;
    if (!kScaled.m_scale.allEqual3(kOne, g_vectorfConstants_35_m128_f32_0)) {
        targetShapeInfoWithScale.m_shapeIsScaled = 1;
        targetShapeInfoWithScale.m_shapeScale = kScaled.m_scale;
        targetShapeInfoWithScale.m_shapeScaleOffset = kScaled.m_translation;
    }
    const hknpShape* pChildShape = kScaled.m_childShape;
    ClosestPointsFunc (*pFuncs)[11] = queryContext.m_dispatcher->m_closestPointsFuncs;
    if (updatedQuery.m_filter) {
        hknpCollisionFilter::FilterInput kShapeInputA;
        const hknpQueryFilterData& rQueryFilterData = updatedQuery.m_filterData;
        kShapeInputA.m_filterData = rQueryFilterData;
        kShapeInputA.m_body = queryShapeInfoWithScale.m_body;
        kShapeInputA.m_rootShape = queryShapeInfoWithScale.m_rootShape;
        kShapeInputA.m_parentShape = queryShapeInfoWithScale.m_parentShape;
        kShapeInputA.m_shapeKey = queryShapeInfoWithScale.m_shapeKeyPath.m_key;
        kShapeInputA.m_shape = updatedQuery.m_shape;
        hknpCollisionFilter::FilterInput kShapeInputB;
        kShapeInputB.m_filterData = targetShapeFilterData;
        kShapeInputB.m_body = targetShapeInfoWithScale.m_body;
        kShapeInputB.m_rootShape = targetShapeInfoWithScale.m_rootShape;
        kShapeInputB.m_parentShape = targetShapeInfoWithScale.m_parentShape;
        kShapeInputB.m_shapeKey = targetShapeInfoWithScale.m_shapeKeyPath.m_key;
        kShapeInputB.m_shape = pChildShape;
        if (!updatedQuery.m_filter->isCollisionEnabled(2, !queryAndTargetSwapped, kShapeInputA, kShapeInputB)) {
            return;
        }
    }
    const int iTypeA = queryContext.m_dispatcher->m_dispatchTypes[updatedQuery.m_shape->getType()];
    pFuncs[iTypeA][queryContext.m_dispatcher->m_dispatchTypes[pChildShape->getType()]](
        queryContext, updatedQuery, queryShapeInfoWithScale, *pChildShape, targetShapeFilterData, targetShapeInfoWithScale, queryToTarget,
        queryAndTargetSwapped, collector, startCollector);
}
}   // namespace ns_unwrapScaledConvexShapeShapeCastFunc_1_hknpWorld

// @f4 0x1414cb8e0
namespace ns_hknpDefaultModifierSet_ctor {
// src: PC_PDB_2019 0x1414cb8e0
class hkReferencedObject { public: virtual void Slot0(); uint32_t m_memSizeAndFlags; hkReferencedObject() { m_memSizeAndFlags = 0xffff0001; } };
class hknpManifoldEventCreator { public: hknpManifoldEventCreator() {} virtual void Slot0(); };
class hknpContactImpulseEventCreator { public: hknpContactImpulseEventCreator() {} virtual void Slot0(); };
class hknpContactImpulseClippedEventCreator { public: hknpContactImpulseClippedEventCreator() {} virtual void Slot0(); };
class hknpConstraintForceEventCreator { public: hknpConstraintForceEventCreator() {} virtual void Slot0(); };
class hknpConstraintForceExceededEventCreator { public: hknpConstraintForceExceededEventCreator() {} virtual void Slot0(); };
class hknpNeighborWeldingModifier { public: hknpNeighborWeldingModifier() {} virtual void Slot0(); };
class hknpMotionWeldingModifier { public: hknpMotionWeldingModifier() {} virtual void Slot0(); };
class hknpTriangleWeldingModifier { public: hknpTriangleWeldingModifier() {} virtual void Slot0(); };
class hknpRestitutionModifier { public: hknpRestitutionModifier() {} virtual void Slot0(); };
class hknpSoftContactModifier { public: hknpSoftContactModifier() {} virtual void Slot0(); };
class hknpTriggerModifier { public: hknpTriggerModifier() {} virtual void Slot0(); };
class hknpSurfaceVelocityModifier { public: hknpSurfaceVelocityModifier(); virtual void Slot0(); };
class hknpMassChangerModifier { public: hknpMassChangerModifier() {} virtual void Slot0(); };
class hknpShapeKeyArrayCacheCdDetector { public: hknpShapeKeyArrayCacheCdDetector() { m_a = 0; } virtual void Slot0(); uint32_t m_a; };
class hknpSetShapeKeyACdDetector { public: hknpSetShapeKeyACdDetector() { m_a = 0; } virtual void Slot0(); uint32_t m_a; };
class hknpConvexConvexCollisionDetector { public: hknpConvexConvexCollisionDetector() { m_a = 0; } virtual void Slot0(); uint32_t m_a; };
class hknpConvexCompositeCollisionDetector { public: hknpConvexCompositeCollisionDetector() { m_a = 1; } virtual void Slot0(); uint32_t m_a; };
class hknpCompositeCompositeCollisionDetector { public: hknpCompositeCompositeCollisionDetector() { m_a = 1; } virtual void Slot0(); uint32_t m_a; };
class hknpSignedDistanceFieldCollisionDetector { public: hknpSignedDistanceFieldCollisionDetector() { m_a = 1; } virtual void Slot0(); uint32_t m_a; };
class hknpTriggerCollisionDetector { public: hknpTriggerCollisionDetector() { m_a = 0; } virtual void Slot0(); uint32_t m_a; };
class hknpDefaultModifierSet : public hkReferencedObject {
public:
    hknpDefaultModifierSet();
    hknpManifoldEventCreator m_ManifoldEventCreator;
    hknpContactImpulseEventCreator m_ContactImpulseEventCreator;
    hknpContactImpulseClippedEventCreator m_ContactImpulseClippedEventCreator;
    hknpConstraintForceEventCreator m_ConstraintForceEventCreator;
    hknpConstraintForceExceededEventCreator m_ConstraintForceExceededEventCreator;
    hknpNeighborWeldingModifier m_NeighborWeldingModifier;
    hknpMotionWeldingModifier m_MotionWeldingModifier;
    hknpTriangleWeldingModifier m_TriangleWeldingModifier;
    hknpRestitutionModifier m_RestitutionModifier;
    hknpSoftContactModifier m_SoftContactModifier;
    hknpTriggerModifier m_TriggerModifier;
    hknpSurfaceVelocityModifier m_SurfaceVelocityModifier;
    hknpMassChangerModifier m_MassChangerModifier;
    hknpShapeKeyArrayCacheCdDetector m_ShapeKeyArrayCacheCdDetector;
    hknpSetShapeKeyACdDetector m_SetShapeKeyACdDetector;
    hknpConvexConvexCollisionDetector m_ConvexConvexCollisionDetector;
    hknpConvexCompositeCollisionDetector m_ConvexCompositeCollisionDetector;
    hknpCompositeCompositeCollisionDetector m_CompositeCompositeCollisionDetector;
    hknpSignedDistanceFieldCollisionDetector m_SignedDistanceFieldCollisionDetector;
    hknpTriggerCollisionDetector m_TriggerCollisionDetector;
};

hknpDefaultModifierSet::hknpDefaultModifierSet() {}
}   // namespace ns_hknpDefaultModifierSet_ctor

// @f4 0x1414cbbe0
namespace ns_hknpSimulationContext_ctor {
// Per-thread simulation state (0x3e0 bytes); constructed out of line.
struct hknpSimulationThreadContext
{
    hknpSimulationThreadContext();
    char m_data[0x3e0];
};


// Array with 32-byte aligned inline storage for N elements.
template <class T, int N>
struct hkInplaceArrayAligned32 : hkArray<T>
{
    __declspec(align(32)) unsigned char m_storage[N * sizeof(T)];

    hkInplaceArrayAligned32()
    {
        this->m_data = reinterpret_cast<T*>(m_storage);
        this->m_size = 0;
        this->m_capacityAndFlags = N | 0x80000000;
    }
};

struct hknpTaskSlot
{
    void* m_task;
};

// src: PC_PDB_2019 0x1414cbbe0
struct hknpSimulationContext
{
    hkTaskGraph* m_vtableOrHeader;                                  // +0x00
    void* m_header08;                                        // +0x08
    hknpSimulationThreadContext m_threadContexts[12];        // +0x10
    hkArray<void*> m_pendingCommands;                        // +0x2e90
    char m_gap2ea0[0x20];                                    // +0x2ea0
    hkInplaceArrayAligned32<hknpTaskSlot, 24> m_tasks;                // +0x2ec0

    hknpSimulationContext();
};

hknpSimulationContext::hknpSimulationContext()
{
}
}   // namespace ns_hknpSimulationContext_ctor

// @f4 0x1414cbde0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkBlockStreamBase_Block_hkContainerHeapAllocator_dtor {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkBlockStreamBase_Block_hkContainerHeapAllocator_dtor();
};

void BufferStub::hkArray_hkBlockStreamBase_Block_hkContainerHeapAllocator_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkBlockStreamBase_Block_hkContainerHeapAllocator_dtor

// @f4 0x1414cbe40  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkTaskGraph_Dependency_hkContainerHeapAllocator_dtor {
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
void hkArray_hkTaskGraph_Dependency_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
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
}   // namespace ns_hkArray_hkTaskGraph_Dependency_hkContainerHeapAllocator_dtor

// @f4 0x1414cbea0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkTaskGraph_TaskInfo_hkContainerHeapAllocator_dtor {
// hkArray_hkTaskGraph_TaskInfo_hkContainerHeapAllocator_dtor: empties an array of 16-byte entries that each hold a reference-counted object pointer, releasing each
// reference from the last entry to the first, and gives the buffer back to the container allocator unless the array
// does not own it.
// Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkRefPtr, hkReferencedObject, hkMemoryAllocator),
// whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.
// The container allocator is a placeholder global.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl



// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void hkArray_hkTaskGraph_TaskInfo_hkContainerHeapAllocator_dtor();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
void hkArray<T>::hkArray_hkTaskGraph_TaskInfo_hkContainerHeapAllocator_dtor()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        int numBytes = getCapacity() * sizeof(T);
        ContainerAllocator().bufFree(m_data, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArray<Entry>::hkArray_hkTaskGraph_TaskInfo_hkContainerHeapAllocator_dtor();
}   // namespace ns_hkArray_hkTaskGraph_TaskInfo_hkContainerHeapAllocator_dtor

// @f4 0x1414cbf70  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkMassElement_hkContainerHeapAllocator_dtor {

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x90);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace ns_hkArray_hkMassElement_hkContainerHeapAllocator_dtor

// @f4 0x1414cbfd0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpBodyId_hkContainerTempAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerTempAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hknpBodyId_hkContainerTempAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerTempAllocator_s_alloc[4](&hkContainerTempAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hknpBodyId_hkContainerTempAllocator_dtor

// @f4 0x1414cc030  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpBodyIdPair_hkContainerHeapAllocator_dtor {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hknpBodyIdPair_hkContainerHeapAllocator_dtor();
};

void BufferStub::hkArray_hknpBodyIdPair_hkContainerHeapAllocator_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hknpBodyIdPair_hkContainerHeapAllocator_dtor

// @f4 0x1414cc090  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkBlockStreamBase_LinkedRange_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hkBlockStreamBase_LinkedRange_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hkBlockStreamBase_LinkedRange_hkContainerHeapAllocator_dtor

// @f4 0x1414cc0f0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpSolverSumVelocity_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hknpSolverSumVelocity_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hknpSolverSumVelocity_hkContainerHeapAllocator_dtor

// @f4 0x1414cc150  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpSolverVelocity_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hknpSolverVelocity_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hknpSolverVelocity_hkContainerHeapAllocator_dtor

// @f4 0x1414cc230  Havok/common/base/container/blockstream/hkblockstream.inl:33
namespace ns_hkBlockStream_char_dtor {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
struct Host { uint64_t unk00[4]; hkArray8 m_arr; };
void hkBlockStream_char_dtor(Host* self) {
    self->m_arr.m_size = 0;
    if (self->m_arr.m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_arr.m_data, (self->m_arr.m_capacityAndFlags & 0x3fffffff) * 8);
    }
    self->m_arr.m_data = 0;
    self->m_arr.m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkBlockStream_char_dtor

// @f4 0x1414cc2a0  Havok/common/base/container/blockstream/hkblockstream.inl:33
namespace ns_hkBlockStream_hknpBodyIdPair_dtor {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
struct Host { uint64_t unk00[4]; hkArray8 m_arr; };
void hkBlockStream_hknpBodyIdPair_dtor(Host* self) {
    self->m_arr.m_size = 0;
    if (self->m_arr.m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_arr.m_data, (self->m_arr.m_capacityAndFlags & 0x3fffffff) * 8);
    }
    self->m_arr.m_data = 0;
    self->m_arr.m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkBlockStream_hknpBodyIdPair_dtor

// @f4 0x1414cc310  Havok/common/base/container/blockstream/hkblockstream.inl:33
namespace ns_hkBlockStream_hknpCollisionCache_dtor {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
struct Host { uint64_t unk00[4]; hkArray8 m_arr; };
void hkBlockStream_hknpCollisionCache_dtor(Host* self) {
    self->m_arr.m_size = 0;
    if (self->m_arr.m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_arr.m_data, (self->m_arr.m_capacityAndFlags & 0x3fffffff) * 8);
    }
    self->m_arr.m_data = 0;
    self->m_arr.m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkBlockStream_hknpCollisionCache_dtor

// @f4 0x1414cc380  Havok/common/base/container/blockstream/hkblockstream.inl:33
namespace ns_hkBlockStream_hkCommand_dtor {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
struct Host { uint64_t unk00[4]; hkArray8 m_arr; };
void hkBlockStream_hkCommand_dtor(Host* self) {
    self->m_arr.m_size = 0;
    if (self->m_arr.m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_arr.m_data, (self->m_arr.m_capacityAndFlags & 0x3fffffff) * 8);
    }
    self->m_arr.m_data = 0;
    self->m_arr.m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkBlockStream_hkCommand_dtor

// @f4 0x1414cc3f0  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_hkMassElement_2_hkContainerHeapAllocator_dtor {

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x90);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace ns_hkInplaceArray_hkMassElement_2_hkContainerHeapAllocator_dtor

// @f4 0x1414cc450  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_hknpBodyId_512_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkInplaceArray_hknpBodyId_512_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkInplaceArray_hknpBodyId_512_hkContainerHeapAllocator_dtor

// @f4 0x1414cc4b0  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_hknpBodyId_128_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkInplaceArray_hknpBodyId_128_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkInplaceArray_hknpBodyId_128_hkContainerHeapAllocator_dtor

// @f4 0x1414cc510  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_hknpBodyIdPair_128_hkContainerHeapAllocator_dtor {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkInplaceArray_hknpBodyIdPair_128_hkContainerHeapAllocator_dtor();
};

void BufferStub::hkInplaceArray_hknpBodyIdPair_128_hkContainerHeapAllocator_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkInplaceArray_hknpBodyIdPair_128_hkContainerHeapAllocator_dtor

// @f4 0x1414cc570  Havok/common/base/container/array/hkarray.h:433
namespace ns_hkInplaceArrayAligned16_dtor_hkBlockStreamBase {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkInplaceArrayAligned16_dtor();
};

void BufferStub::hkInplaceArrayAligned16_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkInplaceArrayAligned16_dtor_hkBlockStreamBase

// @f4 0x1414cc5d0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkBlockStreamAllocator_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkBlockStreamAllocator_dtor

// @f4 0x1414cc630  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkReferencedObject_dtor_hknpWorld {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkReferencedObject_dtor_hknpWorld

// @f4 0x1414cc690  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkSecondaryCommandDispatcher_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkSecondaryCommandDispatcher_dtor

// @f4 0x1414cc6f0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkTask_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkTask_dtor

// @f4 0x1414cc750  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpBodyQualityLibrary_dtor {
union ReferenceState
{
    long combined;
    volatile long atomic;
    struct
    {
        uint32_t count : 16;
        uint32_t allocationSize : 16;
    } fields;
    struct
    {
        uint16_t count;
        uint16_t allocationSize;
    } parts;
};

struct hknpBodyQualityLibrary
{
    virtual void Destroy();
    virtual void GetClassType();
    virtual void CalculateContentStatistics();
    virtual void DeleteThis();

    ReferenceState state;

    void RemoveReference()
    {
        long previous;
        uint32_t next;
        do
        {
            previous = state.atomic;
            ReferenceState updated;
            updated.combined = previous;
            --updated.fields.count;
            next = updated.combined;
        }
        while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);

        if (static_cast<uint16_t>(next) == 0)
            DeleteThis();
    }
};

struct Reference
{
    hknpBodyQualityLibrary* object;

    void hkRefPtr_hknpBodyQualityLibrary_dtor();
};

void Reference::hkRefPtr_hknpBodyQualityLibrary_dtor()
{
    hknpBodyQualityLibrary* current = object;
    if (current && current->state.parts.allocationSize)
        current->RemoveReference();
    object = 0;
}
}   // namespace ns_hkRefPtr_hknpBodyQualityLibrary_dtor

// @f4 0x1414cc7b0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpEventDispatcher_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpEventDispatcher_dtor

// @f4 0x1414cc810  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpInternalCommandProcessor_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpInternalCommandProcessor_dtor

// @f4 0x1414cc870  Havok/common/base/types/hkrefptr.inl:61
struct RefObject {
    virtual void unk00() {}
    virtual void unk08() {}
    virtual void unk10() {}
    virtual void release() {}
    union {
        volatile long refCount;
        struct {
            uint16_t count;
            uint16_t flags;
        };
    };
};

struct PointerHolder {
    RefObject* object;
};

void hkRefPtr_hknpMaterialLibrary_dtor(PointerHolder* holder)
{
    RefObject* object;
    memcpy(&object, holder, sizeof(object));
    if (object == nullptr || object->flags == 0) {
        holder->object = nullptr;
        return;
    }

    long oldCount;
    long newCount;
    do {
        oldCount = object->refCount;
        newCount = (oldCount & 0xFFFF0000L) | ((oldCount - 1) & 0xFFFFL);
    } while (_InterlockedCompareExchange(&object->refCount, newCount, oldCount) != oldCount);

    if ((newCount & 0xFFFFL) == 0)
        object->release();
    holder->object = nullptr;
}

// @f4 0x1414cc8d0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpMotionPropertiesLibrary_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpMotionPropertiesLibrary_dtor

// @f4 0x1414cc930  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpShapeTagCodec_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpShapeTagCodec_dtor

// @f4 0x1414ccab0
namespace ns_hknpGrid_hkBlockStreamBase_LinkedRange_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hknpGrid_hkBlockStreamBase_LinkedRange_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hknpGrid_hkBlockStreamBase_LinkedRange_dtor

// @f4 0x1414ccce0  Havok/common/base/container/blockstream/hkBlockStreamBaseStream.inl:17
namespace ns_hkBlockStreamBase_Stream_dtor {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
struct Stream { uint64_t unk00[4]; hkArray8 m_arr; };
void hkBlockStreamBase_Stream_dtor(Stream* self) {
    self->m_arr.m_size = 0;
    if (self->m_arr.m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_arr.m_data, (self->m_arr.m_capacityAndFlags & 0x3fffffff) * 8);
    }
    self->m_arr.m_data = 0;
    self->m_arr.m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkBlockStreamBase_Stream_dtor

// @f4 0x1414ccd50
namespace ns_hkTaskGraph_TaskInfo_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkTaskGraph_TaskInfo_dtor

// @f4 0x1414ccf20
namespace ns_hknpCollisionCacheStream_dtor {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
struct hknpCollisionCacheStream { uint64_t unk00[4]; hkArray8 m_arr; };
void hknpCollisionCacheStream_dtor(hknpCollisionCacheStream* self) {
    self->m_arr.m_size = 0;
    if (self->m_arr.m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_arr.m_data, (self->m_arr.m_capacityAndFlags & 0x3fffffff) * 8);
    }
    self->m_arr.m_data = 0;
    self->m_arr.m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hknpCollisionCacheStream_dtor

// @f4 0x1414ccfa0
namespace ns_hknpCommandGrid_dtor {
struct hknpCommandGrid {
    void* m_entries_m_data;
    int32_t m_entries_m_size;
    int32_t m_entries_m_capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hknpCommandGrid_dtor(hknpCommandGrid* array) {
    const int32_t capacityAndFlags = array->m_entries_m_capacityAndFlags;
    array->m_entries_m_size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->m_entries_m_data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->m_entries_m_data = nullptr;
    array->m_entries_m_capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hknpCommandGrid_dtor

// @f4 0x1414cd020  Havok/physics/physics/dynamics/constraint/hknpConstraint.inl:21
namespace ns_hknpConstraint_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)


class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }
    static void deallocateChunk(void* p, int numBytes)
    {
        getInstance().heap().blockFree(p, numBytes);
    }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};



class hknpConstraint
{
public:
    ~hknpConstraint() throw();

    uint32_t m_bodyIdA;                 // 0x00
    uint32_t m_bodyIdB;                 // 0x04
    hkpConstraintData* m_data;          // 0x08
    char pad10[0x16];
    unsigned short m_runtimeSize;       // 0x26
    void* m_runtime;                    // 0x28
    uint64_t m_userData;                // 0x30
};

// src: PC_PDB_2019 0x1414cd020
hknpConstraint::~hknpConstraint() throw()
{
    if ((uintptr_t)m_runtime > 1)
        hkMemoryRouter::deallocateChunk(m_runtime, m_runtimeSize);
    if (m_data)
        m_data->removeReference();
    m_data = 0;
}
}   // namespace ns_hknpConstraint_dtor

// @f4 0x1414cd2b0
namespace ns_hknpSimulationContext_dtor {
struct MemoryPool;

// Virtual table of the allocator the arrays below return their blocks to; slot 4 frees a block of the given size.
struct MemoryPoolVtbl {
    void* slots0[4];
    void (*Free)(MemoryPool* self, void* block, uint32_t bytes);   // 20
};

struct MemoryPool {
    MemoryPoolVtbl* vtbl;
};

extern MemoryPool hkContainerHeapAllocator_s_alloc;

// Array whose block comes from the pool; a negative capacity marks a block it does not own,
// and the top two bits of the capacity are flags.
template <class T>
struct PoolArray {
    T* data;
    uint32_t size;
    int32_t capacity;

    void Release()
    {
        int32_t held = capacity;
        size = 0;
        if (held >= 0)
            hkContainerHeapAllocator_s_alloc.vtbl->Free(&hkContainerHeapAllocator_s_alloc, data, (held & 0x3fffffff) * sizeof(T));
        data = 0;
        capacity = 0x80000000;
    }
};

struct Record {
    uint64_t parts[4];
};

// One of the twelve 0x3e0-byte slots; only its trailing list owns memory.
struct hknpSimulationThreadContext {
    char pad000[0x2c0];
    PoolArray<void*> items;
    char pad2d0[0x110];
};

struct hknpSimulationContext {
    char pad00[0x10];
    hknpSimulationThreadContext slots[12];
    PoolArray<Record> records;
    char pad2ea0[0x20];
    PoolArray<void*> pointers;

    void hknpSimulationContext_dtor();
};

// Frees every pool array the object owns, in reverse member order.
// src: reasoned name (FUN_ placeholder until the owning class is known)
void hknpSimulationContext::hknpSimulationContext_dtor()
{
    pointers.Release();
    records.Release();
    hknpSimulationThreadContext* slot = &slots[12];
    for (int i = 11; i >= 0; --i) {
        --slot;
        slot->items.Release();
    }
}
}   // namespace ns_hknpSimulationContext_dtor

// @f4 0x1414cd3b0
namespace ns_hknpSimulationThreadContext_dtor {
// src: PC_PDB_2019 0x1414cd3b0

class hkMemoryAllocator {
public:
    virtual void V00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator {
    // The heap allocator behind Havok containers.  src: RTTI (struct key)
    struct Allocator : public hkMemoryAllocator {
        static hkMemoryAllocator& get();
    };
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::Allocator::get()
{
    return hkContainerHeapAllocator_s_alloc;
}



class hknpSimulationThreadContext {
public:
    ~hknpSimulationThreadContext();

    uint8_t unk000[0x2c0];
    hkArray<void*> m_array;
};

// Releases the context's array.
hknpSimulationThreadContext::~hknpSimulationThreadContext()
{
}
}   // namespace ns_hknpSimulationThreadContext_dtor

// @f4 0x1414cd4d0
namespace ns_hknpWorldSignals_dtor {
struct hknpWorldSignals;

struct BodyRemovedSignal
{
	char data[0x8];
};

struct MotionBufferChangedSignal
{
	char data[0x8];
};

struct MotionCreatedSignal
{
	char data[0x8];
};

struct MotionDestroyedSignal
{
	char data[0x8];
};

struct StaticBodyMovedSignal
{
	char data[0x8];
};

struct BodySwitchStaticDynamicSignal
{
	char data[0x8];
};

struct BodyAttachToCompoundSignal
{
	char data[0x8];
};

struct BodyDetachToCompoundSignal
{
	char data[0x8];
};

struct BodyShapeSetSignal
{
	char data[0x8];
};

struct BodyChangedSignal
{
	char data[0x8];
};

struct ConstraintBufferFullSignal
{
	char data[0x8];
};

struct ConstraintBufferChangedSignal
{
	char data[0x8];
};

struct ConstraintCreatedSignal
{
	char data[0x8];
};

struct ConstraintDestroyedSignal
{
	char data[0x8];
};

struct ConstraintEnabledSignal
{
	char data[0x8];
};

struct ConstraintDisabledSignal
{
	char data[0x8];
};

struct ImmediateConstraintAddedSignal
{
	char data[0x8];
};

struct PreCollideSignal
{
	char data[0x8];
};

struct PostCollideSignal
{
	char data[0x8];
};

struct PreSolveSignal
{
	char data[0x8];
};

struct PostSolveSignal
{
	char data[0x8];
};

struct hknpWorldSignals
{
	char pad00[0x8];
	Member8_Object k8;
	Member10_Object k10;
	Member18_Object k18;
	Member20_Object k20;
	Member28_Object k28;
	BodyRemovedSignal m_bodyRemoved;
	Member38_Object k38;
	Member40_Object k40;
	MotionBufferChangedSignal m_motionBufferChanged;
	MotionCreatedSignal m_motionCreated;
	MotionDestroyedSignal m_motionDestroyed;
	StaticBodyMovedSignal m_staticBodyMoved;
	BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
	BodyAttachToCompoundSignal m_bodyAttached;
	BodyDetachToCompoundSignal m_bodyDetached;
	BodyShapeSetSignal m_bodyShapeChanged;
	BodyChangedSignal m_bodyChanged;
	ConstraintBufferFullSignal m_constraintBufferFull;
	ConstraintBufferChangedSignal m_constraintBufferChanged;
	ConstraintCreatedSignal m_constraintCreated;
	ConstraintDestroyedSignal m_constraintDestroyed;
	ConstraintEnabledSignal m_constraintEnabled;
	ConstraintDisabledSignal m_constraintDisabled;
	ImmediateConstraintAddedSignal m_immediateConstraintAdded;
	PreCollideSignal m_preCollide;
	PostCollideSignal m_postCollide;
	PreSolveSignal m_preSolve;
	PostSolveSignal m_postSolve;
};

void hkSignal_destroy(void*);

void hknpWorldSignals_dtor(hknpWorldSignals* apThis)
{
	hkSignal_destroy(&apThis->m_postSolve);
	hkSignal_destroy(&apThis->m_preSolve);
	hkSignal_destroy(&apThis->m_postCollide);
	hkSignal_destroy(&apThis->m_preCollide);
	hkSignal_destroy(&apThis->m_immediateConstraintAdded);
	hkSignal_destroy(&apThis->m_constraintDisabled);
	hkSignal_destroy(&apThis->m_constraintEnabled);
	hkSignal_destroy(&apThis->m_constraintDestroyed);
	hkSignal_destroy(&apThis->m_constraintCreated);
	hkSignal_destroy(&apThis->m_constraintBufferChanged);
	hkSignal_destroy(&apThis->m_constraintBufferFull);
	hkSignal_destroy(&apThis->m_bodyChanged);
	hkSignal_destroy(&apThis->m_bodyShapeChanged);
	hkSignal_destroy(&apThis->m_bodyDetached);
	hkSignal_destroy(&apThis->m_bodyAttached);
	hkSignal_destroy(&apThis->m_bodySwitchStaticDynamic);
	hkSignal_destroy(&apThis->m_staticBodyMoved);
	hkSignal_destroy(&apThis->m_motionDestroyed);
	hkSignal_destroy(&apThis->m_motionCreated);
	hkSignal_destroy(&apThis->m_motionBufferChanged);
	hkSignal_destroy(&apThis->k40);
	hkSignal_destroy(&apThis->k38);
	hkSignal_destroy(&apThis->m_bodyRemoved);
	hkSignal_destroy(&apThis->k28);
	hkSignal_destroy(&apThis->k20);
	hkSignal_destroy(&apThis->k18);
	hkSignal_destroy(&apThis->k10);
	hkSignal_destroy(&apThis->k8);
	hkSignal_destroy(apThis);
}
}   // namespace ns_hknpWorldSignals_dtor

// @f4 0x1414cd610  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_hknpWorldEx {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_hknpWorldEx()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_hknpWorldEx

// @f4 0x1414cd640  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal1_MemberSlot_operator_new_hknpBodyQualityId {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal1_MemberSlot_operator_new_hknpBodyQualityId()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal1_MemberSlot_operator_new_hknpBodyQualityId

// @f4 0x1414cd670  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal1_MemberSlot_operator_new_hknpMaterialId {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal1_MemberSlot_operator_new_hknpMaterialId()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal1_MemberSlot_operator_new_hknpMaterialId

// @f4 0x1414cd6a0  Havok/common/visualize/container/commandstream/debugcommands/hkDebugCommands.h:70
namespace ns_hkDebugCommandProcessor_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkDebugCommandProcessor_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkDebugCommandProcessor_operator_new

// @f4 0x1414cd6d0  Havok/common/base/container/commandstream/hkCommandStream.h:110
namespace ns_hkPrimaryCommandDispatcher_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkPrimaryCommandDispatcher_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x38);
}
}   // namespace ns_hkPrimaryCommandDispatcher_operator_new

// @f4 0x1414cd700  Havok/common/base/thread/task/hkTask.h:29
namespace ns_hkTask_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkTask_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkTask_operator_new

// @f4 0x1414cd730  Havok/physics/physics/extensions/actions/hknpActionManager.h:33
namespace ns_hknpActionManager_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpActionManager_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpActionManager_operator_new

// @f4 0x1414cd760  Havok/physics/physics/dynamics/world/commands/hknpCommands.h:114
namespace ns_hknpApiCommandProcessor_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpApiCommandProcessor_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpApiCommandProcessor_operator_new

// @f4 0x1414cd790  Havok/physics/physics/dynamics/body/hknpBodyQualityLibrary.h:36
namespace ns_hknpBodyQualityLibrary_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpBodyQualityLibrary_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpBodyQualityLibrary_operator_new

// @f4 0x1414cd7c0  Havok/physics/physics/dynamics/world/cachemanager/hknpCollisionCacheManager.h:31
namespace ns_hknpCollisionCacheManager_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hknpCollisionCacheManager_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0xc40);
}
}   // namespace ns_hknpCollisionCacheManager_operator_new

// @f4 0x1414cd7f0  Havok/physics/physics/collide/dispatcher/hknpCollisionDispatcher.h:31
namespace ns_hknpCollisionDispatcher_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hknpCollisionDispatcher_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0xd0);
}
}   // namespace ns_hknpCollisionDispatcher_operator_new

// @f4 0x1414cd820  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.h:154
namespace ns_hknpCollisionQueryDispatcher_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hknpCollisionQueryDispatcher_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x7e0);
}
}   // namespace ns_hknpCollisionQueryDispatcher_operator_new

// @f4 0x1414cd850  Havok/physics/physics/dynamics/solver/hknpConstraintSolver.h:210
namespace ns_hknpConstraintSolver_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpConstraintSolver_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpConstraintSolver_operator_new

// @f4 0x1414cd880  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.h:95
namespace ns_hknpDeactivationManager_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hknpDeactivationManager_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0xc8);
}
}   // namespace ns_hknpDeactivationManager_operator_new

// @f4 0x1414cd8b0  Havok/physics/physics/collide/broadphase/hknpBroadPhaseConfig.h:95
namespace ns_hknpDefaultBroadPhaseConfig_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpDefaultBroadPhaseConfig_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpDefaultBroadPhaseConfig_operator_new

// @f4 0x1414cd8e0  Havok/physics/physics/dynamics/modifier/defaultmodifierset/hknpDefaultModifierSet.h:35
namespace ns_hknpDefaultModifierSet_operator_new {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkMemoryAllocator {
    virtual void Unknown00();
    virtual void Handle(uint32_t value);
};

struct hknpDefaultModifierSet_operator_new_ThreadData {
    uint8_t base[0x58];
    hkMemoryAllocator* handler;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Forwards the value to the current thread's handler.
void hknpDefaultModifierSet_operator_new(uint64_t nbytes)
{
    hknpDefaultModifierSet_operator_new_ThreadData* data = (hknpDefaultModifierSet_operator_new_ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    data->handler->Handle((uint32_t)nbytes);
}
}   // namespace ns_hknpDefaultModifierSet_operator_new

// @f4 0x1414cd910  Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter.h:225
namespace ns_hknpDynamicSpaceSplitter_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hknpDynamicSpaceSplitter_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x170);
}
}   // namespace ns_hknpDynamicSpaceSplitter_operator_new

// @f4 0x1414cd940  Havok/physics/physics/dynamics/world/events/hknpEventDispatcher.h:82
namespace ns_hknpEventDispatcher_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpEventDispatcher_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpEventDispatcher_operator_new

// @f4 0x1414cd970  Havok/physics/physics/dynamics/world/events/dispatchers/hknpEventMergeAndDispatcher.h:23
namespace ns_hknpEventMergeAndDispatcher_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpEventMergeAndDispatcher_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpEventMergeAndDispatcher_operator_new

// @f4 0x1414cd9a0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase.h:34
namespace ns_hknpHybridBroadPhase_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hknpHybridBroadPhase_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0xa0);
}
}   // namespace ns_hknpHybridBroadPhase_operator_new

// @f4 0x1414cd9d0  Havok/physics/physics/dynamics/world/commands/hknpInternalCommands.h:154
namespace ns_hknpInternalCommandProcessor_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpInternalCommandProcessor_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpInternalCommandProcessor_operator_new

// @f4 0x1414cda00  Havok/physics/physics/dynamics/material/hknpMaterialLibrary.h:35
namespace ns_hknpMaterialLibrary_operator_new_hknpWorld {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpMaterialLibrary_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpMaterialLibrary_operator_new_hknpWorld

// @f4 0x1414cda30  Havok/physics/physics/dynamics/world/modifiermanager/hknpModifierManager.h:33
namespace ns_hknpModifierManager_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hknpModifierManager_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x618);
}
}   // namespace ns_hknpModifierManager_operator_new

// @f4 0x1414cda60  Havok/physics/physics/dynamics/motion/hknpMotionPropertiesLibrary.h:34
namespace ns_hknpMotionPropertiesLibrary_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpMotionPropertiesLibrary_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpMotionPropertiesLibrary_operator_new

// @f4 0x1414cda90  Havok/physics/physics/dynamics/simulation/multithreaded/hknpMultithreadedSimulation.h:32
namespace ns_hknpMultithreadedSimulation_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hknpMultithreadedSimulation_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x1a0);
}
}   // namespace ns_hknpMultithreadedSimulation_operator_new

// @f4 0x1414cdac0  Havok/physics/physics/collide/shape/tagcodec/null/hknpNullShapeTagCodec.h:22
namespace ns_hknpNullShapeTagCodec_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpNullShapeTagCodec_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpNullShapeTagCodec_operator_new

// @f4 0x1414cdaf0  Havok/physics/physics/dynamics/simulation/hknpSimulationContext.h:41
namespace ns_hknpSimulationContext_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hknpSimulationContext_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x2fb0);
}
}   // namespace ns_hknpSimulationContext_operator_new

// @f4 0x1414cdb20  Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter.h:171
namespace ns_hknpSingleCellSpaceSplitter_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hknpSingleCellSpaceSplitter_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x28);
}
}   // namespace ns_hknpSingleCellSpaceSplitter_operator_new

// @f4 0x1414cdb50  Havok/physics/physics/dynamics/simulation/singlethreaded/hknpSingleThreadedSimulation.h:20
namespace ns_hknpSingleThreadedSimulation_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hknpSingleThreadedSimulation_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(8);
}
}   // namespace ns_hknpSingleThreadedSimulation_operator_new

// @f4 0x1414cdb80  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_hknpWorldEx {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_hknpWorldEx(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_hknpWorldEx

// @f4 0x1414cdbc0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal1_MemberSlot_operator_delete_hknpBodyQualityId {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal1_MemberSlot_operator_delete_hknpBodyQualityId(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal1_MemberSlot_operator_delete_hknpBodyQualityId

// @f4 0x1414cdc00  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal1_MemberSlot_operator_delete_hknpMaterialId {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkMemoryAllocator
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Free(void* memory, size_t size);
};

struct ThreadData
{
    uint8_t unk00[0x58];
    hkMemoryAllocator* allocator;
};

extern unsigned long hkMemoryRouter_s_memoryRouter; // thread-local storage slot of the thread data

// Returns a 0x20-byte block to the current thread's allocator.
void hkSignal1_MemberSlot_operator_delete_hknpMaterialId(void* p)
{
    if (p)
    {
        ThreadData* thread = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        thread->allocator->Free(p, 0x20);
    }
}
}   // namespace ns_hkSignal1_MemberSlot_operator_delete_hknpMaterialId

// @f4 0x1414cdc40  Havok/common/base/types/hkSignalSlots.hxx:19
namespace ns_hkSignal1_Slot_operator_delete_hknpBodyQualityId {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal1_Slot_operator_delete_hknpBodyQualityId(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSignal1_Slot_operator_delete_hknpBodyQualityId

// @f4 0x1414cdc80  Havok/common/base/types/hkSignalSlots.hxx:19
namespace ns_hkSignal1_Slot_operator_delete_hknpMaterialId {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal1_Slot_operator_delete_hknpMaterialId(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSignal1_Slot_operator_delete_hknpMaterialId

// @f4 0x1414cdcc0  Havok/common/base/thread/task/hkTaskGraph.h:29
namespace ns_hkTaskGraph_TaskInfo_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkTaskGraph_TaskInfo_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hkTaskGraph_TaskInfo_operator_delete

// @f4 0x1414cdd00  Havok/common/visualize/container/commandstream/debugcommands/hkDebugCommands.h:70
namespace ns_hkDebugCommandProcessor_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkDebugCommandProcessor_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkDebugCommandProcessor_operator_delete

// @f4 0x1414cdd50  Havok/common/base/container/commandstream/hkCommandStream.h:110
namespace ns_hkPrimaryCommandDispatcher_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkPrimaryCommandDispatcher_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x38);
    }
}
}   // namespace ns_hkPrimaryCommandDispatcher_operator_delete

// @f4 0x1414cdd90  Havok/common/base/container/commandstream/hkCommandStream.h:70
namespace ns_hkSecondaryCommandDispatcher_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkSecondaryCommandDispatcher_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkSecondaryCommandDispatcher_operator_delete

// @f4 0x1414cdde0  Havok/common/base/thread/task/hkTask.h:29
namespace ns_hkTask_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkTask_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkTask_operator_delete

// @f4 0x1414cde30  Havok/physics/physics/dynamics/world/commands/hknpCommands.h:114
namespace ns_hknpApiCommandProcessor_operator_delete {
// hknpApiCommandProcessor_operator_delete: frees a Havok referenced object to the thread's Havok heap, using its stored
// allocation size unless that is the 0xffff marker (then a_size).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void BlockFree(void* a_block, int a_bytes);
};

struct HavokMemoryRouter
{
    unsigned char pad00[0x58];
    hkMemoryAllocator* heap;
};

struct hkReferencedObject
{
    void* vtable;
    uint16_t pad08;
    uint16_t memSizeAndFlags;
};

void hknpApiCommandProcessor_operator_delete(hkReferencedObject* p, uint64_t nbytes)
{
    int size = static_cast<int>(nbytes);
    if (p->memSizeAndFlags != 0xffff) {
        size = p->memSizeAndFlags;
    }
    static_cast<HavokMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->BlockFree(p, size);
}
}   // namespace ns_hknpApiCommandProcessor_operator_delete

// @f4 0x1414cde80  Havok/physics/physics/dynamics/world/cachemanager/hknpCollisionCacheManager.h:31
namespace ns_hknpCollisionCacheManager_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpCollisionCacheManager_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xc40);
    }
}
}   // namespace ns_hknpCollisionCacheManager_operator_delete

// @f4 0x1414cdec0  Havok/physics/physics/collide/dispatcher/hknpCollisionDispatcher.h:31
namespace ns_hknpCollisionDispatcher_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpCollisionDispatcher_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xd0);
    }
}
}   // namespace ns_hknpCollisionDispatcher_operator_delete

// @f4 0x1414cdf00  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.h:102
namespace ns_hknpCollisionQueryDispatcherBase_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpCollisionQueryDispatcherBase_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x7e0);
    }
}
}   // namespace ns_hknpCollisionQueryDispatcherBase_operator_delete

// @f4 0x1414cdf40  Havok/physics/physics/collide/narrowphase/detector/compositecomposite/hknpCompositeCompositeCollisionDetector.h:21
namespace ns_hknpCompositeCompositeCollisionDetector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpCompositeCompositeCollisionDetector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hknpCompositeCompositeCollisionDetector_operator_delete

// @f4 0x1414cdf80  Havok/physics/physics/dynamics/constraint/hknpConstraint.h:58
namespace ns_hknpConstraint_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpConstraint_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x38);
    }
}
}   // namespace ns_hknpConstraint_operator_delete

// @f4 0x1414cdfc0  Havok/physics/physics/dynamics/modifier/eventcreators/constraintforce/hknpConstraintForceEventCreator.h:21
namespace ns_hknpConstraintForceEventCreator_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpConstraintForceEventCreator_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace ns_hknpConstraintForceEventCreator_operator_delete

// @f4 0x1414ce000  Havok/physics/physics/dynamics/modifier/eventcreators/constraintforceexceeded/hknpConstraintForceExceededEventCreator.h:22
namespace ns_hknpConstraintForceExceededEventCreator_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpConstraintForceExceededEventCreator_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace ns_hknpConstraintForceExceededEventCreator_operator_delete

// @f4 0x1414ce040  Havok/physics/physics/dynamics/solver/hknpConstraintSolver.h:210
namespace ns_hknpConstraintSolver_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpConstraintSolver_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpConstraintSolver_operator_delete

// @f4 0x1414ce090  Havok/physics/physics/dynamics/modifier/eventcreators/contactimpulseclipped/hknpContactImpulseClippedEventCreator.h:21
namespace ns_hknpContactImpulseClippedEventCreator_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpContactImpulseClippedEventCreator_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace ns_hknpContactImpulseClippedEventCreator_operator_delete

// @f4 0x1414ce0d0  Havok/physics/physics/dynamics/modifier/eventcreators/contactimpulse/hknpContactImpulseEventCreator.h:20
namespace ns_hknpContactImpulseEventCreator_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpContactImpulseEventCreator_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace ns_hknpContactImpulseEventCreator_operator_delete

// @f4 0x1414ce110  Havok/physics/physics/collide/narrowphase/detector/convexcomposite/hknpConvexCompositeCollisionDetector.h:69
namespace ns_hknpConvexCompositeCollisionDetector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpConvexCompositeCollisionDetector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hknpConvexCompositeCollisionDetector_operator_delete

// @f4 0x1414ce150  Havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpConvexConvexCollisionDetector.h:35
namespace ns_hknpConvexConvexCollisionDetector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpConvexConvexCollisionDetector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hknpConvexConvexCollisionDetector_operator_delete

// @f4 0x1414ce190  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.h:95
namespace ns_hknpDeactivationManager_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpDeactivationManager_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xc8);
    }
}
}   // namespace ns_hknpDeactivationManager_operator_delete

// @f4 0x1414ce1d0  Havok/physics/physics/dynamics/modifier/defaultmodifierset/hknpDefaultModifierSet.h:35
namespace ns_hknpDefaultModifierSet_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpDefaultModifierSet_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpDefaultModifierSet_operator_delete

// @f4 0x1414ce220  Havok/physics/physics/dynamics/world/commands/hknpInternalCommands.h:154
namespace ns_hknpInternalCommandProcessor_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpInternalCommandProcessor_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpInternalCommandProcessor_operator_delete

// @f4 0x1414ce270  Havok/physics/physics/collide/modifier/manifoldeventcreator/hknpManifoldEventCreator.h:21
namespace ns_hknpManifoldEventCreator_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpManifoldEventCreator_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace ns_hknpManifoldEventCreator_operator_delete

// @f4 0x1414ce2b0  Havok/physics/physics/dynamics/modifier/masschanger/hknpMassChangerModifier.h:22
namespace ns_hknpMassChangerModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpMassChangerModifier_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace ns_hknpMassChangerModifier_operator_delete

// @f4 0x1414ce2f0  Havok/physics/physics/dynamics/world/modifiermanager/hknpModifierManager.h:33
namespace ns_hknpModifierManager_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpModifierManager_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x618);
    }
}
}   // namespace ns_hknpModifierManager_operator_delete

// @f4 0x1414ce330  Havok/physics/physics/collide/modifier/welding/hknpWeldingModifier.h:56
namespace ns_hknpMotionWeldingModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpMotionWeldingModifier_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace ns_hknpMotionWeldingModifier_operator_delete

// @f4 0x1414ce370  Havok/physics/physics/collide/modifier/welding/hknpWeldingModifier.h:38
namespace ns_hknpNeighborWeldingModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpNeighborWeldingModifier_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace ns_hknpNeighborWeldingModifier_operator_delete

// @f4 0x1414ce3b0  Havok/physics/physics/dynamics/modifier/restitution/hknpRestitutionModifier.h:20
namespace ns_hknpRestitutionModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpRestitutionModifier_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace ns_hknpRestitutionModifier_operator_delete

// @f4 0x1414ce3f0  Havok/physics/physics/collide/narrowphase/detector/signeddistancefield/hknpSignedDistanceFieldCollisionDetector.h:22
namespace ns_hknpSignedDistanceFieldCollisionDetector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpSignedDistanceFieldCollisionDetector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hknpSignedDistanceFieldCollisionDetector_operator_delete

// @f4 0x1414ce430  Havok/physics/physics/dynamics/simulation/hknpSimulation.h:35
namespace ns_hknpSimulation_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpSimulation_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace ns_hknpSimulation_operator_delete

// @f4 0x1414ce470  Havok/physics/physics/dynamics/simulation/hknpSimulationContext.h:41
namespace ns_hknpSimulationContext_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpSimulationContext_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x2fb0);
    }
}
}   // namespace ns_hknpSimulationContext_operator_delete

// @f4 0x1414ce4b0  Havok/physics/physics/dynamics/simulation/singlethreaded/hknpSingleThreadedSimulation.h:20
namespace ns_hknpSingleThreadedSimulation_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpSingleThreadedSimulation_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace ns_hknpSingleThreadedSimulation_operator_delete

// @f4 0x1414ce4f0  Havok/physics/physics/dynamics/modifier/softcontact/hknpSoftContactModifier.h:22
namespace ns_hknpSoftContactModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpSoftContactModifier_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace ns_hknpSoftContactModifier_operator_delete

// @f4 0x1414ce530  Havok/physics/physics/collide/modifier/welding/hknpWeldingModifier.h:21
namespace ns_hknpTriangleWeldingModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpTriangleWeldingModifier_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace ns_hknpTriangleWeldingModifier_operator_delete

// @f4 0x1414ce570  Havok/physics/physics/collide/narrowphase/detector/trigger/hknpTriggerCollisionDetector.h:22
namespace ns_hknpTriggerCollisionDetector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpTriggerCollisionDetector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hknpTriggerCollisionDetector_operator_delete

// @f4 0x1414ce5b0  Havok/physics/physics/dynamics/modifier/trigger/hknpTriggerModifier.h:20
namespace ns_hknpTriggerModifier_operator_delete {
// Releases an eight-byte block through the calling thread's small-block heap.
// src: reasoned name (thread-local heap read from the thread data, virtual free with the
// block size as its only extra argument).

class hkMemoryAllocator
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Free(void* block, uint32_t size);
};

struct ThreadData
{
    int unk00[0x58 / 4];
    hkMemoryAllocator* heap;
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpTriggerModifier_operator_delete(void* p)
{
    if (!p)
    {
        return;
    }

    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    data->heap->Free(p, 8);
}
}   // namespace ns_hknpTriggerModifier_operator_delete

// @f4 0x1414ce5f0  Havok/physics/physics/dynamics/modifier/hknpModifier.h:265
namespace ns_hknpWeldingModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpWeldingModifier_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace ns_hknpWeldingModifier_operator_delete

// @f4 0x1414ce630  Havok/physics/physics/dynamics/world/hknpWorld.h:137
namespace ns_hknpWorld_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpWorld_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpWorld_operator_delete

// @f4 0x1414ce6a0  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hkBlockStreamAllocator_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x1414ce730  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hkReferencedObject_operator_assign_hknpWorld(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x1414ce7c0  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hkSecondaryCommandDispatcher_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x1414ce850  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hkTask_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x1414ce8e0  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hknpBodyQualityLibrary_operator_assign_hknpWorld {
// hkRefPtr_hknpBodyQualityLibrary_operator_assign_hknpWorld: assigns one reference-counted object pointer to another: the new object gains a reference before
// the old one loses its own, so that assigning an object to itself is safe.
// Written after the Havok 2014.1.0 SDK headers (hkRefPtr, hkReferencedObject, hkBaseObject); private stand-ins until
// include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;


// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    void hkRefPtr_hknpBodyQualityLibrary_operator_assign_hknpWorld(const hkRefPtr& rp);

    TYPE* m_pntr;
};

template <class TYPE>
void hkRefPtr<TYPE>::hkRefPtr_hknpBodyQualityLibrary_operator_assign_hknpWorld(const hkRefPtr& rp)
{
    if (rp.m_pntr)
        rp.m_pntr->addReference();
    if (m_pntr)
        m_pntr->removeReference();
    m_pntr = rp.m_pntr;
}

template void hkRefPtr<hkReferencedObject>::hkRefPtr_hknpBodyQualityLibrary_operator_assign_hknpWorld(const hkRefPtr& rp);
}   // namespace ns_hkRefPtr_hknpBodyQualityLibrary_operator_assign_hknpWorld

// @f4 0x1414ce980  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hknpCollisionFilter_operator_assign_hknpWorld(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x1414cea10  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hknpEventDispatcher_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x1414ceaa0  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hknpInternalCommandProcessor_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x1414ceb30  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hknpMaterialLibrary_operator_assign_hknpWorld {
struct SharedObject;
struct SharedObjectDispatch
{
    void (*destroy)(SharedObject*);
    void (*dispose)(SharedObject*);
    void (*retire)(SharedObject*);
    void (*releaseLastReference)(SharedObject*);
};

union ReferenceState
{
    long combined;
    struct
    {
        uint16_t strongCount;
        uint16_t lifetimeTag;
    } counts;
};

struct SharedObject
{
    const SharedObjectDispatch* dispatch;
    ReferenceState references;

    void Retain()
    {
        long desired;
        long previous;
        do
        {
            previous = references.combined;

            const unsigned long incremented = static_cast<unsigned long>(previous) + 1;
            desired = (previous & ~0xffff) | (incremented & 0xffff);
        }
        while (_InterlockedCompareExchange(&references.combined, desired, previous) != previous);
    }

    bool DropReference()
    {
        long desired;
        long previous;
        do
        {
            previous = references.combined;

            const unsigned long decremented = static_cast<unsigned long>(previous) - 1;
            desired = (previous & ~0xffff) | (decremented & 0xffff);
        }
        while (_InterlockedCompareExchange(&references.combined, desired, previous) != previous);
        return !static_cast<uint16_t>(desired);
    }
};

struct SharedReference
{
    SharedObject* object;
};

void hkRefPtr_hknpMaterialLibrary_operator_assign_hknpWorld(SharedReference* destination, const SharedReference& rp)
{
    SharedObject* replacement = rp.object;
    if (replacement && replacement->references.counts.lifetimeTag)
    {
        replacement->Retain();
    }
    SharedObject* previous = destination->object;
    if (previous && previous->references.counts.lifetimeTag && previous->DropReference())
    {
        previous->dispatch->releaseLastReference(previous);
    }
    destination->object = rp.object;
}
}   // namespace ns_hkRefPtr_hknpMaterialLibrary_operator_assign_hknpWorld

// @f4 0x1414cebd0  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hknpMotionPropertiesLibrary_operator_assign_hknpWorld {
// src: Havok (hkReferencedObject: reference count in the low 16 bits of the dword at 0x08, size in the high 16 bits;
// size 0 means not reference counted; deleteThisReferencedObject in slot 3)
class hkReferencedObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThisReferencedObject(); // slot 3

    void AddReference()
    {
        if (memSize != 0)
        {
            long old;
            do
            {
                old = countAndSize;
            } while (_InterlockedCompareExchange(&countAndSize, ((old + 1) ^ old) & 0xFFFF ^ old, old) != old);
        }
    }
    void RemoveReference()
    {
        if (memSize != 0)
        {
            long old;
            long updated;
            do
            {
                old = countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
            } while (_InterlockedCompareExchange(&countAndSize, updated, old) != old);
            if ((uint16_t)updated == 0)
                DeleteThisReferencedObject();
        }
    }

    union
    {
        volatile long countAndSize; // 0x08
        struct
        {
            uint16_t count;   // 0x08
            uint16_t memSize; // 0x0A
        };
    };
};

// src: Havok (hkRefPtr)
struct LocalHkRefPtr
{
    void hkRefPtr_hknpMotionPropertiesLibrary_operator_assign_hknpWorld(const LocalHkRefPtr& other);

    hkReferencedObject* object;
};

// operator=: takes a reference to the other object, drops the old one.
void LocalHkRefPtr::hkRefPtr_hknpMotionPropertiesLibrary_operator_assign_hknpWorld(const LocalHkRefPtr& rp)
{
    if (rp.object)
        rp.object->AddReference();
    if (object)
        object->RemoveReference();
    object = rp.object;

}
}   // namespace ns_hkRefPtr_hknpMotionPropertiesLibrary_operator_assign_hknpWorld

// @f4 0x1414cec70  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hknpShapeTagCodec_operator_assign_hknpWorld {
class hkReferencedObject
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void AddRef() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
        }
    }

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((uint16_t)desired == 0)
                Destroy();
        }
    }
};

struct SmartPtr
{
    hkReferencedObject* ptr;
};

void hkRefPtr_hknpShapeTagCodec_operator_assign_hknpWorld(SmartPtr* self, SmartPtr* rp)
{
    hkReferencedObject* incoming = rp->ptr;
    if (incoming)
        incoming->AddRef();
    hkReferencedObject* old = self->ptr;
    if (old)
        old->Release();
    self->ptr = rp->ptr;
}
}   // namespace ns_hkRefPtr_hknpShapeTagCodec_operator_assign_hknpWorld

// @f4 0x1414ced10  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hknpShapeTagCodec_operator_assign_hknpWorld_2 {
union ReferenceState
{
    long combined;
    volatile long atomic;
    struct
    {
        uint32_t count : 16;
        uint32_t allocationSize : 16;
    } fields;
    struct
    {
        uint16_t count;
        uint16_t allocationSize;
    } parts;
};

struct hkReferencedObject
{
    virtual void Destroy();
    virtual void GetClassType();
    virtual void CalculateContentStatistics();
    virtual void DeleteThis();

    ReferenceState state;

    void AddReference()
    {
        long previous;
        long next;
        do
        {
            previous = state.atomic;
            ReferenceState updated;
            updated.combined = previous;
            ++updated.fields.count;
            next = updated.combined;
        }
        while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);
    }

    void RemoveReference()
    {
        long previous;
        long next;
        do
        {
            previous = state.atomic;
            ReferenceState updated;
            updated.combined = previous;
            --updated.fields.count;
            next = updated.combined;
        }
        while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);

        if (static_cast<uint16_t>(next) == 0)
            DeleteThis();
    }
};

struct Reference
{
    hkReferencedObject* object;
    void hkRefPtr_hknpShapeTagCodec_operator_assign_hknpWorld_2(hkReferencedObject* replacement);
};

void Reference::hkRefPtr_hknpShapeTagCodec_operator_assign_hknpWorld_2(hkReferencedObject* e)
{
    if (e && e->state.parts.allocationSize)
        e->AddReference();

    hkReferencedObject* previous = object;
    if (previous && previous->state.parts.allocationSize)
        previous->RemoveReference();

    object = e;
}
}   // namespace ns_hkRefPtr_hknpShapeTagCodec_operator_assign_hknpWorld_2

// @f4 0x1414cefd0
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpWorldEx {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhknpWorldEx; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhknpWorldEx(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpWorldEx

// @f4 0x1414cf010
namespace ns_hkSignal1_MemberSlot_scalar_deleting_dtor_hknpBodyQualityId {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal1_MemberSlot_scalar_deleting_dtor_hknpBodyQualityId(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkSignal1_MemberSlot_scalar_deleting_dtor_hknpBodyQualityId

// @f4 0x1414cf050
namespace ns_hkSignal1_MemberSlot_scalar_deleting_dtor_hknpMaterialId {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal1_MemberSlot_scalar_deleting_dtor_hknpMaterialId(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkSignal1_MemberSlot_scalar_deleting_dtor_hknpMaterialId

// @f4 0x1414cf090
namespace ns_hkSignal1_Slot_scalar_deleting_dtor_hknpBodyQualityId {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal1HknpBodyQualityIdSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal1HknpBodyQualityIdSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal1_Slot_scalar_deleting_dtor_hknpBodyQualityId

// @f4 0x1414cf0d0
namespace ns_hkSignal1_Slot_scalar_deleting_dtor_hknpMaterialId {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal1HknpMaterialIdSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal1HknpMaterialIdSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal1_Slot_scalar_deleting_dtor_hknpMaterialId

// @f4 0x1414cf110
namespace ns_hkTaskGraph_TaskInfo_scalar_deleting_dtor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)



class hkTask
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((desired & 0xffff) == 0)
                Destroy();
        }
    }
};

struct SharedRef
{
    ~SharedRef() throw()
    {
        hkTask* s = shared;
        if (s)
            s->Release();
        shared = 0;
    }
    hkTask* shared;
};

// src: Havok SDK-style holder with a class allocator (frees through the thread's Havok heap).
class Holder
{
public:
    void operator delete(void* p, size_t nbytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes);
    }

    void* hkTaskGraph_TaskInfo_scalar_deleting_dtor(uint32_t flags);

    SharedRef shared;         // 0x00
    char pad08[8];
};

void* Holder::hkTaskGraph_TaskInfo_scalar_deleting_dtor(uint32_t flags)
{
    this->Holder::~Holder();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hkTaskGraph_TaskInfo_scalar_deleting_dtor

// @f4 0x1414cf1a0
namespace ns_hkDebugCommandProcessor_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkDebugCommandProcessor_scalar_deleting_dtor

// @f4 0x1414cf200
namespace ns_hkPrimaryCommandDispatcher_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkPrimaryCommandDispatcher_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkPrimaryCommandDispatcher_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x38);
    }
    return self;
}
}   // namespace ns_hkPrimaryCommandDispatcher_scalar_deleting_dtor

// @f4 0x1414cf250
namespace ns_hkSecondaryCommandDispatcher_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkSecondaryCommandDispatcher_scalar_deleting_dtor

// @f4 0x1414cf2b0
namespace ns_hkTask_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTask_scalar_deleting_dtor

// @f4 0x1414cf310
namespace ns_hknpApiCommandProcessor_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkSecondaryCommandDispatcher : public hkReferencedObject {};
class hknpWorld;
class hknpApiCommandProcessor : public hkSecondaryCommandDispatcher {
public:
    void* hknpApiCommandProcessor_scalar_deleting_dtor(unsigned flags);   // scalar deleting destructor
    hknpWorld* m_world;   // 10
};

// src: PC_PDB_2019 0x1414cf310
void* hknpApiCommandProcessor::hknpApiCommandProcessor_scalar_deleting_dtor(unsigned flags) {
    this->hknpApiCommandProcessor::~hknpApiCommandProcessor();
    if (flags & 1)
        hkReferencedObject::operator delete(this, sizeof(hknpApiCommandProcessor));
    return this;
}
}   // namespace ns_hknpApiCommandProcessor_scalar_deleting_dtor

// @f4 0x1414cf370
namespace ns_hknpCollisionCacheManager_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpCollisionCacheManager_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hknpCollisionCacheManager_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0xc40);
    }
    return self;
}
}   // namespace ns_hknpCollisionCacheManager_scalar_deleting_dtor

// @f4 0x1414cf3c0
namespace ns_hknpCollisionDetector_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *hknpCollisionDetector_vftable;

struct hknpCollisionDetector {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
hknpCollisionDetector *hknpCollisionDetector_scalar_deleting_dtor(hknpCollisionDetector *object, unsigned char flags)
{
    object->vftable = &hknpCollisionDetector_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_hknpCollisionDetector_scalar_deleting_dtor

// @f4 0x1414cf3f0
namespace ns_hknpCollisionQueryDispatcherBase_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* imp_TlsGetValue;


struct Region
{
    void* vtable;
};

struct HandlerVtable
{
    void* unk00;
    void* unk08;
    void (*release)(Region* region, void* object, uint32_t size);
};

void* hknpCollisionQueryDispatcherBase_scalar_deleting_dtor(void* object, uint8_t shouldRelease)
{
    void* result = object;
    if ((shouldRelease & 1) != 0 && object != 0)
    {
        void* tls = ((void* (*)(uint32_t))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
        Region* region = (Region*)*(void**)((uint8_t*)tls + 0x58);
        HandlerVtable* vtable = (HandlerVtable*)region->vtable;
        vtable->release(region, object, 0x7e0);
    }
    return result;
}
}   // namespace ns_hknpCollisionQueryDispatcherBase_scalar_deleting_dtor

// @f4 0x1414cf430
namespace ns_hknpCompositeCollisionDetector_scalar_deleting_dtor {
struct hknpCompositeCollisionDetector;

struct hknpCompositeCollisionDetector
{
    void* m0; // +0x0
};

extern unsigned char hknpCollisionDetector_vftable[];
void operator_delete_BGSAIWorldLocation(hknpCompositeCollisionDetector*, unsigned char);

void* hknpCompositeCollisionDetector_scalar_deleting_dtor(hknpCompositeCollisionDetector* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hknpCollisionDetector_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hknpCompositeCollisionDetector_scalar_deleting_dtor

// @f4 0x1414cf460
namespace ns_hknpCompositeCompositeCollisionDetector_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hknpCollisionDetector_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpCompositeCompositeCollisionDetector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hknpCollisionDetector_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace ns_hknpCompositeCompositeCollisionDetector_scalar_deleting_dtor

// @f4 0x1414cf4a0
namespace ns_hknpConstraint_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct hknpConstraint;
struct hkMemoryRouter;

struct hknpConstraint
{
    uint8_t pad0[0x8];
    hkpConstraintData* m_data_m_pntr; // +0x8
    uint8_t pad10[0x16];
    unsigned short m_runtimeSize; // +0x26
    void* m_runtime; // +0x28
};

struct hkMemoryRouter
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m_heap; // +0x58
};



extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) hkMemoryRouter* __stdcall TlsGetValue(int);


static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

// src: PC_PDB_2019 0x1414cf4a0 (hknpConstraint scalar deleting destructor)
hknpConstraint* hknpConstraint_ScalarDeletingDestructor(hknpConstraint* self, int flags)
{
    void* value3 = self->m_runtime;
    if ((unsigned __int64)((unsigned __int64)self->m_runtime) > 1)
    {
        void* value = self->m_runtime;
        int value2 = self->m_runtimeSize;
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m_heap->blockFree(value, value2);
        value3 = value;
    }
    if (self->m_data_m_pntr != 0)
    {
        HkRemoveReference(self->m_data_m_pntr);
    }
    self->m_data_m_pntr = 0;
    if ((flags & 1) != 0)
    {
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m_heap->blockFree(self, 0x38);
    }
    return self;
}
}   // namespace ns_hknpConstraint_scalar_deleting_dtor

// @f4 0x1414cf580
namespace ns_hknpConstraintAtomSolver_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpConstraintAtomSolver_scalar_deleting_dtor

// @f4 0x1414cf5e0
namespace ns_hknpConstraintForceEventCreator_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* hknpConstraintForceEventCreator_scalar_deleting_dtor(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace ns_hknpConstraintForceEventCreator_scalar_deleting_dtor

// @f4 0x1414cf620
namespace ns_hknpConstraintForceExceededEventCreator_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* hknpConstraintForceExceededEventCreator_scalar_deleting_dtor(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace ns_hknpConstraintForceExceededEventCreator_scalar_deleting_dtor

// @f4 0x1414cf660
namespace ns_hknpConstraintSolver_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpConstraintSolver_scalar_deleting_dtor

// @f4 0x1414cf6c0
namespace ns_hknpContactConstraintSolver_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpContactConstraintSolver_scalar_deleting_dtor

// @f4 0x1414cf720
namespace ns_hknpContactImpulseClippedEventCreator_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* hknpContactImpulseClippedEventCreator_scalar_deleting_dtor(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace ns_hknpContactImpulseClippedEventCreator_scalar_deleting_dtor

// @f4 0x1414cf760
namespace ns_hknpContactImpulseEventCreator_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* hknpContactImpulseEventCreator_scalar_deleting_dtor(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace ns_hknpContactImpulseEventCreator_scalar_deleting_dtor

// @f4 0x1414cf7a0
namespace ns_hknpConvexCompositeCollisionDetector_scalar_deleting_dtor {
// hknpConvexConvexCollisionDetector::`scalar deleting destructor'  // src: PC_PDB_2019 0x1414cf7a0

extern const unsigned char hknpCollisionDetector_vftable[];  // hknpCollisionDetector::`vftable'
extern unsigned hkMemoryRouter_s_memoryRouter;               // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);


// Allocator object (vtable pointer + implementation data)
struct Allocator
{
    AllocatorVtable* vtable;
};

// hknpConvexConvexCollisionDetector (size 16, base hknpCollisionDetector offset 0)
struct hknpConvexConvexCollisionDetector
{
    const unsigned char* vftable;
};

// Restores the base vtable, then frees the object's storage when the flags ask for it.
hknpConvexConvexCollisionDetector* hknpConvexCompositeCollisionDetector_scalar_deleting_dtor(hknpConvexConvexCollisionDetector* self, char flags)
{
    self->vftable = hknpCollisionDetector_vftable;
    if ((flags & 1) != 0)
    {
        Allocator** router = (Allocator**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, self, 16);
    }
    return self;
}
}   // namespace ns_hknpConvexCompositeCollisionDetector_scalar_deleting_dtor

// @f4 0x1414cf7e0
namespace ns_hknpConvexConvexCollisionDetector_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hknpCollisionDetector_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpConvexConvexCollisionDetector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hknpCollisionDetector_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace ns_hknpConvexConvexCollisionDetector_scalar_deleting_dtor

// @f4 0x1414cf820
namespace ns_hknpDeactivationManager_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hknpDeactivationManager_dtor();

struct ThreadData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* manager;
};

struct ManagerVtable
{
    void* unk00;
    void* unk08;
    void (*unk10)(void* object, void* arg, uint32_t size);
};

void* hknpDeactivationManager_scalar_deleting_dtor(void* object, int flags)
{
    hknpDeactivationManager_dtor();

    if ((flags & 1) != 0 && object != 0)
    {
        ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* manager = data->manager;
        ManagerVtable* vtable = *(ManagerVtable**)manager;
        vtable->unk10(manager, object, 0xc8);
    }

    return object;
}
}   // namespace ns_hknpDeactivationManager_scalar_deleting_dtor

// @f4 0x1414cf870
namespace ns_hknpDefaultModifierSet_scalar_deleting_dtor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)




class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() throw() {}
    uint16_t m_memSizeAndFlags_pad;     // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    char pad0C[4];
};

class hknpModifier
{
public:
    virtual ~hknpModifier() throw() {}
};

class hknpWeldingModifier
{
public:
    virtual ~hknpWeldingModifier() throw() {}
};

class hknpCollisionDetector
{
public:
    virtual ~hknpCollisionDetector() throw() {}
    char pad08[8];
};

class hknpManifoldEventCreator : public hknpModifier {};
class hknpContactImpulseEventCreator : public hknpModifier {};
class hknpContactImpulseClippedEventCreator : public hknpModifier {};
class hknpConstraintForceEventCreator : public hknpModifier {};
class hknpConstraintForceExceededEventCreator : public hknpModifier {};
class hknpNeighborWeldingModifier : public hknpWeldingModifier {};
class hknpMotionWeldingModifier : public hknpWeldingModifier {};
class hknpTriangleWeldingModifier : public hknpWeldingModifier {};
class hknpRestitutionModifier : public hknpModifier {};
class hknpSoftContactModifier : public hknpModifier {};
class hknpTriggerModifier : public hknpModifier {};
class hknpSurfaceVelocityModifier : public hknpModifier {};
class hknpMassChangerModifier : public hknpModifier {};
class hknpShapeKeyArrayCacheCdDetector : public hknpCollisionDetector {};
class hknpSetShapeKeyACdDetector : public hknpCollisionDetector {};
class hknpConvexConvexCollisionDetector : public hknpCollisionDetector {};
class hknpConvexCompositeCollisionDetector : public hknpCollisionDetector {};
class hknpCompositeCompositeCollisionDetector : public hknpCollisionDetector {};
class hknpSignedDistanceFieldCollisionDetector : public hknpCollisionDetector {};
class hknpTriggerCollisionDetector : public hknpCollisionDetector {};

// src: PC_PDB_2019 0x1414cf870
class hknpDefaultModifierSet : public hkReferencedObject
{
public:
    virtual ~hknpDefaultModifierSet() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hknpDefaultModifierSet* object = static_cast<hknpDefaultModifierSet*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* hknpDefaultModifierSet_scalar_deleting_dtor(uint32_t flags);

    hknpManifoldEventCreator m_manifoldEventCreator;
    hknpContactImpulseEventCreator m_contactImpulseEventCreator;
    hknpContactImpulseClippedEventCreator m_clippedImpulseEventCreator;
    hknpConstraintForceEventCreator m_constraintForceEventCreator;
    hknpConstraintForceExceededEventCreator m_constraintForceExceededEventCreator;
    hknpNeighborWeldingModifier m_neighborWeldingModifier;
    hknpMotionWeldingModifier m_motionWeldingModifier;
    hknpTriangleWeldingModifier m_triangleWeldingModifier;
    hknpRestitutionModifier m_restitutionModifier;
    hknpSoftContactModifier m_softContactModifier;
    hknpTriggerModifier m_triggerModifier;
    hknpSurfaceVelocityModifier m_surfaceVelocityModifier;
    hknpMassChangerModifier m_massChangerModifier;
    hknpShapeKeyArrayCacheCdDetector m_shapeKeyArrayCacheCdDetector;
    hknpSetShapeKeyACdDetector m_setShakeKeyACdDetector;
    hknpConvexConvexCollisionDetector m_cvxCvxCdDetector;
    hknpConvexCompositeCollisionDetector m_cvxCompositeCdDetector;
    hknpCompositeCompositeCollisionDetector m_compositeCompositeCdDetector;
    hknpSignedDistanceFieldCollisionDetector m_signedDistanceFieldCdDetector;
    hknpTriggerCollisionDetector m_triggerCdDetector;
};

void* hknpDefaultModifierSet::hknpDefaultModifierSet_scalar_deleting_dtor(uint32_t flags)
{
    this->hknpDefaultModifierSet::~hknpDefaultModifierSet();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hknpDefaultModifierSet_scalar_deleting_dtor

// @f4 0x1414cf950
namespace ns_hknpInternalCommandProcessor_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpInternalCommandProcessor_scalar_deleting_dtor

// @f4 0x1414cf9b0
namespace ns_hknpManifoldEventCreator_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* hknpManifoldEventCreator_scalar_deleting_dtor(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace ns_hknpManifoldEventCreator_scalar_deleting_dtor

// @f4 0x1414cf9f0
namespace ns_hknpMassChangerModifier_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* hknpMassChangerModifier_scalar_deleting_dtor(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace ns_hknpMassChangerModifier_scalar_deleting_dtor

// @f4 0x1414cfa30
namespace ns_hknpModifierManager_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpModifierManager_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hknpModifierManager_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x618);
    }
    return self;
}
}   // namespace ns_hknpModifierManager_scalar_deleting_dtor

// @f4 0x1414cfa80
namespace ns_hknpMotionWeldingModifier_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hknpWeldingModifier_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpMotionWeldingModifier_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hknpWeldingModifier_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hknpMotionWeldingModifier_scalar_deleting_dtor

// @f4 0x1414cfac0
namespace ns_hknpMxContactSolver_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpMxContactSolver_scalar_deleting_dtor

// @f4 0x1414cfb20
namespace ns_hknpNeighborWeldingModifier_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hknpWeldingModifier_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpNeighborWeldingModifier_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hknpWeldingModifier_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hknpNeighborWeldingModifier_scalar_deleting_dtor

// @f4 0x1414cfb60
namespace ns_hknpPostCollideTask_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpPostCollideTask_scalar_deleting_dtor

// @f4 0x1414cfbc0
namespace ns_hknpPostSolveTask_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpPostSolveTask_scalar_deleting_dtor

// @f4 0x1414cfc20
namespace ns_hknpRestitutionModifier_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* hknpRestitutionModifier_scalar_deleting_dtor(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace ns_hknpRestitutionModifier_scalar_deleting_dtor

// @f4 0x1414cfc60
namespace ns_hknpSetShapeKeyACdDetector_scalar_deleting_dtor {
struct hknpSetShapeKeyACdDetector;

struct hknpSetShapeKeyACdDetector
{
    void* m0; // +0x0
};

extern unsigned char hknpCollisionDetector_vftable[];
void operator_delete_BGSAIWorldLocation(hknpSetShapeKeyACdDetector*, unsigned char);

void* hknpSetShapeKeyACdDetector_scalar_deleting_dtor(hknpSetShapeKeyACdDetector* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hknpCollisionDetector_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hknpSetShapeKeyACdDetector_scalar_deleting_dtor

// @f4 0x1414cfc90
namespace ns_hknpShapeKeyArrayCacheCdDetector_scalar_deleting_dtor {
struct hknpShapeKeyArrayCacheCdDetector;

struct hknpShapeKeyArrayCacheCdDetector
{
    void* m0; // +0x0
};

extern unsigned char hknpCollisionDetector_vftable[];
void operator_delete_BGSAIWorldLocation(hknpShapeKeyArrayCacheCdDetector*, unsigned char);

void* hknpShapeKeyArrayCacheCdDetector_scalar_deleting_dtor(hknpShapeKeyArrayCacheCdDetector* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hknpCollisionDetector_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hknpShapeKeyArrayCacheCdDetector_scalar_deleting_dtor

// @f4 0x1414cfcc0
namespace ns_hknpSignedDistanceFieldCollisionDetector_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hknpCollisionDetector_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpSignedDistanceFieldCollisionDetector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hknpCollisionDetector_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace ns_hknpSignedDistanceFieldCollisionDetector_scalar_deleting_dtor

// @f4 0x1414cfd00
namespace ns_hknpSimulation_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hknpSimulation_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpSimulation_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hknpSimulation_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hknpSimulation_scalar_deleting_dtor

// @f4 0x1414cfd40
namespace ns_hknpSimulationContext_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hknpSimulationContext_dtor(void* object, uint32_t flags);

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t kind);
};

struct TLS
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    hkMemoryAllocator* manager;
};

void* hknpSimulationContext_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hknpSimulationContext_dtor(object, flags);
    if ((flags & 1) != 0 && object != 0)
    {
        TLS* tls = (TLS*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->manager->unk10(object, 0x2fb0);
    }
    return object;
}
}   // namespace ns_hknpSimulationContext_scalar_deleting_dtor

// @f4 0x1414cfd90
namespace ns_hknpSingleThreadedSimulation_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hknpSimulation_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpSingleThreadedSimulation_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hknpSimulation_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hknpSingleThreadedSimulation_scalar_deleting_dtor

// @f4 0x1414cfdd0
namespace ns_hknpSoftContactModifier_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* hknpSoftContactModifier_scalar_deleting_dtor(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace ns_hknpSoftContactModifier_scalar_deleting_dtor

// @f4 0x1414cfe10
namespace ns_hknpStreamContactSolver_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpStreamContactSolver_scalar_deleting_dtor

// @f4 0x1414cfe70
namespace ns_hknpStreamContactSolverBase_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpStreamContactSolverBase_scalar_deleting_dtor

// @f4 0x1414cfed0
namespace ns_hknpTriangleWeldingModifier_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hknpWeldingModifier_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpTriangleWeldingModifier_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hknpWeldingModifier_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hknpTriangleWeldingModifier_scalar_deleting_dtor

// @f4 0x1414cff10
namespace ns_hknpTriggerCollisionDetector_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hknpCollisionDetector_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpTriggerCollisionDetector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hknpCollisionDetector_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace ns_hknpTriggerCollisionDetector_scalar_deleting_dtor

// @f4 0x1414cff50
namespace ns_hknpTriggerModifier_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* hknpTriggerModifier_scalar_deleting_dtor(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace ns_hknpTriggerModifier_scalar_deleting_dtor

// @f4 0x1414cff90
namespace ns_hknpWeldingModifier_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hknpWeldingModifier_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpWeldingModifier_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hknpWeldingModifier_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hknpWeldingModifier_scalar_deleting_dtor

// @f4 0x1414cffd0
namespace ns_hknpWorld_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpWorld_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpWorld_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x6d0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpWorld_scalar_deleting_dtor

// @f4 0x1414d0030  Havok/physics/physics/dynamics/world/hknpWorld.cpp:279
namespace ns_hknpWorldEx_allocateBody {
struct Result { char data[0x20]; };
struct Cache {
    int hknpBodyManager_freeDestroyedBodyIds();
    void hknpBodyManager_allocateBody(Result*);
};
struct Builder { void hkSignal2_hknpWorld_hknpBodyManager_fire_2(void* owner, Cache* cache); };
struct hknpWorldEx {
    char pad[0x10]; Cache cache; char pad2[0x23]; int state; char pad3[0x4c0 - 0x38]; Builder builder;
    Result hknpWorldEx_allocateBody();
};
Result hknpWorldEx::hknpWorldEx_allocateBody() {
    if (state == 0x7fffffff) {
        if (cache.hknpBodyManager_freeDestroyedBodyIds() == 0) {
            builder.hkSignal2_hknpWorld_hknpBodyManager_fire_2(this, &cache);
            cache.hknpBodyManager_freeDestroyedBodyIds();
        }
    }
    Result r;
    cache.hknpBodyManager_allocateBody(&r);
    return r;
}
}   // namespace ns_hknpWorldEx_allocateBody

// @f4 0x1414d00a0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:309
extern void hkSignal2_hknpWorld_hknpConstraintManager_fire_2(uint64_t, uint64_t, uint64_t);
extern void hknpConstraintManager_allocateConstraint(uint64_t, uint64_t);
extern uint32_t hknpConstraintManager_freeDestroyedConstraintIds(uint64_t);

uint64_t hknpWorldEx_allocateConstraint(int64_t argument1,uint64_t argument2)
{
  int value1;

  if ((*(int *)(argument1 + 0x13c) == 0x7fffffff) &&
     (value1 = hknpConstraintManager_freeDestroyedConstraintIds((uint64_t)(argument1 + 0x120)), value1 == 0)) {
    hkSignal2_hknpWorld_hknpConstraintManager_fire_2((uint64_t)(argument1 + 0x540), (uint64_t)(argument1), (uint64_t)(argument1 + 0x120));
    hknpConstraintManager_freeDestroyedConstraintIds((uint64_t)(argument1 + 0x120));
  }
  hknpConstraintManager_allocateConstraint((uint64_t)(argument1 + 0x120), (uint64_t)(argument2));
  return argument2;
}

// @f4 0x1414d0120  Havok/physics/physics/dynamics/world/hknpWorld.cpp:294
namespace ns_hknpWorldEx_allocateMotion {
class hknpWorldEx;

// Index of a motion slot; 0x7fffffff marks an invalid index.
struct MotionId
{
    uint32_t value;

    MotionId() {}
};

struct MotionManager
{
    void* unk00;
    void* motions;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t firstFree;

    int hknpMotionManager_deleteMarkedMotions();
    MotionId hknpMotionManager_allocateMotion();
};

struct MotionBufferFullSignal
{
    void hkSignal2_hknpWorld_hknpMotionManager_fire_2(hknpWorldEx* world, MotionManager* manager);
};

class hknpWorldEx
{
public:
    MotionId hknpWorldEx_allocateMotion();

    MotionManager* GetMotionManager()
    {
        return reinterpret_cast<MotionManager*>(reinterpret_cast<uint8_t*>(this) + 0xd8);
    }
    MotionBufferFullSignal* GetMotionBufferFullSignal()
    {
        return reinterpret_cast<MotionBufferFullSignal*>(reinterpret_cast<uint8_t*>(this) + 0x4f0);
    }
};

// Allocates a motion slot; when none is free, compacts the buffer and, if nothing was reclaimed, fires the
// buffer-full signal so listeners can release motions before compacting again.
MotionId hknpWorldEx::hknpWorldEx_allocateMotion()
{
    if (GetMotionManager()->firstFree == 0x7fffffff)
    {
        if (GetMotionManager()->hknpMotionManager_deleteMarkedMotions() == 0)
        {
            GetMotionBufferFullSignal()->hkSignal2_hknpWorld_hknpMotionManager_fire_2(this, GetMotionManager());
            GetMotionManager()->hknpMotionManager_deleteMarkedMotions();
        }
    }
    return GetMotionManager()->hknpMotionManager_allocateMotion();
}
}   // namespace ns_hknpWorldEx_allocateMotion

// @f4 0x1414d01e0  Havok/physics/physics/dynamics/motion/hknpMotionUtil.inl:178
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpMotionUtil_calculateBodyTransform {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkUint32 hkPackedUnitVector_m_offset_2[4];

typedef hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> hknpBodyId;
typedef hkHandle<hkUint32, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> hknpMotionId;
typedef hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant> hknpMaterialId;
typedef hkHandle<hkUint8, 0xff, struct hknpBodyQualityIdBaseDiscriminant> hknpBodyQualityId;
typedef hkFlags<void, int> hknpCollisionFlags;

class hknpBody
{
public:
    enum SpuFlagsEnum : int;

    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    hkUint32 m_collisionFilterInfo;
    const class hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkFlags<SpuFlagsEnum, hkUint8> m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;

    __forceinline void unpackMotionToBodyRotation(hkVector4f* __restrict vecOut) const
    {
        hkIntVector zero;
        zero.setZero();
        hkIntVector iv16;
        iv16.loadNotAligned<2>(reinterpret_cast<const hkUint32*>(&m_motionToBodyRotation));
        hkIntVector iv32;
        iv32.setCombineHead16To32(iv16, zero);
        hkIntVector packedOffset;
        packedOffset.load<4>(hkPackedUnitVector_m_offset_2);
        iv32.setAddU32(iv32, packedOffset);
        hkVector4f v;
        iv32.convertS32ToF32(v);
        vecOut->setMul(hkVector4f::getConstant<HK_QUADREAL_UNPACK16_UNIT_VEC>(), v);
    }

    __forceinline hkVector4f getLocalCenterOfMass() const
    {
        hkVector4f com;
        com.set(m_transform.getRotation().getColumn<0>()(3),
                m_transform.getRotation().getColumn<1>()(3),
                m_transform.getRotation().getColumn<2>()(3), 0.0f);
        return com;
    }
};

class hknpMotionUtil
{
public:
    static __forceinline void applyMotionToBodyTransform(
        hkQuaternionf& motionToBody, const hkQuaternionf& motionOrientation,
        const hkVector4f& motionCom, const hkVector4f& localCom,
        hkTransformf* __restrict worldFromBodyOut)
    {
        motionToBody.normalize();

        hkQuaternionf bodyOrientation;
        bodyOrientation.setMulInverse(motionOrientation, motionToBody);

        hkRotationf bodyRotation;
        hkVector4fUtil::convertQuaternionToRotation(bodyOrientation, bodyRotation);
        worldFromBodyOut->setRotation(bodyRotation);

        hkVector4f rotatedCom;
        rotatedCom._setRotatedDir(bodyRotation, localCom);
        worldFromBodyOut->getTranslation().setSub(motionCom, rotatedCom);
    }

    static void _calculateBodyTransform(const hknpBody& body, const hkVector4f& motionCom,
        const hkQuaternionf& motionOrientation, hkTransformf* __restrict worldFromBodyOut);
};

// src: PC_PDB_2019 0x1414d01e0
void hknpMotionUtil::_calculateBodyTransform(const hknpBody& body, const hkVector4f& motionCom,
    const hkQuaternionf& motionOrientation, hkTransformf* __restrict worldFromBodyOut)
{
    hkQuaternionf motionToBody;
    body.unpackMotionToBodyRotation(&motionToBody.m_vec);

    // Q14: Unpack m_motionToBodyRotation against hkPackedUnitVector_m_offset_2 (hkPackedUnitVector_m_offset is unmapped),
    // extract local COM by value, and finalize through an inlined helper with a local hkRotationf so codegen
    // matches the game's xmm4/xmm3/xmm7 allocation and paddd/mulps operand order.
    hkVector4f localCom = body.getLocalCenterOfMass();
    applyMotionToBodyTransform(motionToBody, motionOrientation, motionCom, localCom, worldFromBodyOut);
}
}   // namespace ns_hknpMotionUtil_calculateBodyTransform
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414d0390  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkBlockStreamBase_Block_clearAndDeallocate {
struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};

struct PointerArray
{
    void** data;
    int count;
    int capacity;
    void hkArrayBase_hkBlockStreamBase_Block_clearAndDeallocate(hkMemoryAllocator& allocator);
};

// src: New Vegas Havok array clear and deallocate reference.
void PointerArray::hkArrayBase_hkBlockStreamBase_Block_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(*data));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkBlockStreamBase_Block_clearAndDeallocate

// @f4 0x1414d03f0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkTaskGraph_Dependency_clearAndDeallocate {
struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};

struct FloatArray
{
    float* data;
    int count;
    int capacity;
    void hkArrayBase_hkTaskGraph_Dependency_clearAndDeallocate(hkMemoryAllocator& allocator);
};

// src: New Vegas Havok array clear and deallocate reference.
void FloatArray::hkArrayBase_hkTaskGraph_Dependency_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(*data));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkTaskGraph_Dependency_clearAndDeallocate

// @f4 0x1414d0450  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkTaskGraph_TaskInfo_clearAndDeallocate {
struct hkTask
{
    virtual void Destroy();
    virtual void ReleaseMemory();
    virtual void GetClass();
    virtual void DeleteThis();

    union ReferenceState
    {
        long word;
        struct
        {
            uint32_t references : 16;
            uint32_t ownership : 16;
        };
    } state;

    void Release()
    {
        if (state.ownership)
        {
            long expected;
            long desired;
            do
            {
                expected = state.word;
                desired = (expected & ~0xffffL) | ((expected - 1) & 0xffffL);
            } while (_InterlockedCompareExchange(&state.word, desired, expected) != expected);

            if (!static_cast<uint16_t>(desired))
                DeleteThis();
        }
    }
};

struct hkMemoryAllocator
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Free(void* storage, uint32_t bytes);
};

struct TaskInfo
{
    hkTask* object;
    uint64_t userData;
};

struct ObjectArray
{
    TaskInfo* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void hkArrayBase_hkTaskGraph_TaskInfo_clearAndDeallocate(hkMemoryAllocator* allocator);
};

void ObjectArray::hkArrayBase_hkTaskGraph_TaskInfo_clearAndDeallocate(hkMemoryAllocator* alloc)
{
    int64_t index = count - 1;
    if (index >= 0)
    {
        TaskInfo* entry = entries + index;
        do
        {
            hkTask* object = entry->object;
            if (object)
                object->Release();
            entry->object = 0;
            --entry;
        } while (--index >= 0);
    }
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
        alloc->Free(entries, (capacity & 0x3fffffff) * sizeof(TaskInfo));
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArrayBase_hkTaskGraph_TaskInfo_clearAndDeallocate

// @f4 0x1414d0520  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkMassElement_clearAndDeallocate {
// Clears the count and returns owned storage through the allocator.
struct hkMemoryAllocator {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_hkMassElement_clearAndDeallocate(hkMemoryAllocator& memory);
};
void Buffer::hkArrayBase_hkMassElement_clearAndDeallocate(hkMemoryAllocator& alloc) {
 used=0;
 if((capacityFlags&0x80000000)==0) alloc.returnStorage(storage,(capacityFlags&0x3fffffff)*144);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace ns_hkArrayBase_hkMassElement_clearAndDeallocate

// @f4 0x1414d0570  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpBodyIdPair_clearAndDeallocate {
typedef void* Element;

struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hknpBodyIdPair_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hknpBodyIdPair_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hknpBodyIdPair_clearAndDeallocate

// @f4 0x1414d05d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkBlockStreamBase_LinkedRange_clearAndDeallocate {
// Empties an hkArray of 32-byte elements and gives its buffer back to the given allocator, unless the array does
// not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

struct LinkedRange
{
    unsigned char unknown000[0x20];
};

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArrayBase_hkBlockStreamBase_LinkedRange_clearAndDeallocate(hkMemoryAllocator& allocator);

    LinkedRange* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArrayBase_hkBlockStreamBase_LinkedRange_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        alloc.BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(LinkedRange));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace ns_hkArrayBase_hkBlockStreamBase_LinkedRange_clearAndDeallocate

// @f4 0x1414d0630  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpSolverSumVelocity_clearAndDeallocate {
struct hknpSolverSumVelocity { const char* name; int type; const char* valueClass; int flags; };

struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    hknpSolverSumVelocity* data;
    int count;
    int capacity;
    void hkArrayBase_hknpSolverSumVelocity_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hknpSolverSumVelocity_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(hknpSolverSumVelocity));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hknpSolverSumVelocity_clearAndDeallocate

// @f4 0x1414d0690  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpSolverVelocity_clearAndDeallocate {
struct hknpSolverVelocity { const char* name; int type; const char* valueClass; int flags; };

struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    hknpSolverVelocity* data;
    int count;
    int capacity;
    void hkArrayBase_hknpSolverVelocity_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hknpSolverVelocity_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(hknpSolverVelocity));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hknpSolverVelocity_clearAndDeallocate

// @f4 0x1414d06f0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:343
namespace ns_hknpWorldEx_detachBodyFromMotion {
struct hknpBodyId
{
    int value() const { return (int)m_serialAndIndex; }
    bool operator==(const hknpBodyId& o) const { return m_serialAndIndex == o.m_serialAndIndex; }
    bool operator!=(const hknpBodyId& o) const { return m_serialAndIndex != o.m_serialAndIndex; }
    unsigned int m_serialAndIndex;
};

class hknpBody
{
public:
    uint64_t m_transform0;
    uint64_t m_transform8;
    uint64_t m_transform10;
    uint64_t m_transform18;
    uint64_t m_transform20;
    uint64_t m_transform28;
    uint64_t m_transform30;
    uint64_t m_transform38;
    unsigned int m_flags;                  // 40
    unsigned int m_collisionFilterInfo;    // 44
    const hknpShape* m_shape;                   // 48
    uint64_t m_aabb0;                      // 50
    uint64_t m_aabb8;                      // 58
    hknpBodyId m_id;                       // 60
    hknpBodyId m_nextAttachedBodyId;       // 64
    unsigned int m_motionId;               // 68
    unsigned int m_broadPhaseId;           // 6c
    uint64_t unk70;
    uint64_t unk78;
    uint64_t m_motionToBodyRotation;       // 80
    uint64_t m_userData;                   // 88
};

class hknpMotion
{
public:
    float m_centerOfMassAndMassFactor[4];  // 00
    float m_orientation[4];                // 10
    uint64_t m_inverseInertia;             // 20
    hknpBodyId m_firstAttachedBodyId;      // 28
};

class hknpWorldEx
{
public:
    void _detachBodyFromMotion(hknpBody* __restrict body, hknpBodyId bodyId, hknpMotion* __restrict motion);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_bodyManager_m_world;
    uint64_t m_bodyManager_m_motionManager;
    hknpBody* m_bodies;   // 20
};

// src: PC_PDB_2019 0x1414d06f0
void hknpWorldEx::_detachBodyFromMotion(hknpBody* __restrict body, hknpBodyId bodyId, hknpMotion* __restrict motion)
{
    hknpBodyId prevId = body->m_nextAttachedBodyId;
    while (m_bodies[prevId.value()].m_nextAttachedBodyId != bodyId)
        prevId = m_bodies[prevId.value()].m_nextAttachedBodyId;
    hknpBody* prev = &m_bodies[prevId.value()];
    if (prev == body)
    {
        motion->m_firstAttachedBodyId.m_serialAndIndex = 0x7fffffff;
    }
    else
    {
        prev->m_nextAttachedBodyId = body->m_nextAttachedBodyId;
        motion->m_firstAttachedBodyId = prevId;
    }
    body->m_nextAttachedBodyId = bodyId;
}
}   // namespace ns_hknpWorldEx_detachBodyFromMotion

// @f4 0x1414d0780  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:107
namespace ns_dispatchClosestPointsQuery_hknpWorld {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hknpShapeSignals;
class hknpCollisionQueryCollector;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId(const hknpMaterialId& other) : m_value(other.m_value) {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf* m_shapeToWorld;
    const hknpShapeKeyMask* m_shapeKeyMask;
    float m_shapeConvexRadius;
    hkUint32 m_shapeIsScaled;
    hkUint32 m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    const hknpShape* m_shape;
    float m_maxDistance;
    const hknpBody* m_body;
};

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[1];
};

class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);

namespace
{
// src: PC_PDB_2019 0x1414d0780
void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}
}   // namespace ns_dispatchClosestPointsQuery_hknpWorld

// @f4 0x1414d0920  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:129
void dispatchShapeCastQuery_hknpWorld(int64_t a1,int64_t *a2,int64_t *a3,uint64_t *a4, int64_t *a5,uint16_t *a6,uint64_t *a7,uint64_t a8, char a9,uint64_t a10,uint64_t a11)
{
    int v1;
    int64_t *v2;
    char v3;
    int v4;
    uint64_t v5;
    struct { uint16_t f0 [2]; uint32_t f1; uint64_t f2; uint64_t f3; uint64_t f4; uint64_t f5; uint32_t f6; int64_t *f7; } m_s98;
    struct { uint16_t f0 [2]; uint32_t f1; int64_t f2; uint64_t f3; uint64_t f4; uint64_t f5; uint32_t f6; int64_t f7; } m_s60;

    v2 = (int64_t *)*a3;
    if (v2 != (int64_t *)0x0) {
        m_s60.f0[0] = (uint16_t)a3[1];
        m_s60.f1 = *(uint32_t *)((int64_t)a3 + 0xc);
        m_s60.f2 = a3[2];
        m_s60.f3 = *a4;
        m_s60.f4 = a4[1];
        m_s60.f5 = a4[2];
        m_s60.f6 = *(uint32_t *)(a4 + 3);
        m_s60.f7 = a3[4];
        m_s98.f0[0] = *a6;
        m_s98.f1 = *(uint32_t *)(a6 + 2);
        m_s98.f2 = *(uint64_t *)(a6 + 4);
        m_s98.f3 = *a7;
        m_s98.f4 = a7[1];
        m_s98.f5 = a7[2];
        m_s98.f6 = *(uint32_t *)(a7 + 3);
        m_s98.f7 = a5;
        v3 = (*(char (**)(int64_t *, uint64_t, bool, uint16_t *, uint16_t *))(*v2 + 0x28))(v2,2,a9 == '\0',m_s60.f0,m_s98.f0);
        if (v3 == '\0') {
            return;
        }
    }
    v5 = (*(uint64_t (**)(int64_t *))(*(int64_t *)a3[4] + 0x20))((int64_t *)a3[4]);
    v1 = *(int *)(*a2 + (int64_t)(int)v5 * 4);
    v4 = (*(int (**)(int64_t *))(*a5 + 0x20))(a5);
    (*(void (**)(int64_t *, int64_t *, uint64_t *, int64_t *, uint16_t *, uint64_t *, uint64_t, char, uint64_t, uint64_t))(a1 + ((int64_t)*(int *)(*a2 + (int64_t)v4 * 4) + (int64_t)v1 * 0xb) * 8))(a2,a3,a4,a5,a6,a7,a8,a9,a10,a11);
    return;
}

// @f4 0x1414d0ad0  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hknpBodyIdPair_expandBy {
struct Buffer {
    uint64_t* data;
    int32_t count;
    int32_t capacity;
};

extern "C" void hkArrayUtil_reserve(uint32_t* amount, void* source, Buffer* buffer, int32_t requiredCapacity, int32_t elementSize);

uint64_t* hkArrayBase_hknpBodyIdPair_expandBy(Buffer* object, void* alloc, uint32_t count)
{
    int64_t index = object->count;
    int32_t capacity = object->capacity & 0x3fffffff;
    int32_t required = (int32_t)(index + count);
    if (capacity < required) {
        capacity += capacity;
        if (required < capacity) required = capacity;
        uint32_t newCount;
        hkArrayUtil_reserve(&newCount, alloc, object, required, 8);
    }
    uint64_t* data = object->data;
    object->count += (int32_t)count;
    return data + index;
}
}   // namespace ns_hkArrayBase_hknpBodyIdPair_expandBy

// @f4 0x1414d0b40  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkTaskGraph_TaskInfo_expandOne {
struct TaskInfo
{
    uint64_t unknown000;
    uint8_t unknown008[8];
};

struct Array
{
    TaskInfo* entries;
    int32_t count;
    int32_t capacity;
};

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

TaskInfo* hkArrayBase_hkTaskGraph_TaskInfo_expandOne(Array* array, void* alloc)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, sizeof(TaskInfo));
    TaskInfo* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->unknown000 = 0;
    return array->entries + array->count++;
}
}   // namespace ns_hkArrayBase_hkTaskGraph_TaskInfo_expandOne

// @f4 0x1414d0ba0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkMassElement_expandOne {
// Reference: saved FNV Havok inertia-tensor expandOne helper. Target 144-byte record and vector constants independently bound; field8 remains untouched.
extern const __m128 g_vectorfConstants_29_m128_f32_0,g_vectorfConstants_30_m128_f32_0,g_vectorfConstants_31_m128_f32_0;
struct Vector {__m128 value;Vector(){}Vector(__m128 v):value(v){}Vector& operator=(const Vector& other){value=other.value;return *this;}};
struct Matrix {Vector first,second,third,translation;void Reset(){first=Vector(g_vectorfConstants_29_m128_f32_0);second=Vector(g_vectorfConstants_30_m128_f32_0);third=Vector(g_vectorfConstants_31_m128_f32_0);translation=Vector(_mm_setzero_ps());}};
struct hkMassElement {void* field0;void* field8;__m128 field10,field20,field30,field40;Matrix matrix;hkMassElement(){memset(&field0,0,sizeof(field0));__m128 zero=_mm_setzero_ps();field10=zero;field20=zero;field30=zero;field40=zero;matrix.Reset();}};
struct Heap;struct Array;extern void hkArrayUtil_reserveMore(Heap*,Array*,int);
struct Array {hkMassElement* data;int count,capacity;hkMassElement& hkArrayBase_hkMassElement_expandOne(Heap&);};
hkMassElement& Array::hkArrayBase_hkMassElement_expandOne(Heap& alloc){if(count==(capacity&0x3fffffff))hkArrayUtil_reserveMore(&alloc,this,sizeof(hkMassElement));hkMassElement* p=data+count;::new(p)hkMassElement;return data[count++];}
}   // namespace ns_hkArrayBase_hkMassElement_expandOne

// @f4 0x1414d0c40  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal1_hknpWorld_fire {
struct VisitContext;
struct TaggedNode;

struct TaggedLink {
    union {
        uintptr_t bits;
        uint8_t flags;
    };

    TaggedNode* Node() const {
        return reinterpret_cast<TaggedNode*>(bits & ~uintptr_t(3));
    }

    bool IsRemoved() const {
        return (flags & 3) != 0;
    }

    void SetNode(TaggedNode* node) {
        bits = reinterpret_cast<uintptr_t>(node) | (static_cast<uint32_t>(bits) & 3);
    }

    void BeginVisit() {
        bits &= ~uintptr_t(2);
        bits |= 1;
    }

    void EndVisit() {
        bits &= ~uintptr_t(3);
    }
};

struct TaggedNode {
    virtual ~TaggedNode();
    virtual void Reset();
    virtual void Visit(VisitContext* context);
    TaggedLink next;
};

struct TaggedList {
    TaggedLink head;
    void hkSignal1_hknpWorld_fire(VisitContext* context);
};

void TaggedList::hkSignal1_hknpWorld_fire(VisitContext* p0) {
    head.BeginVisit();
    TaggedLink* link = &head;
    TaggedNode* node = link->Node();
    while (node) {
        TaggedNode* next = node->next.Node();
        if (node->next.IsRemoved()) {
            delete node;
            link->SetNode(next);
        } else {
            node->Visit(p0);
            if (node->next.IsRemoved()) {
                delete node;
                link->SetNode(next);
            } else {
                link = &node->next;
            }
        }
        node = next;
    }
    head.EndVisit();
}
}   // namespace ns_hkSignal1_hknpWorld_fire

// @f4 0x1414d0d10  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal2_hknpWorld_hknpStepInput_fire {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hknpStepInput_fire(uint64_t* head, void* p0, void* p1)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, p0, p1);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hknpStepInput_fire

// @f4 0x1414d0de0  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal2_hknpWorld_hknpBodyManager_fire {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hknpBodyManager_fire(uint64_t* head, void* p0, void* p1)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, p0, p1);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hknpBodyManager_fire

// @f4 0x1414d0eb0  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal2_hknpWorld_hknpConstraintManager_fire {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hknpConstraintManager_fire(uint64_t* head, void* p0, void* p1)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, p0, p1);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hknpConstraintManager_fire

// @f4 0x1414d0f80  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal2_hknpWorld_hknpMotionManager_fire {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hknpMotionManager_fire(uint64_t* head, void* p0, void* p1)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, p0, p1);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hknpMotionManager_fire

// @f4 0x1414d1050  Havok/common/base/types/hkSignalSlots.hxx:124
struct ListNode_1414d1050;

struct ListNodeVtbl_1414d1050 {
    void* (*unk00)(ListNode_1414d1050* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_1414d1050* self, void* a, void* b);
};

struct ListNode_1414d1050 {
    ListNodeVtbl_1414d1050* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hknpSolverData_fire(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_1414d1050* node = (ListNode_1414d1050*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_1414d1050*)next;
    }
    *head &= ~(uint64_t)3;
}

// @f4 0x1414d1120  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal2_fire_hknpWorld {
class hknpWorld;

struct ConstraintHandle
{
    uint32_t value;
};

// A connected receiver; the low two bits of next mark it for removal.
class SignalSlot
{
public:
    virtual ~SignalSlot();
    virtual void MatchesTarget();
    virtual void Call(hknpWorld* world, ConstraintHandle handle);

    bool IsRemoved() const { return (static_cast<uint8_t>(next) & 3) != 0; }

    uintptr_t next;  // 08
};

// The low bit of slots marks a signal that is firing, the second one a slot list changed while firing.
class ConstraintSignal
{
public:
    void hkSignal2_fire_hknpWorld(hknpWorld* world, ConstraintHandle handle);

    uintptr_t slots;  // 00
};

void ConstraintSignal::hkSignal2_fire_hknpWorld(hknpWorld* p0, ConstraintHandle p1)
{
    slots &= ~uintptr_t(2);
    slots |= 1;
    uintptr_t* link = &slots;
    SignalSlot* slot = reinterpret_cast<SignalSlot*>(slots & ~uintptr_t(3));
    while (slot) {
        SignalSlot* next = reinterpret_cast<SignalSlot*>(slot->next & ~uintptr_t(3));
        if (slot->IsRemoved()) {
            delete slot;
            *link = (*link & 3) | reinterpret_cast<uintptr_t>(next);
        } else {
            slot->Call(p0, p1);
            if (slot->IsRemoved()) {
                delete slot;
                *link = (*link & 3) | reinterpret_cast<uintptr_t>(next);
            } else {
                link = &slot->next;
            }
        }
        slot = next;
    }
    slots &= ~uintptr_t(3);
}
}   // namespace ns_hkSignal2_fire_hknpWorld

// @f4 0x1414d1200  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal2_hknpWorld_hknpMotionId_fire {
// hkSignal2_hknpWorld_hknpMotionId_fire: fires a Havok two-argument signal: while the slot list is marked in use, each subscribed slot is
// called with the two arguments, and a slot that is unsubscribed, before or by its call, is deleted and unlinked.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them. The
// first argument is a world (RTTI name); the second is a 32-bit id passed by value as a small struct (an id handle in
// the SDK's style; which id it is cannot be told from this code), which is what keeps it in its stack slot.

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }
    __forceinline void setInt(ITYPE p) { m_ptrAndInt = reinterpret_cast<uintptr_t>(getPtr()) | static_cast<uintptr_t>(p); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline virtual ~hkSlot() {}
    __forceinline uint32_t hasNoSubscription() const { return (uint32_t)m_next.getInt(); }
    __forceinline hkSlot* getNext() const { return m_next.getPtr(); }
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot* getSlots() const { return m_slots.getPtr(); }

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    // Fires the signal (the SDK's fire, with its inline _fire).
    void hkSignal2_hknpWorld_hknpMotionId_fire(P0 p0, P1 p1) { _fire(p0, p1); }

    __forceinline void _fire(P0 p0, P1 p1)
    {
        // lock the list so that a slot unsubscribed during a call is not deleted at once
        m_slots.setInt(1);

        SlotList* prev = &m_slots;
        for (hkSlot* slot = getSlots(); slot;)
        {
            hkSlot* next = slot->getNext();
            if (slot->hasNoSubscription())
            {
                delete slot;
                prev->setPtr(next);
            }
            else
            {
                ((Slot*)slot)->call(p0, p1);

                // the slot may have been unsubscribed during the call
                if (slot->hasNoSubscription())
                {
                    delete slot;
                    prev->setPtr(next);
                }
                else
                {
                    prev = &slot->m_next;
                }
            }
            slot = next;
        }

        // unlock the list
        m_slots.setInt(0);
    }
};

// A 32-bit id passed by value (own stand-in).
struct ObjectId
{
    unsigned int m_value;
};

class hknpWorld;   // src: RTTI

template void hkSignal2<hknpWorld*, ObjectId>::hkSignal2_hknpWorld_hknpMotionId_fire(hknpWorld* p0, ObjectId p1);
}   // namespace ns_hkSignal2_hknpWorld_hknpMotionId_fire

// @f4 0x1414d12e0  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal3_hknpWorld_hknpBodyCinfo_hknpBodyId_fire {
class hknpWorld;
struct hknpBodyCinfo;

struct hknpBodyId {
    unsigned int m_serialAndIndex;
};

struct hkSlot;

struct hkSlotPtr {
    union {
        unsigned long long m_ptr;
        unsigned char m_flags;
    };

    hkSlot* getPtr() const { return reinterpret_cast<hkSlot*>(m_ptr & ~3ULL); }
    void setPtr(hkSlot* p) { m_ptr = (m_ptr & 3ULL) | reinterpret_cast<unsigned long long>(p); }
    bool hasFlags() const { return (m_flags & 3) != 0; }
};

struct hkSlot {
    virtual ~hkSlot() {}
    virtual void match() {}
    hkSlotPtr m_next;
};

template <typename P0, typename P1, typename P2>
class hkSignal3 {
public:
    struct Slot : public hkSlot {
        virtual void call(P0 p0, P1 p1, P2 p2) = 0;
    };

    hkSlotPtr m_slots;

    void _fire(P0 p0, P1 p1, P2 p2);
};

// src: PC_PDB_2019 0x1414d12e0
template <>
void hkSignal3<hknpWorld*, const hknpBodyCinfo*, hknpBodyId>::_fire(
    hknpWorld* p0, const hknpBodyCinfo* p1, hknpBodyId p2) {
    m_slots.m_ptr &= ~2ULL;
    m_slots.m_ptr |= 1ULL;

    hkSlotPtr* prevPtr = &m_slots;
    Slot* slot = static_cast<Slot*>(m_slots.getPtr());
    while (slot) {
        Slot* nextSlot = static_cast<Slot*>(slot->m_next.getPtr());
        if (slot->m_next.hasFlags()) {
            delete slot;
            prevPtr->setPtr(nextSlot);
        } else {
            slot->call(p0, p1, p2);
            if (slot->m_next.hasFlags()) {
                delete slot;
                prevPtr->setPtr(nextSlot);
            } else {
                prevPtr = &slot->m_next;
            }
        }
        slot = nextSlot;
    }

    m_slots.m_ptr &= ~3ULL;
}
}   // namespace ns_hkSignal3_hknpWorld_hknpBodyCinfo_hknpBodyId_fire

// @f4 0x1414d13c0  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal3_hknpWorld_hknpMotionCinfo_hknpMotionId_fire {
class Observer;
struct TaggedLink
{
    uintptr_t value;

    Observer* Get() const { return reinterpret_cast<Observer*>(value & ~uintptr_t(3)); }
    bool IsMarked() const { return (*reinterpret_cast<const unsigned char*>(&value) & 3) != 0; }

    void Replace(Observer* observer)
    {
        value = (value & 3) | reinterpret_cast<uintptr_t>(observer);
    }
};

struct EventSender;
struct EventData;
struct hknpMotionId { uint32_t code; };

class Observer
{
public:
    virtual ~Observer();
    virtual void Reset();
    virtual void Notify(EventSender* sender, EventData* event, hknpMotionId reason);
    TaggedLink next;
};

struct ObserverList
{
    TaggedLink head;

    void hkSignal3_hknpWorld_hknpMotionCinfo_hknpMotionId_fire(EventSender* sender, EventData* event, hknpMotionId reason);
};

void ObserverList::hkSignal3_hknpWorld_hknpMotionCinfo_hknpMotionId_fire(EventSender* p0, EventData* p1, hknpMotionId p2)
{
    head.value &= ~uintptr_t(2);
    head.value |= 1;

    TaggedLink* link = &head;
    Observer* observer = head.Get();
    while (observer)
    {
        Observer* next = observer->next.Get();
        if (observer->next.IsMarked())
        {
            delete observer;
            link->Replace(next);
        }
        else
        {
            const hknpMotionId& eventReason = p2;
            observer->Notify(p0, p1, eventReason);
            if (observer->next.IsMarked())
            {
                delete observer;
                link->Replace(next);
            }
            else
            {
                link = &observer->next;
            }
        }
        observer = next;
    }
    head.value &= ~uintptr_t(3);
}
}   // namespace ns_hkSignal3_hknpWorld_hknpMotionCinfo_hknpMotionId_fire

// @f4 0x1414d14a0  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal3_fire_hknpWorld {
// hkSignal3_fire: fires a Havok three-argument signal: while the slot list is marked in use, each subscribed slot is
// called with the three arguments, and a slot that is unsubscribed, before or by its call, is deleted and unlinked.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them. The
// signal is taken as the three-argument one the RTTI names (a world, a constraint description and a constraint id
// handle, hkHandle.h); the id's by-value handle is what keeps the third argument in memory.

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }
    __forceinline void setInt(ITYPE p) { m_ptrAndInt = reinterpret_cast<uintptr_t>(getPtr()) | static_cast<uintptr_t>(p); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline virtual ~hkSlot() {}
    __forceinline uint32_t hasNoSubscription() const { return (uint32_t)m_next.getInt(); }
    __forceinline hkSlot* getNext() const { return m_next.getPtr(); }
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot* getSlots() const { return m_slots.getPtr(); }

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the three-argument signal)
template <typename P0, typename P1, typename P2>
struct hkSignal3 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1, P2 p2) = 0;
    };

    // Fires the signal (the SDK's fire, with its inline _fire).
    void hkSignal3_fire(P0 p0, P1 p1, P2 p2) { _fire(p0, p1, p2); }

    __forceinline void _fire(P0 p0, P1 p1, P2 p2)
    {
        // lock the list so that a slot unsubscribed during a call is not deleted at once
        m_slots.setInt(1);

        SlotList* prev = &m_slots;
        for (hkSlot* slot = getSlots(); slot;)
        {
            hkSlot* next = slot->getNext();
            if (slot->hasNoSubscription())
            {
                delete slot;
                prev->setPtr(next);
            }
            else
            {
                ((Slot*)slot)->call(p0, p1, p2);

                // the slot may have been unsubscribed during the call
                if (slot->hasNoSubscription())
                {
                    delete slot;
                    prev->setPtr(next);
                }
                else
                {
                    prev = &slot->m_next;
                }
            }
            slot = next;
        }

        // unlock the list
        m_slots.setInt(0);
    }
};


// src: RTTI (type names, from the slot vtable of this signal)
class hknpWorld;
class hknpConstraintCinfo;
typedef hkHandle<unsigned int, 0x7FFFFFFF, hknpConstraintIdDiscriminant> hknpConstraintId;

template void hkSignal3<hknpWorld*, const hknpConstraintCinfo*, hknpConstraintId>::hkSignal3_fire(hknpWorld* p0, const hknpConstraintCinfo* p1, hknpConstraintId p2);
}   // namespace ns_hkSignal3_fire_hknpWorld

// @f4 0x1414d1580  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal3_hknpWorld_hknpBodyId_hknpBodyId_fire {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class hknpWorld;

class hkSlotBase
{
public:
    virtual ~hkSlotBase();
    virtual void Dummy1();
    virtual void fire_1414d1580(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2);

    uintptr_t m_next;   // 0x08 (low bits: flags)
    bool IsFlagged() const { return ((uint32_t)m_next & 3) != 0; }
};

template <class A, class B, class C>
class hkSignal3
{
public:
    void fire_1414d1580(A p0, B p1, C p2);

    uintptr_t m_slots;      // low bits: flags
};

// src: PC_PDB_2019 0x1414d1580
template <>
void hkSignal3<hknpWorld*, hknpBodyId, hknpBodyId>::fire_1414d1580(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2)
{
    m_slots = (m_slots & ~(uintptr_t)2) | 1;
    uintptr_t* link = &m_slots;
    hkSlotBase* slot = (hkSlotBase*)(m_slots & ~(uintptr_t)3);
    while (slot)
    {
        hkSlotBase* next = (hkSlotBase*)(slot->m_next & ~(uintptr_t)3);
        if (slot->IsFlagged())
        {
            delete slot;
            *link = (*link & 3) | (uintptr_t)next;
        }
        else
        {
            slot->fire_1414d1580(p0, p1, p2);
            if (slot->IsFlagged())
            {
                delete slot;
                *link = (*link & 3) | (uintptr_t)next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        slot = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace ns_hkSignal3_hknpWorld_hknpBodyId_hknpBodyId_fire

// @f4 0x1414d1650  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal3_hknpWorld_hknpBodyId_hknpMotionId_fire {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hknpWorld;

class hkSlotBase
{
public:
    virtual ~hkSlotBase();
    virtual void Dummy1();
    virtual void fire_1414d1650(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2);

    uintptr_t m_next;   // 0x08 (low bits: flags)
    bool IsFlagged() const { return ((uint32_t)m_next & 3) != 0; }
};

template <class A, class B, class C>
class hkSignal3
{
public:
    void fire_1414d1650(A p0, B p1, C p2);

    uintptr_t m_slots;      // low bits: flags
};

// src: PC_PDB_2019 0x1414d1650
template <>
void hkSignal3<hknpWorld*, hknpBodyId, hknpBodyId>::fire_1414d1650(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2)
{
    m_slots = (m_slots & ~(uintptr_t)2) | 1;
    uintptr_t* link = &m_slots;
    hkSlotBase* slot = (hkSlotBase*)(m_slots & ~(uintptr_t)3);
    while (slot)
    {
        hkSlotBase* next = (hkSlotBase*)(slot->m_next & ~(uintptr_t)3);
        if (slot->IsFlagged())
        {
            delete slot;
            *link = (*link & 3) | (uintptr_t)next;
        }
        else
        {
            slot->fire_1414d1650(p0, p1, p2);
            if (slot->IsFlagged())
            {
                delete slot;
                *link = (*link & 3) | (uintptr_t)next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        slot = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace ns_hkSignal3_hknpWorld_hknpBodyId_hknpMotionId_fire

// @f4 0x1414d17d0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:1009
namespace ns_initializeGetClosestPoints_hknpWorld {
// Fills a square table of handler pointers: defaults first, then entries enabled by the type mask.
struct HandlerTable {
    void* entry[11][11];
};

extern char notImplementedClosestPoints_hknpWorld;
extern char hknpClosestPointFuncs_convexVsCompressedMesh_hknpWorld;
extern char hknpClosestPointFuncs_convexVsExternMesh_hknpWorld;
extern char hknpClosestPointFuncs_convexVsStaticCompound_hknpWorld;
extern char hknpClosestPointFuncs_convexVsDynamicCompound_hknpWorld;
extern char hknpClosestPointFuncs_convexVsHeightField_hknpWorld;
extern char hknpClosestPointFuncs_compressedMeshVsCompressedMesh_hknpWorld;
extern char hknpClosestPointFuncs_heightFieldVsCompressedMesh_hknpWorld;
extern char hknpClosestPointFuncs_heightFieldVsHeightfield_hknpWorld;
extern char nopClosestPoints_hknpWorld;
extern char hknpClosestPointFuncs_convexVsConvex_hknpWorld;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_hknpWorld;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_hknpWorld;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_hknpWorld;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_hknpWorld;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_hknpWorld;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_hknpWorld;
extern char hknpClosestPointFuncs_externMeshVsShape_hknpWorld;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_hknpWorld;
extern char hknpClosestPointFuncs_compoundVsShape_hknpWorld;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_hknpWorld;
extern char hknpClosestPointFuncs_compoundVsCompound_hknpWorld;
extern char unwrapMaskedShapeClosestPointsFunc_0_hknpWorld;
extern char unwrapMaskedShapeClosestPointsFunc_1_hknpWorld;
extern char unwrapLodShapeClosestPointsFunc_0_hknpWorld;
extern char unwrapLodShapeClosestPointsFunc_1_hknpWorld;
extern char unwrapScaledConvexShapeClosestPointsFunc_0_hknpWorld;
extern char unwrapScaledConvexShapeClosestPointsFunc_1_hknpWorld;
extern char unwrapMaskedShapeClosestPointsFunc_2_hknpWorld;
extern char unwrapLodShapeClosestPointsFunc_2_hknpWorld;
extern char unwrapScaledConvexShapeClosestPointsFunc_2_hknpWorld;

inline void RegisterEntry(unsigned int mask, HandlerTable* table, int a, int b, void* fn)
{
    int bits = (1 << a) | (1 << b);
    if ((mask & bits) == bits) {
        table->entry[a][b] = fn;
    }
}

void initializeGetClosestPoints_hknpWorld(unsigned int shapeMask, HandlerTable* dispatchTable)
{
    for (int row = 0; row < 11; ++row) {
        for (int column = 0; column < 11; ++column) {
            RegisterEntry(0xFFFFFFFFu, dispatchTable, row, column, &notImplementedClosestPoints_hknpWorld);
        }
        dispatchTable->entry[row][0] = &nopClosestPoints_hknpWorld;
        dispatchTable->entry[0][row] = &nopClosestPoints_hknpWorld;
    }
    RegisterEntry(shapeMask, dispatchTable, 1, 1, &hknpClosestPointFuncs_convexVsConvex_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 1, 2, &hknpClosestPointFuncs_convexVsCompressedMesh_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 2, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 1, 3, &hknpClosestPointFuncs_convexVsExternMesh_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 3, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 1, 4, &hknpClosestPointFuncs_convexVsStaticCompound_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 4, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 1, 5, &hknpClosestPointFuncs_convexVsDynamicCompound_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 5, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 1, 6, &hknpClosestPointFuncs_convexVsHeightField_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 6, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 2, 2, &hknpClosestPointFuncs_compressedMeshVsCompressedMesh_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 6, 2, &hknpClosestPointFuncs_heightFieldVsCompressedMesh_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 2, 6, &hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 6, 6, &hknpClosestPointFuncs_heightFieldVsHeightfield_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 3, 3, &hknpClosestPointFuncs_externMeshVsShape_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 3, 2, &hknpClosestPointFuncs_externMeshVsShape_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 2, 3, &hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 3, 6, &hknpClosestPointFuncs_externMeshVsShape_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 6, 3, &hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 4, 2, &hknpClosestPointFuncs_compoundVsShape_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 2, 4, &hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 4, 3, &hknpClosestPointFuncs_compoundVsShape_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 3, 4, &hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 4, 6, &hknpClosestPointFuncs_compoundVsShape_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 6, 4, &hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 4, 4, &hknpClosestPointFuncs_compoundVsCompound_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 4, 5, &hknpClosestPointFuncs_compoundVsCompound_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 5, 2, &hknpClosestPointFuncs_compoundVsShape_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 2, 5, &hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 5, 3, &hknpClosestPointFuncs_compoundVsShape_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 3, 5, &hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 5, 4, &hknpClosestPointFuncs_compoundVsCompound_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 5, 5, &hknpClosestPointFuncs_compoundVsCompound_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 5, 6, &hknpClosestPointFuncs_compoundVsShape_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 6, 5, &hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_hknpWorld);
    for (int index = 0; index < 11; ++index) {
        RegisterEntry(shapeMask, dispatchTable, 8, index, &unwrapMaskedShapeClosestPointsFunc_0_hknpWorld);
        RegisterEntry(shapeMask, dispatchTable, index, 8, &unwrapMaskedShapeClosestPointsFunc_1_hknpWorld);
        RegisterEntry(shapeMask, dispatchTable, 7, index, &unwrapLodShapeClosestPointsFunc_0_hknpWorld);
        RegisterEntry(shapeMask, dispatchTable, index, 7, &unwrapLodShapeClosestPointsFunc_1_hknpWorld);
        RegisterEntry(shapeMask, dispatchTable, 9, index, &unwrapScaledConvexShapeClosestPointsFunc_0_hknpWorld);
        RegisterEntry(shapeMask, dispatchTable, index, 9, &unwrapScaledConvexShapeClosestPointsFunc_1_hknpWorld);
    }
    RegisterEntry(shapeMask, dispatchTable, 8, 8, &unwrapMaskedShapeClosestPointsFunc_2_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 7, 7, &unwrapLodShapeClosestPointsFunc_2_hknpWorld);
    RegisterEntry(shapeMask, dispatchTable, 9, 9, &unwrapScaledConvexShapeClosestPointsFunc_2_hknpWorld);
}
}   // namespace ns_initializeGetClosestPoints_hknpWorld

// @f4 0x1414d1ba0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:1090
namespace ns_initializeShapeCast_hknpWorld {
extern "C" {
void notImplementedShapeCast_hknpWorld();
void nopShapeCast_hknpWorld();
void hknpCastShapeFuncs_castShapeConvex_hknpWorld();
void hknpCastShapeFuncs_shapeCastFlipped_hknpHeightFieldShape_hknpWorld();
void hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_hknpWorld();
void hknpCastShapeFuncs_shapeCastFlipped_hknpCompressedMeshShape_hknpWorld();
void hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_hknpWorld();
void hknpCastShapeFuncs_shapeCastFlipped_hknpExternMeshShape_hknpWorld();
void hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_hknpWorld();
void hknpCastShapeFuncs_shapeCastFlipped_hknpStaticCompoundShape_hknpWorld();
void hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_hknpWorld();
void hknpCastShapeFuncs_shapeCastFlipped_hknpDynamicCompoundShape_hknpWorld();
void hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_hknpWorld();
void unwrapMaskedShapeShapeCastFunc_0_hknpWorld();
void unwrapMaskedShapeShapeCastFunc_1_hknpWorld();
void unwrapLodShapeShapeCastFunc_0_hknpWorld();
void unwrapLodShapeShapeCastFunc_1_hknpWorld();
void unwrapScaledConvexShapeShapeCastFunc_0_hknpWorld();
void unwrapScaledConvexShapeShapeCastFunc_1_hknpWorld();
void unwrapMaskedShapeShapeCastFunc_2_hknpWorld();
void unwrapLodShapeShapeCastFunc_2_hknpWorld();
void unwrapScaledConvexShapeShapeCastFunc_2_hknpWorld();
}

typedef void (*DispatchFn_1414d1ba0)();

struct DispatchTable_1414d1ba0 {
    DispatchFn_1414d1ba0 entries[11][11];

    inline void set(int mask, int a, int b, DispatchFn_1414d1ba0 fn) {
        int req = (1 << a) | (1 << b);
        if ((mask & req) == req) {
            entries[a][b] = fn;
        }
    }

    inline void setSymmetric(int mask, int a, int b, DispatchFn_1414d1ba0 fnAB, DispatchFn_1414d1ba0 fnBA) {
        set(mask, a, b, fnAB);
        set(mask, b, a, fnBA);
    }
};

static __forceinline void SetCastBlock_1414d1ba0(int shapeMask, DispatchTable_1414d1ba0& table, int col, DispatchFn_1414d1ba0 fnPair1, DispatchFn_1414d1ba0 fnCol) {
    int bit = 1 << col;
    if (shapeMask & bit) {
        for (int i = 0; i < 10; ++i) {
            if (i == 1) {
                table.set(shapeMask, col, 1, fnPair1);
            }
            table.set(shapeMask, i, col, fnCol);
        }
    }
}

// Initializes the 11x11 Havok shape-cast dispatch table from the enabled shape type bitmask.
// src: reasoned name
void InitializeCastShapeFunctions_1414d1ba0(int shapeMask, DispatchTable_1414d1ba0& dispatchTable) {
    for (int i = 0; i < 11; ++i) {
        for (int j = 0; j < 11; ++j) {
            dispatchTable.set(-1, i, j, notImplementedShapeCast_hknpWorld);
        }
        dispatchTable.set(-1, i, 0, nopShapeCast_hknpWorld);
        dispatchTable.set(-1, 0, i, nopShapeCast_hknpWorld);
    }
    dispatchTable.set(shapeMask, 1, 1, hknpCastShapeFuncs_castShapeConvex_hknpWorld);

    SetCastBlock_1414d1ba0(shapeMask, dispatchTable, 6, hknpCastShapeFuncs_shapeCastFlipped_hknpHeightFieldShape_hknpWorld, hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_hknpWorld);
    SetCastBlock_1414d1ba0(shapeMask, dispatchTable, 2, hknpCastShapeFuncs_shapeCastFlipped_hknpCompressedMeshShape_hknpWorld, hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_hknpWorld);
    SetCastBlock_1414d1ba0(shapeMask, dispatchTable, 3, hknpCastShapeFuncs_shapeCastFlipped_hknpExternMeshShape_hknpWorld, hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_hknpWorld);
    SetCastBlock_1414d1ba0(shapeMask, dispatchTable, 4, hknpCastShapeFuncs_shapeCastFlipped_hknpStaticCompoundShape_hknpWorld, hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_hknpWorld);
    SetCastBlock_1414d1ba0(shapeMask, dispatchTable, 5, hknpCastShapeFuncs_shapeCastFlipped_hknpDynamicCompoundShape_hknpWorld, hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_hknpWorld);

    for (int i = 0; i < 11; ++i) {
        dispatchTable.setSymmetric(shapeMask, 8, i, unwrapMaskedShapeShapeCastFunc_0_hknpWorld, unwrapMaskedShapeShapeCastFunc_1_hknpWorld);
        dispatchTable.setSymmetric(shapeMask, 7, i, unwrapLodShapeShapeCastFunc_0_hknpWorld, unwrapLodShapeShapeCastFunc_1_hknpWorld);
        dispatchTable.setSymmetric(shapeMask, 9, i, unwrapScaledConvexShapeShapeCastFunc_0_hknpWorld, unwrapScaledConvexShapeShapeCastFunc_1_hknpWorld);
    }
    dispatchTable.set(shapeMask, 8, 8, unwrapMaskedShapeShapeCastFunc_2_hknpWorld);
    dispatchTable.set(shapeMask, 7, 7, unwrapLodShapeShapeCastFunc_2_hknpWorld);
    dispatchTable.set(shapeMask, 9, 9, unwrapScaledConvexShapeShapeCastFunc_2_hknpWorld);
}
}   // namespace ns_initializeShapeCast_hknpWorld

// @f4 0x1414d1ec0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:955
namespace ns_initializeUnwrapClosestPointsFunctions_hknpWorld {
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    enum
    {
        kShapeTypeCount = 11  // reasoned name: row length of the table
    };

    template <class FUNC>
    struct DispatchTable
    {
        FUNC aFunctions[kShapeTypeCount][kShapeTypeCount];  // reasoned name; [shape type A][shape type B]
    };
};

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

void unwrapMaskedShapeClosestPointsFunc_0_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeClosestPointsFunc_1_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_0_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_1_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_0_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_1_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeClosestPointsFunc_2_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_2_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_2_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ShapeCastFunc func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the shape cast dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x1414d1ec0
void initializeUnwrapClosestPointsFunctions(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, unwrapMaskedShapeClosestPointsFunc_0_hknpWorld);
        SetPairFunction(dispatchTable, shapeMask, i, 8, unwrapMaskedShapeClosestPointsFunc_1_hknpWorld);
        SetPairFunction(dispatchTable, shapeMask, 7, i, unwrapLodShapeClosestPointsFunc_0_hknpWorld);
        SetPairFunction(dispatchTable, shapeMask, i, 7, unwrapLodShapeClosestPointsFunc_1_hknpWorld);
        SetPairFunction(dispatchTable, shapeMask, 9, i, unwrapScaledConvexShapeClosestPointsFunc_0_hknpWorld);
        SetPairFunction(dispatchTable, shapeMask, i, 9, unwrapScaledConvexShapeClosestPointsFunc_1_hknpWorld);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, unwrapMaskedShapeClosestPointsFunc_2_hknpWorld);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, unwrapLodShapeClosestPointsFunc_2_hknpWorld);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, unwrapScaledConvexShapeClosestPointsFunc_2_hknpWorld);
}
}
}   // namespace ns_initializeUnwrapClosestPointsFunctions_hknpWorld

// @f4 0x1414d1ff0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:983
namespace ns_initializeUnwrapShapeCastFunctions_hknpWorld {
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    enum
    {
        kShapeTypeCount = 11  // reasoned name: row length of the table
    };

    template <class FUNC>
    struct DispatchTable
    {
        FUNC aFunctions[kShapeTypeCount][kShapeTypeCount];  // reasoned name; [shape type A][shape type B]
    };
};

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

void unwrapMaskedShapeShapeCastFunc_0_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeShapeCastFunc_1_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_0_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_1_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_0_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_1_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeShapeCastFunc_2_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_2_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_2_hknpWorld(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ShapeCastFunc func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the shape cast dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x1414d1ff0
void initializeUnwrapShapeCastFunctions(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, unwrapMaskedShapeShapeCastFunc_0_hknpWorld);
        SetPairFunction(dispatchTable, shapeMask, i, 8, unwrapMaskedShapeShapeCastFunc_1_hknpWorld);
        SetPairFunction(dispatchTable, shapeMask, 7, i, unwrapLodShapeShapeCastFunc_0_hknpWorld);
        SetPairFunction(dispatchTable, shapeMask, i, 7, unwrapLodShapeShapeCastFunc_1_hknpWorld);
        SetPairFunction(dispatchTable, shapeMask, 9, i, unwrapScaledConvexShapeShapeCastFunc_0_hknpWorld);
        SetPairFunction(dispatchTable, shapeMask, i, 9, unwrapScaledConvexShapeShapeCastFunc_1_hknpWorld);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, unwrapMaskedShapeShapeCastFunc_2_hknpWorld);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, unwrapLodShapeShapeCastFunc_2_hknpWorld);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, unwrapScaledConvexShapeShapeCastFunc_2_hknpWorld);
}
}
}   // namespace ns_initializeUnwrapShapeCastFunctions_hknpWorld

// @f4 0x1414d2210  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_pushBack_2147483647_hknpConstraintIdDiscriminant {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef unsigned int Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack_hkHandle_2(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack_hkHandle_2(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_pushBack_2147483647_hknpConstraintIdDiscriminant

// @f4 0x1414d2350  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpDeactivationState_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hknpDeactivationState_reserve(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hknpDeactivationState_reserve

// @f4 0x1414d23a0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkBlockStreamBase_LinkedRange_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkBlockStreamBase_LinkedRange_reserve(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkBlockStreamBase_LinkedRange_reserve

// @f4 0x1414d23f0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpSolverSumVelocity_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hknpSolverSumVelocity_reserve(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hknpSolverSumVelocity_reserve

// @f4 0x1414d2440  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpSolverVelocity_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hknpSolverVelocity_reserve(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hknpSolverVelocity_reserve

// @f4 0x1414d2490  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hknpDeactivationState_setSize {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_hknpDeactivationState_setSize(hkArray16* self, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArrayBase_hknpDeactivationState_setSize

// @f4 0x1414d24f0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkBlockStreamBase_LinkedRange_setSize {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x1414d24f0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}


class hkBlockStreamBase
{
public:
    struct Block;

    class Range
    {
    public:
        Range() : m_numElements(0) {}

        Block* m_startBlock;
        int    m_startByteLocation;
        int    m_numElements;
    };

    class LinkedRange : public Range
    {
    public:
        LinkedRange() : m_next(0) {}

        LinkedRange* m_next;
        int          m_startBlockNumElements;
    };
};

template void hkArrayBase<hkBlockStreamBase::LinkedRange>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkBlockStreamBase_LinkedRange_setSize

// @f4 0x1414d25c0  Havok/physics/physics/dynamics/world/hknpWorld.inl:336
namespace ns_hknpWorld_accessConstraint {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct WriteAccessGuard
{
    WriteAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireWriteAccess(); }
    ~WriteAccessGuard() throw() { m_check.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_check;
};


typedef hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hknpConstraintId;


class hknpConstraintManager
{
public:
    char pad00[8];
    hknpConstraint* m_constraints;              // 0x08
    char pad10[0x30 - 0x10];
};

class hknpWorld
{
public:
    hknpConstraint& accessConstraint(hknpConstraintId constraintId);

    char pad00[0x120];
    hknpConstraintManager m_constraintManager;  // 0x120
    char pad150[0x690 - 0x150];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 0x1414d25c0
hknpConstraint& hknpWorld::accessConstraint(hknpConstraintId constraintId)
{
    WriteAccessGuard guard(m_threadSafetyCheck);
    {
        ReadAccessGuard readGuard(m_threadSafetyCheck);
    }
    return m_constraintManager.m_constraints[constraintId.m_value];
}
}   // namespace ns_hknpWorld_accessConstraint

// @f4 0x1414d2630  Havok/common/base/thread/task/hkTaskGraph.inl:10
namespace ns_hkTaskGraph_addTask {
// src: PC_PDB_2019 0x1414d2630
// src: Havok Content Tools 2012.1.0

class hkMemoryAllocator {};
class hkTask;

// src: PC_PDB_2019 (hkArrayUtil::_reserveMore, bound in the shared symbol map)
struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int itemSize);
};

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


// src: Havok Content Tools 2012.1.0 (hkReferencedObject layout)
class hkTask {
public:
    void* m_vtable;                 // +0
    unsigned short m_refCount;      // +8
    unsigned short m_flags;         // +0xa

    // src: Havok Content Tools 2012.1.0 (hkReferencedObject::addReference)
    inline void addReference() {
        if (m_flags == 0) return;
        long* ref = (long*)&m_refCount;
        for (;;) {
            long old = *ref;
            long next = (((old + 1) ^ old) & 0xffff) ^ old;
            if (_InterlockedCompareExchange(ref, next, old) == old) break;
        }
    }

    // src: Havok Content Tools 2012.1.0 (hkReferencedObject::removeReference)
    inline void removeReference() {
        if (m_flags == 0) return;
        long* ref = (long*)&m_refCount;
        long next;
        for (;;) {
            long old = *ref;
            next = (((old - 1) ^ old) & 0xffff) ^ old;
            if (_InterlockedCompareExchange(ref, next, old) == old) break;
        }
        if ((unsigned short)next == 0) {
            void** vt = (void**)m_vtable;
            typedef void (__fastcall *DestroyFn)(hkTask*);
            ((DestroyFn)vt[3])(this);
        }
    }
};

struct TaskInfo {
    hkTask* m_task;          // +0
    int m_multiplicity;      // +8
    int m_pad;               // +12
};

struct hkTaskGraph {
    struct TaskIdDiscriminant {};

    TaskInfo* m_tasks_data;        // +0
    int m_tasks_size;                // +8
    int m_tasks_capacityAndFlags;    // +12
    char m_dependencies[16];         // +16

    // src: PC_PDB_2019 0x1414d2630
    hkHandle<unsigned short, 65535, TaskIdDiscriminant> addTask(hkTask* task, int multiplicity);
};

hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>
hkTaskGraph::addTask(hkTask* task, int multiplicity)
{
    hkHandle<unsigned short, 65535, TaskIdDiscriminant> handle;
    handle.m_value = (unsigned short)m_tasks_size;

    if (m_tasks_size == (m_tasks_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, (int)sizeof(TaskInfo));
    }

    TaskInfo* p = m_tasks_data + m_tasks_size;
    if (p) *(void**)p = 0;

    TaskInfo& info = m_tasks_data[m_tasks_size];
    ++m_tasks_size;

    if (task) task->addReference();

    hkTask* old = info.m_task;
    if (old) old->removeReference();

    info.m_task = task;
    info.m_multiplicity = multiplicity;

    return handle;
}
}   // namespace ns_hkTaskGraph_addTask

// @f4 0x1414d28e0  Havok/common/base/container/bitfield/hkBitField.inl:76
namespace ns_hkBitFieldBase_assignAll {
// src: reasoned layout: a counted array of 32-bit values
struct Array {
    unsigned int* data;  // 00
    int count;  // 08
};

// src: reasoned; fills every element with the negated value. Name unknown.
void hkBitFieldBase_assignAll(Array* array, unsigned int bitVal)
{
    unsigned int* p = array->data;
    for (int i = array->count - 1; i >= 0; --i) {
        *p++ = 0u - bitVal;
    }
}
}   // namespace ns_hkBitFieldBase_assignAll

// @f4 0x1414d2990  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_hknpWorldEx {
struct Object
{
    void hkSignal2_MemberSlot_call_hknpWorldEx();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::hkSignal2_MemberSlot_call_hknpWorldEx()
{
    callback(context);
}
}   // namespace ns_hkSignal2_MemberSlot_call_hknpWorldEx

// @f4 0x1414d29a0  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal1_MemberSlot_call_hknpBodyQualityId {

class hknpWorldEx {};

struct BodyQualityMemberSlot
{
    const void* dispatch;
    BodyQualityMemberSlot* next;
    hknpWorldEx* world;
    void (hknpWorldEx::*callback)(hknpBodyQualityId);

    void hkSignal1_MemberSlot_call_hknpBodyQualityId(hknpBodyQualityId quality);
};

void BodyQualityMemberSlot::hkSignal1_MemberSlot_call_hknpBodyQualityId(hknpBodyQualityId p0)
{
    (world->*callback)(p0);
}
}   // namespace ns_hkSignal1_MemberSlot_call_hknpBodyQualityId

// @f4 0x1414d29c0  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal1_MemberSlot_call_hknpMaterialId {
// call: a Havok signal's member slot passes the fired argument on to its subscriber: it calls the subscribed
// method on the subscribed object (the slot's call, vtable slot 2, named by its placeholder here).
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h); private stand-ins of
// those classes until include/ has them. The signal, slot, subscriber and argument types are named by the RTTI of
// this slot's vtable.




// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the one-argument signal)
template <typename P0>
struct hkSignal1 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        // call: calls the subscribed method on the subscribed object.
        void call(P0 p0) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0); }

        METHOD m_method;
    };
};


class __single_inheritance hknpWorldEx;  // src: RTTI

template void hkSignal1<hknpMaterialId>::MemberSlot<hknpWorldEx, void (hknpWorldEx::*)(hknpMaterialId)>::call(hknpMaterialId p0);
}   // namespace ns_hkSignal1_MemberSlot_call_hknpMaterialId

// @f4 0x1414d29e0  Havok/physics/physics/dynamics/simulation/hknpSimulation.h:51
namespace ns_hknpSimulation_checkConsistency {
// src: PC_PDB_2019 0x1414d29e0
class hknpWorld;
class hknpSimulation
{
public:
	virtual void checkConsistency(hknpWorld* world, int checkFlags);
};

void hknpSimulation::checkConsistency(hknpWorld* world, int checkFlags)
{
}
}   // namespace ns_hknpSimulation_checkConsistency

// @f4 0x1414d29f0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkBlockStreamBase_Block_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_hkBlockStreamBase_Block_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_hkBlockStreamBase_Block_clear

// @f4 0x1414d2a00  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_clear_hknpConstraintIdDiscriminant {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear_hkHandle(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_clear_hknpConstraintIdDiscriminant

// @f4 0x1414d2a10  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkTaskGraph_Dependency_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_hkTaskGraph_Dependency_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_hkTaskGraph_Dependency_clear

// @f4 0x1414d2a20  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkTaskGraph_TaskInfo_clear {


namespace hkTaskGraph
{
	struct TaskInfo
	{
		hkReferencedObject* m_ptr;
		char m_pad[8];

		~TaskInfo()
		{
			if (m_ptr != 0)
				m_ptr->removeReference();
			m_ptr = 0;
		}
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x1414d2a20
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkTaskGraph::TaskInfo>;
}   // namespace ns_hkArrayBase_hkTaskGraph_TaskInfo_clear

// @f4 0x1414d2b60  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkBlockStreamBase_Block {
// The heap every array's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_clearAndDeallocate_hkBlockStreamBase(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_clearAndDeallocate_hkBlockStreamBase_Block

// @f4 0x1414d2bc0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkTaskGraph_Dependency_hkContainerHeapAllocator {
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
void hkArray_clearAndDeallocate_hkTaskGraph(ValueBuffer* buffer)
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
}   // namespace ns_hkArray_clearAndDeallocate_hkTaskGraph_Dependency_hkContainerHeapAllocator

// @f4 0x1414d2c20  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkTaskGraph_TaskInfo_hkContainerHeapAllocator_clearAndDeallocate {
// A task held by a graph entry.  The fourth virtual function (vtable slot 3)
// runs when the last reference is released; the two 16-bit counters share one
// 32-bit word.
struct hkTask {
    virtual void fn0();
    virtual void fn1();
    virtual void fn2();
    virtual void onReleased();

    void removeReference() {
        if (m_activeCount == 0) {
            return;
        }
        uint32_t* word = reinterpret_cast<uint32_t*>(&m_refCount);
        for (;;) {
            uint32_t oldWord = *word;
            uint32_t newWord = (oldWord & 0xFFFF0000u) | ((oldWord - 1) & 0xFFFFu);
            if (_InterlockedCompareExchange(word, (long)newWord, (long)oldWord) == (long)oldWord) {
                if (static_cast<uint16_t>(newWord) == 0) {
                    onReleased();
                }
                break;
            }
        }
    }

    uint16_t m_refCount;
    uint16_t m_activeCount;
};

struct TaskInfo {
    hkTask* m_task;
    void* m_owner;
};

// The heap allocator singleton the graph arrays are bound to.
class hkContainerHeapAllocator {
public:
    virtual void fn0();
    virtual void fn1();
    virtual void fn2();
    virtual void fn3();
    virtual void deallocate(void* memory, int bytes);
    virtual void fn5();
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct hkArray {
    TaskInfo* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_hkTaskGraph_TaskInfo_hkContainerHeapAllocator_clearAndDeallocate(hkArray* array) {
    TaskInfo* data = array->m_data;
    for (int i = array->m_size - 1; i >= 0; --i) {
        TaskInfo* info = &data[i];
        if (info->m_task != 0) {
            info->m_task->removeReference();
        }
        info->m_task = 0;
    }
    array->m_size = 0;
    if (array->m_capacityAndFlags >= 0) {
        hkContainerHeapAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.deallocate(array->m_data, (array->m_capacityAndFlags & 0x3fffffff) * 16);
    }
    array->m_data = 0;
    array->m_capacityAndFlags = static_cast<int>(0x80000000u);
}
}   // namespace ns_hkArray_hkTaskGraph_TaskInfo_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1414d2cf0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkMassElement_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x0x
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;



struct Elem
{
	char m_pad[144];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template void hkArray<Elem, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_hkMassElement_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1414d2d50  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpBodyId_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x0x
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

struct Elem
{
	char m_pad[4];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template void hkArray<Elem, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_hknpBodyId_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1414d2db0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpBodyIdPair_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1414d2db0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct BodyIdPair
{
	char m_pad[8];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<BodyIdPair, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_hknpBodyIdPair_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1414d2e10  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_LinkedRange {
// src: PC_PDB_2019 0x1414d2e10
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hkBlockStreamBase
{
	class LinkedRange
	{
		char m_pad[32];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1414d2e10
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1414d2e10
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hkBlockStreamBase::LinkedRange, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_LinkedRange

// @f4 0x1414d2e70  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpSolverSumVelocity {
// src: PC_PDB_2019 0x1414d2e70
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hknpSolverSumVelocity
{
	char m_pad[32];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1414d2e70
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1414d2e70
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hknpSolverSumVelocity

// @f4 0x1414d2ed0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpSolverVelocity_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1414d2ed0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hknpSolverVelocity
{
	char m_pad[32];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1414d2ed0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1414d2ed0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hknpSolverVelocity, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_hknpSolverVelocity_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1414d2fc0  Havok/physics/physics/collide/narrowphase/detector/hknpCollisionDetector.h:43
struct hknpCsContactJacInjector;


void hknpCollisionDetector::collide(hknpSimulationThreadContext const& tl, hknpModifierSharedData const& sharedData, hknpCdBody* cdBodyA, hknpShape const* shapeA, hknpCdBody* cdBodyB, hknpShape const* shapeB, hknpCollisionCache* collisionCache, hknpCsContactJacInjector* jacInjector)
{
}

// @f4 0x1414d3120  Havok/physics/physics/dynamics/body/hknpBodyManager.inl:78
namespace ns_hknpBodyManager_destroyBody {
// src: PC_PDB_2019 0x1414d3120  hknpBodyManager::destroyBody (Havok 2014.1, hknpBodyManager.cpp)



extern hkBool hknpBody_s_isShapeReferenceCountingEnabled;   // shape reference counting enabled

class hknpBody
{
public:
    enum FlagsEnum
    {
        IS_STATIC = 1 << 0,
        IS_DYNAMIC = 1 << 1,
        IS_KEYFRAMED = 1 << 2,
        IS_ACTIVE = 1 << 3,
    };

    hkUint8 m_pad0[0x40];
    hkFlags<FlagsEnum, hkUint32> m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint8 m_pad50[0x90 - 0x50];
};

class hknpBodyManager
{
public:
    struct ScheduledBodyChange
    {
        enum ChangeFlags
        {
            ADD_ACTIVE = 1 << 0,
            ADD_INACTIVE = 1 << 2,
            DESTROY = 1 << 4,
        };
        void clear();

        hknpBodyId m_bodyId;
        hkFlags<ChangeFlags, hkUint16> m_scheduledBodyFlags;
        int m_pendingAddIndex;
    };

    void destroyBody(hknpBodyId bodyId);

    __forceinline ScheduledBodyChange& getOrCreateScheduledBodyChange(hknpBodyId bodyId)
    {
        int& changeIndex = m_scheduledBodyChangeIndices[bodyId.value()];
        if (changeIndex != 0x7fffffff)
        {
            return m_scheduledBodyChanges[changeIndex];
        }
        changeIndex = m_scheduledBodyChanges.getSize();
        ScheduledBodyChange& change = m_scheduledBodyChanges.expandOne();
        change.clear();
        change.m_bodyId = bodyId;
        return change;
    }


    hkUint8 m_pad0[0x10];
    hkArray<hknpBody> m_bodies;
    hkUint8 m_pad20[0x5c - 0x20];
    hkUint32 m_numMarkedBodies;
    hkUint8 m_pad60[0x88 - 0x60];
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;
    hkArray<int> m_scheduledBodyChangeIndices;
};

void hknpBodyManager::destroyBody(hknpBodyId bodyId)
{
    hknpBody& body = m_bodies[bodyId.value()];
    body.m_flags.clear(hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC | hknpBody::IS_KEYFRAMED | hknpBody::IS_ACTIVE);
    if (body.m_shape && hknpBody_s_isShapeReferenceCountingEnabled)
    {
        body.m_shape->removeReference();
    }

    ScheduledBodyChange& change = getOrCreateScheduledBodyChange(bodyId);
    change.m_scheduledBodyFlags.orWith(ScheduledBodyChange::DESTROY);
    m_numMarkedBodies++;
}
}   // namespace ns_hknpBodyManager_destroyBody

// @f4 0x1414d3240  Havok/physics/physics/dynamics/constraint/hknpConstraintManager.inl:63
struct ConstraintId
{
    unsigned int m_value;
};

struct Constraint
{
    ConstraintId id;
    ConstraintId next;
    char pad08[0x30];
};

void hknpConstraint_scalar_deleting_dtor(Constraint*, unsigned int);

struct ConstraintManager
{
    void* m_world;
    Constraint* m_constraintBuffer;
    unsigned int m_capacity;
    char m_constraintBufferIsUserOwned;
    ConstraintId m_firstDestroyedConstraintId;
    ConstraintId m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    ConstraintId m_peakConstraintId;
};

// src: PC_PDB_2019 0x1414d3240
void hknpConstraintManager_destroyConstraint(ConstraintManager* manager, ConstraintId id)
{
    Constraint* constraint = &manager->m_constraintBuffer[id.m_value];
    hknpConstraint_scalar_deleting_dtor(constraint, 0);
    constraint->id.m_value = 0x7fffffff;
    constraint->next = manager->m_firstDestroyedConstraintId;
    (&manager->m_firstDestroyedConstraintId)[0] = id;
    ++manager->m_numDestroyedConstraints;
    --manager->m_numAllocatedConstraints;
}

// @f4 0x1414d3290  Havok/physics/physics/collide/narrowphase/detector/hknpCollisionDetector.h:141
namespace ns_hknpSetShapeKeyACdDetector_destructAndKillJacobian {
class hknpCollisionCacheStream;

class hknpShapeKeyArrayCacheCdDetector {
public:
    virtual void hknpSetShapeKeyACdDetector_destructAndKillJacobian(
        hknpSimulationThreadContext const& tl,
        hknpModifierSharedData const& sharedData,
        hknpCollisionCache* cacheToDestruct,
        hknpCollisionCacheStream* childCdCacheStream,
        hknpCollisionCacheStream* childCdCacheStreamPpu,
        hknpCdBodyBase* __restrict cdBodyA,
        hknpCdBodyBase* __restrict cdBodyB,
        hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 0x1414d3290
void hknpShapeKeyArrayCacheCdDetector::hknpSetShapeKeyACdDetector_destructAndKillJacobian(
    hknpSimulationThreadContext const&,
    hknpModifierSharedData const&,
    hknpCollisionCache*,
    hknpCollisionCacheStream*,
    hknpCollisionCacheStream*,
    hknpCdBodyBase* __restrict,
    hknpCdBodyBase* __restrict,
    hknpCollisionCacheDestructReason::Enum) {}
}   // namespace ns_hknpSetShapeKeyACdDetector_destructAndKillJacobian

// @f4 0x1414d32a0  Havok/physics/physics/collide/narrowphase/detector/hknpCollisionDetector.h:166
class hknpCollisionCacheStream;

class hknpShapeKeyArrayCacheCdDetector
{
public:
    virtual void destructAndKillJacobian(hknpSimulationThreadContext const& tl,
                                         hknpModifierSharedData const& sharedData,
                                         hknpCollisionCache* cacheToDestruct,
                                         hknpCollisionCacheStream* childCdCacheStream,
                                         hknpCollisionCacheStream* childCdCacheStreamPpu,
                                         hknpCdBodyBase* __restrict cdBodyA,
                                         hknpCdBodyBase* __restrict cdBodyB,
                                         hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 0x1414d32a0
void hknpShapeKeyArrayCacheCdDetector::destructAndKillJacobian(hknpSimulationThreadContext const& tl,
                                                               hknpModifierSharedData const& sharedData,
                                                               hknpCollisionCache* cacheToDestruct,
                                                               hknpCollisionCacheStream* childCdCacheStream,
                                                               hknpCollisionCacheStream* childCdCacheStreamPpu,
                                                               hknpCdBodyBase* __restrict cdBodyA,
                                                               hknpCdBodyBase* __restrict cdBodyB,
                                                               hknpCollisionCacheDestructReason::Enum reason)
{
}

// @f4 0x1414d32b0  Havok/physics/physics/dynamics/simulation/hknpSimulationThreadContext.inl:49
namespace ns_hknpSimulationThreadContext_endCommands {
class hkBlockStreamBase
{
public:
    struct Block
    {
        hkUint8 m_header[0x20];         // +0x00
        hkUint8 m_data[0xfe0];          // +0x20
    };
    struct Stream
    {
        void* m_allocator;          // +0x00
        int m_numTotalElements;     // +0x08
    };

    class Writer
    {
    protected:
        void* allocateAndAccessNewBlock();

    public:

        __forceinline void* reserve(int numBytes)
        {
            const int nextLocation = m_currentByteLocation + numBytes;
            if (nextLocation <= 0xfe0)
                return m_currentBlock->m_data + m_currentByteLocation;
            return allocateAndAccessNewBlock();
        }
        __forceinline void advance(int numBytes)
        {
            m_currentByteLocation += numBytes;
            m_currentBlockNumElems++;
        }

        Stream* m_blockStream;          // +0x00
        Block* m_currentBlock;          // +0x08
        int m_currentByteLocation;      // +0x10
        int m_currentBlockNumElems;     // +0x14
    };

    struct Range
    {
        void setEndPoint(const Writer* __restrict it);
        __forceinline bool isEmpty() const { return m_numElements == 0; }
        __forceinline void setStartPoint(const Writer* __restrict it)
        {
            const hkUint16 byteLocation = hkUint16(it->m_currentByteLocation);
            const hkUint16 blockNumElements = hkUint16(it->m_currentBlockNumElems);
            const int numElements = -(it->m_blockStream->m_numTotalElements + it->m_currentBlockNumElems);
            m_startBlock = it->m_currentBlock;
            m_startByteLocation = byteLocation;
            m_startBlockNumElements = blockNumElements;
            m_numElements = numElements;
        }

        Block* m_startBlock;                // +0x00
        hkUint16 m_startByteLocation;       // +0x08
        hkUint16 m_startBlockNumElements;   // +0x0a
        int m_numElements;                  // +0x0c
    };

    struct __declspec(align(16)) LinkedRange : public Range
    {
        __forceinline void appendPersistentRange(Writer* __restrict writer, const LinkedRange& range)
        {
            LinkedRange* __restrict r = (LinkedRange*)writer->reserve(sizeof(LinkedRange));
            *r = range;
            if (isEmpty()) {
                *this = *r;
            } else {
                r->m_next = m_next;
                m_next = r;
            }
            writer->advance(sizeof(LinkedRange));
        }
        LinkedRange* m_next;                // +0x10
    };
};

class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
    hkBlockStreamBase::Writer m_writer;     // +0x10
};

class hknpCommandGrid
{
public:
    __forceinline void addRange(hkBlockStreamBase::Writer& writer, int index, const hkBlockStreamBase::LinkedRange& range)
    {
        hkBlockStreamBase::LinkedRange& entry = m_entries[index];
        if (entry.isEmpty())
            entry = range;
        else
            entry.appendPersistentRange(&writer, range);
    }
    hkBlockStreamBase::LinkedRange* m_entries;
};

class hknpSimulationThreadContext
{
public:
    void endCommands(int gridEntryIndex) const;

    char m_pad[0x3a0];
    hkBlockStreamCommandWriter* m_commandWriter;                    // +0x3a0
    hknpCommandGrid* m_commandGrid;                                 // +0x3a8
    mutable hkBlockStreamBase::LinkedRange m_currentGridEntryRange; // +0x3b0
};

// src: PC_PDB_2019 0x1414d32b0
void hknpSimulationThreadContext::endCommands(int gridEntryIndex) const
{
    hkBlockStreamBase::LinkedRange* range = &m_currentGridEntryRange;
    range->setEndPoint(&m_commandWriter->m_writer);
    hkBlockStreamBase::Writer* writer = &m_commandWriter->m_writer;
    if (!range->isEmpty())
        m_commandGrid->addRange(*writer, gridEntryIndex, *range);
    range->setStartPoint(&m_commandWriter->m_writer);
}
}   // namespace ns_hknpSimulationThreadContext_endCommands

// @f4 0x1414d33e0  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_hknpBodyIdPair_hkContainerHeapAllocator_expandBy {
// hkArray<hknpBodyIdPair, hkContainerHeapAllocator>::expandBy
// src: PDB 1.10.155 0x1414d33e0

struct hknpBodyIdPair
{
    uint32_t bodyId;
    uint32_t pad;
};

class hkMemoryAllocator;


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElements, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArray
{
    hknpBodyIdPair* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hknpBodyIdPair* hkArray_hknpBodyIdPair_hkContainerHeapAllocator_expandBy(hkArray* array, int n)
{
    int oldSize = array->m_size;
    int newSize = oldSize + n;
    if ((array->m_capacityAndFlags & 0x3FFFFFFF) < newSize)
    {
        int grown = (array->m_capacityAndFlags & 0x3FFFFFFF) * 2;
        if (newSize < grown)
            newSize = grown;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, array, newSize, sizeof(hknpBodyIdPair));
    }
    array->m_size += n;
    return array->m_data + oldSize;
}
}   // namespace ns_hkArray_hknpBodyIdPair_hkContainerHeapAllocator_expandBy

// @f4 0x1414d3450  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkTaskGraph_TaskInfo_hkContainerHeapAllocator_expandOne {
class Object;

struct TaskInfo
{
    void* m_task;
    uint64_t unk08;
};

struct PairEntryArray
{
    TaskInfo* data;
    int32_t size;
    uint32_t flags;
};

extern Object hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, PairEntryArray* array, uint32_t count);

TaskInfo* hkArray_hkTaskGraph_TaskInfo_hkContainerHeapAllocator_expandOne(PairEntryArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x10);

    TaskInfo* entry = array->data + array->size;
    if (entry != 0)
        entry->m_task = 0;

    return array->data + array->size++;
}
}   // namespace ns_hkArray_hkTaskGraph_TaskInfo_hkContainerHeapAllocator_expandOne

// @f4 0x1414d34b0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkMassElement_hkContainerHeapAllocator_expandOne {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        new (m_data + m_size) T();
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};



// hkVector4f constants (1,0,0,0), (0,1,0,0), (0,0,1,0) in the game's data.
extern const hkVector4f g_vectorfConstants_29_m128_f32_0;
extern const hkVector4f g_vectorfConstants_30_m128_f32_0;
extern const hkVector4f g_vectorfConstants_31_m128_f32_0;




struct hkMassProperties
{
    hkMassProperties() : m_volume(0.0f), m_mass(0.0f)
    {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }

    float      m_volume;
    float      m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    hkMassElement()
    {
        m_transform.setIdentity();
    }

    hkMassProperties m_properties;
    hkTransformf     m_transform;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1414d34b0
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template hkMassElement& hkArray<hkMassElement, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_hkMassElement_hkContainerHeapAllocator_expandOne

// @f4 0x1414d3550  Havok/common/base/types/hkSignalSlots.hxx:120
namespace ns_hkSignal1_hknpWorld_fire_2 {
// hkSignal1_hknpWorld_fire_2: calls every node of a singly linked list (its virtual at +0x10, with the given argument) while the list
// is marked busy. The low two bits of each link are flags: a node whose flags are set, before or after its call, is
// deleted and unlinked (the link keeps its own flags). The list's flags are cleared at the end. The list and its
// nodes are private stand-ins in own words.

class ListNode
{
public:
    virtual ~ListNode();
    virtual void unknown008();
    virtual void unknown010(void* argument);

    union
    {
        uintptr_t next;   // the next node, flags in the low two bits
        uint8_t flags;    // the low byte of the link
    };
};

struct NodeList
{
    void hkSignal1_hknpWorld_fire_2(void* argument);

    uintptr_t head;   // the first node, flags in the low two bits
};

void NodeList::hkSignal1_hknpWorld_fire_2(void* p0)
{
    head &= ~static_cast<uintptr_t>(2);
    head |= 1;
    uintptr_t* link = &head;
    ListNode* node = reinterpret_cast<ListNode*>(head & ~static_cast<uintptr_t>(3));
    while (node)
    {
        ListNode* next = reinterpret_cast<ListNode*>(node->next & ~static_cast<uintptr_t>(3));
        if (node->flags & 3)
        {
            delete node;
            *link = (*link & 3) | reinterpret_cast<uintptr_t>(next);
        }
        else
        {
            node->unknown010(p0);
            if (node->flags & 3)
            {
                delete node;
                *link = (*link & 3) | reinterpret_cast<uintptr_t>(next);
            }
            else
            {
                link = &node->next;
            }
        }
        node = next;
    }
    head &= ~static_cast<uintptr_t>(3);
}
}   // namespace ns_hkSignal1_hknpWorld_fire_2

// @f4 0x1414d3620  Havok/common/base/types/hkSignalSlots.hxx:120
namespace ns_hkSignal2_hknpWorld_hknpStepInput_fire_2 {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hknpStepInput_fire_2(uint64_t* head, void* p0, void* p1)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, p0, p1);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hknpStepInput_fire_2

// @f4 0x1414d36f0  Havok/common/base/types/hkSignalSlots.hxx:120
namespace ns_hkSignal2_hknpWorld_hknpBodyManager_fire_2 {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hknpBodyManager_fire_2(uint64_t* head, void* p0, void* p1)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, p0, p1);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hknpBodyManager_fire_2

// @f4 0x1414d37c0  Havok/common/base/types/hkSignalSlots.hxx:120
namespace ns_hkSignal2_hknpWorld_hknpConstraintManager_fire_2 {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hknpConstraintManager_fire_2(uint64_t* head, void* p0, void* p1)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, p0, p1);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hknpConstraintManager_fire_2

// @f4 0x1414d3890  Havok/common/base/types/hkSignalSlots.hxx:120
namespace ns_hkSignal2_hknpWorld_hknpMotionManager_fire_2 {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hknpMotionManager_fire_2(uint64_t* head, void* p0, void* p1)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, p0, p1);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hknpMotionManager_fire_2

// @f4 0x1414d3960  Havok/common/base/types/hkSignalSlots.hxx:120
namespace ns_hkSignal2_hknpWorld_hknpSolverData_fire_2 {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hknpSolverData_fire_2(uint64_t* head, void* p0, void* p1)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, p0, p1);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hknpSolverData_fire_2

// @f4 0x1414d3a30  Havok/common/base/types/hkSignalSlots.hxx:120
namespace ns_hkSignal2_fire_hknpWorld_2 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hknpWorld;


class hkSlotBase
{
public:
    virtual void Destroy(int mode);
    virtual void Slot1();
    virtual void Fire(hknpWorld* world, hknpBodyId bodyId);

    uintptr_t m_next;
};

template <class A, class B>
class hkSignal2
{
public:
    void fire(A p0, B p1);

    uintptr_t m_slots;
};

// src: PC_PDB_2019 0x1414d3a30
template <>
void hkSignal2<hknpWorld*, hknpBodyId>::fire(hknpWorld* p0, hknpBodyId p1)
{
    m_slots &= ~(uintptr_t)2;
    m_slots |= 1;
    uintptr_t current = m_slots & ~(uintptr_t)3;
    uintptr_t* link = &m_slots;
    while (current)
    {
        hkSlotBase* slot = (hkSlotBase*)current;
        uintptr_t next = slot->m_next & ~(uintptr_t)3;
        if ((*(uint8_t*)&slot->m_next & 3) != 0)
        {
            slot->Destroy(1);
            *link = (*link & 3) | next;
        }
        else
        {
            slot->Fire(p0, p1);
            if ((*(uint8_t*)&slot->m_next & 3) != 0)
            {
                slot->Destroy(1);
                *link = (*link & 3) | next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        current = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace ns_hkSignal2_fire_hknpWorld_2

// @f4 0x1414d3b10  Havok/common/base/types/hkSignalSlots.hxx:120
namespace ns_hkSignal2_hknpWorld_hknpMotionId_fire_2 {
class hknpWorld;


// src: reasoned (Havok signal slot layout)
struct hkSlot
{
    virtual ~hkSlot() {}
    virtual int matchMethod(const void* methodData, int methodLength) const = 0;

    unsigned int hasNoSubscription() const { return (unsigned int)((uint64_t)m_next & (uint64_t)3); }
    hkSlot* getNext() const { return (hkSlot*)((uint64_t)m_next & ~(uint64_t)3); }

    hkSlot* m_next;
};

template <typename P0, typename P1>
struct hkSignal2Slot : hkSlot
{
    virtual void call(P0 p0, P1 p1) = 0;
};

template <typename P0, typename P1>
struct hkSignal2
{
    hkSlot* m_slots;
};

// hkSignal2<hknpWorld*, hknpMotionId>::fire  // src: PC_PDB_2019 0x1414d3b10
void hkSignal2_hknpWorld_hknpMotionId_fire_2(hkSignal2<hknpWorld*, hknpMotionId>* self, hknpWorld* p0, hknpMotionId p1)
{
    self->m_slots = (hkSlot*)((uint64_t)self->m_slots & ~(uint64_t)2);
    self->m_slots = (hkSlot*)((uint64_t)self->m_slots | (uint64_t)1);

    hkSlot** prev = &self->m_slots;
    hkSlot* slot = (hkSlot*)((uint64_t)self->m_slots & ~(uint64_t)3);
    if (slot)
    {
        do
        {
            hkSlot* next = slot->getNext();
            if (slot->hasNoSubscription())
            {
                delete slot;
                *prev = (hkSlot*)((uint64_t)next | ((uint64_t)*prev & (uint64_t)3));
            }
            else
            {
                static_cast<hkSignal2Slot<hknpWorld*, hknpMotionId>*>(slot)->call(p0, p1);
                // The callback may have unsubscribed the slot, so check it again.
                if (slot->hasNoSubscription())
                {
                    delete slot;
                    *prev = (hkSlot*)((uint64_t)next | ((uint64_t)*prev & (uint64_t)3));
                }
                else
                {
                    prev = &slot->m_next;
                }
            }
            slot = next;
        } while (slot);
    }
    self->m_slots = (hkSlot*)((uint64_t)self->m_slots & ~(uint64_t)3);
}
}   // namespace ns_hkSignal2_hknpWorld_hknpMotionId_fire_2

// @f4 0x1414d3bf0  Havok/common/base/types/hkSignalSlots.hxx:120
namespace ns_hkSignal3_hknpWorld_hknpMotionCinfo_hknpMotionId_fire_2 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hknpWorld;
struct hknpBodyCinfo;

struct hknpBodyId {
    unsigned int m_serialAndIndex;
};

struct hkSlot;

struct hkSlotPtr {
    union {
        unsigned long long m_ptr;
        unsigned char m_flags;
    };

    hkSlot* getPtr() const { return reinterpret_cast<hkSlot*>(m_ptr & ~3ULL); }
    void setPtr(hkSlot* p) { m_ptr = (m_ptr & 3ULL) | reinterpret_cast<unsigned long long>(p); }
    bool hasFlags() const { return (m_flags & 3) != 0; }
};

struct hkSlot {
    virtual ~hkSlot() {}
    virtual void match() {}
    hkSlotPtr m_next;
};

template <typename P0, typename P1, typename P2>
class hkSignal3 {
public:
    struct Slot : public hkSlot {
        virtual void call(P0 p0, P1 p1, P2 p2) = 0;
    };

    hkSlotPtr m_slots;

    void fire(P0 p0, P1 p1, P2 p2);
};

// src: PC_PDB_2019 0x1414d3bf0
template <>
void hkSignal3<hknpWorld*, const hknpBodyCinfo*, hknpBodyId>::fire(
    hknpWorld* p0, const hknpBodyCinfo* p1, hknpBodyId p2) {
    m_slots.m_ptr &= ~2ULL;
    m_slots.m_ptr |= 1ULL;

    hkSlotPtr* prevPtr = &m_slots;
    Slot* slot = static_cast<Slot*>(m_slots.getPtr());
    while (slot) {
        Slot* nextSlot = static_cast<Slot*>(slot->m_next.getPtr());
        if (slot->m_next.hasFlags()) {
            delete slot;
            prevPtr->setPtr(nextSlot);
        } else {
            slot->call(p0, p1, p2);
            if (slot->m_next.hasFlags()) {
                delete slot;
                prevPtr->setPtr(nextSlot);
            } else {
                prevPtr = &slot->m_next;
            }
        }
        slot = nextSlot;
    }

    m_slots.m_ptr &= ~3ULL;
}
}   // namespace ns_hkSignal3_hknpWorld_hknpMotionCinfo_hknpMotionId_fire_2

// @f4 0x1414d3cd0  Havok/common/base/types/hkSignalSlots.hxx:120
namespace ns_hkSignal3_fire_hknpWorld_2 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hknpWorld;
struct hknpBodyCinfo;

struct hknpBodyId {
    unsigned int m_serialAndIndex;
};

struct hkSlot;

struct hkSlotPtr {
    union {
        unsigned long long m_ptr;
        unsigned char m_flags;
    };

    hkSlot* getPtr() const { return reinterpret_cast<hkSlot*>(m_ptr & ~3ULL); }
    void setPtr(hkSlot* p) { m_ptr = (m_ptr & 3ULL) | reinterpret_cast<unsigned long long>(p); }
    bool hasFlags() const { return (m_flags & 3) != 0; }
};

struct hkSlot {
    virtual ~hkSlot() {}
    virtual void match() {}
    hkSlotPtr m_next;
};

template <typename P0, typename P1, typename P2>
class hkSignal3 {
public:
    struct Slot : public hkSlot {
        virtual void call(P0 p0, P1 p1, P2 p2) = 0;
    };

    hkSlotPtr m_slots;

    void fire(P0 p0, P1 p1, P2 p2);
};

// src: PC_PDB_2019 0x1414d3cd0
template <>
void hkSignal3<hknpWorld*, const hknpBodyCinfo*, hknpBodyId>::fire(
    hknpWorld* p0, const hknpBodyCinfo* p1, hknpBodyId p2) {
    m_slots.m_ptr &= ~2ULL;
    m_slots.m_ptr |= 1ULL;

    hkSlotPtr* prevPtr = &m_slots;
    Slot* slot = static_cast<Slot*>(m_slots.getPtr());
    while (slot) {
        Slot* nextSlot = static_cast<Slot*>(slot->m_next.getPtr());
        if (slot->m_next.hasFlags()) {
            delete slot;
            prevPtr->setPtr(nextSlot);
        } else {
            slot->call(p0, p1, p2);
            if (slot->m_next.hasFlags()) {
                delete slot;
                prevPtr->setPtr(nextSlot);
            } else {
                prevPtr = &slot->m_next;
            }
        }
        slot = nextSlot;
    }

    m_slots.m_ptr &= ~3ULL;
}
}   // namespace ns_hkSignal3_fire_hknpWorld_2

// @f4 0x1414d3db0  Havok/common/base/types/hkSignalSlots.hxx:120
namespace ns_hkSignal3_hknpWorld_hknpBodyId_hknpBodyId_fire_2 {
class hknpWorld;
struct hknpBodyId { uint32_t m_serial; };

class hkSlotBase
{
public:
    virtual ~hkSlotBase();
    virtual void Dummy1();
    virtual void fire(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2);

    uintptr_t m_next;   // 0x08 (low bits: flags)
    bool IsFlagged() const { return ((uint32_t)m_next & 3) != 0; }
};

template <class A, class B, class C>
class hkSignal3
{
public:
    void fire(A p0, B p1, C p2);

    uintptr_t m_slots;      // low bits: flags
};

// src: PC_PDB_2019 0x1414d3db0
template <>
void hkSignal3<hknpWorld*, hknpBodyId, hknpBodyId>::fire(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2)
{
    m_slots = (m_slots & ~(uintptr_t)2) | 1;
    uintptr_t* link = &m_slots;
    hkSlotBase* slot = (hkSlotBase*)(m_slots & ~(uintptr_t)3);
    while (slot)
    {
        hkSlotBase* next = (hkSlotBase*)(slot->m_next & ~(uintptr_t)3);
        if (slot->IsFlagged())
        {
            delete slot;
            *link = (*link & 3) | (uintptr_t)next;
        }
        else
        {
            slot->fire(p0, p1, p2);
            if (slot->IsFlagged())
            {
                delete slot;
                *link = (*link & 3) | (uintptr_t)next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        slot = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace ns_hkSignal3_hknpWorld_hknpBodyId_hknpBodyId_fire_2

// @f4 0x1414d3e80  Havok/common/base/types/hkSignalSlots.hxx:120
namespace ns_hkSignal3_hknpWorld_hknpBodyId_hknpMotionId_fire_2 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class hknpWorld;
struct hknpBodyId { uint32_t m_serial; };

class hkSlotBase
{
public:
    virtual ~hkSlotBase();
    virtual void Dummy1();
    virtual void fire(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2);

    uintptr_t m_next;   // 0x08 (low bits: flags)
    bool IsFlagged() const { return ((uint32_t)m_next & 3) != 0; }
};

template <class A, class B, class C>
class hkSignal3
{
public:
    void fire(A p0, B p1, C p2);

    uintptr_t m_slots;      // low bits: flags
};

// src: PC_PDB_2019 0x1414d3e80
template <>
void hkSignal3<hknpWorld*, hknpBodyId, hknpBodyId>::fire(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2)
{
    m_slots = (m_slots & ~(uintptr_t)2) | 1;
    uintptr_t* link = &m_slots;
    hkSlotBase* slot = (hkSlotBase*)(m_slots & ~(uintptr_t)3);
    while (slot)
    {
        hkSlotBase* next = (hkSlotBase*)(slot->m_next & ~(uintptr_t)3);
        if (slot->IsFlagged())
        {
            delete slot;
            *link = (*link & 3) | (uintptr_t)next;
        }
        else
        {
            slot->fire(p0, p1, p2);
            if (slot->IsFlagged())
            {
                delete slot;
                *link = (*link & 3) | (uintptr_t)next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        slot = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace ns_hkSignal3_hknpWorld_hknpBodyId_hknpMotionId_fire_2

// @f4 0x1414d4080  Havok/physics/physics/dynamics/constraint/hknpConstraintManager.inl:80
void hknpConstraintManager_Iterator_ctor(void*, void*);

void* hknpConstraintManager_getConstraintIterator(void* apArg1, void* apArg2)
{
    hknpConstraintManager_Iterator_ctor(apArg2, apArg1);
    return apArg2;
}

// @f4 0x1414d40a0  Havok/physics/physics/dynamics/world/hknpWorld.inl:317
namespace ns_hknpWorld_getConstraintIterator {

class hknpConstraintManager
{
public:
    class Iterator
    {
    public:
        Iterator(const hknpConstraintManager& manager) throw();

        const void* m_constraints;
        const unsigned int m_numConstraints;
        unsigned int m_index;
    };

    unsigned char m_storage[0x30];
};

class hknpWorld : public hkReferencedObject
{
public:
    hknpConstraintManager::Iterator getConstraintIterator() const;

    unsigned char m_pad10[0x120 - 0x10];
    hknpConstraintManager m_constraintManager;
    unsigned char m_pad150[0x690 - 0x150];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

private:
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
};

// src: PC_PDB_2019 0x1414d40a0
hknpConstraintManager::Iterator hknpWorld::getConstraintIterator() const
{
    ScopedReadAccess access(m_threadSafetyCheck);
    hknpConstraintManager::Iterator iterator(m_constraintManager);
    return iterator;
}
}   // namespace ns_hknpWorld_getConstraintIterator

// @f4 0x1414d40f0  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver.h:74
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hknpMxContactSolver_getContactSolverType()
{
    return 1;
}

// @f4 0x1414d4100  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.h:95
namespace ns_hknpStreamContactSolver_getContactSolverType {
struct hknpContactSolverType
{
    enum Enum { kUnknown = 0 };
};

class hknpStreamContactSolver
{
public:
    virtual hknpContactSolverType::Enum getContactSolverType();
};

// src: PC_PDB_2019 0x1414d4100
hknpContactSolverType::Enum hknpStreamContactSolver::getContactSolverType()
{
    return hknpContactSolverType::kUnknown;
}
}   // namespace ns_hknpStreamContactSolver_getContactSolverType

// @f4 0x1414d4110  Havok/physics/physics/dynamics/modifier/eventcreators/constraintforce/hknpConstraintForceEventCreator.h:28
// Returns the bitmask of enabled functions for the event creator.
int hknpConstraintForceEventCreator_getEnabledFunctions()
{
    return 0x40;
}

// @f4 0x1414d4120  Havok/physics/physics/dynamics/modifier/eventcreators/constraintforceexceeded/hknpConstraintForceExceededEventCreator.h:29

int hknpConstraintForceExceededEventCreator::getEnabledFunctions()
{
    return 0x40;
}

// @f4 0x1414d4130  Havok/physics/physics/dynamics/modifier/eventcreators/contactimpulseclipped/hknpContactImpulseClippedEventCreator.h:28
// Returns the bitmask of enabled event functions.
int hknpContactImpulseClippedEventCreator_getEnabledFunctions()
{
	return 33;
}

// @f4 0x1414d4140  Havok/physics/physics/dynamics/modifier/eventcreators/contactimpulse/hknpContactImpulseEventCreator.h:27
// Returns the bitmask of enabled functions for this event creator.
int hknpContactImpulseEventCreator_getEnabledFunctions()
{
    return 0x11;
}

// @f4 0x1414d4150  Havok/physics/physics/collide/modifier/manifoldeventcreator/hknpManifoldEventCreator.h:28


int hknpRestitutionModifier::getEnabledFunctions()
{
    return 11;
}

// @f4 0x1414d4160  Havok/physics/physics/dynamics/modifier/masschanger/hknpMassChangerModifier.h:25


// src: PC_PDB_2019 0x1414d4160
int hknpMassChangerModifier::getEnabledFunctions()
{
    return 2;
}

// @f4 0x1414d4170  Havok/physics/physics/dynamics/modifier/restitution/hknpRestitutionModifier.h:25


// src: PC_PDB_2019 0x1414d4170
int hknpTriggerModifier::getEnabledFunctions()
{
	return 5;
}

// @f4 0x1414d4180  Havok/physics/physics/dynamics/modifier/softcontact/hknpSoftContactModifier.h:34
// Returns the enabled modifier functions as a bitmask.
int hknpSoftContactModifier_getEnabledFunctions()
{
    return 15;
}

// @f4 0x1414d4190  Havok/physics/physics/dynamics/modifier/trigger/hknpTriggerModifier.h:27
// hknpTriggerModifier virtual slot 1: returns the enabled-function bitmask.
int hknpTriggerModifier_getEnabledFunctions()
{
    return 0x17;
}

// @f4 0x1414d41a0  Havok/physics/physics/dynamics/world/hknpWorld.inl:179
namespace ns_hknpWorld_getEventDispatcher {

struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpEventDispatcher;

class hknpWorld
{
public:
    hknpEventDispatcher* getEventDispatcher() const;

    char pad00[0x648];
    hknpEventDispatcher* m_eventDispatcher;     // 0x648
    char pad650[0x690 - 0x650];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 0x1414d41a0
hknpEventDispatcher* hknpWorld::getEventDispatcher() const
{
    ReadAccessGuard guard(m_threadSafetyCheck);
    return m_eventDispatcher;
}
}   // namespace ns_hknpWorld_getEventDispatcher

// @f4 0x1414d42b0  Havok/common/base/thread/task/hkTask.h:49
namespace ns_hkTask_getName {


// src: PC_PDB_2019 (hkTask), 16 bytes
class hkTask : public hkReferencedObject {
public:
    virtual void getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut) const;
};

// The empty string literal the node attribute buffer is set to.
// src: PC_PDB_2019 0x142c4bb83 (pooled "")
extern "C" const char str_empty[];

// src: PC_PDB_2019 0x1414d42b0
//
// A task with no special name: the base name is "Unnamed" and, when the caller
// wants node attributes, they are cleared to the empty string.
void hkTask::getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut) const
{
    nameOut = "Unnamed";
    if (nodeAttributesOut != NULL)
        *nodeAttributesOut = str_empty;
}
}   // namespace ns_hkTask_getName

// @f4 0x1414d42f0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:177
void hkStringBuf_operator_assign_char(void*, const char*);

void hknpPostCollideTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_operator_assign_char(apArg2, "Post Collide");
}

// @f4 0x1414d4300  Havok/physics/physics/dynamics/world/hknpWorld.cpp:200
void hkStringBuf_operator_assign_char(void*, const char*);

void hknpPostSolveTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_operator_assign_char(apArg2, "Post Solve");
}

// @f4 0x1414d4310  Havok/physics/physics/dynamics/simulation/hknpSimulationContext.inl:10
namespace ns_hknpSimulationContext_getNumCpuThreads {
// src: PC_PDB_2019 0x1414d4310  hkArrayBase<unsigned int>::getSize
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hknpSimulationContext_getNumCpuThreads

// @f4 0x1414d4320  Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter.inl:88
// src: PC_PDB_2019 0x1414d4320  hknpSpaceSplitter::getNumLinks
struct hknpSpaceSplitter
{
    uint8_t pad0[0x20];      // 0x00
    int numLinks;             // 0x20
    int getNumLinks() const;
};

int hknpSpaceSplitter::getNumLinks() const
{
    return numLinks;
}

// @f4 0x1414d4330  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_unsigned_int_getSize {
// src: PC_PDB_2019 0x1414d4330  hkArrayBase<hkTaskGraph::TaskInfo>::getSize
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_unsigned_int_getSize

// @f4 0x1414d4340  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hknpDeactivatedIsland_getSize {
// src: PC_PDB_2019 0x1414d4340  hkArrayBase<hknpDeactivatedIsland*>::getSize
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hknpDeactivatedIsland_getSize

// @f4 0x1414d4350  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkTaskGraph_TaskInfo_getSize {
// src: PC_PDB_2019 0x1414d4350  hkArrayBase<hknpDeactivationState>::getSize
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hkTaskGraph_TaskInfo_getSize

// @f4 0x1414d4360  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hknpSolverData_ThreadData_getSize {
// src: PC_PDB_2019 0x1414d4360  int hkArrayBase<hknpSolverData::ThreadData>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hknpSolverData_ThreadData_getSize

// @f4 0x1414d4370  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hknpDeactivationState_getSize {
// src: PC_PDB_2019 0x1414d4370  int hkArrayBase<hkBlockStreamBase::Range>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hknpDeactivationState_getSize

// @f4 0x1414d4380  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkBlockStreamBase_LinkedRange_getSize {
// src: PC_PDB_2019 0x1414d4380  int hkArrayBase<hkBlockStreamBase::LinkedRange>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hkBlockStreamBase_LinkedRange_getSize

// @f4 0x1414d4390  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkBlockStreamBase_Range_getSize {
// src: PC_PDB_2019 0x1414d4390
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hkBlockStreamBase_Range_getSize

// @f4 0x1414d43a0  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hknpBody_getSize {
// src: PC_PDB_2019 0x1414d43a0  int hkArrayBase<hkBlockStreamBase::Range>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hknpBody_getSize

// @f4 0x1414d43b0  Havok/common/base/thread/task/hkTask.h:41
class hkTask
{
public:
    virtual void* getSpuElf();
};

// src: PC_PDB_2019 0x1414d43b0
void* hkTask::getSpuElf()
{
    return NULL;
}

// @f4 0x1414d43c0  Havok/common/base/thread/task/hkTaskGraph.h:65
void* hkTaskGraph_getTasks(void* value)
{
    return value;
}

// @f4 0x1414d43d0  Havok/physics/physics/dynamics/simulation/hknpSimulationContext.inl:25

// src: reasoned layout: entries start at +0x10
struct hknpSimulationContext {
    char header[0x10];
    hknpSimulationThreadContext entries[1];  // 10
    hknpSimulationThreadContext* getThreadContext(int i);
};

// src: reasoned; address of entry i. Name unknown.
hknpSimulationThreadContext* hknpSimulationContext::getThreadContext(int i)
{
    return &entries[i];
}

// @f4 0x1414d43f0  Havok/common/base/types/hkSignalSlots.h:75
bool hkSignal_hasSubscriptions(const uint64_t* self)
{
    return (*self & 0xfffffffffffffffcULL) != 0;
}

// @f4 0x1414d4400  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.inl:65
void hknpDeactivationManager_initDeactivationManager(__int64* destination, __int64 value)
{
    *destination = value;
}

// @f4 0x1414d4410  Havok/physics/physics/dynamics/constraint/hknpConstraintManager.h:124
// src: REASONED sets the result to the largest signed 32-bit value.
void SetSignedMaximum(int32_t* value) {
    *value = 2147483647;
}

// @f4 0x1414d4420  Havok/physics/physics/dynamics/world/shapemanager/hknpShapeManager.h:36
namespace ns_hknpShapeManager_isAnyShapeMutated {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x20];
	unsigned char u20;
};

struct Arg1
{
	unsigned char u0;
};

Arg1* hknpShapeManager_isAnyShapeMutated(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = (unsigned char)apThis->u20;
	return apArg1;
}
}   // namespace ns_hknpShapeManager_isAnyShapeMutated

// @f4 0x1414d4430  Havok/common/base/container/array/hkarray.inl:59
namespace ns_hkArrayBase_hknpBodyManager_ScheduledBodyChange_isEmpty {
// src: reasoned layout: a count at +8
struct Counted {
    void* unk00;  // 00
    int count;    // 08
};

// src: reasoned; writes whether the count is zero to *result and returns result. Name unknown.
bool* hkArrayBase_hknpBodyManager_ScheduledBodyChange_isEmpty(const Counted* object, bool* result)
{
    *result = object->count == 0;
    return result;
}
}   // namespace ns_hkArrayBase_hknpBodyManager_ScheduledBodyChange_isEmpty

// @f4 0x1414d4440  Havok/common/base/container/array/hkarray.inl:59
namespace ns_hkArrayBase_hkTaskGraph_TaskInfo_isEmpty {
// src: reasoned layout: a count at +8
struct Counted {
    void* unk00;  // 00
    int count;    // 08
};

// src: reasoned; writes whether the count is zero to *result and returns result (a second instantiation). Name unknown.
bool* hkArrayBase_hkTaskGraph_TaskInfo_isEmpty(const Counted* object, bool* result)
{
    *result = object->count == 0;
    return result;
}
}   // namespace ns_hkArrayBase_hkTaskGraph_TaskInfo_isEmpty

// @f4 0x1414d4450  Havok/common/base/container/blockstream/hkBlockStreamBaseRange.inl:40
// src: reasoned - negated dword field test at 0xc
bool hkBlockStreamBase_Range_isEmpty(void* self)
{
    return !(*(int*)((char*)self + 0xc));
}

// @f4 0x1414d4460  Havok/physics/physics/dynamics/constraint/hknpConstraint.h:85
namespace ns_hknpConstraint_isEnabled {
// src: reasoned layout: a flag in bit 2 of the byte at +0x16
struct hknpConstraint {
    char unk00[0x16];
    unsigned char bit0 : 1;  // 16
    unsigned char bit1 : 1;
    unsigned char bit2 : 1;
    bool isEnabled() const;
};

// src: reasoned; true when bit 2 of the +0x16 byte is clear. Name unknown.
bool hknpConstraint::isEnabled() const
{
    return !bit2;
}
}   // namespace ns_hknpConstraint_isEnabled

// @f4 0x1414d4470  Havok/physics/physics/dynamics/body/hknpBodyManager.inl:73
bool hknpBodyManager_isFull(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const uint32_t *>(bytes + 0x24) == 0x7fffffff;
}

// @f4 0x1414d4480  Havok/physics/physics/dynamics/constraint/hknpConstraintManager.inl:53
bool hknpConstraintManager_isFull(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x1c) == 0x7fffffffu;
}

// @f4 0x1414d4490  Havok/physics/physics/dynamics/motion/hknpMotionManager.inl:53
bool hknpMotionManager_isFull(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x1c) == 0x7fffffffu;
}

// @f4 0x1414d44a0  Havok/common/base/math/vector/sse/hkssesimdreal.inl:281
// Whether the first lanes of the two vectors differ.
int32_t hkSimdFloat32_isNotEqual(const __m128* vector, const __m128* other) {
    return _mm_ucomineq_ss(*vector, *other);
}

// @f4 0x1414d44c0  Havok/physics/physics/dynamics/motion/hknpMotion.inl:134
// src: reasoned - negated dword field test at 0x2c
bool hknpMotion_isStatic(void* self)
{
    return !(*(int *)&((fields::hknpMotion *)self)->m_solverId_m_value);
}

// @f4 0x1414d44d0  Havok/common/base/types/hkhandle.h:75
bool hkHandle_unsigned_int_2_hknpConstraintIdDiscriminant_isValid(const uint32_t* self)
{
    return *self != 0x7fffffffu;
}

// @f4 0x1414d44e0  Havok/common/base/types/hkhandle.h:75
bool hkHandle_unsigned_int_2_hknpMotionIdBaseDiscriminant_isValid(const uint32_t* self)
{
    return *self != 0x7fffffffu;
}

// @f4 0x1414d44f0  Havok/common/base/types/hkhandle.h:75
bool hkHandle_unsigned_int_2_hknpSolverIdDiscriminant_isValid(const uint32_t* self)
{
    return *self != 0x7fffffffu;
}

// @f4 0x1414d4500  Havok/physics/physics/dynamics/constraint/hknpConstraintManager.inl:22
bool hknpConstraintManager_Iterator_isValid(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0xc) != 0x7fffffffu;
}

// @f4 0x1414d4510  Havok/physics/physics/dynamics/constraint/hknpConstraint.inl:29
bool hknpConstraint_isValid(const uint32_t* self)
{
    return *self != 0x7fffffffu;
}

// @f4 0x1414d4520  Havok/common/base/types/hkSignalSlots.hxx:61
int hkSignal2_MemberSlot_matchMethod_hknpWorldEx(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}

// @f4 0x1414d4540  Havok/common/base/types/hkSignalSlots.hxx:61
int hkSignal1_MemberSlot_matchMethod_hknpBodyQualityId(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}

// @f4 0x1414d4560  Havok/common/base/types/hkSignalSlots.hxx:61
int hkSignal1_MemberSlot_matchMethod_hknpMaterialId(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}

// @f4 0x1414d4580  Havok/physics/physics/dynamics/constraint/hknpConstraintManager.inl:10
uint32_t hknpConstraintManager_Iterator_next(int64_t *self)
{
  uint32_t value1;

  value1 = *(int *)((int64_t)self + 0xc) + 1;
  *(uint32_t *)((int64_t)self + 0xc) = value1;
  if (value1 < ((uint32_t *)self)[2]) {
    do {
      if (*(int *)((uint64_t)value1 * 0x38 + *self) != 0x7fffffff) {
        return value1;
      }
      value1 = value1 + 1;
      *(uint32_t *)((int64_t)self + 0xc) = value1;
    } while (value1 < ((uint32_t *)self)[2]);
  }
  *(uint32_t *)((int64_t)self + 0xc) = 0x7fffffff;
  return value1;
}

// @f4 0x1414d45d0  Havok/common/base/types/hkBaseTypes.h:807
// Whether none of the bits in a_mask are set in the flag byte, as a 32-bit 0 or 1.
int hkFlags_hknpConstraint_FlagsEnum_unsigned_char_noneIsSet(const unsigned char* a_flags, unsigned char a_mask)
{
	return (*a_flags & a_mask) == 0;
}

// @f4 0x1414d45e0  Havok/common/base/types/hkBaseTypes.h:807
// src: reasoned; 1 when none of the mask bits are set in the 16-bit value. Name unknown.
int hkFlags_hknpBodyManager_ScheduledBodyFlagsEnum_unsigned_short_noneIsSet(const unsigned short* value, unsigned short mask)
{
    return (*value & mask) == 0;
}

// @f4 0x1414d45f0  Havok/common/base/types/hkBaseTypes.h:799
// src: reasoned; adds a set of bits to a flag byte.
void hkFlags_hknpConstraint_FlagsEnum_unsigned_char_orWith(uint8_t* flags, uint8_t bits)
{
    *flags |= bits;
}

// @f4 0x1414d4600  Havok/physics/physics/dynamics/motion/hknpMotionManager.inl:109
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    unsigned char unk3c;
    unsigned char unk3d;
    unsigned char unk3e;
};
void hknpMotionManager_overrideCellIndexInternal(UnknownRecord* record, unsigned char value)
{
    record->unk3e = value;
}

// @f4 0x1414d4610  Havok/common/base/container/commandstream/hkCommandStream.h:76
class hkOstream;


// src: PC_PDB_2019 0x1414d4610
void hkSecondaryCommandDispatcher::print(hkCommand const& command, hkOstream& stream) const
{
}

// @f4 0x1414d4620  Havok/physics/physics/dynamics/world/hknpWorld.cpp:171
namespace ns_hknpPostCollideTask_process {
struct hknpPostCollideTask;

class hknpWorld;
class hknpSolverData;
struct hknpPostCollideTask
{
    uint8_t pad0[0x10];
    hknpWorld* m_world; // +0x10
    hknpSolverData* m_solverData; // +0x18
};

void hknpWorldEx_postCollide(void*, void*);

void hknpPostCollideTask_process(hknpPostCollideTask* apArg1)
{
    hknpWorldEx_postCollide(apArg1->m_world, apArg1->m_solverData);
}
}   // namespace ns_hknpPostCollideTask_process

// @f4 0x1414d4630  Havok/physics/physics/dynamics/world/hknpWorld.cpp:194
namespace ns_hknpPostSolveTask_process {
struct hknpPostSolveTask;

class hknpWorld;
class hknpSolverData;
struct hknpPostSolveTask
{
    uint8_t pad0[0x10];
    hknpWorld* m_world; // +0x10
    hknpSolverData* m_solverData; // +0x18
};

void hknpWorldEx_postSolve(void*, void*);

void hknpPostSolveTask_process(hknpPostSolveTask* apArg1)
{
    hknpWorldEx_postSolve(apArg1->m_world, apArg1->m_solverData);
}
}   // namespace ns_hknpPostSolveTask_process
