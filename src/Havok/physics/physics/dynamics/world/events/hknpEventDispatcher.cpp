// Functions of Havok/physics/physics/dynamics/world/events/hknpEventDispatcher in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <stdint.h>
#include <intrin.h>
#include "havok_base.h"
#include <cstdint>
#include "BSTArray.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkObj.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSignal.h"
#include "shared/hkSlot.h"
#include "shared/hkStringMapOperations.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpSimulation.h"
#include "hknpCollisionTypes.h"
#include "shared/hkFixedArray.h"
#include "hkAabb16.h"
#include "shared/hkSignal2.h"
#include "shared/hkCachedHashMap.h"
#include "types/hknpEventHandlerInput.h"
#include "types/hknpEvent.h"
#include "types/hkSecondaryCommandDispatcher.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkBlockStreamCommandWriter.h"
#include "types/hkCommand.h"
#include "types/hkLocalFrame.h"
#include "types/hkPrimaryCommandDispatcher.h"
#include "types/hkRefCountedProperties.h"
#include "types/hkSignal0.h"
#include "types/hkTask.h"
#include "types/hkTaskGraph.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hkUnionFind.h"
#include "types/hknpAction.h"
#include "types/hknpActionManager.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpBodyIdPair.h"
#include "types/hknpBodyQualityIdBaseDiscriminant.h"
#include "types/hknpBroadPhaseConfig.h"
#include "types/hknpClosestPointsQuery.h"
#include "types/hknpCollisionCacheManager.h"
#include "types/hknpCollisionDetector.h"
#include "types/hknpCollisionDispatcher.h"
#include "shared/hknpCollisionQueryContext.h"
#include "types/hknpCollisionQueryDispatcherBase.h"
#include "types/hknpConstraint.h"
#include "types/hknpConstraintAtomSolver.h"
#include "types/hknpConstraintCinfo.h"
#include "types/hknpConstraintSolver.h"
#include "types/hknpContactConstraintSolver.h"
#include "types/hknpCsAbstractJacGrid.h"
#include "types/hknpDeactivationManager.h"
#include "shared/hknpDeactivationState.h"
#include "types/hknpDeactivationStepInfo.h"
#include "types/hknpIdxRange.h"
#include "types/hknpImmediateConstraintIdDiscriminant.h"
#include "types/hknpInternalCommandProcessor.h"
#include "types/hknpIslandIdDiscriminant.h"
#include "types/hknpMaterialIdBaseDiscriminant.h"
#include "types/hknpMaterialLibrary.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/hknpMotionPropertiesIdBaseDiscriminant.h"
#include "types/hknpMotionPropertiesLibrary.h"
#include "types/hknpNullShapeTagCodec.h"
#include "types/hknpPostCollideTask.h"
#include "types/hknpPostSolveTask.h"
#include "shared/hknpQueryFilterData.h"
#include "types/hknpShapeCastQuery.h"
#include "shared/hknpShapeQueryInfo.h"
#include "types/hknpShapeSignals.h"
#include "types/hknpShapeTagCodec.h"
#include "types/hknpSimulationContext.h"
#include "types/hknpSolverIdDiscriminant.h"
#include "hknpSolverInfo.h"
#include "types/hknpSpaceSplitter.h"
#include "types/hknpSpaceSplitterData.h"
#include "shared/hknpStepInput.h"
#include "types/hknpSurfaceVelocity.h"
#include "types/hknpWorldSignals.h"
#include "types/hkpConstraintAtom.h"
#include "types/hkpConstraintData.h"

// @f4 0x141773500  Havok/physics/physics/dynamics/world/events/hknpEventDispatcher.cpp:92
namespace ns_hknpEventDispatcher_getSignal {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hknpWorld;
struct hknpSolverData;




struct hknpEventType
{
    enum Enum
    {
        NUM_TYPES = 0
    };
};

template<typename P1, typename P2>
struct hkSignal2
{
    hkSlot* m_slots;
};

struct hknpEventSignal : public hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>
{
};


class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
public:
    enum { INVALID_ENTRY = 0xffff };

    struct Entry
    {
        hkUint16                               m_nextEntry;
        hkEnum<hknpEventType::Enum, hkUint16>  m_eventType;
        hknpEventSignal                        m_signal;
    };

    hknpEventSignal& getSignal(hknpEventType::Enum eventType);

protected:
    Entry* allocateEntry(hknpBodyId bodyId);

    hknpWorld*                                  m_world;
    hknpSolverData*                             m_solverData;
    void*                                       m_commandWriter;
    hknpSimulationThreadContext*                m_simulationThreadContext;
    hkUint16                                    m_firstFreeElement;
    hkArray<Entry, hkContainerHeapAllocator>    m_entryPool;
    hkArray<hkUint16, hkContainerHeapAllocator> m_bodyToEntryMap;
};

// The global signals hang off body 0's entry chain.
// src: PC_PDB_2019 0x141773500
hknpEventSignal& hknpEventDispatcher::getSignal(hknpEventType::Enum eventType)
{
    for (hkUint16 i = m_bodyToEntryMap[0]; i != INVALID_ENTRY; i = m_entryPool[i].m_nextEntry)
    {
        if (m_entryPool[i].m_eventType == eventType)
        {
            return m_entryPool[i].m_signal;
        }
    }
    Entry* entry = allocateEntry(hknpBodyId(0));
    entry->m_eventType = eventType;
    return entry->m_signal;
}
}   // namespace ns_hknpEventDispatcher_getSignal

// @f4 0x141773570  Havok/physics/physics/dynamics/world/events/hknpEventDispatcher.cpp:69
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpEventDispatcher_getSignal_hknpBodyId {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
template<class T0> class hkBlockStream;
template<class T0> class hknpGrid;
template<class T0> struct hkSignal1;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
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
class hkCriticalSection;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal0;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hkUnionFind;
class hknpAction;
class hknpActionManager;
struct hknpBodyCinfo;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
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
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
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
template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
public:
    class Writer;
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
    };
};
class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
};
template<class T0, class T1> struct hkSignal2 : public hkSignal
{
};
struct hknpEventSignal : public hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>
{
};
struct hknpEventType
{
    enum Enum {};
};
class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
public:
    struct Entry;
    struct Entry
    {
        unsigned short m_nextEntry;
        hkEnum<hknpEventType::Enum,unsigned short> m_eventType;
        hknpEventSignal m_signal;
    };
    hknpEventSignal & getSignal(hknpEventType::Enum eventType, hknpBodyId id);
protected:
    hknpEventDispatcher::Entry * allocateEntry(hknpBodyId id);
public:
    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    hkBlockStream<hkCommand>::Writer* m_commandWriter;
    hknpSimulationThreadContext* m_simulationThreadContext;
    unsigned short m_firstFreeElement;
    hkArray<hknpEventDispatcher::Entry,hkContainerHeapAllocator> m_entryPool;
    hkArray<unsigned short,hkContainerHeapAllocator> m_bodyToEntryMap;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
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
struct hkSignal0 : public hkSignal
{
};
template<class T0> struct hkSignal1 : public hkSignal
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
template<class T0, class T1, class T2> struct hkSignal3 : public hkSignal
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
struct hknpBodyIdBaseDiscriminant
{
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
class hknpBodyQuality
{
public:
    enum FlagsEnum {};
    int m_priority;
    hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_supportedFlags;
    hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_requestedFlags;
    float m_contactCachingRelativeMovementThreshold;
};
struct hknpCollisionCacheType
{
    enum Enum {};
};
struct hknpCollisionCache
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkEnum<hknpCollisionCacheType::Enum,unsigned char> m_type;
    unsigned char m_sizeDiv16;
    __declspec(align(2)) unsigned char m_scratch[0x2];
    unsigned short m_linearTim;
    hkFlags<hknpBodyQuality::FlagsEnum,unsigned short> m_qualityFlagsOrTriggerFlags;
};
class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache>
{
public:
};
template<class T0> class hknpGrid
{
public:
    hkArray<T0,hkContainerHeapAllocator> m_entries;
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
struct hknpStepInput
{
    float m_deltaTime;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    int m_numCpuThreads;
    int m_numSpuThreads;
};
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
    class Writer;
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
    };
};
template<> class hkBlockStream<hknpCollisionPair> : public hkBlockStreamBase::Stream
{
public:
};
struct hknpCollisionPair
{
    hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant> m_id[2];
    unsigned char m_cell[2];
};
class hknpCdPairStream : public hkBlockStream<hknpCollisionPair>
{
public:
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
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
public:
};
class hknpSolverData : public hkBaseObject
{
public:
    struct ThreadData;
    struct ThreadData
    {
        hknpCdPairStream m_activePairStream;
        hkBlockStream<unsigned char> m_jacMovingStream;
        hkBlockStream<unsigned char> m_jacFixedStream;
        hkBlockStream<unsigned char> m_jacConstraintsStream;
        hkBlockStream<unsigned char> m_solverTempsStream;
    };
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
template<class T0, class T1, int V2, class T3> struct hkFreeListArray
{
    hkArray<hkFreeListArrayElement<T0>,hkContainerHeapAllocator> m_elements;
    int m_firstFree;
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
class hknpCommandGrid : public hknpGrid<hkBlockStreamBase::LinkedRange>
{
public:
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
class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
    unsigned char pad_0034[0xc];
};
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face;
    struct Face
    {
        unsigned short m_firstIndex;
        unsigned char m_numIndices;
        unsigned char m_minHalfAngle;
    };
    hkRelArray<hkVector4f> m_planes;
    hkRelArray<hknpConvexPolytopeShape::Face> m_faces;
    hkRelArray<unsigned char> m_indices;
};
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
};
struct hknpDeactivationThreadData
{
    hkBitField m_solverVelOkToDeactivate;
    unsigned char pad_0018[0x8];
};
class hknpSolverStepInfo
{
public:
    hkPadSpu<hkBlockStreamAllocator *> m_tempAllocator;
    hkPadSpu<hkBlockStreamAllocator *> m_heapAllocator;
    hknpSimulationContext* m_simulationContext;
    hknpSolverData* m_solverData;
    hkPadSpu<hkBool> m_updateBodiesOnLastSubIntegrationStep;
    hkPadSpu<hknpSolverInfo const *> m_solverInfo;
    hkPadSpu<hknpSpaceSplitter const *> m_spaceSplitter;
    hkPadSpu<hkIntSpaceUtil const *> m_intSpaceUtil;
    hkPadSpu<hknpIdxRange *> m_motionGridEntriesStart;
    hkPadSpu<hknpBody *> m_bodies;
    hkPadSpu<hknpMotion *> m_motions;
    hkPadSpu<hknpBodyQuality const *> m_qualities;
    hkPadSpu<hknpSolverVelocity *> m_solverVelocities;
    hkPadSpu<hknpConstraint const *> m_constraints;
    hkPadSpu<hknpCsAbstractJacGrid *> m_jacGrids[3];
    hkPadSpu<hknpSolverSumVelocity *> m_solverSumVelocities;
    hkPadSpu<hknpDeactivationState *> m_deactivationStates;
    hkPadSpu<hknpMotionProperties const *> m_motionProperties;
    hkPadSpu<unsigned int> m_numMotionProperties;
    hkPadSpu<hknpBodyId const *> m_dynamicBodyIds;
    hkPadSpu<unsigned int> m_numDynamicBodyIds;
    hkPadSpu<unsigned int *> m_numBodyChunksUpdated;
    unsigned int m_numBodyChunksUpdatedVar;
    unsigned char pad_00c4[0xc];
};
class hknpDeactivationStepInfo
{
public:
    hkUnionFind* m_unionFind;
    hkFixedArray<int>* m_buffer;
    hknpDeactivationThreadData m_data[12];
    int m_numBodies;
    int m_numThreads;
    bool m_canAddEdges;
};
struct hknpIdxRange
{
    int m_start;
    int m_numElements;
};
struct hknpSpaceSplitterData
{
    class Int64Vector4;
    class Int64Vector4
    {
    public:
        __int64 m_values[4];
    };
    hknpSpaceSplitterData::Int64Vector4 m_cellCenter[16];
};
class hkThreadLocalBlockStreamAllocator
{
public:
    int m_threadId;
    hkPadSpu<hkBlockStreamAllocator *> m_blockStreamAllocator;
    hkPadSpu<int> m_numFreeBlocks;
    hkBlockStreamBase::Block* m_freeBlocks[8];
};
class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher
{
public:
    hkBlockStream<hkCommand>::Writer m_writer;
};
struct hknpEventHandlerInput
{
    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    hkBlockStream<hkCommand>::Writer* m_commandWriter;
    hknpSimulationThreadContext* m_simulationThreadContext;
    unsigned int m_bodiesAreReversed;
};
struct hknpEvent : public hkCommand
{
};
// src: rebuilt from the listing and PDB layouts (no SDK body for hknp in the 2014 tree)
struct hknpReadAccessScope
{
    hknpThreadSafetyCheck* m_check;
    hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
};
static inline int hknpWorld_getBodyBufferCapacity(hknpWorld* world)
{
    hknpReadAccessScope scope(&world->m_threadSafetyCheck);
    return world->m_bodyManager.m_bodies.getCapacity();
}
hknpEventSignal& hknpEventDispatcher::getSignal(hknpEventType::Enum eventType, hknpBodyId id)
{
    const unsigned size = (unsigned)m_bodyToEntryMap.getSize();
    if (size < (unsigned)hknpWorld_getBodyBufferCapacity(m_world))
    {
        m_bodyToEntryMap.setSize(hknpWorld_getBodyBufferCapacity(m_world), 0xffff);
    }
    unsigned short idx = m_bodyToEntryMap[id.value()];
    for (; idx != 0xffff; idx = m_entryPool[idx].m_nextEntry)
    {
        if (m_entryPool[idx].m_eventType == eventType)
        {
            return m_entryPool[idx].m_signal;
        }
    }
    Entry* e = allocateEntry(id);
    hknpEventSignal& sig = e->m_signal;
    e->m_eventType = eventType;
    return sig;
}
}   // namespace ns_hknpEventDispatcher_getSignal_hknpBodyId
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417736b0  Havok/physics/physics/dynamics/world/events/hknpEventDispatcher.cpp:109
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpEventDispatcher_unsubscribeAllSignals {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?unsubscribeAllSignals@hknpEventDispatcher@@QEAAXUhknpBodyId@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/World/Events/hknpEventDispatcher.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0> class hkBlockStream;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<class T0> struct hkSignal1;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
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
class hkCriticalSection;
class hkIntSpaceUtil;
struct hkSlot;
struct hknpBodyCinfo;
class hknpBodyManager;
class hknpBodyQualityLibrary;
class hknpCdPairStream;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
class hknpCollisionFilter;
struct hknpCollisionPair;
class hknpCollisionQueryCollector;
class hknpCommandGrid;
class hknpConstraintManager;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
struct hknpEventSignal;
struct hknpEventType;
struct hknpMotionCinfo;
class hknpMotionManager;
class hknpShapeManager;
class hknpSolverData;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpThreadSafetyCheck;
class hknpWorld;
struct hknpWorldCinfo;
struct hkpConstraintRuntime;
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
template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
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
template<> struct hkSignal2<hknpEventHandlerInput const &,hknpEvent const &> : public hkSignal
{
};
struct hknpEventSignal : public hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>
{
};
struct hknpEventType
{
	enum Enum {};
};
class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
public:
	struct Entry;
	struct Entry
	{
		unsigned short m_nextEntry;
		hkEnum<hknpEventType::Enum,unsigned short> m_eventType;
		hknpEventSignal m_signal;
	};
	void unsubscribeAllSignals(hknpBodyId id);
	hknpWorld* m_world;
	hknpSolverData* m_solverData;
	hkBlockStream<hkCommand>::Writer* m_commandWriter;
	hknpSimulationThreadContext* m_simulationThreadContext;
	unsigned short m_firstFreeElement;
	hkArray<hknpEventDispatcher::Entry,hkContainerHeapAllocator> m_entryPool;
	hkArray<unsigned short,hkContainerHeapAllocator> m_bodyToEntryMap;
};
// src: PC_PDB_2019 0x1417736b0
void hknpEventDispatcher::unsubscribeAllSignals(hknpBodyId id)
{
    if ((unsigned int)id.value() < (unsigned int)m_bodyToEntryMap.getSize())
    {
        unsigned short entryIdx = m_bodyToEntryMap[(int)id.value()];
        if (entryIdx != 0xffff)
        {
            Entry* first = &m_entryPool[(int)entryIdx];
            int firstIdx = (int)(first - m_entryPool.begin());
            first->m_signal.reset();
            m_bodyToEntryMap[(int)id.value()] = 0xffff;
            Entry* last;
            do
            {
                last = &m_entryPool[(int)entryIdx];
                last->m_signal.reset();
                entryIdx = last->m_nextEntry;
            } while (entryIdx != 0xffff);
            last->m_nextEntry = m_firstFreeElement;
            m_firstFreeElement = (unsigned short)firstIdx;
        }
    }
}
}   // namespace ns_hknpEventDispatcher_unsubscribeAllSignals
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141773770  Havok/physics/physics/dynamics/world/events/hknpEventDispatcher.cpp:139
namespace ns_hknpEventDispatcher_print {
class hknpWorld;
class hkOstream;

class hkCommand
{
public:
    uint16_t m_sizePaddedTo16;
    uint16_t m_primaryType;
    uint16_t m_subType;
    uint16_t m_filterBits;
};

class hknpEvent : public hkCommand
{
};

class hknpTriggerEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x141739e80
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpManifoldStatusEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x141739aa0
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpManifoldProcessedEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x141739d60
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpContactImpulseEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1416dc100
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpContactImpulseClippedEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1416dc2b0
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpBinaryBodyDebugEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1418eee90
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpBodyActivationEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1418eed50
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpLinearIntegrationClippedEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1416dc400
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpBodyBreachedExpandedAabbEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1418eedf0
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpUnaryBodyDebugEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1418eee20
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

void hknpBodyExitedBroadPhaseEvent_printCommand(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void hknpConstraintForceEvent_printCommand(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void hknpConstraintForceExceededEvent_printCommand(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void hknpReserved0Event_printCommand(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void hknpReserved1Event_printCommand(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void hknpReserved2Event_printCommand(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void hknpReserved3Event_printCommand(const hkCommand& event, hknpWorld* world, hkOstream& stream);

class hknpEventDispatcher
{
public:
    virtual void print(const hkCommand& command, hkOstream& stream) const;

    uint32_t m_memSizeAndRefCount;
    uint32_t unk0C;
    hknpWorld* m_world;
};

// src: PC_PDB_2019 0x141773770
void hknpEventDispatcher::print(const hkCommand& command, hkOstream& stream) const
{
    switch (command.m_subType)
    {
    case 0:
        static_cast<const hknpTriggerEvent&>(command).printCommand(m_world, stream);
        break;
    case 1:
        static_cast<const hknpManifoldStatusEvent&>(command).printCommand(m_world, stream);
        break;
    case 2:
        static_cast<const hknpManifoldProcessedEvent&>(command).printCommand(m_world, stream);
        break;
    case 3:
        static_cast<const hknpContactImpulseEvent&>(command).printCommand(m_world, stream);
        break;
    case 4:
        static_cast<const hknpContactImpulseClippedEvent&>(command).printCommand(m_world, stream);
        break;
    case 5:
        static_cast<const hknpBinaryBodyDebugEvent&>(command).printCommand(m_world, stream);
        break;
    case 11:
        static_cast<const hknpBodyActivationEvent&>(command).printCommand(m_world, stream);
        break;
    case 12:
        hknpBodyExitedBroadPhaseEvent_printCommand(command, m_world, stream);
        break;
    case 13:
        static_cast<const hknpLinearIntegrationClippedEvent&>(command).printCommand(m_world, stream);
        break;
    case 14:
        static_cast<const hknpBodyBreachedExpandedAabbEvent&>(command).printCommand(m_world, stream);
        break;
    case 15:
        static_cast<const hknpUnaryBodyDebugEvent&>(command).printCommand(m_world, stream);
        break;
    case 21:
        hknpConstraintForceEvent_printCommand(command, m_world, stream);
        break;
    case 22:
        hknpConstraintForceExceededEvent_printCommand(command, m_world, stream);
        break;
    case 23:
        hknpReserved0Event_printCommand(command, m_world, stream);
        break;
    case 24:
        hknpReserved1Event_printCommand(command, m_world, stream);
        break;
    case 25:
        hknpReserved2Event_printCommand(command, m_world, stream);
        break;
    case 26:
        hknpReserved3Event_printCommand(command, m_world, stream);
        break;
    case 32:
        // this event type has nothing to print
        return;
    }
}
}   // namespace ns_hknpEventDispatcher_print

// @f4 0x1417738f0  Havok/physics/physics/dynamics/world/events/hknpEventDispatcher.cpp:26
// src: PC_PDB_2019 0x1417738f0

class hknpWorld;
class hknpSolverData;


struct hknpEventSignal {
    hknpEventSignal() : m_data(0) {}
    hkUint64 m_data;
};


class hknpEventDispatcher : public hkSecondaryCommandDispatcher {
public:
    struct Entry {
        unsigned short m_nextEntry;
        unsigned short m_eventType;
        hknpEventSignal m_signal;
    };

    Entry* allocateEntry(hknpBodyId id);

    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    void* m_commandWriter;
    hknpSimulationThreadContext* m_simulationThreadContext;
    unsigned short m_firstFreeElement;
    hkArray<Entry, hkContainerHeapAllocator> m_entryPool;
    hkArray<unsigned short, hkContainerHeapAllocator> m_bodyToEntryMap;
};

hknpEventDispatcher::Entry* hknpEventDispatcher::allocateEntry(hknpBodyId id) {
    unsigned short freeIdx = m_firstFreeElement;
    Entry* entry;
    if (freeIdx != 0xFFFF) {
        entry = &m_entryPool[freeIdx];
        m_firstFreeElement = entry->m_nextEntry;
    } else {
        freeIdx = static_cast<unsigned short>(m_entryPool.getSize());
        entry = m_entryPool.expandBy(1);
    }
    entry->m_nextEntry = m_bodyToEntryMap[id.value()];
    m_bodyToEntryMap[id.value()] = freeIdx;
    return entry;
}

// @f4 0x1417739d0  Havok/physics/physics/dynamics/world/events/hknpEventDispatcher.cpp:46
namespace ns_hknpEventDispatcher_freeEntry {



class hknpWorld;
class hknpSolverData;
class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
public:
    struct Entry
    {
        uint16_t m_nextEntry;
        uint16_t m_eventType;
        uint32_t pad04;
        uint64_t m_signal;
    };

    void freeEntry(hknpBodyId id, Entry& entry);

    hknpWorld* m_world;                      // 0x10
    hknpSolverData* m_solverData;                 // 0x18
    void* m_commandWriter;              // 0x20
    hknpSimulationThreadContext* m_simulationThreadContext;    // 0x28
    uint16_t m_firstFreeElement;        // 0x30
    hkArray<Entry> m_entryPool;         // 0x38
    hkArray<uint16_t> m_bodyToEntryMap; // 0x48
};

// src: PC_PDB_2019 0x1417739d0
void hknpEventDispatcher::freeEntry(hknpBodyId id, Entry& entry)
{
    int entryIndex = (int)(&entry - m_entryPool.begin());
    uint16_t prev = 0xffff;
    uint16_t* head = &m_bodyToEntryMap[id.value()];
    uint16_t cur = *head;
    while (cur != 0xffff)
    {
        if (cur == entryIndex)
            break;
        prev = cur;
        cur = m_entryPool[cur].m_nextEntry;
    }
    if (prev == 0xffff)
        *head = entry.m_nextEntry;
    else
        m_entryPool[prev].m_nextEntry = entry.m_nextEntry;
    entry.m_nextEntry = m_firstFreeElement;
    m_firstFreeElement = (uint16_t)entryIndex;
}
}   // namespace ns_hknpEventDispatcher_freeEntry

// @f4 0x141773aa0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hknpEventDispatcher_Entry {
void hkSignal_destroy(void* entry);

struct hknpEventSignal {
    char unk00[0x10];
};

struct Entry {
    uint64_t unk00;
    hknpEventSignal entries[1];
};

void hkArrayUtil_destruct_hknpEventDispatcher_Entry(Entry* t, int n)
{
    for (int index = n - 1; index >= 0; --index)
    {
        hkSignal_destroy(&t->entries[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hknpEventDispatcher_Entry

// @f4 0x141773b60  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpEventDispatcher_Entry_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141773b60
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


namespace hknpEventDispatcher
{
	struct Entry
	{
	public:
		char m_head[8];
		hkSignal m_member;

		~Entry() { m_member.destroy(); }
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
};

// src: PC_PDB_2019 0x141773b60
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hknpEventDispatcher::Entry, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hknpEventDispatcher_Entry_hkContainerHeapAllocator_dtor

// @f4 0x141773c20
namespace ns_hknpEventDispatcher_dtor {
class hkSignal
{
public:
    ~hkSignal() { destroy(); }
    void destroy();

private:
    struct Slot;
    Slot* m_slots;
};

extern const void* const hkBaseObject_vftable[];
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hknpWorld;
class hknpSolverData;
class CommandStreamWriter;

class hknpEventDispatcher
{
public:
    void hknpEventDispatcher_dtor();

private:
    struct Entry
    {
        uint16_t m_nextEntry;
        uint16_t m_eventType;
        uint32_t m_bodyId;
        hkSignal m_signal;
    };

    const void* const* m_dispatchOperations;
    uint64_t m_commandTypeMask;
    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    CommandStreamWriter* m_commandWriter;
    hknpSimulationThreadContext* m_simulationThreadContext;
    uint16_t m_firstFreeElement;
    hkArrayBase<Entry> m_entryPool;
    hkArrayBase<uint16_t> m_bodyToEntryMap;
};

// src: PC_PDB_2019 0x141773c20
void hknpEventDispatcher::hknpEventDispatcher_dtor()
{
    m_bodyToEntryMap._clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
    m_entryPool._clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
    m_dispatchOperations = hkBaseObject_vftable;
}
}   // namespace ns_hknpEventDispatcher_dtor

// @f4 0x141773d00  Havok/physics/physics/dynamics/world/events/hknpEventDispatcher.h:127
namespace ns_hknpEventDispatcher_Entry_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hknpEventDispatcher_Entry_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hknpEventDispatcher_Entry_operator_delete

// @f4 0x141773d40  Havok/physics/physics/dynamics/world/events/hknpEventDispatcher.h:82
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpEventDispatcher_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141773db0
namespace ns_hknpEventDispatcher_Entry_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkSignal_destroy(void* arg);

struct Object
{
    void* vtable;
};

struct Vtable
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

struct ThreadState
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
    Object* allocator;
};

void* hknpEventDispatcher_Entry_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkSignal_destroy((uint8_t*)object + 8);

    if ((flags & 1) != 0 && object != 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Object* allocator = ((ThreadState*)tls)->allocator;
        Vtable* vtable = (Vtable*)allocator->vtable;
        vtable->deallocate(allocator, object, 0x10);
    }

    return object;
}
}   // namespace ns_hknpEventDispatcher_Entry_scalar_deleting_dtor

// @f4 0x141773e00
namespace ns_hknpEventDispatcher_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpEventDispatcher_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpEventDispatcher_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x58 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpEventDispatcher_scalar_deleting_dtor

// @f4 0x141773e60  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpEventDispatcher_Entry_clearAndDeallocate {
// src: PC_PDB_2019 0x141773e60
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};


namespace hknpEventDispatcher
{
	struct Entry
	{
	public:
		char m_head[8];
		hkSignal m_signal;

		~Entry() { m_signal.destroy(); }
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141773e60
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hknpEventDispatcher::Entry>;
}   // namespace ns_hkArrayBase_hknpEventDispatcher_Entry_clearAndDeallocate

// @f4 0x141773ef0  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hknpEventDispatcher_Entry_expandBy {



struct hknpEventSignal
{
    unsigned __int64 m_value;
};

namespace hknpEventDispatcher
{
    struct Entry
    {
        unsigned short m_nextEntry;
        unsigned short m_eventType;
        unsigned int m_reserved;
        hknpEventSignal m_signal;
    };
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
public:
    hknpEventDispatcher::Entry* _expandBy(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141773ef0
template <>
hknpEventDispatcher::Entry* hkArrayBase<hknpEventDispatcher::Entry>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    typedef hknpEventDispatcher::Entry Entry;
    int oldSize = m_size;
    int capacity = m_capacityAndFlags & 0x3fffffff;
    int newSize = oldSize + n;
    if (capacity < newSize)
    {
        int doubled = capacity + capacity;
        int reserveSize = (newSize < doubled) ? doubled : newSize;
        hkArrayUtil::_reserve(alloc, this, reserveSize, sizeof(Entry));
    }
    Entry* e = m_data + m_size;
    for (intptr_t i = 0; i < (intptr_t)n; ++i)
    {
        if (e)
        {
            e->m_signal.m_value = 0;
        }
        ++e;
    }
    m_size += n;
    return m_data + oldSize;
}
}   // namespace ns_hkArrayBase_hknpEventDispatcher_Entry_expandBy

// @f4 0x141773f80  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal2_hknpEventHandlerInput_hknpEvent_fire_hknpEventDispatcher {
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

void hkSignal2_hknpEventHandlerInput_hknpEvent_fire_hknpEventDispatcher(uint64_t* head, void* p0, void* p1)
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
}   // namespace ns_hkSignal2_hknpEventHandlerInput_hknpEvent_fire_hknpEventDispatcher

// @f4 0x141774050  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpEventDispatcher_Entry_reserve {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141774050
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
}   // namespace ns_hkArrayBase_hknpEventDispatcher_Entry_reserve

// @f4 0x1417740e0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hknpEventDispatcher_Entry_clear {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;




namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x0x
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

struct Elem
{
	char m_pad[8];
	hkSignal m_signal;

	~Elem()
	{
		m_signal.destroy();
	}
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}
template class hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hknpEventDispatcher_Entry_clear

// @f4 0x141774140  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpEventDispatcher {
// src: PC_PDB_2019 0x141774140
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


class Elem
{
public:
	char m_head[8];
	hkSignal m_member;

	~Elem() { m_member.destroy(); }
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141774140
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_clearAndDeallocate_hknpEventDispatcher

// @f4 0x1417741d0  Havok/physics/physics/dynamics/world/events/hknpEventDispatcher.inl:11
namespace ns_hknpEventDispatcher_exec {
// src: PC_PDB_2019 0x1417741d0
struct hknpEvent {
    unsigned short m_sizePaddedTo16;
    unsigned short m_filterBits;
    unsigned short m_type;
    unsigned short m_pad6;
    unsigned int m_bodyIds[2];
};

struct hkCommand : public hknpEvent {};

class hknpWorld;
class hknpSolverData;
class hknpSimulationThreadContext;
struct hknpEventHandlerInput {
    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    void* m_commandWriter;
    hknpSimulationThreadContext* m_simulationThreadContext;
    int m_bodyIndex;
};

template <typename A, typename B>
class hkSignal2 {
public:
    void fire(A a, B b);
    void* m_slots;
};

template <>
void hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>::fire(const hknpEventHandlerInput& a, const hknpEvent& b);

struct hknpEventDispatcher {
    struct Entry {
        unsigned short m_next;
        unsigned short m_eventType;
        unsigned int m_pad4;
        hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> m_signal;
    };

    virtual void exec(const hkCommand& command);

    void* m_pad8;
    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    void* m_commandWriter;
    hknpSimulationThreadContext* m_simulationThreadContext;
    void* m_pad30;
    Entry* m_entries;
    unsigned int m_entriesSize;
    unsigned int m_entriesCap;
    unsigned short* m_bodyHeads;
    unsigned int m_bodyHeadsSize;
};

void hknpEventDispatcher::exec(const hkCommand& command) {
    hknpEventHandlerInput handleInput;
    handleInput.m_world = m_world;
    handleInput.m_solverData = m_solverData;
    handleInput.m_commandWriter = m_commandWriter;
    handleInput.m_simulationThreadContext = m_simulationThreadContext;
    handleInput.m_bodyIndex = 0;

    unsigned short idx = m_bodyHeads[0];
    while (idx != 0xffff) {
        Entry& e = m_entries[idx];
        if (command.m_type == e.m_eventType) {
            e.m_signal.fire(handleInput, command);
        }
        idx = m_entries[idx].m_next;
    }

    unsigned short type = command.m_type;
    if (type < 10) {
        for (int i = 0; i < 2; ++i) {
            int bodyId = static_cast<int>(command.m_bodyIds[i]);
            if (static_cast<unsigned int>(bodyId) < m_bodyHeadsSize) {
                handleInput.m_bodyIndex = i;
                unsigned short bidx = m_bodyHeads[bodyId];
                while (bidx != 0xffff) {
                    Entry& e = m_entries[bidx];
                    if (command.m_type == e.m_eventType) {
                        e.m_signal.fire(handleInput, command);
                    }
                    bidx = m_entries[bidx].m_next;
                }
            }
        }
    } else if ((unsigned short)(type - 11) <= 8) {
        int bodyId = static_cast<int>(command.m_bodyIds[0]);
        if (static_cast<unsigned int>(bodyId) < m_bodyHeadsSize) {
            handleInput.m_bodyIndex = 0;
            unsigned short bidx = m_bodyHeads[bodyId];
            while (bidx != 0xffff) {
                Entry& e = m_entries[bidx];
                if (command.m_type == e.m_eventType) {
                    e.m_signal.fire(handleInput, command);
                }
                bidx = m_entries[bidx].m_next;
            }
        }
    }
}
}   // namespace ns_hknpEventDispatcher_exec

// @f4 0x141774380  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_hknpEventDispatcher_Entry_hkContainerHeapAllocator_expandBy {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

struct hknpEventSignal
{
    unsigned __int64 m_value;
};

namespace hknpEventDispatcher
{
    struct Entry
    {
        unsigned short m_nextEntry;
        unsigned short m_eventType;
        unsigned int m_reserved;
        hknpEventSignal m_signal;
    };
}


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hknpEventDispatcher::Entry* expandBy(int n);
};

// src: PC_PDB_2019 0x141774380
template <>
hknpEventDispatcher::Entry* hkArray<hknpEventDispatcher::Entry, hkContainerHeapAllocator>::expandBy(int n)
{
    typedef hknpEventDispatcher::Entry Entry;
    int oldSize = m_size;
    int capacity = m_capacityAndFlags & 0x3fffffff;
    int newSize = oldSize + n;
    if (capacity < newSize)
    {
        int doubled = capacity + capacity;
        int reserveSize = (newSize < doubled) ? doubled : newSize;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, reserveSize, sizeof(Entry));
    }
    Entry* e = m_data + m_size;
    for (intptr_t i = 0; i < (intptr_t)n; ++i)
    {
        if (e)
        {
            e->m_signal.m_value = 0;
        }
        ++e;
    }
    m_size += n;
    return m_data + oldSize;
}
}   // namespace ns_hkArray_hknpEventDispatcher_Entry_hkContainerHeapAllocator_expandBy

// @f4 0x141774420  Havok/common/base/types/hkSignalSlots.hxx:120
namespace ns_hkSignal2_hknpEventHandlerInput_hknpEvent_fire_hknpEventDispatcher_2 {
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

void hkSignal2_hknpEventHandlerInput_hknpEvent_fire_hknpEventDispatcher_2(uint64_t* head, void* p0, void* p1)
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
}   // namespace ns_hkSignal2_hknpEventHandlerInput_hknpEvent_fire_hknpEventDispatcher_2

// @f4 0x1417744f0  Havok/physics/physics/dynamics/world/events/hknpEventDispatcher.inl:71
namespace ns_hknpEventDispatcher_flushRemainingEvents {
// src: PC_PDB_2019 (hknpEventDispatcher), 88 bytes
class hknpEventDispatcher {
public:
    virtual void flushRemainingEvents();
};

// The base dispatcher has no queued events of its own.
// src: PC_PDB_2019 0x1417744f0
void hknpEventDispatcher::flushRemainingEvents()
{
}
}   // namespace ns_hknpEventDispatcher_flushRemainingEvents

// @f4 0x141774500  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_hknpEventDispatcher_Entry_getCapacity {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int hkArrayBase_hknpEventDispatcher_Entry_getCapacity(Object* apArg1)
{
    return apArg1->mc & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hknpEventDispatcher_Entry_getCapacity

// @f4 0x141774510  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hknpEventDispatcher_Entry_getSize {
// src: PC_PDB_2019 0x141774510  int hkArrayBase<hknpEventDispatcher::Entry>::getSize() const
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
}   // namespace ns_hkArrayBase_hknpEventDispatcher_Entry_getSize

// @f4 0x141774520  Havok/physics/physics/dynamics/world/events/hknpEvents.h:46
namespace ns_hknpEvent_isBinaryEvent {
struct hknpEvent;

struct hknpEvent
{
    uint8_t pad0[0x4];
    unsigned short m_secondaryType; // +0x4
    bool isBinaryEvent();
};


bool hknpEvent::isBinaryEvent()
{
    return (m_secondaryType < 0xa);
}
}   // namespace ns_hknpEvent_isBinaryEvent

// @f4 0x141774530  Havok/physics/physics/dynamics/world/events/hknpEvents.h:43
namespace ns_hknpEvent_isUnaryEvent {
struct hknpEvent;

struct hknpEvent
{
    uint8_t pad0[0x4];
    unsigned short m_secondaryType; // +0x4
    bool isUnaryEvent();
};


bool hknpEvent::isUnaryEvent()
{
    return (((unsigned short)(m_secondaryType - 0xb)) <= 8);
}
}   // namespace ns_hknpEvent_isUnaryEvent

// @f4 0x141774540  Havok/physics/physics/dynamics/world/events/hknpEvents.h:101
// src: PC_PDB_2019 0x141774540
extern "C" void hknpEmptyEvent_printCommand()
{
}

// @f4 0x141774550  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hknpEventDispatcher_Entry_hkContainerHeapAllocator_reserve {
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
    uint8_t unk00[16];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141774550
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
}   // namespace ns_hkArray_hknpEventDispatcher_Entry_hkContainerHeapAllocator_reserve
