// Functions of Havok/physics/physics/collide/modifier/welding/hknpWeldingModifier in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"
#include <windows.h>
#include <Windows.h>
#include "shared/hkBitFieldBase.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkFixedArray.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSlot.h"
#include "shared/hkSignal2.h"
#include "hknpCollisionTypes.h"
#include "hkAabb16.h"
#include "shared/hkSignal.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpDeactivationState.h"
#include "shared/hknpSimulation.h"
#include "shared/hknpStepInput.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "havok_base.h"
#include "hkbGeneratorOutput.h"
#include "types/hknpShapeSignals.h"
#include "types/hkRefCountedProperties.h"
#include "types/hkcdWeldingUtil.h"
#include "types/hknpConvexShapeUtil.h"

// @f4 0x14177ff80  Havok/physics/physics/collide/modifier/welding/hknpWeldingModifier.cpp:288
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpTriangleWeldingModifier_postMeshCollideCallback {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x14177ff80); timer idiom from work/1414c4cb0

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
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
class hknpSolverData;
struct hknpSolverIdDiscriminant;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
class hknpSurfaceVelocity;
class hknpTriangleWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
class hknpTriangleWeldingModifier : public hknpWeldingModifier
{
public:
    virtual void postMeshCollideCallback(hknpSimulationThreadContext const & tl, hknpModifierSharedData const & sharedData, hknpWeldingModifier::WeldingInfo const & wInfo, hknpCdBody const & cdBodyA, hknpCdBodyBase const & cdBodyB, hknpManifold * __restrict manifolds, int numManifolds);   // the target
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
class hkCommand
{
public:
    enum PrimaryType {};   // enumerators are not in the PDB facts
    unsigned short m_sizePaddedTo16;   // 0x0
    unsigned char m_filterBits;   // 0x2
    hkEnum<hkCommand::PrimaryType,unsigned char> m_primaryType;   // 0x3
    unsigned short m_secondaryType;   // 0x4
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
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;   // 0x0
    long LockCount;   // 0x8
    long RecursionCount;   // 0xc
    void* OwningThread;   // 0x10
    void* LockSemaphore;   // 0x18
    unsigned __int64 SpinCount;   // 0x20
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
class hkBlockStreamAllocator : public hkReferencedObject
{
public:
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
class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher
{
public:
    hkBlockStream<hkCommand>::Writer m_writer;   // 0x10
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
void hknpTriangleWeldingModifier::postMeshCollideCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpWeldingModifier::WeldingInfo& wInfo, const hknpCdBody& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpManifold* __restrict manifolds, int numManifolds) {
	hkMonitorStreamHolder* ms = (hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance);
	hkTimerRecord(ms, "TtTriangleWelding");
	const __int64 n = numManifolds;
	hkVector4f relVel;
	relVel.setSub(cdBodyA.m_motion->m_linearVelocity, cdBodyB.m_motion->m_linearVelocity);
	for (__int64 i = 0; i < n; i++) {
		hknpManifold& m = manifolds[i];
		hkVector4f* pos = m.m_positions;
		if (m.m_numVerticesOfQuad == 0) continue;
		hkVector4f wn0 = m.m_weldNormal;
		const hkVector4f n = m.m_normal;
		if (n.dot<3>(wn0).isGreaterEqual(hkSimdFloat32::fromFloat(0.99f))) continue;
		if (n.dot<3>(relVel).isGreaterEqual(-hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>())) continue;
		const hkVector4f wn = m.m_weldNormal;
		const hkSimdFloat32 wnDotRel = wn.dot<3>(relVel);
		if ((wnDotRel * wnDotRel).isGreater(relVel.dot<3>(relVel) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>())) continue;
		const hkSimdFloat32 radius = hkSimdFloat32::fromFloat(cdBodyA.m_leafShape->m_convexRadius);
		hkVector4f radiusV;
		radiusV.setAll(radius);
		const hkSimdFloat32 d = n.dot<3>(wn);
		hkVector4f corr;
		corr.setMul(wn, -d);
		corr.add(n);
		hkSimdFloat32 absD;
		absD.setAbs(d);
		hkVector4f minDist;
		minDist.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
		const int numPoints = m.m_numPoints;
		for (int j = 0; j < numPoints; j += 4) {
			hkVector4f dist;
			dist.load<4>(m.m_distances + j);
			dist.add(radiusV);
			hkVector4f p0 = pos[0];
			hkVector4f p1 = pos[1];
			hkVector4f p2 = pos[2];
			hkVector4f p3 = pos[3];
			p0.addMul(dist.getComponent<0>(), corr);
			p1.addMul(dist.getComponent<1>(), corr);
			p2.addMul(dist.getComponent<2>(), corr);
			p3.addMul(dist.getComponent<3>(), corr);
			pos[0] = p0;
			pos[1] = p1;
			pos[2] = p2;
			pos[3] = p3;
			dist.mul(absD);
			dist.sub(radiusV);
			minDist.setMin(minDist, dist);
			dist.store<4>(m.m_distances + j);
		}
		const hkSimdFloat32 mn = minDist.horizontalMin<4>();
		mn.store<1>(&m.m_minimumDistance);
		m.m_normal = wn;
	}
	hkTimerRecord(ms, str_Et);
}
}   // namespace ns_hknpTriangleWeldingModifier_postMeshCollideCallback
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141780bc0  Havok/physics/physics/collide/modifier/welding/hknpWeldingModifier.cpp:48
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_setupMotionWeldConfigBodyA {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok hkLocalBuffer and PC_PDB_2019 0x141780bc0
template <typename TVertex>
class hkFixedArray
{
public:
    TVertex* begin() { return m_data; }
    const TVertex* begin() const { return m_data; }
protected:
    TVertex* m_data;
    int m_size;
};

template <typename TVertex>
class hkLocalBuffer : public hkFixedArray<TVertex>
{
public:
    int getSize() const { return this->m_size; }
};





namespace hknpShapeType { enum Enum : int; }



// src: PC_PDB_2019 0x141780bc0
struct hkcdWeldingUtil
{
    struct MotionWeldConfig
    {
        hkTransformf m_transformA;
        const hkcdVertex* m_verticesA;
        int m_numVerticesA;
        const void* m_shapeA;
        hkVector4f m_velocityDirection;
        hkVector4f m_velocityDirectionA;
        hkSimdFloat32 m_relLinearVelocity;
        hkSimdFloat32 m_maxAllowedTotalCastDistance;
        hkSimdFloat32 m_gskDistance;
        hkSimdFloat32 m_extraConvexRadius;
        hkSimdFloat32 m_allowedApproachingVelocity;
        hkTransformf m_aTb;
        const hkcdVertex* m_verticesB;
        int m_numVerticesB;
        const void* m_shapeB;
        hkSimdFloat32 m_allowedPenetration;
    };
};

static_assert(sizeof(hknpMotion) == 128, "Motion layout");
static_assert(sizeof(hknpShape) == 48, "Shape layout");
static_assert(sizeof(hkcdVertex) == 16, "Vertex layout");
static_assert(sizeof(hknpCdBodyBase) == 48, "Body base layout");
static_assert(sizeof(hknpCdBody) == 64, "Body layout");
static_assert(sizeof(hkLocalBuffer<hkcdVertex>) == 16, "Local buffer layout");
static_assert(sizeof(hkcdWeldingUtil::MotionWeldConfig) == 320, "Weld configuration layout");

namespace
{
// src: PC_PDB_2019 0x141780bc0
hkResult setupMotionWeldConfigBodyA(const hknpSolverInfo* __restrict solverInfo,
                                    const hknpCdBody& cdBodyA, const hknpCdBodyBase& cdBodyB,
                                    const hkSimdFloat32& accuracy, hkLocalBuffer<hkcdVertex>* vertexBufferA,
                                    hkcdWeldingUtil::MotionWeldConfig& configOut)
{
    configOut.m_transformA = *cdBodyA.m_transform;
    configOut.m_allowedApproachingVelocity.setMul(solverInfo->m_unitScale, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

    hkVector4f velocityDifference;
    velocityDifference.setSub(cdBodyA.m_motion->m_linearVelocity, cdBodyB.m_motion->m_linearVelocity);

    hkSimdFloat32 velocityDifferenceLengthSquared = velocityDifference.lengthSquared<3>();
    hkSimdFloat32 minimumVelocityDifferenceSquared;
    minimumVelocityDifferenceSquared.setMul(configOut.m_allowedApproachingVelocity, configOut.m_allowedApproachingVelocity);
    if (velocityDifferenceLengthSquared < minimumVelocityDifferenceSquared)
    {
        return HK_FAILURE;
    }

    // Q14: Keep the inverse length by reference and use one packed multiply for the world direction.
    const hkSimdFloat32& inverseLength = velocityDifferenceLengthSquared.sqrtInverse<HK_ACC_MID, HK_SQRT_IGNORE>();
    configOut.m_velocityDirectionA._setRotatedInverseDir(configOut.m_transformA.getRotation(), velocityDifference);
    configOut.m_velocityDirection.m_quad = _mm_mul_ps(inverseLength.m_real, velocityDifference.m_quad);
    configOut.m_velocityDirectionA.mul(inverseLength);
    configOut.m_relLinearVelocity = inverseLength * velocityDifferenceLengthSquared;

    int numVerticesA = cdBodyA.m_leafShape->getNumberOfSupportVertices();
    configOut.m_verticesA = cdBodyA.m_leafShape->getSupportVertices(vertexBufferA->begin(), numVerticesA);
    configOut.m_numVerticesA = numVerticesA;

    const hkSimdFloat32 castAllowance = solverInfo->m_deltaTime * configOut.m_relLinearVelocity + accuracy;

    hkVector4f oppositeDirectionA;
    oppositeDirectionA.setNeg<4>(configOut.m_velocityDirectionA);

    // Search the same support vertices in the forward and reverse directions.
    const hkVector4f* supportVertices = configOut.m_verticesA;
    hk4xVector4 furthestAlongVerts; furthestAlongVerts.moveLoad(supportVertices);
    hk4xVector4 furthestAgainstVerts; furthestAgainstVerts.moveLoad(supportVertices);

    hk4xSingle alongSingle; alongSingle.setVector(configOut.m_velocityDirectionA);
    hk4xSingle againstSingle; againstSingle.setVector(oppositeDirectionA);

    hk4xReal bestAlongDots; bestAlongDots.setDot<3>(alongSingle, furthestAlongVerts);
    hk4xReal bestAgainstDots; bestAgainstDots.setDot<3>(againstSingle, furthestAgainstVerts);

    // Q14: The paired scan updates both cursors and both counts before the individual tails.
    int remainingAlong;
    const hkVector4f* scanAlong = supportVertices + 4;
    int remainingAgainst;
    remainingAgainst = remainingAlong = numVerticesA - 4;
    const hkVector4f* scanAgainst = supportVertices + 4;
    int jointRemaining = numVerticesA - 4;

    while (jointRemaining > 0)
    {
        hk4xVector4 groupAlongVerts; groupAlongVerts.moveLoad(scanAlong);
        hk4xVector4 groupAgainstVerts; groupAgainstVerts.moveLoad(scanAgainst);

        hk4xReal groupAlongDots; groupAlongDots.setDot<3>(alongSingle, groupAlongVerts);
        hk4xReal groupAgainstDots; groupAgainstDots.setDot<3>(againstSingle, groupAgainstVerts);

        hk4xVector4 broadcastAlong; broadcastAlong.setBroadcast(bestAlongDots);
        hk4xVector4 broadcastAgainst; broadcastAgainst.setBroadcast(bestAgainstDots);

        hk4xMask alongWins; groupAlongDots.greater(broadcastAlong, alongWins);
        hk4xMask againstWins; groupAgainstDots.greater(broadcastAgainst, againstWins);

        bestAlongDots.setSelect(alongWins, groupAlongDots, bestAlongDots);
        furthestAlongVerts.setSelect(alongWins, groupAlongVerts, furthestAlongVerts);
        bestAgainstDots.setSelect(againstWins, groupAgainstDots, bestAgainstDots);
        furthestAgainstVerts.setSelect(againstWins, groupAgainstVerts, furthestAgainstVerts);

        scanAlong += 4;
        scanAgainst += 4;
        remainingAlong -= 4;
        remainingAgainst -= 4;
        jointRemaining -= 4;
    }

    while (remainingAlong > 0)
    {
        hk4xVector4 groupAlongVerts; groupAlongVerts.moveLoad(scanAlong);
        hk4xReal groupAlongDots; groupAlongDots.setDot<3>(alongSingle, groupAlongVerts);

        hk4xVector4 broadcastAlong; broadcastAlong.setBroadcast(bestAlongDots);

        hk4xMask alongWins; groupAlongDots.greater(broadcastAlong, alongWins);

        bestAlongDots.setSelect(alongWins, groupAlongDots, bestAlongDots);
        furthestAlongVerts.setSelect(alongWins, groupAlongVerts, furthestAlongVerts);

        scanAlong += 4;
        remainingAlong -= 4;
    }

    while (remainingAgainst > 0)
    {
        hk4xVector4 groupAgainstVerts; groupAgainstVerts.moveLoad(scanAgainst);
        hk4xReal groupAgainstDots; groupAgainstDots.setDot<3>(againstSingle, groupAgainstVerts);

        hk4xVector4 broadcastAgainst; broadcastAgainst.setBroadcast(bestAgainstDots);

        hk4xMask againstWins; groupAgainstDots.greater(broadcastAgainst, againstWins);

        bestAgainstDots.setSelect(againstWins, groupAgainstDots, bestAgainstDots);
        furthestAgainstVerts.setSelect(againstWins, groupAgainstVerts, furthestAgainstVerts);

        scanAgainst += 4;
        remainingAgainst -= 4;
    }

    // Reduce the four winning lanes in pairs, retaining the original tie order.
    hkVector4f furthestVertex;
    {
        hkVector4fComparison lane1Wins = bestAlongDots.getReal<1>().greater(bestAlongDots.getReal<0>());
        hkVector4fComparison lane3Wins = bestAlongDots.getReal<3>().greater(bestAlongDots.getReal<2>());

        hkSimdFloat32 alongDots01; alongDots01.setSelect(lane1Wins, bestAlongDots.getReal<1>(), bestAlongDots.getReal<0>());
        hkVector4f alongVert01; alongVert01.setSelect(lane1Wins, furthestAlongVerts.getVector<1>(), furthestAlongVerts.getVector<0>());

        hkSimdFloat32 alongDots23; alongDots23.setSelect(lane3Wins, bestAlongDots.getReal<3>(), bestAlongDots.getReal<2>());
        hkVector4f alongVert23; alongVert23.setSelect(lane3Wins, furthestAlongVerts.getVector<3>(), furthestAlongVerts.getVector<2>());

        hkVector4fComparison along01Wins = alongDots01.greater(alongDots23);
        furthestVertex.setSelect(along01Wins, alongVert01, alongVert23);
    }
    hkVector4f nearestVertex;
    {
        hkVector4fComparison lane1Wins = bestAgainstDots.getReal<1>().greater(bestAgainstDots.getReal<0>());
        hkVector4fComparison lane3Wins = bestAgainstDots.getReal<3>().greater(bestAgainstDots.getReal<2>());

        hkSimdFloat32 againstDots01; againstDots01.setSelect(lane1Wins, bestAgainstDots.getReal<1>(), bestAgainstDots.getReal<0>());
        hkVector4f againstVert01; againstVert01.setSelect(lane1Wins, furthestAgainstVerts.getVector<1>(), furthestAgainstVerts.getVector<0>());

        hkSimdFloat32 againstDots23; againstDots23.setSelect(lane3Wins, bestAgainstDots.getReal<3>(), bestAgainstDots.getReal<2>());
        hkVector4f againstVert23; againstVert23.setSelect(lane3Wins, furthestAgainstVerts.getVector<3>(), furthestAgainstVerts.getVector<2>());

        hkVector4fComparison against01Wins = againstDots01.greater(againstDots23);
        nearestVertex.setSelect(against01Wins, againstVert01, againstVert23);
    }

    hkVector4f vertexExtent;
    vertexExtent.setSub(furthestVertex, nearestVertex);

    hkSimdFloat32 halfExtent;
    halfExtent.setMul(vertexExtent.dot<3>(configOut.m_velocityDirectionA), hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

    configOut.m_maxAllowedTotalCastDistance.setAdd(
        halfExtent + castAllowance, hkSimdFloat32::fromFloat(cdBodyA.m_leafShape->m_convexRadius));

    return HK_SUCCESS;
}

}
}   // namespace ns_setupMotionWeldConfigBodyA
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141781860  Havok/physics/physics/collide/modifier/welding/hknpWeldingModifier.cpp:106
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_triNormalWeld {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct MotionData
{
    hkVector4f m_pad00;
    hkVector4f m_pad10;
    hkVector4f m_pad20;
    hkVector4f m_pad30;
    hkVector4f m_linearVelocity;
};

struct ShapeData
{
    int32_t m_pad00;
    int32_t m_pad04;
    int32_t m_pad08;
    int32_t m_pad0c;
    int32_t m_pad10;
    float m_convexRadius;
};

struct CdBody
{
    void* m_pad00;
    void* m_pad08;
    MotionData* m_motion;
    void* m_pad18;
    void* m_pad20;
    void* m_pad28;
    ShapeData* m_shape;
};

struct Manifold
{
    int32_t m_numPoints;
    float m_minDistance;
    int32_t m_pad08;
    int32_t m_pad0c;
    hkVector4f m_normal;
    hkVector4f m_triangleNormal;
    float m_distances[4];
    hkVector4f m_positions[4];
    hkVector4f m_pad80;
    int32_t m_pad90;
    int32_t m_weldingFlag;
    int32_t m_pad98;
    int32_t m_pad9c;
    hkVector4f m_padA0;
    hkVector4f m_padB0;
    hkVector4f m_padC0;
    hkVector4f m_padD0;
    hkVector4f m_padE0;
    hkVector4f m_padF0;
};

extern const hkSimdFloat32 g_vectorfConstants_28_m128_f32_0;
extern const hkSimdFloat32 g_vectorfConstants_18_m128_f32_0;
extern const hkSimdFloat32 g_vectorfConstants_33_m128_f32_0;

namespace {

// src: PC_PDB_2019 0x141781860
void _triNormalWeld(
    void* tl,
    CdBody* cdBodyA,
    CdBody* cdBodyB,
    Manifold* __restrict manifolds,
    int numManifolds,
    float accuracy,
    float deltaTime)
{
    (void)tl;
    (void)accuracy;
    (void)deltaTime;

    hkVector4f relVel;
    relVel.setSub(cdBodyA->m_motion->m_linearVelocity, cdBodyB->m_motion->m_linearVelocity);

    for (int i = 0; i < numManifolds; ++i)
    {
        Manifold& m = manifolds[i];
        if (m.m_weldingFlag != 0)
        {
            hkVector4f normal = m.m_normal;
            hkSimdFloat32 cosThresh = hkSimdFloat32::fromFloat(0.99f);
            if (m.m_normal.dot<3>(m.m_triangleNormal).isLess(cosThresh))
            {
                if (normal.dot<3>(relVel).isLess(-g_vectorfConstants_28_m128_f32_0))
                {
                    hkVector4f triNormal = m.m_triangleNormal;
                    hkSimdFloat32 dotTriVel = triNormal.dot<3>(relVel);
                    hkSimdFloat32 velLenSq = relVel.lengthSquared<3>();
                    if ((dotTriVel * dotTriVel).isLessEqual(velLenSq * g_vectorfConstants_18_m128_f32_0))
                    {
                        hkSimdFloat32 radius = hkSimdFloat32::fromFloat(cdBodyA->m_shape->m_convexRadius);
                        hkSimdFloat32 dotTN = triNormal.dot<3>(normal);
                        hkSimdFloat32 negDotTN = -dotTN;

                        hkVector4f ortho;
                        ortho.setAddMul(normal, triNormal, negDotTN);

                        dotTN.setAbs(dotTN);

                        hkVector4f minDist;
                        minDist.setAll(g_vectorfConstants_33_m128_f32_0);

                        int numPoints = m.m_numPoints;
                        hkVector4f* pos = m.m_positions;
                        for (int j = 0; j < numPoints; j += 4)
                        {
                            hkVector4f d;
                            d.load<4>(&m.m_distances[j]);
                            d.setAdd(d, radius);
                            pos[0].setAddMul(pos[0], ortho, d.getComponent<0>());
                            pos[1].setAddMul(pos[1], ortho, d.getComponent<1>());
                            pos[2].setAddMul(pos[2], ortho, d.getComponent<2>());
                            pos[3].setAddMul(pos[3], ortho, d.getComponent<3>());
                            d.m_quad = _mm_sub_ps(_mm_mul_ps(d.m_quad, dotTN.m_real), radius.m_real);
                            minDist.setMin(minDist, d);
                            _mm_store_ps(&m.m_distances[j], d.m_quad);
                        }

                        minDist.horizontalMin<4>().store<1>(&m.m_minDistance);
                        m.m_normal = triNormal;
                    }
                }
            }
        }
    }
}

} // namespace
}   // namespace ns_triNormalWeld
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141781ab0  Havok/physics/physics/collide/modifier/welding/hknpWeldingModifier.cpp:139
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_neighborWeld {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2

struct hknpMotion;
class hknpMaterial;
struct hknpShape {
    char m_referenceAndFlags[20];
    float m_convexRadius;
};
struct hknpTriangleShape;
class hknpSimulationThreadContext {
  public:
    char m_threadState[560];
    hkPadSpu<hknpTriangleShape *> m_triangleShapePrototypes[2];
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
struct hknpShapeCollector {
    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    unsigned m_flags;
    const hknpShape *m_shapeOut;
    unsigned short m_shapeTagOut;
    hknpTriangleShape *m_triangleShapePrototype;
    const hknpShape *m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    char m_shapeTagPath[256];
    int m_numShapeTags;
    hkVector4f m_vertices[40];
    unsigned short m_shapeTags[10], m_trianglesFlags[10];
    float m_convexRadius;
    __declspec(align(16)) unsigned char m_shapeBuffer[2048];
    int m_debugNumShapesStored;
    hknpShapeCollector(hknpTriangleShape *prototype) : m_numShapeTags(0) { m_triangleShapePrototype = prototype; }
};
namespace hkcdGsk {
struct Cache {
    unsigned char m_vertexIds[4], m_dimAb;
    int getDimB() const { return m_dimAb & 3; }
    const unsigned char *idsB() const { return m_vertexIds + (m_dimAb >> 6); }
};
}
struct hknpManifoldCollisionCache {
    unsigned m_bodies[2];
    unsigned char m_type, m_sizeDiv16, m_scratch, m_properties;
    unsigned short m_linearTim, m_qualityFlagsOrTriggerFlags;
    hkcdGsk::Cache m_gskCache;
};
struct hknpManifold : hkcdManifold4 {
    hkVector4f m_gskPosition;
    unsigned char m_manifoldType, m_useIncreasedIterations, m_isNewSurface, m_isNewManifold;
    int m_numVerticesOfQuad;
    const hknpMaterial *m_materialB;
    unsigned m_shapeKeyA, m_shapeKeyB;
    hknpManifoldCollisionCache *m_collisionCache, *m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset, m_comBOffset, m_invInertiaAndMassFactorA, m_invInertiaAndMassFactorB;
};
namespace hknpWeldingUtil {
struct ManifoldData {
    hkVector4f m_triangleNormal, m_normal, m_gskPosition;
    float m_distance;
    unsigned char m_dimB;
    hkBool m_isTriangleOrQuad;
    hknpManifold *m_manifold;
    unsigned short m_weldedBy;
};
}
extern const float real_3d4ccccd;
class hkcdWeldingUtil {
  public:
    struct MotionWeldConfig {
        hkTransformf m_transformA;
        const hkcdVertex *m_verticesA;
        int m_numVerticesA;
        const void *m_shapeA;
        hkVector4f m_velocityDirection, m_velocityDirectionA;
        hkSimdFloat32 m_relLinearVelocity, m_maxAllowedTotalCastDistance, m_gskDistance, m_extraConvexRadius,
            m_allowedApproachingVelocity;
        hkTransformf m_aTb;
        const hkcdVertex *m_verticesB;
        int m_numVerticesB;
        const void *m_shapeB;
        hkSimdFloat32 m_allowedPenetration;
    };
    struct Config {
        float m_radiusA, m_tolerance;
        Config(float radius) : m_radiusA(radius), m_tolerance(real_3d4ccccd) {}
    };
};
template <class T> class hkFixedArray {
  public:
    hkPadSpu<T *> m_data;
    hkPadSpu<int> m_size;
    hkFixedArray(T *data, int size) : m_data(data), m_size(size) {}
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
  public:
    hkLocalBuffer(T *storage, int size) : hkFixedArray<T>(storage, size) {}
};
extern const unsigned char LOOKUP_EDGE_BITS_FROM_TWO_VERTICES[2][4][4], LOOKUP_EDGE_BITS_FROM_SINGLE_VERTEX[2][4];
extern hkResult setupMotionWeldConfigBodyA(const hknpSolverInfo *__restrict solverInfo, const hknpCdBody &cdBodyA,
                              const hknpCdBodyBase &cdBodyB, const hkSimdFloat32 &accuracy,
                              hkLocalBuffer<hkcdVertex> *vertexBufferA,
                              hkcdWeldingUtil::MotionWeldConfig &configOut);
extern void hknpWeldingUtil_neighborWeld(hknpManifold *manifolds, hknpWeldingUtil::ManifoldData *extraDatas,
                          int manifoldStriding, int numManifolds, const hknpCdBody &cdBodyA,
                          const hknpCdBodyBase &cdBodyB, hknpShapeCollector *leafShapeCollector,
                          const hkcdWeldingUtil::Config &config, hkcdWeldingUtil::MotionWeldConfig *motionConfig);

struct hknpWeldingModifier {
    struct WeldingInfo {
        hkFlags<hknpBodyQuality::FlagsEnum, unsigned> m_qualityFlags;
    };
};
namespace {
// src: PC_PDB_2019 0x141781ab0
void _neighborWeld(const hknpSimulationThreadContext &tl, const hknpSolverInfo *solverInfo,
                   const hknpWeldingModifier::WeldingInfo &wInfo, const hknpCdBody &cdBodyA,
                   const hknpCdBodyBase &cdBodyB, hknpManifold *manifolds, int numManifolds,
                   const hkSimdFloat32 &accuracy) {
    // The fresh stack allocation cannot overlap the input manifolds or their caches.
    hknpWeldingUtil::ManifoldData *__restrict extraDatas = hkAllocateStack<hknpWeldingUtil::ManifoldData>(128);
    hknpShapeCollector leafShapeCollector(tl.m_triangleShapePrototypes[0]);
    const hknpManifold *manifoldIt = manifolds;
    hknpWeldingUtil::ManifoldData *dataIt = extraDatas;
    hkLong remaining = numManifolds;
    if (remaining > 0) {
        const hkSimdFloat32 scale = accuracy * hkSimdFloat32::getConstant<HK_QUADREAL_INV_7>();
        const hkSimdFloat32 threshold =
            hkSimdFloat32::getConstant<HK_QUADREAL_1>() - hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>();
        const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
        do {
            const hknpManifold &manifold = *manifoldIt;
            hknpWeldingUtil::ManifoldData &data = *dataIt;
            const hkVector4f contactNormal = manifold.m_normal;
            const hknpManifoldCollisionCache &cache = *manifold.m_collisionCache;
            const int vertices = manifold.m_numVerticesOfQuad;
            const hkVector4f position = manifold.m_gskPosition;
            data.m_normal = contactNormal;
            const int dimB = cache.m_gskCache.getDimB();
            data.m_dimB = dimB;
            data.m_gskPosition = position;
            if (!vertices) {
                data.m_triangleNormal.setZero();
                data.m_isTriangleOrQuad = 0;
            } else {
                data.m_triangleNormal = manifold.m_weldNormal;
                const int edgeFlags = cache.m_scratch;
                data.m_isTriangleOrQuad = 1;
                if (edgeFlags && dimB < 3) {
                    const int quad = vertices == 4;
                    if (dimB == 2) {
                        const unsigned char *ids = cache.m_gskCache.idsB();
                        if (edgeFlags & LOOKUP_EDGE_BITS_FROM_TWO_VERTICES[quad][ids[0]][ids[1]])
                            data.m_normal = data.m_triangleNormal;
                    } else {
                        const int id = cache.m_gskCache.idsB()[0];
                        if (edgeFlags & LOOKUP_EDGE_BITS_FROM_SINGLE_VERTEX[quad][id])
                            data.m_normal = data.m_triangleNormal;
                    }
                }
            }
            hkSimdFloat32 alignment = data.m_normal.dot<3>(data.m_triangleNormal);
            if (alignment.isGreater(threshold)) {
                data.m_dimB = 3;
                data.m_normal = data.m_triangleNormal;
            } else if (data.m_dimB == 3 && alignment.isLess(zero)) {
                data.m_dimB = 0;
            }
            (position.getComponent<3>() - alignment * scale).store<1>(&data.m_distance);
            ++dataIt;
            ++manifoldIt;
        } while (--remaining);
    }
    // Keep the allocation and its size independent of the descriptor passed to motion setup.
    hkcdVertex *verticesA = hkAllocateStack<hkcdVertex>(256);
    hkLocalBuffer<hkcdVertex> vertexBufferA(verticesA, 256);
    hkcdWeldingUtil::MotionWeldConfig motionWeldConfig;
    unsigned useMotionWelding = wInfo.m_qualityFlags.get(hknpBodyQuality::ENABLE_MOTION_WELDING);
    if (useMotionWelding) {
        hkResult result = setupMotionWeldConfigBodyA(solverInfo, cdBodyA, cdBodyB, accuracy, &vertexBufferA, motionWeldConfig);
        if (result == HK_FAILURE)
            useMotionWelding = 0;
    }
    hkcdWeldingUtil::Config config(cdBodyA.m_leafShape->m_convexRadius);
    accuracy.store<1>(&config.m_tolerance);
    hknpWeldingUtil_neighborWeld(manifolds, extraDatas, sizeof(hknpManifold), numManifolds, cdBodyA, cdBodyB,
                  &leafShapeCollector, config, useMotionWelding ? &motionWeldConfig : 0);
    hkDeallocateStack(verticesA, 256);
    hkDeallocateStack(extraDatas, 128);
}
} // namespace
}   // namespace ns_neighborWeld
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141781f80  Havok/common/base/memory/router/hkMemoryRouter.h:385
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int numBytes);


void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int numBytes);  // src: reasoned

extern DWORD hkMemoryRouter_s_memoryRouter;  // src: reasoned


// src: PC_PDB_2019 0x141781f80
void hkDeallocateStack_hknpWeldingUtil_ManifoldData(hkbGeneratorOutput* ptr, int n) {
    int bytes = (n * 80 + 127) & ~127;
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    stack->fastBlockFree(ptr, bytes);
}

// @f4 0x141782000  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hknpWeldingUtil_ManifoldData_ctor {
// src: PC_PDB_2019 0x141782000

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern int hkMemoryRouter_s_memoryRouter;

class ManifoldData {
public:
    char m_pad[80];
};

class LocalBuffer;

class hkLifoAllocator {
public:
    char m_pad[0x10];
    int m_maxSize;
    char* m_current;
    char* m_end;

protected:
    void* allocateFromNewSlab(int nbytes);

    friend void* hkLocalBuffer_hknpWeldingUtil_ManifoldData_ctor(LocalBuffer* self, int capacity, char const* what);
};

class LocalBuffer {
public:
    ManifoldData* m_data;
    int m_size;
};

void* hkLocalBuffer_hknpWeldingUtil_ManifoldData_ctor(LocalBuffer* self, int capacity, char const* what) {
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = capacity * static_cast<int>(sizeof(ManifoldData));
    int aligned = (bytes + 0x7f) & ~0x7f;
    char* pointer = allocator->m_current;
    char* newPointer = pointer + aligned;
    ManifoldData* data;
    if (aligned > allocator->m_maxSize || newPointer > allocator->m_end) {
        data = static_cast<ManifoldData*>(allocator->allocateFromNewSlab(aligned));
    } else {
        allocator->m_current = newPointer;
        data = reinterpret_cast<ManifoldData*>(pointer);
    }
    self->m_data = data;
    self->m_size = capacity;
    return self;
}
}   // namespace ns_hkLocalBuffer_hknpWeldingUtil_ManifoldData_ctor

// @f4 0x141782090  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_hknpWeldingUtil_ManifoldData_dtor {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);

public:
    void blockFree(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize &&
            static_cast<char*>(p) + alignedSize == m_cur &&
            m_firstNonLifoEnd != p)
            m_cur = static_cast<char*>(p);
        else
            slowBlockFree(p, alignedSize);
    }
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    ~hkLocalBuffer();
};

namespace hknpWeldingUtil
{
    class ManifoldData
    {
        char data[80];
    };
}

// src: PC_PDB_2019 0x141782090
template <>
hkLocalBuffer<hknpWeldingUtil::ManifoldData>::~hkLocalBuffer()
{
    int numBytes = (m_size * static_cast<int>(sizeof(hknpWeldingUtil::ManifoldData)) + 127) & ~127;
    hknpWeldingUtil::ManifoldData* p = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator->blockFree(p, numBytes);
}
}   // namespace ns_hkLocalBuffer_hknpWeldingUtil_ManifoldData_dtor

// @f4 0x141782130  Havok/geometry/internal/algorithms/welding/hkcdWeldingUtil.inl:10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// src: PC_PDB_2019 0x141782130
// src: Havok 2013.2 (Source/Geometry/Internal/Algorithms/Welding/hkcdWeldingUtil.inl, modified loop version)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif


// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdWeldingUtil hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkcdManifold4 hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 128 ? 1 : -1];
typedef char hkl_off1_m_numPoints[offsetof(hkl_t1, m_numPoints) == 0 ? 1 : -1];
typedef char hkl_off1_m_minimumDistance[offsetof(hkl_t1, m_minimumDistance) == 4 ? 1 : -1];
typedef char hkl_off1_m_normal[offsetof(hkl_t1, m_normal) == 16 ? 1 : -1];
typedef char hkl_off1_m_weldNormal[offsetof(hkl_t1, m_weldNormal) == 32 ? 1 : -1];
typedef char hkl_off1_m_distances[offsetof(hkl_t1, m_distances) == 48 ? 1 : -1];
typedef char hkl_off1_m_positions[offsetof(hkl_t1, m_positions) == 64 ? 1 : -1];

// src: Havok 2013.2 + PC_PDB_2019 0x141782130
void hkcdWeldingUtil::_applyModifiedNormal(hkVector4f const & newNormal, hkSimdFloat32 const & radiusA, hkcdManifold4 * __restrict manifoldBInOut)
{
    hkVector4f planeB = manifoldBInOut->m_normal;
    hkSimdFloat32 product = manifoldBInOut->m_normal.dot<3>(newNormal);
    hkVector4f projDirection; projDirection.setAddMul(planeB, newNormal, -product);
    product.setAbs(product);

    hkVector4f minDist; minDist.setConstant<HK_QUADREAL_MAX>();
    const int numPoints = manifoldBInOut->m_numPoints;
    if (numPoints > 0)
    {
        hkVector4f* __restrict pOnBs = manifoldBInOut->m_positions;
        hkVector4f* __restrict dists = (hkVector4f*)manifoldBInOut->m_distances;
        for (int i = 0; numPoints > i; i += 4, ++dists)
        {
            hkVector4f d = *dists;
            hkVector4f radiusCorrectedDistance; radiusCorrectedDistance.setAdd(d, radiusA);

            pOnBs[0].setAddMul(pOnBs[0], projDirection, radiusCorrectedDistance.getComponent<0>());
            pOnBs[1].setAddMul(pOnBs[1], projDirection, radiusCorrectedDistance.getComponent<1>());
            pOnBs[2].setAddMul(pOnBs[2], projDirection, radiusCorrectedDistance.getComponent<2>());
            pOnBs[3].setAddMul(pOnBs[3], projDirection, radiusCorrectedDistance.getComponent<3>());

            radiusCorrectedDistance.mul(product);
            hkVector4f newDistances; newDistances.setSub(radiusCorrectedDistance, radiusA);
            minDist.setMin(minDist, newDistances);
            *dists = newDistances;
        }
    }

    minDist.horizontalMin<4>().store<1>(&manifoldBInOut->m_minimumDistance);
    manifoldBInOut->m_normal = newNormal;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141782280  Havok/physics/physics/collide/shape/convex/hknpConvexShapeUtil.inl:28
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_MATH_CONSTRUCTORS


// src: PC_PDB_2019 0x141782280
void hknpConvexShapeUtil::getSupportingVertices2(
        const hkVector4f* fvA, int numA, const hkVector4f* fvB, int numB,
        const hkVector4f& directionA, const hkVector4f& directionB,
        hkVector4f* bestAOut, hkVector4f* bestBOut)
{
    // Q14: Load A before B here and load both groups before projecting in the paired loop.
    hkMxVectorf<4> bestA;
    bestA.moveLoad(fvA);
    hkMxVectorf<4> bestB;
    bestB.moveLoad(fvB);
    hkMxSinglef<4> axisA;
    axisA.setVector(directionA);
    hkMxSinglef<4> axisB;
    axisB.setVector(directionB);
    hkMxRealf<4> bestDotsA;
    bestDotsA.setDot<3>(axisA, bestA);
    hkMxRealf<4> bestDotsB;
    bestDotsB.setDot<3>(axisB, bestB);

    // Q14: Count down the input sizes and take their minimum directly.
    numA -= 4;
    numB -= 4;
    fvA += 4;
    fvB += 4;

    for (int remainingCommon = numA < numB ? numA : numB; remainingCommon > 0; remainingCommon -= 4)
    {
        hkMxVectorf<4> verticesA;
        verticesA.moveLoad(fvA);
        hkMxVectorf<4> verticesB;
        verticesB.moveLoad(fvB);
        hkMxRealf<4> dotsA;
        dotsA.setDot<3>(axisA, verticesA);
        hkMxRealf<4> dotsB;
        dotsB.setDot<3>(axisB, verticesB);

        // Q14: In all three loops, broadcast the winning dots and update the vertices in place.
        hkMxVectorf<4> broadcastA;
        broadcastA.setBroadcast(bestDotsA);
        hkMxMaskf<4> closerA;
        dotsA.greater(broadcastA, closerA);
        hkMxVectorf<4> broadcastB;
        broadcastB.setBroadcast(bestDotsB);
        hkMxMaskf<4> closerB;
        dotsB.greater(broadcastB, closerB);

        bestDotsA.setSelect(closerA, dotsA, bestDotsA);
        bestA.setSelect(closerA, verticesA, bestA);
        bestDotsB.setSelect(closerB, dotsB, bestDotsB);
        bestB.setSelect(closerB, verticesB, bestB);
        fvA += 4;
        fvB += 4;
        numA -= 4;
        numB -= 4;
    }

    for (; numA > 0; numA -= 4)
    {
        hkMxVectorf<4> vertices;
        vertices.moveLoad(fvA);
        hkMxRealf<4> dots;
        dots.setDot<3>(axisA, vertices);
        hkMxVectorf<4> broadcastA;
        broadcastA.setBroadcast(bestDotsA);
        hkMxMaskf<4> closer;
        dots.greater(broadcastA, closer);
        bestDotsA.setSelect(closer, dots, bestDotsA);
        bestA.setSelect(closer, vertices, bestA);
        fvA += 4;
    }

    for (; numB > 0; numB -= 4)
    {
        hkMxVectorf<4> vertices;
        vertices.moveLoad(fvB);
        hkMxRealf<4> dots;
        dots.setDot<3>(axisB, vertices);
        hkMxVectorf<4> broadcastB;
        broadcastB.setBroadcast(bestDotsB);
        hkMxMaskf<4> closer;
        dots.greater(broadcastB, closer);
        bestDotsB.setSelect(closer, dots, bestDotsB);
        bestB.setSelect(closer, vertices, bestB);
        fvB += 4;
    }

    // Q14: Keep the pair masks and winners in locals and store both final results together.
    // On a tie the lower lane wins each pair, then the second pair wins.
    hkVector4 bestSelectA;
    {
        hkVector4Comparison cmp1gt0 = bestDotsA.getReal<1>().greater(bestDotsA.getReal<0>());
        hkVector4Comparison cmp3gt2 = bestDotsA.getReal<3>().greater(bestDotsA.getReal<2>());

        hkSimdReal bestDotA01;
        bestDotA01.setSelect(cmp1gt0, bestDotsA.getReal<1>(), bestDotsA.getReal<0>());
        hkVector4 bestVertA01;
        bestVertA01.setSelect(cmp1gt0, bestA.getVector<1>(), bestA.getVector<0>());
        hkSimdReal bestDotA23;
        bestDotA23.setSelect(cmp3gt2, bestDotsA.getReal<3>(), bestDotsA.getReal<2>());
        hkVector4 bestVertA23;
        bestVertA23.setSelect(cmp3gt2, bestA.getVector<3>(), bestA.getVector<2>());

        hkVector4Comparison a01GTa23 = bestDotA01.greater(bestDotA23);
        bestSelectA.setSelect(a01GTa23, bestVertA01, bestVertA23);
    }

    hkVector4 bestSelectB;
    {
        hkVector4Comparison cmp1gt0 = bestDotsB.getReal<1>().greater(bestDotsB.getReal<0>());
        hkVector4Comparison cmp3gt2 = bestDotsB.getReal<3>().greater(bestDotsB.getReal<2>());

        hkSimdReal bestDotB01;
        bestDotB01.setSelect(cmp1gt0, bestDotsB.getReal<1>(), bestDotsB.getReal<0>());
        hkVector4 bestVertB01;
        bestVertB01.setSelect(cmp1gt0, bestB.getVector<1>(), bestB.getVector<0>());
        hkSimdReal bestDotB23;
        bestDotB23.setSelect(cmp3gt2, bestDotsB.getReal<3>(), bestDotsB.getReal<2>());
        hkVector4 bestVertB23;
        bestVertB23.setSelect(cmp3gt2, bestB.getVector<3>(), bestB.getVector<2>());

        hkVector4Comparison b01GTb23 = bestDotB01.greater(bestDotB23);
        bestSelectB.setSelect(b01GTb23, bestVertB01, bestVertB23);
    }

    *bestAOut = bestSelectA;
    *bestBOut = bestSelectB;
}
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
