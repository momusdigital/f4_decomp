// src/f4staging/f4blk_141780000_b_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14178b7c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14178b7c0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?findNewPairs@hknpHybridBroadPhase@@UEAAXAEBVhknpSimulationThreadContext@@PEAVhknpBody@@PEBUhkAabb16@@PEAVWriter@?$hkBlockStream@UhknpBodyIdPair@@@@@Z
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Collide/BroadPhase/Hybrid/hknpHybridBroadPhase.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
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
template<class T0, class T1, class T2> class hknpHybridAabbTree;
template<class T0> class hkFixedArray;
template<class T0> class hkRelArray;
template<class T0> class hknpGrid;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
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
class hkCriticalSection;
class hkIntSpaceUtil;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hkUnionFind;
class hkcdVertex;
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
class hknpCollisionCacheManager;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpConvexPolytopeShape;
class hknpConvexShape;
class hknpCsAbstractJacGrid;
struct hknpCsContactJacInjector;
class hknpDeactivationManager;
struct hknpDeactivationState;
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
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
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
class hknpBroadPhase
{
public:
	virtual ~hknpBroadPhase();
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
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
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
class hkCommand
{
public:
	enum PrimaryType {};
	unsigned short m_sizePaddedTo16;
	unsigned char m_filterBits;
	hkEnum<hkCommand::PrimaryType,unsigned char> m_primaryType;
	unsigned short m_secondaryType;
};
struct hknpContactSolverType
{
	enum Enum {};
};
class hknpInplaceTriangleShape
{
public:
	unsigned char m_buffer[240];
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
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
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
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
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
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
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
	hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(DAT_145b02f18), "TtFindNewPairs");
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
	hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(DAT_145b02f18), DAT_142c630d0);
}
}   // namespace f4m_14178b7c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14178bcc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14178bcc0 {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 via hklayout); convertIntToFloatAabbIntSpace below ported from havokstuff 2014SDK hkIntSpaceUtil.inl:98-111 (HK_FORCE_INLINE, hkIntSpaceUtil.h:43); queryAabbWithNmp body inlined as the sibling worka79e280; hkAabb::overlapsUpdateSmallestNonExtraHitAabb is the prelude/SDK one

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkBlockStream;
template<class T0> class hknpGrid;
template<class T0, class T1, class T2> class hknpHybridAabbTree;
struct hkAabb16;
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
class hkBlockStreamCommandWriter;
class hkCommand;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
class hknpCollisionFilter;
struct hknpBodyIdPair;
class hknpWorld;
struct hknpCollisionQueryType { enum Enum { X }; };
struct hknpCollisionFlags;
class hknpCommandGrid;
struct hknpContactSolverType;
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
class hknpInplaceTriangleShape;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpModifierManager;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpQueryFilterData;
class hknpShape;
class hknpShapeTagCodec;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverStepInfo;
struct hknpSpaceSplitterData;
class hknpTriangleShape;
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
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;   // 0x0
    hkPadSpu<unsigned int> m_collisionFilterInfo;   // 0x4
    hkPadSpu<unsigned __int64> m_userData;   // 0x8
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
class hkCommand
{
public:
    enum PrimaryType {};   // enumerators are not in the PDB facts
    unsigned short m_sizePaddedTo16;   // 0x0
    unsigned char m_filterBits;   // 0x2
    hkEnum<hkCommand::PrimaryType,unsigned char> m_primaryType;   // 0x3
    unsigned short m_secondaryType;   // 0x4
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
struct hknpContactSolverType
{
    enum Enum {};   // enumerators are not in the PDB facts
};
class hknpInplaceTriangleShape
{
public:
    unsigned char m_buffer[240];   // 0x0
};
class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld *> m_world;   // 0x0
    hkPadSpu<hknpBodyQuality const *> m_qualities;   // 0x8
    hkPadSpu<unsigned int> m_numQualities;   // 0x10
    hkPadSpu<hknpMaterial const *> m_materials;   // 0x18
    hkPadSpu<unsigned int> m_numMaterials;   // 0x20
    hkPadSpu<hknpMotionProperties const *> m_motionProperties;   // 0x28
    hkPadSpu<hknpModifierManager *> m_modifierManager;   // 0x30
    hkPadSpu<hknpShapeTagCodec const *> m_shapeTagCodec;   // 0x38
    hknpContactSolverType::Enum m_contactSolverType;   // 0x40
    unsigned char pad_0044[0xc];
    hknpInplaceTriangleShape m_triangleShapePrototype0;   // 0x50
    hknpInplaceTriangleShape m_triangleShapePrototype1;   // 0x140
    hkPadSpu<hknpTriangleShape *> m_triangleShapePrototypes[2];   // 0x230
    hkPadSpu<hknpDeactivationThreadData *> m_deactivationData;   // 0x240
    hkPadSpu<hknpSolverStepInfo *> m_solverStepInfo;   // 0x248
    hkPadSpu<hknpDeactivationStepInfo *> m_deactivationStepInfo;   // 0x250
    hkPadSpu<hknpGrid<hknpIdxRange> *> m_cellIdxToGlobalSolverId;   // 0x258
    hkPadSpu<hknpSpaceSplitterData *> m_spaceSplitterData;   // 0x260
    hkPadSpu<bool> m_useHeapMemoryForJacobians;   // 0x268
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_tempAllocator;   // 0x270
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_heapAllocator;   // 0x278
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_jacobianAllocator;   // 0x280
    hknpCsContactJacInjector* m_jacInjectors[3];   // 0x288
    hkBlockStream<hkCommand> m_commandBlockStream;   // 0x2a0
    hkPadSpu<hkBlockStreamCommandWriter *> m_commandWriter;   // 0x3a0
    hkPadSpu<hknpCommandGrid *> m_commandGrid;   // 0x3a8
    hkBlockStreamBase::LinkedRange m_currentGridEntryRange;   // 0x3b0
    int m_currentGridEntryDebug;   // 0x3d0
    unsigned char pad_03d4[0xc];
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
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
    hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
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
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
    hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
    enum SpuFlagsEnum {};   // enumerators are not in the PDB facts
    hkTransformf m_transform;   // 0x0
    hknpCollisionFlags m_flags;   // 0x40
    unsigned int m_collisionFilterInfo;   // 0x44
    const hknpShape* m_shape;   // 0x48
    hkAabb16 m_aabb;   // 0x50
    hknpBodyId m_id;   // 0x60
    hknpBodyId m_nextAttachedBodyId;   // 0x64
    hknpMotionId m_motionId;   // 0x68
    unsigned int m_broadPhaseId;   // 0x6c
    hknpMaterialId m_materialId;   // 0x70
    hknpBodyQualityId m_qualityId;   // 0x72
    unsigned char m_timAngle;   // 0x73
    unsigned short m_maxTimDistance;   // 0x74
    unsigned short m_maxContactDistance;   // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;   // 0x7c
    hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;   // 0x7e
    unsigned char m_shapeSizeDiv16;   // 0x7f
    hkPackedUnitVector<4> m_motionToBodyRotation;   // 0x80
    unsigned __int64 m_userData;   // 0x88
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
class hkTask : public hkReferencedObject
{
public:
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
}   // namespace f4m_14178bcc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
