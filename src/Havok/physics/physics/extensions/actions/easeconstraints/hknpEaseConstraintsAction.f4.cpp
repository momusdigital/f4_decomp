// Functions of Havok/physics/physics/extensions/actions/easeconstraints/hknpEaseConstraintsAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSignal2.h"
#include "hkAabb16.h"
#include "shared/hkSignal.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpDeactivationState.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeQueryInfo.h"
#include "shared/hknpSimulation.h"
#include "shared/hknpStepInput.h"
#include "havok_base.h"
#include "types/hkpConstraintData.h"
#include "types/hkpConstraintAtom.h"
#include "types/hkpTwistLimitConstraintAtom.h"
#include "types/hkpConeLimitConstraintAtom.h"
#include "types/hkpAngLimitConstraintAtom.h"
#include "types/hkp2dAngConstraintAtom.h"
#include "types/_LIST_ENTRY.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkBlockStreamCommandWriter.h"
#include "types/hkCommand.h"
#include "types/hkCriticalSection.h"
#include "types/hkLocalFrame.h"
#include "types/hkPrimaryCommandDispatcher.h"
#include "types/hkRefCountedProperties.h"
#include "types/hkSecondaryCommandDispatcher.h"
#include "types/hkSignal0.h"
#include "types/hkTask.h"
#include "types/hkTaskGraph.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hknpAction.h"
#include "types/hknpArrayAction.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpBodyIdPair.h"
#include "types/hknpBodyQualityIdBaseDiscriminant.h"
#include "types/hknpBroadPhaseConfig.h"
#include "types/hknpClosestPointsQuery.h"

// @f4 0x141884450  Havok/physics/physics/extensions/actions/easeconstraints/hknpEaseConstraintsAction.cpp:141
namespace ns_hknpEaseConstraintsAction_ctor {
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant>
    hknpConstraintId;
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
class hknpConstraint {
public:
  hknpBodyId m_bodyIdA, m_bodyIdB;
  hkpConstraintData *m_data;
  hknpConstraintId m_id;
  unsigned short m_immediateId;
  unsigned char m_flags, m_type;
  hkpConstraintAtom* m_atoms;
  unsigned short m_sizeOfAtoms, m_sizeOfSchemas;
  unsigned char m_numSolverResults, m_numSolverElemTemps;
  unsigned short m_runtimeSize;
  void *m_runtime;
  hkUlong m_userData;
};
class hknpWorld;
class hknpConstraintManager {
public:
  hknpWorld *m_world;
  hknpConstraint *m_constraintBuffer;
  const hknpConstraint &getConstraint(hknpConstraintId id) const {
    return m_constraintBuffer[id.value()];
  }
};
class hknpWorld {
public:
  char bodyAndMotionManagers[0x120];
  hknpConstraintManager m_constraintManager;
  char worldSystems[0x690 - 0x130];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  const hknpConstraintManager &getConstraintManager() const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return m_constraintManager;
  }
  const hknpConstraint &getConstraint(hknpConstraintId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return getConstraintManager().getConstraint(id);
  }
};
extern void hkArrayBase_hknpBodyId_append(void *, hkMemoryAllocator &, const hknpBodyId *, int);
class hknpAction : public hkReferencedObject {
public:
  hkUlong m_userData;
  hknpAction() : m_userData(0) {}
};
class hknpArrayAction : public hknpAction {
public:
  hkArray<hknpBodyId> m_bodyIds;
  hknpArrayAction(const hknpBodyId *ids, int count) {
    hkArrayBase_hknpBodyId_append(&m_bodyIds, hkContainerHeapAllocator::s_alloc, ids, count);
  }
};
class hknpEaseConstraintsAction : public hknpArrayAction {
public:
  float m_duration, m_timePassed;
  hkArray<hknpConstraintId> m_constraintIds;
  hkArray<float> m_originalLimits;
  hknpEaseConstraintsAction(const hknpWorld *, const hknpConstraintId *, int);

protected:
  static void _saveLimits(hkArray<float> &, const hknpConstraint &);
};
// src: PC_PDB_2019 0x141884450
hknpEaseConstraintsAction::hknpEaseConstraintsAction(
    const hknpWorld *world, const hknpConstraintId *ids, int numIds)
    : hknpArrayAction(0, 0), m_duration(-1.0f), m_timePassed(0) {
  m_constraintIds.reserve(numIds);
  m_bodyIds.reserve(numIds * 2);
  for (int i = 0; i < numIds; ++i) {
    const hknpConstraint &constraint = world->getConstraint(ids[i]);
    int type = constraint.m_data->getType();
    if (type == 7 || type == 2) {
      m_constraintIds.pushBack(ids[i]);
      if (m_bodyIds.indexOf(constraint.m_bodyIdA) < 0)
        m_bodyIds.pushBack(constraint.m_bodyIdA);
      if (m_bodyIds.indexOf(constraint.m_bodyIdB) < 0)
        m_bodyIds.pushBack(constraint.m_bodyIdB);
      _saveLimits(m_originalLimits, constraint);
    }
  }
}
}   // namespace ns_hknpEaseConstraintsAction_ctor

// @f4 0x141884a70  Havok/physics/physics/extensions/actions/easeconstraints/hknpEaseConstraintsAction.cpp:52
namespace ns_hknpEaseConstraintsAction_restoreLimits {
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant>
    hknpConstraintId;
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
class hkpConstraintData : public hkReferencedObject {
public:
  enum Type { LimitedHinge = 2, Ragdoll = 7 };
  virtual int getType() const;
  hkUlong m_userData;
};
class hknpConstraint {
public:
  hknpBodyId m_bodyIdA, m_bodyIdB;
  hkpConstraintData *m_data;
  hknpConstraintId m_id;
  unsigned short m_immediateId;
  unsigned char m_flags, m_type;
  hkpConstraintAtom* m_atoms;
  unsigned short m_sizeOfAtoms, m_sizeOfSchemas;
  unsigned char m_numSolverResults, m_numSolverElemTemps;
  unsigned short m_runtimeSize;
  void *m_runtime;
  hkUlong m_userData;
};
class hknpWorld;
class hknpConstraintManager {
public:
  hknpWorld *m_world;
  hknpConstraint *m_constraintBuffer;
  const hknpConstraint &getConstraint(hknpConstraintId id) const {
    return m_constraintBuffer[id.value()];
  }
};
class hknpWorld {
public:
  char bodyAndMotionManagers[0x120];
  hknpConstraintManager m_constraintManager;
  char worldSystems[0x690 - 0x130];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  const hknpConstraintManager &getConstraintManager() const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return m_constraintManager;
  }
  const hknpConstraint &getConstraint(hknpConstraintId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return getConstraintManager().getConstraint(id);
  }
};
struct hkpSetLocalTransformsConstraintAtom {
  hkUint16 m_type;
  hkTransformf m_transformA, m_transformB;
};
class hkpLimitedHingeConstraintData : public hkpConstraintData {
public:
  hkpSetLocalTransformsConstraintAtom m_transforms;
  char m_stabilizationMotorAndFriction[72];
  hkpAngLimitConstraintAtom m_angLimit;
  hkp2dAngConstraintAtom m_2dAng;
};
class hkpRagdollConstraintData : public hkpConstraintData {
public:
  hkpSetLocalTransformsConstraintAtom m_transforms;
  char m_stabilizationMotorsAndFriction[128];
  hkpTwistLimitConstraintAtom m_twistLimit;
  hkpConeLimitConstraintAtom m_coneLimit, m_planesLimit;
};

class hknpEaseConstraintsAction {
protected:
  static void _restoreLimits(const hknpWorld &,
                             const hkArray<hknpConstraintId> &,
                             const hkArray<float> &);
};

static __forceinline void
restoreConstraintLimits(const hknpConstraint &constraint,
                        const hkArray<float> &src, int &limitIndex) {
  hkpConstraintData *data = constraint.m_data;
  switch (data->getType()) {
  case hkpConstraintData::LimitedHinge: {
    hkpLimitedHingeConstraintData *hinge =
        static_cast<hkpLimitedHingeConstraintData *>(data);
    hinge->m_angLimit.m_maxAngle = src[limitIndex++];
    hinge->m_angLimit.m_minAngle = src[limitIndex++];
    break;
  }
  case hkpConstraintData::Ragdoll: {
    hkpRagdollConstraintData *ragdoll =
        static_cast<hkpRagdollConstraintData *>(data);
    ragdoll->m_coneLimit.m_maxAngle = src[limitIndex++];
    ragdoll->m_planesLimit.m_maxAngle = src[limitIndex++];
    ragdoll->m_planesLimit.m_minAngle = src[limitIndex++];
    ragdoll->m_twistLimit.m_maxAngle = src[limitIndex++];
    ragdoll->m_twistLimit.m_minAngle = src[limitIndex++];
    break;
  }
  }
}

// src: PC_PDB_2019 0x141884a70
void hknpEaseConstraintsAction::_restoreLimits(
    const hknpWorld &world, const hkArray<hknpConstraintId> &dst,
    const hkArray<float> &src) {
  int limitIndex = 0;
  for (int i = 0; i < dst.getSize(); ++i) {
    restoreConstraintLimits(world.getConstraint(dst[i]), src, limitIndex);
  }
}
}   // namespace ns_hknpEaseConstraintsAction_restoreLimits

// @f4 0x141884bc0  Havok/physics/physics/extensions/actions/easeconstraints/hknpEaseConstraintsAction.cpp:91
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpEaseConstraintsAction_loosenConstraints_hkArray {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpEaseConstraintsAction::_loosenConstraints (0x141884bc0, 237 bytes). Inline this text into the source; keep the shared include.
//
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
template<class T0> class hkBlockStream;
template<class T0> class hknpGrid;
template<class T0> struct hkSignal1;
template<class T0, class T1, class T2> struct hkSignal3;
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
class hkIntSpaceUtil;
struct hkSlot;
class hknpActionManager;
struct hknpBodyCinfo;
class hknpBodyManager;
class hknpBodyQualityLibrary;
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
class hknpEaseConstraintsAction;
class hknpEventDispatcher;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
class hknpMaterial;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
struct hknpMotionCinfo;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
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
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
class hknpEaseConstraintsAction : public hknpArrayAction
{
public:
protected:
	static void _loosenConstraints(hknpWorld const & world, hkArray<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>,hkContainerHeapAllocator> const & constraintIds);
public:
	float m_duration;
	float m_timePassed;
	hkArray<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>,hkContainerHeapAllocator> m_constraintIds;
	hkArray<float,hkContainerHeapAllocator> m_originalLimits;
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
template<> class hknpGrid<hkBlockStreamBase::LinkedRange>
{
public:
	hkArray<hkBlockStreamBase::LinkedRange,hkContainerHeapAllocator> m_entries;
};
class hknpCommandGrid : public hknpGrid<hkBlockStreamBase::LinkedRange>
{
public:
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
class hknpCollisionFilter : public hkReferencedObject
{
public:
	enum Type {};
	hkEnum<hknpCollisionFilter::Type,unsigned char> m_type;
};
namespace hkpConstraintDataUtils {
	hkResult loosenConstraintLimits(hkpConstraintData * data, hkTransformf const & bodyATransform, hkTransformf const & bodyBTransform);
}
typedef hknpEaseConstraintsAction hkl_t0;
typedef hknpArrayAction hkl_t1;
typedef hknpAction hkl_t2;
typedef hknpBodyId hkl_t3;
typedef hknpBodyIdBaseDiscriminant hkl_t4;
typedef hknpConstraintIdDiscriminant hkl_t5;
typedef hknpWorld hkl_t6;
typedef hknpBodyManager hkl_t7;
typedef hknpMotionManager hkl_t8;
typedef hknpMotionId hkl_t9;
typedef hknpBody hkl_t10;
typedef hknpCollisionFlags hkl_t11;
typedef hkAabb16 hkl_t12;
typedef hknpMaterialId hkl_t13;
typedef hknpBodyQualityId hkl_t14;
typedef hknpBodyManager::PropertyBuffer hkl_t15;
typedef hkBitField hkl_t16;
typedef hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > hkl_t17;
typedef hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > > hkl_t18;
typedef hknpBodyManager::ScheduledBodyChange hkl_t19;
typedef hknpMotion hkl_t20;
typedef hknpMotionPropertiesId hkl_t21;
typedef hknpMotionIdBaseDiscriminant hkl_t22;
typedef hknpMotionManager::CellData hkl_t23;
typedef hknpConstraintManager hkl_t24;
typedef hknpConstraint hkl_t25;
typedef hkpConstraintData hkl_t26;
typedef hknpModifierManager hkl_t27;
typedef hknpModifierManager::ModifierEntries hkl_t28;
typedef hknpModifierManager::ModifierEntry hkl_t29;
typedef hkBlockStreamAllocator hkl_t30;
typedef hknpSimulation hkl_t31;
typedef hknpSpaceSplitter hkl_t32;
typedef hknpBroadPhase hkl_t33;
typedef hkIntSpaceUtil hkl_t34;
typedef hknpCollisionCacheManager hkl_t35;
typedef hknpCollisionCacheStream hkl_t36;
typedef hknpCollisionCache hkl_t37;
typedef hknpCollisionCacheType hkl_t38;
typedef hknpBodyQuality hkl_t39;
typedef hkBlockStream<hknpCollisionCache> hkl_t40;
typedef hkBlockStreamBase::Stream hkl_t41;
typedef hkBlockStreamBase::Range hkl_t42;
typedef hknpGrid<hkBlockStreamBase::Range> hkl_t43;
typedef hknpCollisionDispatcher hkl_t44;
typedef hknpCollisionQueryDispatcherBase hkl_t45;
typedef hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpClosestPointsQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *)> hkl_t46;
typedef hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpShapeCastQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *,hknpCollisionQueryCollector *)> hkl_t47;
typedef hkBlockStream<char> hkl_t48;
typedef hkBlockStreamBase::Block hkl_t49;
typedef hknpContactSolverType hkl_t50;
typedef hknpContactConstraintSolver hkl_t51;
typedef hknpConstraintSolver hkl_t52;
typedef hknpConstraintAtomSolver hkl_t53;
typedef hknpSolverInfo hkl_t54;
typedef hknpSolverVelocity hkl_t55;
typedef hknpSolverSumVelocity hkl_t56;
typedef hknpDeactivationManager hkl_t57;
typedef hknpWorldSignals hkl_t58;
typedef hknpWorldSignals::WorldDestroyedSignal hkl_t59;
typedef hkSignal1<hknpWorld *> hkl_t60;
typedef hkSignal hkl_t61;
typedef hkSlot hkl_t62;
typedef hkPtrAndInt<hkSlot,unsigned int,3> hkl_t63;
typedef hknpWorldSignals::WorldShiftedSignal hkl_t64;
typedef hkSignal2<hknpWorld *,hkVector4f const &> hkl_t65;
typedef hknpWorldSignals::BodyBufferFullSignal hkl_t66;
typedef hkSignal2<hknpWorld *,hknpBodyManager *> hkl_t67;
typedef hknpWorldSignals::BodyBufferChangedSignal hkl_t68;
typedef hknpWorldSignals::BodyCreatedSignal hkl_t69;
typedef hknpBodyCinfo hkl_t70;
typedef hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId> hkl_t71;
typedef hknpWorldSignals::BodyAddedSignal hkl_t72;
typedef hkSignal2<hknpWorld *,hknpBodyId> hkl_t73;
typedef hknpWorldSignals::BodyRemovedSignal hkl_t74;
typedef hknpWorldSignals::BodyDestroyedSignal hkl_t75;
typedef hknpWorldSignals::MotionBufferFullSignal hkl_t76;
typedef hkSignal2<hknpWorld *,hknpMotionManager *> hkl_t77;
typedef hknpWorldSignals::MotionBufferChangedSignal hkl_t78;
typedef hknpWorldSignals::MotionCreatedSignal hkl_t79;
typedef hknpMotionCinfo hkl_t80;
typedef hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId> hkl_t81;
typedef hknpWorldSignals::MotionDestroyedSignal hkl_t82;
typedef hkSignal2<hknpWorld *,hknpMotionId> hkl_t83;
typedef hknpWorldSignals::StaticBodyMovedSignal hkl_t84;
typedef hknpWorldSignals::BodySwitchStaticDynamicSignal hkl_t85;
typedef hkSignal3<hknpWorld *,hknpBodyId,bool> hkl_t86;
typedef hknpWorldSignals::BodyAttachToCompoundSignal hkl_t87;
typedef hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId> hkl_t88;
typedef hknpWorldSignals::BodyDetachToCompoundSignal hkl_t89;
typedef hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId> hkl_t90;
typedef hknpWorldSignals::BodyShapeSetSignal hkl_t91;
typedef hknpShape hkl_t92;
typedef hknpCollisionDispatchType hkl_t93;
typedef hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &> hkl_t94;
typedef hknpWorldSignals::BodyChangedSignal hkl_t95;
typedef hknpWorldSignals::ConstraintBufferFullSignal hkl_t96;
typedef hkSignal2<hknpWorld *,hknpConstraintManager *> hkl_t97;
typedef hknpWorldSignals::ConstraintBufferChangedSignal hkl_t98;
typedef hknpWorldSignals::ConstraintCreatedSignal hkl_t99;
typedef hknpConstraintCinfo hkl_t100;
typedef hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > hkl_t101;
typedef hknpWorldSignals::ConstraintDestroyedSignal hkl_t102;
typedef hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > hkl_t103;
typedef hknpWorldSignals::ConstraintEnabledSignal hkl_t104;
typedef hknpWorldSignals::ConstraintDisabledSignal hkl_t105;
typedef hknpWorldSignals::ImmediateConstraintAddedSignal hkl_t106;
typedef hkSignal2<hknpWorld *,hknpConstraint *> hkl_t107;
typedef hknpWorldSignals::PreCollideSignal hkl_t108;
typedef hknpStepInput hkl_t109;
typedef hkSignal2<hknpWorld *,hknpStepInput const &> hkl_t110;
typedef hknpWorldSignals::PostCollideSignal hkl_t111;
typedef hknpSolverData hkl_t112;
typedef hknpCsContactJacGrid hkl_t113;
typedef hknpCsContactJacRange hkl_t114;
typedef hknpCsJacAndTempsRange hkl_t115;
typedef hknpCsJacRange hkl_t116;
typedef hkBlockStreamBase::LinkedRange hkl_t117;
typedef hknpCsContactJacWriter::SolveStateInfo hkl_t118;
typedef hknpCsContactJacWriter hkl_t119;
typedef hkBlockStream<unsigned char>::Writer hkl_t120;
typedef hkBlockStream<unsigned char> hkl_t121;
typedef hkBlockStreamBase::Writer hkl_t122;
typedef hknpGrid<hknpCsContactJacRange> hkl_t123;
typedef hknpCsAtomJacGrid hkl_t124;
typedef hknpCsAtomJacRange hkl_t125;
typedef hknpGrid<hknpCsAtomJacRange> hkl_t126;
typedef hkSignal2<hknpWorld *,hknpSolverData *> hkl_t127;
typedef hknpWorldSignals::PreSolveSignal hkl_t128;
typedef hknpWorldSignals::PostSolveSignal hkl_t129;
typedef hkPrimaryCommandDispatcher hkl_t130;
typedef hkSecondaryCommandDispatcher hkl_t131;
typedef hknpMaterialLibrary hkl_t132;
typedef hknpMaterialLibrary::MaterialAddedSignal hkl_t133;
typedef hkSignal1<hknpMaterialId> hkl_t134;
typedef hknpMaterialLibrary::MaterialModifiedSignal hkl_t135;
typedef hknpMaterialLibrary::MaterialRemovedSignal hkl_t136;
typedef hknpMaterial hkl_t137;
typedef hknpMaterial::FreeListArrayOperations hkl_t138;
typedef hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations> hkl_t139;
typedef hknpMotionPropertiesLibrary hkl_t140;
typedef hknpMotionPropertiesLibrary::MotionPropertiesAddedSignal hkl_t141;
typedef hkSignal1<hknpMotionPropertiesId> hkl_t142;
typedef hknpMotionPropertiesLibrary::MotionPropertiesModifiedSignal hkl_t143;
typedef hknpMotionPropertiesLibrary::MotionPropertiesRemovedSignal hkl_t144;
typedef hknpMotionProperties hkl_t145;
typedef hknpMotionProperties::FreeListArrayOperations hkl_t146;
typedef hkFreeListArray<hknpMotionProperties,hknpMotionPropertiesId,8,hknpMotionProperties::FreeListArrayOperations> hkl_t147;
typedef hknpBodyQualityLibrary hkl_t148;
typedef hknpBodyQualityLibrary::QualityModifiedSignal hkl_t149;
typedef hkSignal1<hknpBodyQualityId> hkl_t150;
typedef hknpShapeManager hkl_t151;
typedef hknpShapeManager::MutableShapeInfo hkl_t152;
typedef hknpShapeSignals hkl_t153;
typedef hknpShapeSignals::ShapeMutatedSignal hkl_t154;
typedef hkSignal1<unsigned char> hkl_t155;
typedef hknpShapeSignals::ShapeDestroyedSignal hkl_t156;
typedef hkSignal0 hkl_t157;
typedef hknpShapeTagCodec hkl_t158;
typedef hknpNullShapeTagCodec hkl_t159;
typedef hknpEventDispatcher hkl_t160;
typedef hkBlockStream<hkCommand> hkl_t161;
typedef hknpInternalCommandProcessor hkl_t162;
typedef hknpPostCollideTask hkl_t163;
typedef hkTask hkl_t164;
typedef hknpPostSolveTask hkl_t165;
typedef hknpSimulationContext hkl_t166;
typedef hknpSimulationThreadContext hkl_t167;
typedef hknpInplaceTriangleShape hkl_t168;
typedef hkCommand hkl_t169;
typedef hknpCommandGrid hkl_t170;
typedef hknpGrid<hkBlockStreamBase::LinkedRange> hkl_t171;
typedef hknpActionManager hkl_t172;
typedef hknpActionManager::Signals hkl_t173;
typedef hknpActionManager::ActionAddedSignal hkl_t174;
typedef hkSignal1<hknpAction *> hkl_t175;
typedef hknpActionManager::ActionRemovedSignal hkl_t176;
typedef hknpWorldCinfo hkl_t177;
typedef hknpBroadPhaseConfig hkl_t178;
typedef hknpCollisionFilter hkl_t179;
typedef hknpThreadSafetyCheck hkl_t180;
typedef hknpThreadSafetyCheck::State hkl_t181;
typedef hkCriticalSection hkl_t182;
typedef _RTL_CRITICAL_SECTION hkl_t183;
typedef _RTL_CRITICAL_SECTION_DEBUG hkl_t184;
typedef _LIST_ENTRY hkl_t185;
struct hkl_ReadCheck
{
	const hknpWorld* m_world;
	hkl_ReadCheck(const hknpWorld* world) : m_world(world) { const_cast<hknpThreadSafetyCheck&>(m_world->m_threadSafetyCheck).acquireReadAccess(); }
	~hkl_ReadCheck() { const_cast<hknpThreadSafetyCheck&>(m_world->m_threadSafetyCheck).releaseReadAccess(); }
};
inline const hknpBody& hkl_getBody(const hknpWorld& world, hknpBodyId id)
{
	hkl_ReadCheck check(&world);
	return world.m_bodyManager.m_bodies[(int)id.value()];
}
inline const hknpConstraint& hkl_getConstraint(const hknpWorld& world, unsigned int id)
{
	hkl_ReadCheck check(&world);
	{ hkl_ReadCheck inner(&world); }
	return world.m_constraintManager.m_constraintBuffer[id];
}
void hknpEaseConstraintsAction::_loosenConstraints(const hknpWorld& world, const hkArray<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>,hkContainerHeapAllocator>& constraintIds)
{
	for (int i = constraintIds.getSize() - 1; i >= 0; --i)
	{
		const hknpConstraint& constraint = hkl_getConstraint(world, constraintIds[i].value());
		hkpConstraintDataUtils::loosenConstraintLimits(constraint.m_data,
			hkl_getBody(world, constraint.m_bodyIdA).m_transform, hkl_getBody(world, constraint.m_bodyIdB).m_transform);
	}
}
}   // namespace ns_hknpEaseConstraintsAction_loosenConstraints_hkArray
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141884e60  Havok/physics/physics/extensions/actions/hknpAction.h:173
namespace ns_hknpArrayAction_ctor {
class hkMemoryAllocator
{
public:
    virtual void Slot0();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hknpBodyId
{
    unsigned int m_serialAndIndex;
};

template <class T>
class hkArrayBase
{
public:
    void _append(hkMemoryAllocator& allocator, const T* ptr, int num);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray() { this->m_data = 0; this->m_size = 0; this->m_capacityAndFlags = 0x80000000; }
};


class hknpAction : public hkReferencedObject
{
public:
    hknpAction() : m_userData(0) {}
    unsigned long long m_userData;
};

class hknpArrayAction : public hknpAction
{
public:
    hknpArrayAction(const hknpBodyId* bodyIds, int numBodyIds);
    hkArray<hknpBodyId> m_bodyIds;
};

// src: PC_PDB_2019 0x141884e60
hknpArrayAction::hknpArrayAction(const hknpBodyId* bodyIds, int numBodyIds)
{
    m_bodyIds._append(hkContainerHeapAllocator_s_alloc, bodyIds, numBodyIds);
}
}   // namespace ns_hknpArrayAction_ctor

// @f4 0x141885080
namespace ns_hknpArrayAction_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141885080
// hknpArrayAction's scalar deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkContainerHeapAllocator
{
public:
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return hkContainerHeapAllocator_s_alloc;
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Element
{
    uint8_t unk00[0x4];
};


class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hknpArrayAction : public hkReferencedObject
{
public:
    virtual ~hknpArrayAction() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hknpArrayAction) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hknpArrayAction_scalar_deleting_dtor(unsigned int auiFlags);

    uint8_t unk10[0x18 - 0x10];
    hkArray<Element, hkContainerHeapAllocator> m_array;
};

// The compiler-generated scalar deleting destructor, written out under the placeholder name.
void* hknpArrayAction::hknpArrayAction_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hknpArrayAction::~hknpArrayAction();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hknpArrayAction_scalar_deleting_dtor
