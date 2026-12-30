// Functions of Havok/physics/physics/dynamics/modifier/softcontact/hknpSoftContactModifier in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hkPlanarPrelude.h"
#include <type_traits>
#include "shared/hkBitFieldBase.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSlot.h"
#include "shared/hkSignal2.h"
#include "hknpCollisionTypes.h"
#include "shared/hkFixedArray.h"
#include "hkAabb16.h"
#include "shared/hkSignal.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpDeactivationState.h"
#include "shared/hknpSimulation.h"
#include "shared/hknpStepInput.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkBlockStreamCommandWriter.h"
#include "types/hkCommand.h"

// @f4 0x14177f5d0  Havok/physics/physics/dynamics/modifier/softcontact/hknpSoftContactModifier.cpp:71
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpSoftContactModifier_manifoldProcessCallback {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, class T2> struct hkSignal3;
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
class hkCriticalSection;
class hkIntSpaceUtil;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
class hkThreadLocalBlockStreamAllocator;
class hkUnionFind;
namespace hkcdGsk {
    struct Cache;
}
class hknpActionManager;
struct hknpBodyCinfo;
struct hknpBodyIdBaseDiscriminant;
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
struct hknpIdxRange;
class hknpInternalCommandProcessor;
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
class hknpShapeManager;
class hknpShapeTagCodec;
class hknpSimulationContext;
class hknpSoftContactModifier;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
class hknpSurfaceVelocity;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
class hknpSoftContactModifier : public hknpModifier
{
public:
    virtual void manifoldProcessCallback(hknpSimulationThreadContext const & tl, hknpModifierSharedData const & sharedData, hknpCdBody const & cdBodyA, hknpCdBody const & cdBodyB, hknpManifold * __restrict manifold);   // the target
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
namespace hkBlockStreamBase {
    // havok/source/common/base/container/blockstream/hkblockstreambaseiterators.h:128  (size 0x28)
    class Writer
    {
    public:
        hkBlockStreamBase::Stream* m_blockStream;   // 0x0
        hkBlockStreamBase::Block* m_currentBlock;   // 0x8
        int m_currentByteLocation;   // 0x10
        int m_currentBlockNumElems;   // 0x14
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;   // 0x18
        hkBool m_finalized;   // 0x20
        int m_accessSize;   // 0x24
    };
}
template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
public:
    class Writer;
    // havok/source/common/base/container/blockstream/hkblockstream.h:52  (size 0x28)
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
    };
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
    hkVector4f m_bitOffsetLow;   // 0x0
    hkVector4f m_bitOffsetHigh;   // 0x10
    hkVector4f m_bitScale;   // 0x20
    hkVector4f m_bitScaleInv;   // 0x30
    hkAabb m_aabb;   // 0x40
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
class hknpConstraintManager
{
public:
    hknpWorld* m_world;   // 0x0
    hknpConstraint* m_constraintBuffer;   // 0x8
    unsigned int m_capacity;   // 0x10
    hkBool m_constraintBufferIsUserOwned;   // 0x14
    hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;   // 0x18
    hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;   // 0x1c
    unsigned int m_numAllocatedConstraints;   // 0x20
    unsigned int m_numDestroyedConstraints;   // 0x24
    hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;   // 0x28
};
class hknpMotionManager
{
public:
    struct CellData;
    hknpBodyManager* m_bodyManager;   // 0x0
    hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;   // 0x8
    hkBool m_motionBufferIsUserOwned;   // 0x18
    hknpMotionId m_firstFreeMotionId;   // 0x1c
    hknpMotionId m_firstMarkedMotionId;   // 0x20
    unsigned int m_numAllocatedMotions;   // 0x24
    unsigned int m_numMarkedMotions;   // 0x28
    unsigned int m_peakMotionIndex;   // 0x2c
    hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;   // 0x30
    hkBool m_isLocked;   // 0x40
};
class hknpShapeManager
{
public:
    struct MutableShapeInfo;
    hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;   // 0x0
    hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;   // 0x10
    hkBool m_isAnyShapeMutated;   // 0x20
};
class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;   // 0x0
};
struct hknpWorldCinfo
{
    enum LeavingBroadPhaseBehavior {};   // enumerators are not in the PDB facts
    enum SimulationType {};   // enumerators are not in the PDB facts
    int m_bodyBufferCapacity;   // 0x0
    hknpBody* m_userBodyBuffer;   // 0x8
    int m_motionBufferCapacity;   // 0x10
    hknpMotion* m_userMotionBuffer;   // 0x18
    int m_constraintBufferCapacity;   // 0x20
    hknpConstraint* m_userConstraintBuffer;   // 0x28
    hkBlockStreamAllocator* m_persistentStreamAllocator;   // 0x30
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;   // 0x38
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;   // 0x40
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;   // 0x48
    hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;   // 0x50
    int m_numSplitterCells;   // 0x54
    hkVector4f m_gravity;   // 0x60
    hkBool m_enableContactCaching;   // 0x70
    hkBool m_mergeEventsBeforeDispatch;   // 0x71
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;   // 0x72
    hkAabb m_broadPhaseAabb;   // 0x80
    hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;   // 0xa0
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;   // 0xa8
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;   // 0xb0
    float m_collisionTolerance;   // 0xb8
    float m_relativeCollisionAccuracy;   // 0xbc
    hkBool m_enableWeldingForDefaultObjects;   // 0xc0
    hkBool m_enableWeldingForCriticalObjects;   // 0xc1
    float m_solverTau;   // 0xc4
    float m_solverDamp;   // 0xc8
    int m_solverIterations;   // 0xcc
    int m_solverMicrosteps;   // 0xd0
    float m_defaultSolverTimestep;   // 0xd4
    float m_maxApproachSpeedForHighQualitySolver;   // 0xd8
    hkBool m_enableDeactivation;   // 0xdc
    hkBool m_deleteCachesOnDeactivation;   // 0xdd
    int m_largeIslandSize;   // 0xe0
    hkBool m_enableSolverDynamicScheduling;   // 0xe4
    hknpContactSolverType::Enum m_contactSolverType;   // 0xe8
    float m_unitScale;   // 0xec
    hkBool m_applyUnitScaleToStaticConstants;   // 0xf0
};
template<class T0> struct hkSignal1 : public hkSignal
{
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
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:29  (size 0x8)
    struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:33  (size 0x8)
    struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:41  (size 0x8)
    struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:45  (size 0x8)
    struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:49  (size 0x8)
    struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:53  (size 0x8)
    struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:57  (size 0x8)
    struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:61  (size 0x8)
    struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:65  (size 0x8)
    struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:69  (size 0x8)
    struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:73  (size 0x8)
    struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:77  (size 0x8)
    struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:81  (size 0x8)
    struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:85  (size 0x8)
    struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:89  (size 0x8)
    struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:93  (size 0x8)
    struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:97  (size 0x8)
    struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:101  (size 0x8)
    struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:109  (size 0x8)
    struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:113  (size 0x8)
    struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:117  (size 0x8)
    struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:121  (size 0x8)
    struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:125  (size 0x8)
    struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:129  (size 0x8)
    struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:133  (size 0x8)
    struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:141  (size 0x8)
    struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:145  (size 0x8)
    struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:149  (size 0x8)
    struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:153  (size 0x8)
    struct PostSolveSignal : public hkSignal1<hknpWorld *>
    {
    };
    hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;   // 0x0
    hknpWorldSignals::WorldShiftedSignal m_worldShifted;   // 0x8
    hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;   // 0x10
    hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;   // 0x18
    hknpWorldSignals::BodyCreatedSignal m_bodyCreated;   // 0x20
    hknpWorldSignals::BodyAddedSignal m_bodyAdded;   // 0x28
    hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;   // 0x30
    hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;   // 0x38
    hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;   // 0x40
    hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;   // 0x48
    hknpWorldSignals::MotionCreatedSignal m_motionCreated;   // 0x50
    hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;   // 0x58
    hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;   // 0x60
    hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;   // 0x68
    hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;   // 0x70
    hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;   // 0x78
    hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;   // 0x80
    hknpWorldSignals::BodyChangedSignal m_bodyChanged;   // 0x88
    hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;   // 0x90
    hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;   // 0x98
    hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;   // 0xa0
    hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;   // 0xa8
    hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;   // 0xb0
    hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;   // 0xb8
    hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;   // 0xc0
    hknpWorldSignals::PreCollideSignal m_preCollide;   // 0xc8
    hknpWorldSignals::PostCollideSignal m_postCollide;   // 0xd0
    hknpWorldSignals::PreSolveSignal m_preSolve;   // 0xd8
    hknpWorldSignals::PostSolveSignal m_postSolve;   // 0xe0
};
class hknpWorld : public hkReferencedObject
{
public:
    enum SimulationStage {};   // enumerators are not in the PDB facts
    hknpBodyManager m_bodyManager;   // 0x10
    hknpMotionManager m_motionManager;   // 0xd8
    hknpConstraintManager m_constraintManager;   // 0x120
    hknpModifierManager* m_modifierManager;   // 0x150
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;   // 0x158
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;   // 0x160
    hknpSimulation* m_simulation;   // 0x168
    hknpSpaceSplitter* m_spaceSplitter;   // 0x170
    hknpBroadPhase* m_broadPhase;   // 0x178
    hkIntSpaceUtil m_intSpaceUtil;   // 0x180
    hkSimdFloat32 m_collisionTolerance;   // 0x1e0
    hknpCollisionCacheManager* m_collisionCacheManager;   // 0x1f0
    hknpCollisionDispatcher* m_collisionDispatcher;   // 0x1f8
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;   // 0x200
    hkBool m_contactCachingEnabled;   // 0x208
    hkBlockStream<char> m_lastFrameContactData;   // 0x210
    hknpContactSolverType::Enum m_contactSolverType;   // 0x310
    hknpContactConstraintSolver* m_contactSolver;   // 0x318
    hknpConstraintAtomSolver* m_constraintAtomSolver;   // 0x320
    hknpSolverInfo m_solverInfo;   // 0x330
    hkBool m_enableSolverDynamicScheduling;   // 0x470
    hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;   // 0x478
    hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;   // 0x488
    hkBool m_deactivationEnabled;   // 0x498
    hknpDeactivationManager* m_deactivationManager;   // 0x4a0
    hkBool m_deleteCachesOnDeactivation;   // 0x4a8
    hknpWorldSignals m_signals;   // 0x4b0
    hkPrimaryCommandDispatcher* m_commandDispatcher;   // 0x598
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;   // 0x5a0
    unsigned __int64 m_userData;   // 0x5a8
    hkVector4f m_gravity;   // 0x5b0
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;   // 0x5c0
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;   // 0x5c8
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;   // 0x5d0
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;   // 0x5d8
    hkBitField m_dirtyMaterials;   // 0x5e0
    hkBitField m_dirtyQualities;   // 0x5f8
    hknpShapeManager m_shapeManager;   // 0x610
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;   // 0x638
    hknpNullShapeTagCodec* m_nullShapeTagCodec;   // 0x640
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;   // 0x648
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;   // 0x650
    hkBool m_consistencyChecksEnabled;   // 0x658
    hknpPostCollideTask* m_postCollideTask;   // 0x660
    hknpPostSolveTask* m_postSolveTask;   // 0x668
    hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;   // 0x670
    hknpSimulationContext* m_simulationContext;   // 0x678
    hknpActionManager* m_actionManager;   // 0x680
    hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;   // 0x688
    hkBool m_mergeEventsBeforeDispatch;   // 0x689
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;   // 0x68a
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};   // enumerators are not in the PDB facts
    hkEnum<hknpShapeTagCodec::Type,unsigned char> m_type;   // 0x10
};
struct hknpDeactivationThreadData
{
    hkBitField m_solverVelOkToDeactivate;   // 0x0
    unsigned char pad_0018[0x8];
};
class hknpSolverStepInfo
{
public:
    hkPadSpu<hkBlockStreamAllocator *> m_tempAllocator;   // 0x0
    hkPadSpu<hkBlockStreamAllocator *> m_heapAllocator;   // 0x8
    hknpSimulationContext* m_simulationContext;   // 0x10
    hknpSolverData* m_solverData;   // 0x18
    hkPadSpu<hkBool> m_updateBodiesOnLastSubIntegrationStep;   // 0x20
    hkPadSpu<hknpSolverInfo const *> m_solverInfo;   // 0x28
    hkPadSpu<hknpSpaceSplitter const *> m_spaceSplitter;   // 0x30
    hkPadSpu<hkIntSpaceUtil const *> m_intSpaceUtil;   // 0x38
    hkPadSpu<hknpIdxRange *> m_motionGridEntriesStart;   // 0x40
    hkPadSpu<hknpBody *> m_bodies;   // 0x48
    hkPadSpu<hknpMotion *> m_motions;   // 0x50
    hkPadSpu<hknpBodyQuality const *> m_qualities;   // 0x58
    hkPadSpu<hknpSolverVelocity *> m_solverVelocities;   // 0x60
    hkPadSpu<hknpConstraint const *> m_constraints;   // 0x68
    hkPadSpu<hknpCsAbstractJacGrid *> m_jacGrids[3];   // 0x70
    hkPadSpu<hknpSolverSumVelocity *> m_solverSumVelocities;   // 0x88
    hkPadSpu<hknpDeactivationState *> m_deactivationStates;   // 0x90
    hkPadSpu<hknpMotionProperties const *> m_motionProperties;   // 0x98
    hkPadSpu<unsigned int> m_numMotionProperties;   // 0xa0
    hkPadSpu<hknpBodyId const *> m_dynamicBodyIds;   // 0xa8
    hkPadSpu<unsigned int> m_numDynamicBodyIds;   // 0xb0
    hkPadSpu<unsigned int *> m_numBodyChunksUpdated;   // 0xb8
    unsigned int m_numBodyChunksUpdatedVar;   // 0xc0
    unsigned char pad_00c4[0xc];
};
class hknpDeactivationStepInfo
{
public:
    hkUnionFind* m_unionFind;   // 0x0
    hkFixedArray<int>* m_buffer;   // 0x8
    hknpDeactivationThreadData m_data[12];   // 0x10
    int m_numBodies;   // 0x190
    int m_numThreads;   // 0x194
    bool m_canAddEdges;   // 0x198
};
struct hknpIdxRange
{
    int m_start;   // 0x0
    int m_numElements;   // 0x4
};
struct hknpSpaceSplitterData
{
    class Int64Vector4;
    // Havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.h:139  (size 0x20)
    class Int64Vector4
    {
    public:
        __int64 m_values[4];   // 0x0
    };
    hknpSpaceSplitterData::Int64Vector4 m_cellCenter[16];   // 0x0
};
class hkThreadLocalBlockStreamAllocator
{
public:
    int m_threadId;   // 0x0
    hkPadSpu<hkBlockStreamAllocator *> m_blockStreamAllocator;   // 0x8
    hkPadSpu<int> m_numFreeBlocks;   // 0x10
    hkBlockStreamBase::Block* m_freeBlocks[8];   // 0x18
};
namespace hkBlockStreamBase {
    // havok/source/common/base/container/blockstream/hkblockstreambaseblock.h:21  (size 0x1000)
    struct Block
    {
        unsigned int m_numElementsAndBytesUsed;   // 0x0
        int m_blockIndexInStream;   // 0x4
        hkBlockStreamBase::Block* m_next;   // 0x8
        hkBlockStreamAllocator* m_allocator;   // 0x10
        hkBlockStreamBase::Stream* m_blockStream;   // 0x18
        unsigned char m_data[4064];   // 0x20
    };
}
class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
};
template<class T0> class hknpGrid
{
public:
    hkArray<T0,hkContainerHeapAllocator> m_entries;   // 0x0
};
class hknpCommandGrid : public hknpGrid<hkBlockStreamBase::LinkedRange>
{
public:
};
class hknpSpaceSplitter : public hkBaseObject
{
public:
    struct Link;
    hkArray<hknpSpaceSplitter::Link,hkContainerHeapAllocator> m_linksSortedForMultithreadedSolving;   // 0x8
    hkPadSpu<unsigned int> m_type;   // 0x18
    hkPadSpu<int> m_numGridCells;   // 0x1c
    hkPadSpu<int> m_numLinks;   // 0x20
};
namespace hkcdGsk {
    // havok/source/geometry/internal/algorithms/gsk/hkcdgskdata.h:21  (size 0x5)
    struct Cache
    {
        unsigned char m_vertexIds[4];   // 0x0
        unsigned char m_dimAb;   // 0x4
    };
}

// src: reconstructed from the PDB line map of hknpSoftContactModifier.cpp (no SDK body for hknp in the 2014 tree)
void hknpSoftContactModifier::manifoldProcessCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB, hknpManifold* __restrict manifold)
{
    hknpManifoldCollisionCache* cache = manifold->m_collisionCache;
    const unsigned char* base = (const unsigned char*)cache;

    const float* factorPtr = 0;
    if (cache->m_propertyKeysUsed & 4)
    {
        const int po = (cache->m_propertyOffsets >> 8) & 0xf;
        const int idx = po + base[0xb] * 4;
        factorPtr = (const float*)(base + idx * 4);
    }
    hkVector4f zero; zero.setZero();
    hkVector4f factor; factor.setAll(*factorPtr);

    const int flag = ((const hknpGskCollisionCache*)(const void*)manifold->m_collisionCache)->m_propertyKeysUsed & 1;
    const int off = ((((cache->m_propertyOffsets & 0xf) * 4 + 15) & ~15) * (1 - flag)) + ((base[0xb] + flag * 4) << 4);
    const int off2 = ((cache->m_numContactPoints + 3) & ~3) * 4;
    float* out = (float*)(base + off + off2);

    const int numPoints = manifold->m_numPoints;
    for (int i = 0; i < numPoints; i += 4)
    {
        hkVector4f d; d.load<4>(&manifold->m_distances[i]);
        d.addMul(sharedData.m_solverInfo->m_deltaTime, factor);
        hkVector4f c; c.load<4>(&out[i]);
        c.setMin(c, zero);
        c.setMin(c, d);
        c.store<4>(&out[i]);
    }
}
}   // namespace ns_hknpSoftContactModifier_manifoldProcessCallback
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14177f6b0  Havok/physics/physics/dynamics/modifier/softcontact/hknpSoftContactModifier.cpp:106
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpSoftContactModifier_postContactJacobianReused {
#define HK_DISABLE_MATH_CONSTRUCTORS



struct hknpStreamContactJacobian
{
    hkUint8 m_type;
    hkUint8 m_flags;
    hkUint8 m_numPoints;
};

struct hknpManifoldCollisionCache
{
    char pad00[0xb];
    hkUint8 m_sizeInQuads;
    char pad0c[9];
    hkUint8 m_propertyFlags;
    char pad16[2];
    hkUint32 m_propertyLayout;
    char pad1c[0x1f];
    hkUint8 m_numContactPoints;

    float* getSoftContactProperty()
    {
        float* result = 0;
        if (m_propertyFlags & 4)
        {
            const int offset = (m_sizeInQuads * 4 + ((m_propertyLayout >> 8) & 0xf)) * int(sizeof(float));
            result = (float*)((char*)this + offset);
        }
        return result;
    }

    char* getPropertyBufferEnd()
    {
        const int hasExtra = m_propertyFlags & 1;
        const int propertySize = ((m_propertyLayout & 0xf) * int(sizeof(float)) + 15) & ~15;
        const int offset = (m_sizeInQuads + hasExtra * 4) * 16 + propertySize * (1 - hasExtra);
        return (char*)this + offset;
    }

    float* getPreviousDistances()
    {
        const int numPointsAligned = (m_numContactPoints + 3) & ~3;
        return (float*)(getPropertyBufferEnd() + numPointsAligned * int(sizeof(float)));
    }
};

void hkString_memSet(void* dst, int value, int numBytes);

struct hknpStreamContactJacobianUtil
{
    static void calcDistances(const hknpStreamContactJacobian* jac, const hknpSolverInfo& solverInfo,
        float* __restrict distancesOut);
    static void setDistances(const hknpSolverInfo& solverInfo, const float* distances,
        hknpStreamContactJacobian* __restrict jac);
};


class hknpSoftContactModifier : public hknpModifier
{
public:
    virtual void postContactJacobianReused(const hknpSimulationThreadContext& tl, const hknpSolverInfo& solverInfo,
        const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* mcc,
        hknpStreamContactJacobian* jac);
};

// src: PC_PDB_2019 0x14177f6b0
void hknpSoftContactModifier::postContactJacobianReused(const hknpSimulationThreadContext& tl,
    const hknpSolverInfo& solverInfo, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
    hknpManifoldCollisionCache* mcc, hknpStreamContactJacobian* jac)
{
    hkSimdFloat32 softness;
    softness.setFromFloat(*mcc->getSoftContactProperty());
    hkVector4f zero;
    zero.setZero();
    float* __restrict previousDistances = mcc->getPreviousDistances();

    __declspec(align(16)) float distanceBuffer[4];
    hkString_memSet(distanceBuffer, 0, sizeof(distanceBuffer));
    hknpStreamContactJacobianUtil::calcDistances(jac, solverInfo, distanceBuffer);


    const int numPoints = jac->m_numPoints;
    for (int i = 0; i < numPoints; i += 4)
    {
        hkVector4f dist;
        dist.load<4>(&distanceBuffer[i]);
        hkVector4f prev;
        prev.load<4>(&previousDistances[i]);
        hkVector4f limit;
        limit.setAll(solverInfo.m_deltaTime * softness);
        limit.add(dist);
        limit.add(prev);
        hkVector4f newPrev;
        newPrev.setMin(prev, zero);
        newPrev.setMin(newPrev, limit);
        newPrev.store<4>(&previousDistances[i]);
        hkVector4f delta;
        delta.setSub(newPrev, prev);
        dist.sub(delta);
        dist.store<4>(&distanceBuffer[i]);
    }

    hknpStreamContactJacobianUtil::setDistances(solverInfo, distanceBuffer, jac);
}
}   // namespace ns_hknpSoftContactModifier_postContactJacobianReused
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14177f810  Havok/physics/physics/dynamics/modifier/softcontact/hknpSoftContactModifier.cpp:155
namespace ns_hknpSoftContactModifier_postContactJacobianSetup {
namespace hknpContactSolverType { enum Enum { }; }
struct hknpContactJacobian;

namespace hknpContactJacobianUtil
{
void __cdecl scaleEffectiveMass(hknpContactSolverType::Enum type, hknpContactJacobian* jac, float factor);
void __cdecl scalePenetrations(hknpContactSolverType::Enum type, hknpContactJacobian* jac, float factor);
}

struct hknpSimulationThreadContext
{
    char pad0[64];
    hknpContactSolverType::Enum m_contactSolverType;
    char padRest[992 - 68];
};

// Only the cache bytes this hook inspects are declared.
struct hknpManifoldCollisionCache
{
    char pad0[11];
    unsigned char m_numContactPoints;
    char pad1[12];
    unsigned int m_contactPointData;
    char padRest[80 - 36];
};

struct hknpSoftContactModifier
{
    // src: PC_PDB_2019 0x14177f810
    virtual void postContactJacobianSetup(
        hknpSimulationThreadContext const& tl,
        hknpSolverInfo const& solverInfo,
        hknpCdBodyBase const& cdBodyA,
        hknpCdBodyBase const& cdBodyB,
        hknpManifoldCollisionCache const* cache,
        hknpManifold const* manifold,
        hknpContactJacobian* jac,
        int mxJacIdx);
};

void hknpSoftContactModifier::postContactJacobianSetup(
    hknpSimulationThreadContext const& tl,
    hknpSolverInfo const& solverInfo,
    hknpCdBodyBase const& cdBodyA,
    hknpCdBodyBase const& cdBodyB,
    hknpManifoldCollisionCache const* cache,
    hknpManifold const* manifold,
    hknpContactJacobian* jac,
    int mxJacIdx)
{
    float const* factors = 0;
    if (*(unsigned char const*)((char const*)cache + 0x15) & 4)
    {
        int idx = ((cache->m_contactPointData >> 8) & 0xf)
                + cache->m_numContactPoints * 4;
        factors = (float const*)((char const*)cache + (idx << 2));
    }
    hknpContactJacobianUtil::scaleEffectiveMass(tl.m_contactSolverType, jac, factors[2]);
    hknpContactJacobianUtil::scalePenetrations(tl.m_contactSolverType, jac, factors[1]);
}
}   // namespace ns_hknpSoftContactModifier_postContactJacobianSetup
