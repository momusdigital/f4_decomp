// Functions of Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolverSetup in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpSimulation.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSignal2.h"
#include "shared/hkSignal.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpDeactivationState.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeQueryInfo.h"
#include "shared/hknpStepInput.h"
#include "shared/hknpThreadSafetyCheck.h"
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
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpBodyIdPair.h"
#include "types/hknpBodyQualityIdBaseDiscriminant.h"
#include "types/hknpBroadPhaseConfig.h"
#include "types/hknpClosestPointsQuery.h"
#include "types/hknpCollisionDetector.h"
#include "types/hknpCollisionDispatcher.h"
#include "types/hknpCollisionQueryDispatcherBase.h"
#include "types/hknpConstraintAtomSolver.h"
#include "types/hknpConstraintSolver.h"
#include "types/hknpContactConstraintSolver.h"
#include "types/hknpDeactivationStepInfo.h"
#include "types/hknpIdxRange.h"
#include "types/hknpImmediateConstraintIdDiscriminant.h"
#include "types/hknpIslandIdDiscriminant.h"
#include "types/hknpMaterialIdBaseDiscriminant.h"
#include "types/hknpMaterialLibrary.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/hknpMotionPropertiesIdBaseDiscriminant.h"
#include "types/hknpMotionPropertiesLibrary.h"
#include "types/hknpNullShapeTagCodec.h"
#include "types/hknpShapeCastQuery.h"
#include "types/hknpShapeTagCodec.h"
#include "types/hknpSolverIdDiscriminant.h"
#include "types/hknpSpaceSplitterData.h"
#include "types/hknpSurfaceVelocity.h"
#include "types/hkpConstraintAtom.h"
#include "types/hknpConstraint.h"

// @f4 0x1418f6f30  Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolverSetup.cpp:531
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpConstraintAtomSolverSetup_ConstraintStates_init {
// src: PC_PDB_2019 0x1418f6f30 (hknpConstraintAtomSolverSetup.cpp:531-628)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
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
class hkRadixSort;
struct hkSlot;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
class hknpBodyManager;
class hknpBodyQualityLibrary;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
class hknpCommandGrid;
class hknpConstraint;
namespace hknpConstraintAtomSolverSetup {
    struct ConstraintState;
}
namespace hknpConstraintAtomSolverSetup {
    struct ConstraintStates;
}
class hknpConstraintCinfo;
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
class hknpDeactivationManager;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpMaterial;
struct hknpMotionCinfo;
class hknpMotionManager;
class hknpMotionProperties;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpShapeManager;
class hknpShapeSignals;
class hknpSimulationContext;
class hknpSolverData;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
class hkpConstraintData;
struct hkpConstraintRuntime;
namespace hknpConstraintAtomSolverSetup {
    struct ConstraintStates : public hkArray<hknpConstraintAtomSolverSetup::ConstraintState,hkContainerHeapAllocator>
    {
        void init(hknpWorld const * world, hknpConstraint const * constraints, int numConstraints);   // the target
        int m_numActive;
        int m_numReactivated;
    };
}
namespace hknpConstraintAtomSolverSetup {
    struct ConstraintState
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;   // HK_DECLARE_POD_TYPE()
        __forceinline void setActive(hkUint16 linkIndex)
        {
            m_linkIndex = linkIndex;
            m_islandIndex = 0xffff;
        }
        __forceinline void setInactive(hkUint16 islandIndex)
        {
            m_linkIndex = 0xffff;
            m_islandIndex = islandIndex;
        }
        unsigned short m_islandIndex;
        unsigned short m_linkIndex;
        hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_constraintId;
    };
}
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
    enum ScheduledBodyFlagsEnum {};   // enumerators are not in the PDB facts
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
    __forceinline const hknpBody& getBody(hknpBodyId id) const { return m_bodies[id.value()]; }
    __forceinline hkUint8 getCellIndex(hknpBodyId id) const { return m_bodyIdToCellIndexMap[id.value()]; }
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
    __forceinline hkUint32 getNumAllocatedConstraints() const { return m_numAllocatedConstraints; }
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
    // virtual list not emitted: slot 1 (+0x8) holds _purecall, not a hkSlot member (folded code or pure virtual)
    virtual ~hkSlot();   // the vptr at 0 (declared only)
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
    enum MutationFlagsEnum {};   // enumerators are not in the PDB facts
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
struct hknpWorldCinfo
{
    enum LeavingBroadPhaseBehavior {};   // enumerators are not in the PDB facts
    enum SimulationType {};   // enumerators are not in the PDB facts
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
    enum SimulationStage {};   // enumerators are not in the PDB facts
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hknpWorld();   // slot 0 (+0x0)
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
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const { return m_bodyManager.getBody(bodyId); }
    __forceinline hkUint32 getNumConstraints() const { return m_constraintManager.getNumAllocatedConstraints(); }
};
class hknpBody
{
public:
    enum SpuFlagsEnum {};   // enumerators are not in the PDB facts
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
    enum { IS_STATIC = 1 << 0, IS_DYNAMIC = 1 << 1, IS_KEYFRAMED = 1 << 2 };
    __forceinline hkBool32 isAddedToWorld() const { return (m_broadPhaseId + 1) != 0; }
    __forceinline hkBool32 isStaticOrKeyframed() const { return m_flags.anyIsSet(IS_STATIC | IS_KEYFRAMED); }
    __forceinline hkBool32 isDynamic() const { return m_flags.anyIsSet(IS_DYNAMIC); }
};
class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType {};   // enumerators are not in the PDB facts
    // virtual list not emitted: slot 4 (+0x20) holds _purecall, not a hkpConstraintData member (folded code or pure virtual)
    unsigned __int64 m_userData;
};
class hknpConstraint
{
public:
    enum FlagsEnum {};   // enumerators are not in the PDB facts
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
    __forceinline bool isValid() const { return m_bodyIdA.isValid(); }
};
// Havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.h:24  (size 0x28)
class hknpSpaceSplitter : public hkBaseObject
{
public:
    struct Link;
    hkArray<hknpSpaceSplitter::Link,hkContainerHeapAllocator> m_linksSortedForMultithreadedSolving;
    hkPadSpu<unsigned int> m_type;
    hkPadSpu<int> m_numGridCells;
    hkPadSpu<int> m_numLinks;
    __forceinline static int getLinkIdx(int cellA, int cellB);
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
// Havok/physics/physics/dynamics/world/grid/hknpgrid.h:18  (size 0x10)
template<> class hknpGrid<hkBlockStreamBase::Range>
{
public:
    hkArray<hkBlockStreamBase::Range,hkContainerHeapAllocator> m_entries;
};
// Havok/physics/physics/dynamics/world/cachemanager/hknpcollisioncachemanager.h:18  (size 0xc40)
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
    enum CombinePolicy {};   // enumerators are not in the PDB facts
    enum MassChangerCategory {};   // enumerators are not in the PDB facts
    enum TriggerType {};   // enumerators are not in the PDB facts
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
class hknpMotionProperties
{
public:
    struct FreeListArrayOperations;
    enum FlagsEnum {};   // enumerators are not in the PDB facts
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
// Havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h:150  (size 0x28)
class hknpInternalCommandProcessor : public hkSecondaryCommandDispatcher
{
public:
    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    hknpSimulationThreadContext* m_simulationThreadContext;
};
// Havok/physics/physics/dynamics/world/hknpworld.cpp:166  (size 0x20)
class hknpPostCollideTask : public hkTask
{
public:
    const hknpWorld* m_world;
    hknpSolverData* m_solverData;
};
// Havok/physics/physics/dynamics/world/hknpworld.cpp:189  (size 0x20)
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
    enum Type {};   // enumerators are not in the PDB facts
    hkEnum<hknpCollisionFilter::Type,unsigned char> m_type;
};
class hkRadixSort
{
public:
    struct SortData32;
    static void sort32(hkRadixSort::SortData32 * data, int numObjects, hkRadixSort::SortData32 * buffer);   // callee 0x1419df6b0
};

typedef hkHandle<unsigned short,65535,hknpIslandIdDiscriminant> hknpIslandId;
typedef hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> hknpConstraintId;

extern "C" const unsigned char hknpSpaceSplitter_s_cellPairToLinkIdlookup[];   // hknpSpaceSplitter::s_cellPairToLinkIdlookup (17x17)
extern const char str_Et[];                // "Et" (HK_TIMER_END)

__forceinline int hknpSpaceSplitter::getLinkIdx(int cellA, int cellB)
{
    return hknpSpaceSplitter_s_cellPairToLinkIdlookup[((cellB + 1) & 0xff) * 17 + ((cellA + 1) & 0xff)];
}

// src: Havok 2014.1.0 Common/Base/Monitor/hkMonitorStream.h & hkMonitorStream.inl
class hkMonitorStream
{
public:
    static __forceinline hkMonitorStream& getInstance()
    {
        extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
        return *hkMonitorStream__m_instance.getData();
    }
    __forceinline char* getEnd() { return m_end.val(); }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() { if (getEnd() < getCapacityMinus16()) { return true; } return false; }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    struct Command
    {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
        __forceinline void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };
};

// src: PC_PDB_2019 0x1418f6f30 (hknpConstraintAtomSolverSetup.cpp:531-628)
void hknpConstraintAtomSolverSetup::ConstraintStates::init(const hknpWorld* world, const hknpConstraint* constraints, int numConstraints)
{
    hkArray<ConstraintState, hkContainerTempAllocator> states;
    states.reserve(HK_NEXT_MULTIPLE_OF(4, hkMath::max2(1, world->getNumConstraints())));
    for (int i = 0; i < numConstraints; i++)
    {
        const hknpConstraint& constraint = constraints[i];
        if (constraint.isValid() && constraint.m_flags.noneIsSet(4))
        {
            const hknpBody& bodyA = world->getBody(constraint.m_bodyIdA);
            const hknpBody& bodyB = world->getBody(constraint.m_bodyIdB);
            if (bodyA.isAddedToWorld() && bodyB.isAddedToWorld() &&
                (!bodyA.isStaticOrKeyframed() || !bodyB.isStaticOrKeyframed()))
            {
                ConstraintState* __restrict state = states.expandByUnchecked(1);
                const int cellA = world->m_bodyManager.getCellIndex(constraint.m_bodyIdA);
                const int cellB = world->m_bodyManager.getCellIndex(constraint.m_bodyIdB);
                if (cellA != 0xff || cellB != 0xff)
                {
                    int linkIndex = hknpSpaceSplitter::getLinkIdx(cellA, cellB);
                    state->setActive(hkUint16(linkIndex));
                    m_numActive++;
                }
                else
                {
                    hknpIslandId islandIdA = bodyA.isDynamic() ? hknpIslandId(bodyA.m_indexIntoActiveListOrDeactivatedIslandId) : hknpIslandId::invalid();
                    hknpIslandId islandIdB = bodyB.isDynamic() ? hknpIslandId(bodyB.m_indexIntoActiveListOrDeactivatedIslandId) : hknpIslandId::invalid();
                    islandIdA = islandIdA.isValid() ? islandIdA : islandIdB;
                    state->setInactive(islandIdA.valueUnchecked());
                }
                state->m_constraintId = hknpConstraintId(i);
            }
        }
    }

    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "TtSort";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    // Pad to a multiple of 4 with all-ones states, radix sort into this array, then drop the padding.
    {
        const int numStates = states.getSize();
        const int numPaddedStates = HK_NEXT_MULTIPLE_OF(4, numStates);
        ConstraintState paddingState;
        hkString::memSet(&paddingState, 0xff, sizeof(ConstraintState));
        states.setSize(numPaddedStates, paddingState);
        setSize(numPaddedStates);

        hkRadixSort::sort32(reinterpret_cast<hkRadixSort::SortData32*>(states.begin()), numPaddedStates,
                            reinterpret_cast<hkRadixSort::SortData32*>(begin()));

        setSize(numStates);
    }

    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = str_Et;
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}
}   // namespace ns_hknpConstraintAtomSolverSetup_ConstraintStates_init
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418f83f0  Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolverSetup.cpp:510
namespace ns_hknpConstraintAtomSolverSetup_buildJacobianMt {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get();
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
inline hkMemoryAllocator& hkContainerHeapAllocator::get() { return hkContainerHeapAllocator_s_alloc; }

template <class T, class A>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            A::get().bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * (int)sizeof(T));
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hknpWorld;
class hknpCsAtomJacGrid;
class hknpCdPairStream;
template <class T> class hkBlockStream;

namespace hknpConstraintAtomSolverSetup
{
    struct ConstraintState { void* p; };

    struct ConstraintStates : public hkArray<ConstraintState, hkContainerHeapAllocator>
    {
        ConstraintStates();
        char m_pad[8];
        void init(const hknpWorld* world, const hknpConstraint* constraint, int numSteps);
    };

    void buildJacobiansMt(const hknpSimulationThreadContext& tl, hknpWorld* world, hknpConstraint* constraint,
                          const hkArray<ConstraintState, hkContainerHeapAllocator>& states, int first, int last,
                          hknpCsAtomJacGrid& grid, hkBlockStream<unsigned char>* stream,
                          hkBlockStream<unsigned char>* tempsStream, hknpCdPairStream* activeStream);

    void buildJacobianMt(const hknpSimulationThreadContext& tl, hknpWorld* world, hknpConstraint* constraint,
                         hknpCsAtomJacGrid& grid, hkBlockStream<unsigned char>* stream,
                         hkBlockStream<unsigned char>* tempsStream, hknpCdPairStream* activeStream);
}

// src: PC_PDB_2019 0x1418f83f0
void hknpConstraintAtomSolverSetup::buildJacobianMt(const hknpSimulationThreadContext& tl, hknpWorld* world, hknpConstraint* constraint,
                                                    hknpCsAtomJacGrid& grid, hkBlockStream<unsigned char>* stream,
                                                    hkBlockStream<unsigned char>* tempsStream, hknpCdPairStream* activeStream)
{
    ConstraintStates states;
    states.init(world, constraint, 1);
    buildJacobiansMt(tl, world, constraint, states, 0, states.m_size - 1, grid, stream, tempsStream, activeStream);
}
}   // namespace ns_hknpConstraintAtomSolverSetup_buildJacobianMt
