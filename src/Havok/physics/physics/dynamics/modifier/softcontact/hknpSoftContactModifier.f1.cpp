// Functions of Havok/physics/physics/dynamics/modifier/softcontact/hknpSoftContactModifier in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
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
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkBlockStreamCommandWriter.h"

// @f4 0x14177f4b0  Havok/physics/physics/dynamics/modifier/softcontact/hknpSoftContactModifier.cpp:26
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpSoftContactModifier_manifoldCreatedCallback {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
template<int V0> struct hknpPaddedManifold;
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
struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
struct hknpCollisionCacheType;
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
struct hknpGskCollisionCache;
struct hknpIdxRange;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpManifold;
struct hknpManifoldBase;
struct hknpManifoldCollisionCache;
struct hknpManifoldSolverInfo;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpModifierSharedData;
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
class hknpShape;
class hknpShapeManager;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSoftContactModifier;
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
class hknpModifier
{
public:
    struct ManifoldCreatedCallbackInput;
    struct ManifoldCreatedCallbackInput
    {
        hknpManifoldCollisionCache* m_collisionCache;   // 0x0
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory;   // 0x8
        hknpManifold* m_manifold;   // 0x10
    };
    virtual ~hknpModifier();   // the vptr at 0 (declared only)
};
class hknpSoftContactModifier : public hknpModifier
{
public:
    virtual void manifoldCreatedCallback(hknpSimulationThreadContext const & tl, hknpModifierSharedData const & sharedData, hknpCdBody const & bodyDataA, hknpCdBody const & bodyDataB, hknpModifier::ManifoldCreatedCallbackInput * __restrict info);   // the target
};
namespace hkBlockStreamBase {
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
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
    };
};
namespace hkBlockStreamBase {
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
struct hknpSolverInfo
{
    float m_tau;   // 0x0
    float m_frictionTau;   // 0x4
    hkSimdFloat32 m_damping;   // 0x10
    hkSimdFloat32 m_deltaTime;   // 0x20
    hkSimdFloat32 m_invDeltaTime;   // 0x30
    hkSimdFloat32 m_subStepDeltaTime;   // 0x40
    hkSimdFloat32 m_subStepInvDeltaTime;   // 0x50
    hkSimdFloat32 m_distanceToLinearTim;   // 0x60
    hkSimdFloat32 m_linearTimToDistance;   // 0x70
    hkSimdFloat32 m_collisionTolerance;   // 0x80
    hkSimdFloat32 m_unitScale;   // 0x90
    hkSimdFloat32 m_collisionAccuracy;   // 0xa0
    float m_maxApproachSpeedForHighQualitySolver;   // 0xb0
    int m_numSteps;   // 0xb4
    float m_invNumSteps;   // 0xb8
    int m_numMicroSteps;   // 0xbc
    float m_invNumMicroSteps;   // 0xc0
    float m_nominalGravityLength;   // 0xc4
    float m_expectedDeltaTime;   // 0xc8
    unsigned int m_stepSolveCount;   // 0xcc
    hkVector4f m_globalAccelerationPerSubStep;   // 0xd0
    hkVector4f m_globalAccelerationPerStep;   // 0xe0
    hkVector4f m_integrateVelocityFactor;   // 0xf0
    hkVector4f m_invIntegrateVelocityFactor;   // 0x100
    hkSimdFloat32 m_rhsFactor;   // 0x110
    hkSimdFloat32 m_frictionRhsFactor;   // 0x120
    float m_dampDivTau;   // 0x130
    float m_tauDivDamp;   // 0x134
    float m_dampDivFrictionTau;   // 0x138
    float m_frictionTauDivDamp;   // 0x13c
};
class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;   // 0x0
};
class hknpThreadSafetyCheck
{
public:
    struct State;
    struct State
    {
        unsigned int m_numReaders : 5;   // 0x0
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    hknpThreadSafetyCheck::State m_state;   // 0x0
    hkCriticalSection m_criticalSection;   // 0x8
    hkBool m_enabled;   // 0x30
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
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
class hknpMaterial
{
public:
    enum CombinePolicy {};   // enumerators are not in the PDB facts
    enum MassChangerCategory {};   // enumerators are not in the PDB facts
    enum TriggerType {};   // enumerators are not in the PDB facts
    hkStringPtr m_name;   // 0x0
    unsigned int m_isExclusive;   // 0x8
    hknpCollisionFlags m_flags;   // 0xc
    hkEnum<hknpMaterial::TriggerType,unsigned char> m_triggerType;   // 0x10
    hkUFloat8 m_triggerManifoldTolerance;   // 0x11
    hkHalf m_dynamicFriction;   // 0x12
    hkHalf m_staticFriction;   // 0x14
    hkHalf m_restitution;   // 0x16
    hkEnum<hknpMaterial::CombinePolicy,unsigned char> m_frictionCombinePolicy;   // 0x18
    hkEnum<hknpMaterial::CombinePolicy,unsigned char> m_restitutionCombinePolicy;   // 0x19
    hkHalf m_weldingTolerance;   // 0x1a
    float m_maxContactImpulse;   // 0x1c
    float m_fractionOfClippedImpulseToApply;   // 0x20
    hkEnum<hknpMaterial::MassChangerCategory,unsigned char> m_massChangerCategory;   // 0x24
    hkHalf m_massChangerHeavyObjectFactor;   // 0x26
    hkHalf m_softContactForceFactor;   // 0x28
    hkHalf m_softContactDampFactor;   // 0x2a
    hkUFloat8 m_softContactSeperationVelocity;   // 0x2c
    hknpSurfaceVelocity* m_surfaceVelocity;   // 0x30
    hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;   // 0x38
    unsigned __int64 m_userData;   // 0x40
    hkBool m_isShared;   // 0x48
};
class hknpMotionProperties
{
public:
    enum FlagsEnum {};   // enumerators are not in the PDB facts
    unsigned int m_isExclusive;   // 0x0
    hkFlags<hknpMotionProperties::FlagsEnum,unsigned int> m_flags;   // 0x4
    float m_gravityFactor;   // 0x8
    float m_timeFactor;   // 0xc
    float m_maxLinearSpeed;   // 0x10
    float m_maxAngularSpeed;   // 0x14
    float m_linearDamping;   // 0x18
    float m_angularDamping;   // 0x1c
    float m_solverStabilizationSpeedThreshold;   // 0x20
    float m_solverStabilizationSpeedReduction;   // 0x24
    float m_maxDistSqrd;   // 0x28
    float m_maxRotSqrd;   // 0x2c
    float m_invBlockSize;   // 0x30
    short m_pathingUpperThreshold;   // 0x34
    short m_pathingLowerThreshold;   // 0x36
    unsigned char m_numDeactivationFrequencyPasses;   // 0x38
    unsigned char m_deactivationVelocityScaleSquare;   // 0x39
    unsigned char m_minimumPathingVelocityScaleSquare;   // 0x3a
    unsigned char m_spikingVelocityScaleThresholdSquared;   // 0x3b
    unsigned char m_minimumSpikingVelocityScaleSquared;   // 0x3c
};
class hknpModifierManager
{
public:
    struct ModifierEntries;
    struct ModifierEntry;
    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags;   // 0x0
        hknpModifier* m_modifier;   // 0x8
    };
    struct ModifierEntries
    {
        int m_allEnablingFlags;   // 0x0
        int m_numModifiers;   // 0x4
        hknpModifierManager::ModifierEntry m_entries[8];   // 0x8
    };
    hknpModifierManager::ModifierEntries m_modifiersPerFunction[10];   // 0x0
    hknpWeldingModifier* m_neighborWeldingModifier;   // 0x550
    hknpWeldingModifier* m_motionWeldingModifier;   // 0x558
    hknpWeldingModifier* m_triangleWeldingModifier;   // 0x560
    hknpConstraintSolver* m_constraintSolvers[8];   // 0x568
    hknpCollisionDetector* m_collisionDetectors[8];   // 0x5a8
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;   // 0x5e8
    hknpCollisionFlags m_globalBodyFlags;   // 0x5f0
    unsigned char m_globalBodyFlagCounts[32];   // 0x5f4
};
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};   // enumerators are not in the PDB facts
    hkEnum<hknpShapeTagCodec::Type,unsigned char> m_type;   // 0x10
};
struct hknpCollisionDispatchType
{
    enum Enum {};   // enumerators are not in the PDB facts
};
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum {};   // enumerators are not in the PDB facts
    hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;   // 0x10
    unsigned char m_numShapeKeyBits;   // 0x12
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;   // 0x13
    float m_convexRadius;   // 0x14
    unsigned __int64 m_userData;   // 0x18
    hkRefCountedProperties* m_properties;   // 0x20
    unsigned char pad_0028[0x8];
};
class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;   // 0x30
    unsigned char pad_0034[0xc];
};
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face;
    struct Face
    {
        unsigned short m_firstIndex;   // 0x0
        unsigned char m_numIndices;   // 0x2
        unsigned char m_minHalfAngle;   // 0x3
    };
    hkRelArray<hkVector4f> m_planes;   // 0x40
    hkRelArray<hknpConvexPolytopeShape::Face> m_faces;   // 0x44
    hkRelArray<unsigned char> m_indices;   // 0x48
};
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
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
class hknpModifierSharedData
{
public:
    hkPadSpu<hkBlockStream<char> *> m_lastFrameContactData;   // 0x0
    hkPadSpu<hknpSpaceSplitter *> m_spaceSplitter;   // 0x8
    hkPadSpu<unsigned int> m_spaceSplitterSize;   // 0x10
    hkPadSpu<hknpSolverInfo const *> m_solverInfo;   // 0x18
    hkSimdFloat32 m_collisionTolerance;   // 0x20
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
struct hknpCdBodyBase
{
    const hknpBody* m_body;   // 0x0
    const hknpBodyQuality* m_quality;   // 0x8
    const hknpMotion* m_motion;   // 0x10
    const hknpShape* m_rootShape;   // 0x18
    const hknpMaterial* m_material;   // 0x20
    unsigned int m_shapeKey;   // 0x28
};
struct hknpCdBody : public hknpCdBodyBase
{
    const hknpShape* m_leafShape;   // 0x30
    const hkTransformf* m_transform;   // 0x38
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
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
    hkVector4f m_centerOfMassAndMassFactor;   // 0x0
    hkQuaternionf m_orientation;   // 0x10
    hkHalf m_inverseInertia[4];   // 0x20
    hknpBodyId m_firstAttachedBodyId;   // 0x28
    hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant> m_solverId;   // 0x2c
    hkHalf m_linearVelocityCage[3];   // 0x30
    hkHalf m_integrationFactor;   // 0x36
    hknpMotionPropertiesId m_motionPropertiesId;   // 0x38
    hkHalf m_maxLinearAccelerationDistancePerStep;   // 0x3a
    hkHalf m_maxRotationToPreventTunneling;   // 0x3c
    unsigned char m_cellIndex;   // 0x3e
    unsigned char m_spaceSplitterWeight;   // 0x3f
    hkVector4f m_linearVelocity;   // 0x40
    hkVector4f m_angularVelocity;   // 0x50
    hkVector4f m_previousStepLinearVelocity;   // 0x60
    hkVector4f m_previousStepAngularVelocity;   // 0x70
};
namespace hkcdGsk {
    struct Cache
    {
        unsigned char m_vertexIds[4];   // 0x0
        unsigned char m_dimAb;   // 0x4
    };
}
struct hknpCollisionCacheType
{
    enum Enum {};   // enumerators are not in the PDB facts
};
struct hknpCollisionCache
{
    hknpBodyId m_bodyA;   // 0x0
    hknpBodyId m_bodyB;   // 0x4
    hkEnum<hknpCollisionCacheType::Enum,unsigned char> m_type;   // 0x8
    unsigned char m_sizeDiv16;   // 0x9
    __declspec(align(2)) unsigned char m_scratch[0x2];   // 0xa: unnamed type in the PDB (no record); its bytes up to the next field
    unsigned short m_linearTim;   // 0xc
    hkFlags<hknpBodyQuality::FlagsEnum,unsigned short> m_qualityFlagsOrTriggerFlags;   // 0xe
};
struct hknpGskCollisionCache : public hknpCollisionCache
{
    hkcdGsk::Cache m_gskCache;   // 0x10
    unsigned char m_propertyKeysUsed;   // 0x15
    hknpMaterialId m_shapeBmaterialId;   // 0x16
    unsigned int m_propertyOffsets;   // 0x18
    hkPackedUnitVector8 m_separatingNormal;   // 0x1c
};
struct hknpManifoldSolverInfo
{
    enum FlagsEnum {};   // enumerators are not in the PDB facts
    hkHalf m_frictionRhsMultiplier;   // 0x0
    unsigned char m_manifoldIndex;   // 0x2
    hkFlags<hknpManifoldSolverInfo::FlagsEnum,unsigned char> m_flags;   // 0x3
};
struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
    enum PropertyKey {};   // enumerators are not in the PDB facts
    void * allocateProperty(hknpManifoldCollisionCache::PropertyKey key, unsigned int sizeRequested, unsigned int alignment);   // callee 0x1418eb650
    hknpManifoldSolverInfo m_manifoldSolverInfo;   // 0x20
    hknpCollisionFlags m_collisionFlags;   // 0x24
    hkBlockStreamBase::Block* m_contactJacobianBlock;   // 0x28
    unsigned short m_contactJacobianOffset;   // 0x30
    hkHalf m_friction;   // 0x32
    hkHalf m_staticFrictionExtra;   // 0x34
    hkHalf m_restitution;   // 0x36
    hkHalf m_maxImpulse;   // 0x38
    unsigned char m_fractionOfClippedImpulseToApply;   // 0x3a
    unsigned char m_numContactPoints;   // 0x3b
    __declspec(align(4)) unsigned char m_scratch2[0x4];   // 0x3c: unnamed type in the PDB (no record); its bytes up to the next field
    hkVector4f m_integratedFrictionRhs;   // 0x40
};
struct hknpManifoldBase : public hkcdManifold4
{
    enum ManifoldType {};   // enumerators are not in the PDB facts
};
template<int V0> struct hknpPaddedManifold : public hknpManifoldBase
{
    hkVector4f m_gskPosition;   // 0x80
    hkEnum<hknpManifoldBase::ManifoldType,unsigned char> m_manifoldType;   // 0x90
    unsigned char m_useIncreasedIterations;   // 0x91
    unsigned char m_isNewSurface;   // 0x92
    unsigned char m_isNewManifold;   // 0x93
    int m_numVerticesOfQuad;   // 0x94
    const hknpMaterial* m_materialB;   // 0x98
    unsigned int m_shapeKeyA;   // 0xa0
    unsigned int m_shapeKeyB;   // 0xa4
    hknpManifoldCollisionCache* m_collisionCache;   // 0xa8
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;   // 0xb0
    hkVector4f m_comAOffset;   // 0xc0
    hkVector4f m_comBOffset;   // 0xd0
    hkVector4f m_invInertiaAndMassFactorA;   // 0xe0
    hkVector4f m_invInertiaAndMassFactorB;   // 0xf0
};
struct hknpManifold : public hknpPaddedManifold<0>
{
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};

extern const hkSimdFloat32 g_vectorfConstants_3_m128_f32_0;

// src: rebuilt from the listing and PDB layouts (no SDK body for hknp in the 2014 tree)
void hknpSoftContactModifier::manifoldCreatedCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBody& bodyDataA, const hknpCdBody& bodyDataB, hknpModifier::ManifoldCreatedCallbackInput* __restrict info)
{
    const hknpMaterial* matA = bodyDataA.m_material;
    const hknpMaterial* mat = bodyDataB.m_material;
    if ((unsigned)(*(const short*)&matA->m_softContactForceFactor - 1) < (unsigned)(*(const short*)&mat->m_softContactForceFactor - 1))
    {
        mat = matA;
    }
    hkSimdFloat32 force; force.setFromFloat((float)mat->m_softContactForceFactor);
    hkSimdFloat32 damp; damp.setFromFloat((float)mat->m_softContactDampFactor);

    hknpManifoldCollisionCache* cache = info->m_collisionCache;
    float* out = (float*)cache->allocateProperty((hknpManifoldCollisionCache::PropertyKey)2, 16, 16);
    hkSimdFloat32 f; f.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(force, damp);
    hkSimdFloat32 s; s.setFromFloat((float)mat->m_softContactSeperationVelocity);
    s.store<1>(&out[0]);
    f.setMin(f, g_vectorfConstants_3_m128_f32_0);
    f.store<1>(&out[1]);
    damp.store<1>(&out[2]);
}
}   // namespace ns_hknpSoftContactModifier_manifoldCreatedCallback
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
