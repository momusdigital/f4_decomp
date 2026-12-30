// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkSignal2.h"
#include "shared/hkFixedArray.h"
#include "hknpCollisionTypes.h"
#include "hkAabb16.h"
#include "shared/hkSignal.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpDeactivationState.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeKeyPath.h"
#include "shared/hknpCollisionQueryContext.h"
#include "hkcdRay.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hknpCollisionQuery.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpBodyQualityIdBaseDiscriminant.h"
#include "types/hknpBodyIdPair.h"
#include "types/hknpMaterialIdBaseDiscriminant.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/hkBlockStreamCommandWriter.h"
#include "types/hkCommand.h"
#include "types/hkCriticalSection.h"
#include "types/hkTask.h"
#include "types/hknpShapeCastQuery.h"

// @f4 0x14178b7c0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase.cpp:555
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHybridBroadPhase_findNewPairs {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?findNewPairs@hknpHybridBroadPhase@@UEAAXAEBVhknpSimulationThreadContext@@PEAVhknpBody@@PEBUhkAabb16@@PEAVWriter@?$hkBlockStream@UhknpBodyIdPair@@@@@Z
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Collide/BroadPhase/Hybrid/hknpHybridBroadPhase.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0, class T1, class T2> class hknpHybridAabbTree;
template<class T0> class hknpGrid;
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
class hkIntSpaceUtil;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hkUnionFind;
class hknpActionManager;
struct hknpBodyCinfo;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhaseConfig;
class hknpCollisionCacheManager;
class hknpCollisionDetector;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
class hknpCsAbstractJacGrid;
struct hknpCsContactJacInjector;
class hknpDeactivationManager;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
class hknpHBPFinishUpdateTask;
class hknpHBPTreeVsTreeTask;
class hknpHBPUpdateDirtyBodiesTask;
class hknpHBPUpdateTreeTask;
class hknpHybridBroadPhase;
class hknpHybridBroadPhaseTaskContext;
struct hknpIdxRange;
class hknpInternalCommandProcessor;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpShape;
class hknpShapeManager;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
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
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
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
template<> class hkBlockStream<hknpBodyIdPair> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
};
class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
	virtual void findNewPairs(hknpSimulationThreadContext const & context, hknpBody * bodies, hkAabb16 const * previousAabbs, hkBlockStream<hknpBodyIdPair>::Writer * newPairsWriter);
	hkRefPtr<hknpBroadPhaseConfig const > m_broadPhaseConfig;
	hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>* m_trees[8];
	hkBool m_isTreeVolatile[8];
	hkBool m_isTreeDirty[8];
	int m_numLayers;
	hkArray<int,hkContainerHeapAllocator> m_collideTreePairs;
	hkBitField m_dirtyBodies;
	unsigned int m_minDirtyBodiesBit;
	unsigned int m_maxDirtyBodiesBit;
	hknpHybridBroadPhaseTaskContext* m_taskContext;
};
template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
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
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		unsigned char pad_0018[0x8];
	};
}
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
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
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
struct hknpBodyIdPair
{
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
};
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
struct hknpMotionIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpBodyQualityIdBaseDiscriminant
{
};
template<> class hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>
{
public:
	struct LeafData;
	struct Node;
	class NodeManager;
	class NodeManager
	{
	public:
		hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node,hkContainerHeapAllocator> m_nodes;
		hkArray<unsigned int,hkContainerHeapAllocator> m_freeList;
	};
	static void queryTreeCollision(hknpSimulationThreadContext const & context, hknpCollisionFilter const * collisionFilter, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> const * treeA, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> const * treeB, hkBlockStream<hknpBodyIdPair>::Writer * pairWriter, hkAabb16 const * previousAabbs);
	hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::NodeManager m_nodeManager;
	unsigned int m_rootNodeIdx;
	int m_numLeaves;
	int m_numObjects;
	hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData,hkContainerHeapAllocator> m_leafDatas;
	hkArray<unsigned int,hkContainerHeapAllocator> m_freeLeafDataIdx;
	int m_numObjPerLeaf;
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

void hknpHybridBroadPhase::findNewPairs(hknpSimulationThreadContext const& context, hknpBody* bodies, hkAabb16 const* previousAabbs, hkBlockStream<hknpBodyIdPair>::Writer* newPairsWriter)
{
	hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance), "TtFindNewPairs");
	hknpCollisionFilter* collisionFilter = context.m_world.val()->m_modifierManager->m_collisionFilter;
	int numPairs = m_collideTreePairs.getSize();
	for (int i = 0; i < numPairs; i += 2)
	{
		hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>* treeA = m_trees[m_collideTreePairs[i]];
		hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>* treeB = m_trees[m_collideTreePairs[i + 1]];
		if (treeA->m_numObjects > 0 && treeB->m_numObjects > 0)
		{
			hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::queryTreeCollision(context, collisionFilter, treeA, treeB, newPairsWriter, previousAabbs);
		}
	}
	hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance), str_Et);
}
}   // namespace ns_hknpHybridBroadPhase_findNewPairs
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14178bcc0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase.cpp:632
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHybridBroadPhase_queryAabbNmp {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 via hklayout); convertIntToFloatAabbIntSpace below ported from havokstuff 2014SDK hkIntSpaceUtil.inl:98-111 (HK_FORCE_INLINE, hkIntSpaceUtil.h:43); queryAabbWithNmp body inlined as the sibling worka79e280; hkAabb::overlapsUpdateSmallestNonExtraHitAabb is the prelude/SDK one

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBlockStream;
template<class T0> class hknpGrid;
template<class T0, class T1, class T2> class hknpHybridAabbTree;
struct hkAabb16;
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
class hkBlockStreamCommandWriter;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
class hknpCollisionFilter;
struct hknpBodyIdPair;
class hknpWorld;
struct hknpCollisionQueryType { enum Enum { X }; };
class hknpCommandGrid;
struct hknpCsContactJacInjector;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpHBPFinishUpdateTask;
class hknpHBPTreeVsTreeTask;
class hknpHBPUpdateDirtyBodiesTask;
class hknpHBPUpdateTreeTask;
class hknpHybridBroadPhase;
class hknpHybridBroadPhaseTaskContext;
struct hknpIdxRange;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpShapeTagCodec;
class hknpSimulationContext;
class hknpSolverStepInfo;
struct hknpSpaceSplitterData;
class hknpWorld;
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
    hkArray<unsigned int,hkContainerHeapAllocator> m_words;   // 0x0
    int m_numBits;   // 0x10
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
    hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;   // 0x0
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
struct hkAabb16
{
    unsigned short m_min[3];   // 0x0
    unsigned short m_key;   // 0x6
    unsigned short m_max[3];   // 0x8
    unsigned short m_key1;   // 0xe
    unsigned int disjoint(const hkAabb16& o) const
    {
        int z0 = m_max[2] - o.m_min[2];
        int z1 = o.m_max[2] - m_min[2];
        unsigned int maxAxy = *(const unsigned int*)&m_max[0] - *(const unsigned int*)&o.m_min[0];
        unsigned int maxBxy = *(const unsigned int*)&o.m_max[0] - *(const unsigned int*)&m_min[0];
        return (z0 | z1 | maxAxy | maxBxy) & 0x80008000;
    }
    void getKey(unsigned int& k) const { k = ((unsigned int)m_key1 << 16) | m_key; }
};
class hknpBroadPhase
{
public:
    struct AabbQuery;
    // havok/source/physics/physics/collide/broadphase/hknpbroadphase.h:44  (size 0x30)
    struct AabbQuery
    {
        hkAabb16 m_aabb16;   // 0x0
        const hknpCollisionFilter* m_collisionFilter;   // 0x10
        hknpQueryFilterData m_filterData;   // 0x18
        const hknpBody* m_bodies;   // 0x28
    };
    // virtual list not emitted: slot 1 (+0x8) holds _purecall, not a hknpBroadPhase member (folded code or pure virtual)
    virtual ~hknpBroadPhase();   // the vptr at 0 (declared only)
};
class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    // virtual list not emitted: base hknpBroadPhase: slot 1 (+0x8) holds _purecall, not a hknpBroadPhase member (folded code or pure virtual)
    virtual void queryAabbNmp(hknpBroadPhase::AabbQuery const & query, hkAabb16 const & expandedAabb, hkAabb * nmpOut, hkArray<hknpBodyId,hkContainerHeapAllocator> & hits) const throw();   // the target
    hkRefPtr<hknpBroadPhaseConfig const > m_broadPhaseConfig;   // 0x8
    hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>* m_trees[8];   // 0x10
    hkBool m_isTreeVolatile[8];   // 0x50
    hkBool m_isTreeDirty[8];   // 0x58
    int m_numLayers;   // 0x60
    hkArray<int,hkContainerHeapAllocator> m_collideTreePairs;   // 0x68
    hkBitField m_dirtyBodies;   // 0x78
    unsigned int m_minDirtyBodiesBit;   // 0x90
    unsigned int m_maxDirtyBodiesBit;   // 0x94
    hknpHybridBroadPhaseTaskContext* m_taskContext;   // 0x98
};
class hknpBroadPhaseConfig : public hkReferencedObject
{
public:
    // virtual list not emitted: slot 4 (+0x20) holds _purecall, not a hknpBroadPhaseConfig member (folded code or pure virtual)
};
class hknpHybridBroadPhaseTaskContext
{
public:
    hknpSimulationContext* m_simulationContext;   // 0x0
    hknpHybridBroadPhase* m_broadPhase;   // 0x8
    hknpBody* m_bodies;   // 0x10
    const hkAabb16* m_previousAabbs;   // 0x18
    hknpBodyManager* m_bodyManager;   // 0x20
    hknpHBPUpdateDirtyBodiesTask* m_updateDirtyBodiesTask;   // 0x28
    hknpHBPUpdateTreeTask* m_updateTreeTaskPool[8];   // 0x30
    hknpHBPTreeVsTreeTask* m_treeVsTreeTaskPool[16];   // 0x70
    hknpHBPFinishUpdateTask* m_finishUpdateTask;   // 0xf0
    hkBlockStream<hknpBodyIdPair>* m_newPairsStream;   // 0xf8
};
namespace hkBlockStreamBase {
    // havok/source/common/base/container/blockstream/hkblockstreambasestream.h:28  (size 0x100)
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;   // 0x0
        int m_numTotalElements;   // 0x8
        hkBlockStreamBase::Stream* m_blockStreamPpu;   // 0x10
        hkBool m_partiallyFreed;   // 0x18
        hkBool m_zeroNewBlocks;   // 0x19
        hkBool m_isLocked;   // 0x1a
        hkBool m_spuWronglySentConsumedBlockStreamBack;   // 0x1b
        hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;   // 0x20
    };
}
template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
public:
};
namespace hkBlockStreamBase {
    // havok/source/common/base/container/blockstream/hkblockstreambaserange.h:23  (size 0x10)
    class Range
    {
    public:
        hkBlockStreamBase::Block* m_startBlock;   // 0x0
        unsigned short m_startByteLocation;   // 0x8
        unsigned short m_startBlockNumElements;   // 0xa
        int m_numElements;   // 0xc
    };
}
namespace hkBlockStreamBase {
    // havok/source/common/base/container/blockstream/hkblockstreambaserange.h:80  (size 0x20)
    class LinkedRange : public hkBlockStreamBase::Range
    {
    public:
        hkBlockStreamBase::LinkedRange* m_next;   // 0x10
        unsigned char pad_0018[0x8];
    };
}
template<> class hknpGrid<hkBlockStreamBase::LinkedRange>
{
public:
    hkArray<hkBlockStreamBase::LinkedRange,hkContainerHeapAllocator> m_entries;   // 0x0
};
class hknpCommandGrid : public hknpGrid<hkBlockStreamBase::LinkedRange>
{
public:
};
class hknpSimulationContext
{
public:
    hkTaskGraph* m_taskGraph;   // 0x0
    int m_numCpuThreads;   // 0x8
    int m_numSpuThreads;   // 0xc
    hknpSimulationThreadContext m_threadContexts[12];   // 0x10
    hknpCommandGrid m_commandGrid;   // 0x2e90
    hkBlockStream<hkCommand> m_deferredCommandStream;   // 0x2ea0
    hkThreadLocalBlockStreamAllocator* m_deferredCommandStreamAllocator;   // 0x2fa0
    unsigned char pad_2fa8[0x8];
};
class hknpBodyManager
{
public:
    struct PropertyBuffer;
    struct ScheduledBodyChange;
    hknpWorld* m_world;   // 0x0
    hknpMotionManager* m_motionManager;   // 0x8
    hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;   // 0x10
    hkBool m_bodyBufferIsUserOwned;   // 0x20
    hknpBodyId m_firstFreeBodyId;   // 0x24
    hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;   // 0x28
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;   // 0x38
    hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;   // 0x48
    unsigned int m_numAllocatedBodies;   // 0x58
    unsigned int m_numMarkedBodies;   // 0x5c
    unsigned int m_peakBodyIndex;   // 0x60
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;   // 0x68
    hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;   // 0x78
    hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;   // 0x88
    hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;   // 0x98
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;   // 0xa8
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;   // 0xb8
};
class hknpHBPUpdateDirtyBodiesTask : public hkTask
{
public:
    const hknpHybridBroadPhaseTaskContext* m_context;   // 0x10
    unsigned char pad_0018[0x8];
};
class hknpHBPUpdateTreeTask : public hkTask
{
public:
    const hknpHybridBroadPhaseTaskContext* m_context;   // 0x10
    const int m_treeIndex;   // 0x18
};
template<> class hkBlockStream<hknpBodyIdPair> : public hkBlockStreamBase::Stream
{
public:
};
struct hknpBodyIdPair
{
    hknpBodyId m_bodyA;   // 0x0
    hknpBodyId m_bodyB;   // 0x4
};
class hknpHBPTreeVsTreeTask : public hkTask
{
public:
    const hknpHybridBroadPhaseTaskContext* m_context;   // 0x10
    const int m_treePairIndex;   // 0x18
    hkBlockStream<hknpBodyIdPair> m_bodyPairsStream;   // 0x20
};
class hknpHBPFinishUpdateTask : public hkTask
{
public:
    hknpHybridBroadPhaseTaskContext* m_context;   // 0x10
    unsigned char pad_0018[0x8];
};
class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type {};   // enumerators are not in the PDB facts
    hkEnum<hknpCollisionFilter::Type,unsigned char> m_type;   // 0x10
    virtual int filterBodyPairs(hknpWorld const & world, hknpBodyIdPair* pairs, int numPairs) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layer) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpQueryFilterData const & filterData, hknpBody const & body) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId idA, hknpBodyId idB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool swapped, const void* a, const void* b) const = 0;
};
struct hknpMaterialIdBaseDiscriminant
{
};


template<> class hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>
{
public:
    struct LeafData;
    struct Node;
    class NodeManager;
    class NodeManager
    {
    public:
        hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node,hkContainerHeapAllocator> m_nodes;   // 0x0
        hkArray<unsigned int,hkContainerHeapAllocator> m_freeList;   // 0x10
    };
    hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::NodeManager m_nodeManager;   // 0x0
    unsigned int m_rootNodeIdx;   // 0x20
    int m_numLeaves;   // 0x24
    int m_numObjects;   // 0x28
    hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData,hkContainerHeapAllocator> m_leafDatas;   // 0x30
    hkArray<unsigned int,hkContainerHeapAllocator> m_freeLeafDataIdx;   // 0x40
    int m_numObjPerLeaf;   // 0x50
};
struct hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node
{
    hkAabb16 m_volume;
    unsigned int m_children[2];   // 0x10
    int m_totalNumberOfLeafs;   // 0x18
    unsigned int pad;
    bool isLeaf() const { return m_children[1] == 0x7fffffff; }
};
struct hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData
{
    int m_numAabbs;
    unsigned int m_age;
    unsigned char pad[8];
    hkAabb16 m_aabbs[31];
};

// src: havokstuff 2014SDK Source/Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.inl:98-111 (HK_FORCE_INLINE per hkIntSpaceUtil.h:43)
static __forceinline void convertIntToFloatAabbIntSpace(const hkAabb16& aabbI, hkAabb& aabbOut)
{
    hkIntVector iZero; iZero.setZero();
    hkIntVector intAabb; intAabb.load<4>((const hkUint32*)&aabbI);
    hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
    hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);
    hkVector4f mi; iMi.convertS32ToF32(mi);
    hkVector4f ma; iMa.convertS32ToF32(ma);
    aabbOut.m_min = mi;
    aabbOut.m_max = ma;
}

void hknpHybridBroadPhase::queryAabbNmp(hknpBroadPhase::AabbQuery const & query, hkAabb16 const & expandedAabb, hkAabb * nmpOut, hkArray<hknpBodyId,hkContainerHeapAllocator> & hits) const throw()
{
    typedef hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> Tree;
    hkAabb aabbNmp;
    convertIntToFloatAabbIntSpace(expandedAabb, aabbNmp);
    for (unsigned char i = 0; i < m_numLayers; i++)
    {
        if (query.m_collisionFilter)
        {
            if (!query.m_collisionFilter->isCollisionEnabled((hknpCollisionQueryType::Enum)5, i)) continue;
        }
        const Tree* tree = m_trees[i];
        {
            hkAabb queryF;
            convertIntToFloatAabbIntSpace(query.m_aabb16, queryF);
            hkInplaceArray<unsigned int,128,hkContainerHeapAllocator> leaves;
            if (tree->m_rootNodeIdx != 0x7fffffff)
            {
                hkInplaceArray<unsigned int,128,hkContainerHeapAllocator> stack;
                unsigned int iIdx = tree->m_rootNodeIdx;
                for (;;)
                {
                    const Tree::Node* node = &tree->m_nodeManager.m_nodes[(int)iIdx];
                    if (!node->m_volume.disjoint(expandedAabb))
                    {
                        iIdx = node->m_children[1];
                        if (iIdx != 0x7fffffff)
                        {
                            unsigned int c0 = node->m_children[0];
                            stack.pushBack(c0);
                            continue;
                        }
                        leaves.pushBack(node->m_children[0]);
                    }
                    if (stack.isEmpty()) break;
                    iIdx = stack.back();
                    stack.popBack();
                }
            }
            for (int k = 0; k < leaves.getSize(); k++)
            {
                const Tree::LeafData& leafData = tree->m_leafDatas[(int)leaves[k]];
                const __int64 n = leafData.m_numAabbs;
                for (__int64 j = 0; j < n; j++)
                {
                    const hkAabb16& aabb = leafData.m_aabbs[j];
                    if (!aabb.disjoint(expandedAabb))
                    {
                        unsigned int bodyId;
                        aabb.getKey(bodyId);
                        bool enabled = true;
                        if (query.m_collisionFilter)
                        {
                            enabled = query.m_collisionFilter->isCollisionEnabled((hknpCollisionQueryType::Enum)5, query.m_filterData, query.m_bodies[bodyId]);
                        }
                        if (enabled)
                        {
                            if (!aabb.disjoint(query.m_aabb16))
                            {
                                hits.pushBack(hknpBodyId(bodyId));
                            }
                            else
                            {
                                hkAabb e;
                                convertIntToFloatAabbIntSpace(aabb, e);
                                queryF.overlapsUpdateSmallestNonExtraHitAabb(e, aabbNmp);
                            }
                        }
                    }
                }
            }
        }
    }
    *nmpOut = aabbNmp;
}
}   // namespace ns_hknpHybridBroadPhase_queryAabbNmp
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14178f8f0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:785
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCastShapeFuncs_castShapeConvex_hknpHybridBroadPhase {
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
static __forceinline void hkcdPointTriangleProject(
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
    hkcdPointTriangleProject(p, targetVerts, closestPoint, zero);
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

// src: PC_PDB_2019 0x14178f8f0
void hknpCastShapeFuncs_castShapeConvex_hknpHybridBroadPhase(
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
    hkSimdFloat32 distance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    const hkcdVertex* queryVerts = queryShape->getVertices();
    int numTargetShapeVertices = targetShape->m_numVertices;
    hkSimdFloat32 castFraction; castFraction.setZero();
    hkSimdFloat32 maxPen = byvalFromFloat(query.m_maxExtraPenetration);
    hkFloat32 targetShapeConvexRadius = targetShape->m_convexRadius;
    int numQueryShapeVertices = queryShape->m_numVertices;
    hkVector4f normal; normal.setZero();
    hkSimdFloat32 zero; zero.setZero();
    hkFloat32 queryShapeConvexRadius = queryShape->m_convexRadius;
    hkVector4f point; point.setZero();
    const hkcdVertex* targetVerts = targetShape->getVertices();
    hkSimdFloat32 startTolerance = byvalFromFloat(query.m_startFraction);
    if (queryShapeInfo.m_isScaled) {
        queryVerts = scaleVerticesPtr(queryVerts, numQueryShapeVertices, queryShapeInfo);
        queryShapeConvexRadius = queryShapeInfo.m_scaledRadius;
    }
    if (targetShapeInfo.m_isScaled) {
        targetVerts = scaleVerticesPtr(targetVerts, numTargetShapeVertices, targetShapeInfo);
        targetShapeConvexRadius = targetShapeInfo.m_scaledRadius;
    }

    int iterations = 0;
    hkSimdFloat32 radB, combinedRadius;
    loadBothRadiiSwapOrder(targetShapeConvexRadius, queryShapeConvexRadius, combinedRadius, radB);

    do {
        if (numQueryShapeVertices == 1 && numTargetShapeVertices == 3) {
            if (!sphereVsTriangleStep(curBToA, queryVerts, targetVerts, zero, combinedRadius, radB, distance, point, normal)) {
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
                targetVerts, numTargetShapeVertices,
                queryVerts, numQueryShapeVertices,
                input, &cache, result);
            hkSimdFloat32 dist;
            dist.setSub(result.m_distance, combinedRadius);
            if (st > 4 || dist >= distance) {
                break;
            }
            point.setSubMul(result.m_closestPointOnA, result.m_normalInA, radB);
            normal.setNeg<4>(result.m_normalInA);
            distance = dist;
        }

        hkSimdFloat32 accuracy = byvalFromFloat(query.m_accuracy);
        hkSimdFloat32 distWithAcc;
        distWithAcc.setAdd(distance, accuracy);

        if (iterations == 0 && startCollector != 0 && distance <= startTolerance) {
            hknpCollisionResult hit;
            fillCollisionResult(
                hit, point, normal, distance,
                query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, 4);
            startCollector->addHit(hit);
        }

        if (distWithAcc <= maxPen) {
            hitFound = true;
            break;
        }
        curBToA.getTranslation() = query.m_ray;
        hkSimdFloat32 projCastDir = curBToA.getTranslation().dot<3>(normal);
        if (projCastDir >= zero) {
            break;
        }
        hkSimdFloat32 step;
        step.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distWithAcc, projCastDir);
        hkSimdFloat32 nextFrac;
        nextFrac.setSub(castFraction, step);
        if (nextFrac > collector->m_earlyOutThreshold) {
            break;
        }
        curBToA.getTranslation().mul(nextFrac);
        curBToA.getTranslation().add(queryToTarget.getTranslation());
        castFraction = nextFrac;
        ++iterations;
    } while (iterations < 0x100);

    freeScaledVertices(targetVerts, numTargetShapeVertices, targetShapeInfo);
    freeScaledVertices(queryVerts, numQueryShapeVertices, queryShapeInfo);

    if (hitFound) {
        hknpCollisionResult hit;
        fillCollisionResult(
            hit, point, normal, castFraction,
            query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, 2);
        collector->addHit(hit);
    }
}
}   // namespace ns_hknpCastShapeFuncs_castShapeConvex_hknpHybridBroadPhase
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141798940  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:2228
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_ShapeCastVisitor_ctor {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpCollisionQueryCollector;





class hknpInplaceTriangleShape
{
public:
    explicit hknpInplaceTriangleShape(float radius);
    // The constructor copies fifteen vector blocks containing the triangle and its relative arrays.
    hkVector4f triangleStorage[15];
};

struct hknpCollisionQueryContext
{
    hknpCollisionQueryContext(hknpTriangleShape* query, hknpTriangleShape* target)
        : m_dispatcher(0), m_shapeTagCodec(0), m_queryTriangle(query),
          m_targetTriangle(target), m_externallyAllocatedTriangles(1) {}

    const class hknpCollisionQueryDispatcherBase* m_dispatcher;
    const class hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : key(~0u), usedBits(0) {}

    hkUint32 key; // inferred
    hkUint32 usedBits; // inferred
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo()
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const class hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

namespace {
class ShapeCastVisitor
{
public:
    ShapeCastVisitor(const hknpShapeCastQuery& query, const hkcdRay& rayInTreeSpace,
        const hkVector4f& halfExtentInTreeSpace, const hknpBody* bodies,
        hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector);

private:
    // Visitor field names are inferred from the traversal.
    hkVector4f origin;
    hkVector4f direction;
    hkVector4f halfExtent;
    hkSimdFloat32 clippedFraction;
    hknpInplaceTriangleShape queryTriangle;
    hknpInplaceTriangleShape targetTriangle;
    hknpCollisionQueryContext context;
    hknpShapeCastQuery castQuery;
    const hkcdRay& ray;
    const hknpBody* bodyArray;
    hknpCollisionQueryCollector* hitCollector;
    hknpCollisionQueryCollector* startHitCollector;
    hknpShapeQueryInfo queryInfo;
};

} // namespace

// src: PC_PDB_2019 0x141798940
ShapeCastVisitor::ShapeCastVisitor(const hknpShapeCastQuery& query, const hkcdRay& rayInTreeSpace,
    const hkVector4f& halfExtentInTreeSpace, const hknpBody* bodies,
    hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
    : halfExtent(halfExtentInTreeSpace), queryTriangle(0.0f), targetTriangle(0.0f),
      context(reinterpret_cast<hknpTriangleShape*>(queryTriangle.triangleStorage),
              reinterpret_cast<hknpTriangleShape*>(targetTriangle.triangleStorage)),
      castQuery(query), ray(rayInTreeSpace), bodyArray(bodies), hitCollector(collector),
      startHitCollector(startCollector)
{
}
}   // namespace ns_ShapeCastVisitor_ctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14179e280  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:1910
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHybridBroadPhaseUtils_queryAabbWithNmp {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 via hklayout); hkAabb::overlapsUpdateSmallestNonExtraHitAabb is the prelude/SDK one

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0, class T1, class T2> class hknpHybridAabbTree;
struct hkAabb16;
class hknpBroadPhase;
class hknpCollisionFilter;
class hknpWorld;
struct hknpCollisionQueryType { enum Enum { X }; };
class hknpHybridBroadPhaseUtils;
struct hkAabb16
{
    unsigned short m_min[3];   // 0x0
    unsigned short m_key;   // 0x6
    unsigned short m_max[3];   // 0x8
    unsigned short m_key1;   // 0xe
    unsigned int disjoint(const hkAabb16& o) const
    {
        int z0 = m_max[2] - o.m_min[2];
        int z1 = o.m_max[2] - m_min[2];
        unsigned int maxAxy = *(const unsigned int*)&m_max[0] - *(const unsigned int*)&o.m_min[0];
        unsigned int maxBxy = *(const unsigned int*)&o.m_max[0] - *(const unsigned int*)&m_min[0];
        return (z0 | z1 | maxAxy | maxBxy) & 0x80008000;
    }
    void getKey(unsigned int& k) const { k = ((unsigned int)m_key1 << 16) | m_key; }
};
class hknpBroadPhase
{
public:
    struct AabbQuery;
    // havok/source/physics/physics/collide/broadphase/hknpbroadphase.h:44  (size 0x30)
    struct AabbQuery
    {
        hkAabb16 m_aabb16;   // 0x0
        const hknpCollisionFilter* m_collisionFilter;   // 0x10
        hknpQueryFilterData m_filterData;   // 0x18
        const hknpBody* m_bodies;   // 0x28
    };
    // virtual list not emitted: slot 1 (+0x8) holds _purecall, not a hknpBroadPhase member (folded code or pure virtual)
    virtual ~hknpBroadPhase();   // the vptr at 0 (declared only)
};
class hknpHybridBroadPhaseUtils
{
public:
    static void queryAabbWithNmp(hknpBroadPhase::AabbQuery const & query, hkAabb16 const & expandedAabb, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> const * tree, unsigned int rootIdx, hkAabb & nmpAabb, hkArray<hknpBodyId,hkContainerHeapAllocator> & hits) throw();   // the target
};
class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type {};   // enumerators are not in the PDB facts
    hkEnum<hknpCollisionFilter::Type,unsigned char> m_type;   // 0x10
    virtual int filterBodyPairs(hknpWorld const & world, hknpBodyIdPair* pairs, int numPairs) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layer) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpQueryFilterData const & filterData, hknpBody const & body) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId idA, hknpBodyId idB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool swapped, const void* a, const void* b) const = 0;
};
template<> class hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>
{
public:
    struct LeafData;
    struct Node;
    class NodeManager;
    // Havok/physics/internal/collide/broadphase/hybrid/hknphybridaabbtree.h:260  (size 0x20)
    class NodeManager
    {
    public:
        hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node,hkContainerHeapAllocator> m_nodes;   // 0x0
        hkArray<unsigned int,hkContainerHeapAllocator> m_freeList;   // 0x10
    };
    hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::NodeManager m_nodeManager;   // 0x0
    unsigned int m_rootNodeIdx;   // 0x20
    int m_numLeaves;   // 0x24
    int m_numObjects;   // 0x28
    hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData,hkContainerHeapAllocator> m_leafDatas;   // 0x30
    hkArray<unsigned int,hkContainerHeapAllocator> m_freeLeafDataIdx;   // 0x40
    int m_numObjPerLeaf;   // 0x50
};


struct hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node
{
    hkAabb16 m_volume;
    unsigned int m_children[2];   // 0x10
    int m_totalNumberOfLeafs;   // 0x18
    unsigned int pad;
    bool isLeaf() const { return m_children[1] == 0x7fffffff; }
};
struct hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData
{
    int m_numAabbs;
    unsigned int m_age;
    unsigned char pad[8];
    hkAabb16 m_aabbs[31];
};


void hknpHybridBroadPhaseUtils::queryAabbWithNmp(hknpBroadPhase::AabbQuery const & query, hkAabb16 const & expandedAabb, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> const * tree, unsigned int rootIdx, hkAabb & nmpAabb, hkArray<hknpBodyId,hkContainerHeapAllocator> & hits) throw()
{
    typedef hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> Tree;
    hkAabb queryF;
    {
        hkIntVector intAabb; intAabb.load<4>((const hkUint32*)&query.m_aabb16);
        hkIntVector zero; zero.setZero();
        hkIntVector iMi; iMi.setCombineHead16To32(zero, intAabb);
        hkIntVector iMa; iMa.setCombineTail16To32(zero, intAabb);
        iMi.convertS32ToF32(queryF.m_min);
        iMa.convertS32ToF32(queryF.m_max);
    }
    hkInplaceArray<unsigned int,128,hkContainerHeapAllocator> leaves;
    if (tree->m_rootNodeIdx != 0x7fffffff)
    {
        hkInplaceArray<unsigned int,128,hkContainerHeapAllocator> stack;
        unsigned int iIdx = rootIdx;
        for (;;)
        {
            const Tree::Node* node = &tree->m_nodeManager.m_nodes[(int)iIdx];
            if (!node->m_volume.disjoint(expandedAabb))
            {
                iIdx = node->m_children[1];
                if (iIdx != 0x7fffffff)
                {
                    unsigned int c0 = node->m_children[0];
                    stack.pushBack(c0);
                    continue;
                }
                leaves.pushBack(node->m_children[0]);
            }
            if (stack.isEmpty()) break;
            iIdx = stack.back();
            stack.popBack();
        }
    }
    for (int i = 0; i < leaves.getSize(); i++)
    {
        const Tree::LeafData& leafData = tree->m_leafDatas[(int)leaves[i]];
        const __int64 n = leafData.m_numAabbs;
        for (__int64 j = 0; j < n; j++)
        {
            const hkAabb16& aabb = leafData.m_aabbs[j];
            if (aabb.disjoint(expandedAabb)) continue;
            unsigned int bodyId;
            aabb.getKey(bodyId);
            if (query.m_collisionFilter)
            {
                if (!query.m_collisionFilter->isCollisionEnabled((hknpCollisionQueryType::Enum)5, query.m_filterData, query.m_bodies[bodyId])) continue;
            }
            if (!aabb.disjoint(query.m_aabb16))
            {
                hits.pushBack(hknpBodyId(bodyId));
            }
            else
            {
                hkAabb e;
                hkIntVector intAabb; intAabb.load<4>((const hkUint32*)&aabb);
                hkIntVector zero; zero.setZero();
                hkIntVector iMi; iMi.setCombineHead16To32(zero, intAabb);
                hkIntVector iMa; iMa.setCombineTail16To32(zero, intAabb);
                iMi.convertS32ToF32(e.m_min);
                iMa.convertS32ToF32(e.m_max);
                queryF.overlapsUpdateSmallestNonExtraHitAabb(e, nmpAabb);
            }
        }
    }
}
}   // namespace ns_hknpHybridBroadPhaseUtils_queryAabbWithNmp
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
