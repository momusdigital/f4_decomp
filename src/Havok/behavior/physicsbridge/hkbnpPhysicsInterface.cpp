// Functions of Havok/behavior/physicsbridge/hkbnpPhysicsInterface in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include "hkcdRay.h"
#include "havok_base.h"
#include <intrin.h>
#include <type_traits>
#include <new>
#include <cstdint>
#include <stdint.h>
#include "shared/AllocatorVtable.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkObj.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkaRaycastInterface.h"
#include "shared/hkbSpatialQueryInterface.h"
#include "shared/hkbnpRefCountedId.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpDeactivationState.h"
#include "shared/hknpSimulation.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/hkpSolverResults.h"
#include "hknpCollisionTypes.h"
#include "shared/hkSignal2.h"
#include "shared/hkFixedArray.h"
#include "hkAabb16.h"
#include "shared/hkDiagonalizedMassProperties.h"
#include "shared/hkSignal.h"
#include "shared/hkSlot.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeKeyPath.h"
#include "shared/hknpShapeQueryInfo.h"
#include "shared/hknpStepInput.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "types/hkSimplePropertyValue.h"
#include "types/hkLocalFrame.h"
#include "types/hkClass.h"
#include "types/hkRootLevelContainer.h"
#include "types/hkbCharacterSetup.h"
#include "types/hkbRagdollInterface.h"
#include "types/hkbPhysicsInterface.h"
#include "types/hkBlockStreamAllocator.h"

// @f4 0x1418d41e0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hkbnpPhysicsInterface(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x1418d4200  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:168
namespace ns_hkbnpPhysicsInterface_ctor_hknpWorld {
class hkBlockStreamAllocator;
class hkTaskQueue;
class hkThreadPool;
class hknpWorld;
struct hkbnpPhysicsInterface;

struct hkbnpPhysicsInterface
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    unsigned int m38; // +0x38
    uint8_t pad3c[0x4];
    unsigned short m40; // +0x40
    uint8_t pad42[0xe];
    void* m50; // +0x50
    int m58; // +0x58
    unsigned int m5c; // +0x5c
    void* m60; // +0x60
    int m68; // +0x68
    unsigned int m6c; // +0x6c
    void* m70; // +0x70
    int m78; // +0x78
    unsigned int m7c; // +0x7c
    void* m80; // +0x80
    int m88; // +0x88
    unsigned int m8c; // +0x8c
    void* m90; // +0x90
    int m98; // +0x98
    unsigned int m9c; // +0x9c
};

extern unsigned char hkbnpPhysicsInterface_vftable_hkReferencedObject[];
extern unsigned char hkbnpPhysicsInterface_vftable_hkbSpatialQueryInterface[];
void hkbnpPhysicsInterface_init(void*, void*, void*, void*, void*);

void* hkbnpPhysicsInterface_ctor_hknpWorld(hkbnpPhysicsInterface* apArg1, hknpWorld* world, hkTaskQueue* taskQueue, hkThreadPool* threadPool, hkBlockStreamAllocator* stepLocalStreamAllocator)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbnpPhysicsInterface_vftable_hkReferencedObject;
    apArg1->m10 = hkbnpPhysicsInterface_vftable_hkbSpatialQueryInterface;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    (&apArg1->m40)[0] = 0x8000;
    (&apArg1->m38)[0] = 0xfffffff1;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    (&apArg1->m5c)[0] = 0x80000000;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    (&apArg1->m6c)[0] = 0x80000000;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    (&apArg1->m7c)[0] = 0x80000000;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    (&apArg1->m8c)[0] = 0x80000000;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    apArg1->m9c = 0x80000000;
    hkbnpPhysicsInterface_init(apArg1, world, taskQueue, threadPool, stepLocalStreamAllocator);
    return apArg1;
}
}   // namespace ns_hkbnpPhysicsInterface_ctor_hknpWorld

// @f4 0x1418d48a0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:293
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkbnpPhysicsInterface_createHandle_hknpBodyId {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyId
{
    int32_t m_serialAndIndex;

    hkBool isValid() const { return m_serialAndIndex != 0x7fffffff; }
};

struct hknpBody
{
    uint8_t pad00[0x40];
    uint8_t m_flags;
    uint8_t pad41[0x4f];
};


struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck* m_check;
    hknpReadAccessGuard(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    ~hknpReadAccessGuard() { m_check->releaseReadAccess(); }
};

class hknpWorld : public hkReferencedObject
{
public:
    hkBool32 isBodyValid(hknpBodyId bodyId)
    {
        hknpReadAccessGuard guard(m_threadSafetyCheck);
        return (bodyId.isValid() &&
            static_cast<uint32_t>(bodyId.m_serialAndIndex) < static_cast<uint32_t>(m_bodies.getCapacity()) &&
            (m_bodies[bodyId.m_serialAndIndex].m_flags & 3) != 0);
    }

    uint8_t pad10[0x10];
    hkArray<hknpBody> m_bodies;
    uint8_t pad30[0x660];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

template <typename T>
struct hkbnpRefCountedId : public hkReferencedObject
{
    hkbnpRefCountedId(T id) : m_id(id) {}
    virtual ~hkbnpRefCountedId();

    T m_id;
};

class hkbPhysicsInterface : public hkReferencedObject
{
public:
    uint8_t pad10[0x08];
};

class hkbnpPhysicsInterface : public hkbPhysicsInterface
{
public:
    hkbnpRefCountedId<hknpBodyId>* createHandle(hknpBodyId bodyId) const;

    hkRefPtr<hknpWorld> m_world;
    uint8_t pad20[0x30];
    mutable hkArray<hkbnpRefCountedId<hknpBodyId>*> m_newRbHandles;
};

// src: PC_PDB_2019 0x1418d48a0
hkbnpRefCountedId<hknpBodyId>* hkbnpPhysicsInterface::createHandle(hknpBodyId bodyId) const
{
    hkReferencedObject::lockAll();
    hknpWorld* world = m_world.val();
    if (world && bodyId.isValid() && world->isBodyValid(bodyId))
    {
        hkbnpRefCountedId<hknpBodyId>* handle = new hkbnpRefCountedId<hknpBodyId>(bodyId);
        m_newRbHandles.pushBack(handle);
        hkReferencedObject::unlockAll();
        return handle;
    }
    hkReferencedObject::unlockAll();
    return 0;
}
}   // namespace ns_hkbnpPhysicsInterface_createHandle_hknpBodyId
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418d49d0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:316
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkbnpPhysicsInterface_createHandle_hkHandle {
// src: rebuilt from the listing and PDB layouts (hkbnpPhysicsInterface.cpp is not in the SDK)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
template<class T0> class hkBlockStream;
template<class T0> class hknpGrid;
template<class T0> struct hkSignal1;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkMinHeapDefaultOperations;
template<class T0, class T1> class hkMinHeap;
template<class T0> struct hkbnpRefCountedId;
template<class T0> struct hkFreeListArrayElement;
template<int V0> struct hknpMxContactJacobianBase;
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
struct hkGeometry;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkMultiThreadCheck;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
class hkSemaphore;
struct hkSignal0;
class hkTask;
struct hkTaskGraph;
class hkTaskQueue;
class hkTaskScheduler;
class hkThreadLocalBlockStreamAllocator;
class hkThreadPool;
class hkUnionFind;
class hkbPhysicsInterface;
class hkbnpPhysicsInterface;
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
struct hknpPointQuery;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpRayCastQuery;
class hknpShape;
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
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
class hkMultiThreadCheck
{
public:
unsigned int m_threadId;
int m_stackTraceId;
unsigned short m_markCount;
unsigned short m_markBitStack;
};
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface
{
public:
};
class hkbnpPhysicsInterface : public hkbPhysicsInterface
{
public:
hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > * createHandle(hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> constraintId) const;
hkRefPtr<hknpWorld> m_world;
hkRefPtr<hkTaskQueue> m_taskQueue;
hkRefPtr<hkThreadPool> m_threadPool;
hkRefPtr<hkBlockStreamAllocator> m_stepLocalAllocator;
hkMultiThreadCheck m_multiThreadCheck;
hkCriticalSection* m_criticalSection;
hkArray<hkbnpRefCountedId<hknpBodyId> *,hkContainerHeapAllocator> m_newRbHandles;
hkArray<hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > *,hkContainerHeapAllocator> m_newConstraintHandles;
hkArray<hkbnpRefCountedId<hknpBodyId> *,hkContainerHeapAllocator> m_referencedRbHandles;
hkArray<hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > *,hkContainerHeapAllocator> m_referencedConstraintHandles;
hkArray<hkRefPtr<hkReferencedObject const >,hkContainerHeapAllocator> m_referencedBodiesLocalFrames;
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
struct hknpBodyIdBaseDiscriminant
{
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
class hkBlockStreamAllocator : public hkReferencedObject
{
public:
};
class hknpSpaceSplitter : public hkBaseObject
{
public:
struct Link;
struct Link
{
unsigned char m_cellA;
unsigned char m_cellB;
};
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
struct SimpleMaterial;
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
class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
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
template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
public:
class Writer;
class Writer : public hkBlockStreamBase::Writer
{
public:
};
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
template<class T0> struct hkMinHeapDefaultOperations
{
};
template<class T0, class T1> class hkMinHeap
{
public:
hkArray<T0,hkContainerHeapAllocator> m_contents;
};
class hkSemaphore
{
public:
void* m_semaphore;
};
struct hkTaskGraph
{
struct Dependency;
struct TaskIdDiscriminant;
struct TaskInfo;
struct TaskIdDiscriminant
{
};
hkArray<hkTaskGraph::TaskInfo,hkContainerHeapAllocator> m_tasks;
hkArray<hkTaskGraph::Dependency,hkContainerHeapAllocator> m_dependencies;
};
class hkTaskScheduler
{
public:
struct TaskInfo;
struct TaskInfo
{
hkTask* m_task;
int m_firstChildIndex;
unsigned short m_numUnfinishedParents;
unsigned short m_numChildren;
unsigned char m_reaminingMultiplicity;
};
hkArray<hkTaskScheduler::TaskInfo,hkContainerHeapAllocator> m_taskInfos;
hkArray<hkHandle<unsigned short,65535,hkTaskGraph::TaskIdDiscriminant>,hkContainerHeapAllocator> m_children;
hkArray<hkHandle<unsigned short,65535,hkTaskGraph::TaskIdDiscriminant>,hkContainerHeapAllocator> m_availableTasks;
int m_nextTask;
int m_numAvailableTasks;
unsigned int m_numUnfinishedTasks;
};
class hkTaskQueue : public hkReferencedObject
{
public:
class EmptyTask;
struct GraphIdDiscriminant;
struct GraphInfo;
struct PrioritizedTask;
enum WaitingMode {};
struct GraphInfo
{
struct FreeListArrayOperations;
struct FreeListArrayOperations
{
};
hkTaskScheduler m_scheduler;
int m_numRemainingTasks;
unsigned char m_priority;
hkTaskQueue::WaitingMode m_ownerWaitingMode;
hkBool m_isEmpty;
hkDebugOnlyMember<int> m_ownerThreadId;
};
struct GraphIdDiscriminant
{
};
struct PrioritizedTask
{
unsigned int m_priorityAndTaskId;
hkHandle<unsigned char,255,hkTaskQueue::GraphIdDiscriminant> m_graphId;
unsigned char m_reaminingMultiplicity;
};
class EmptyTask : public hkTask
{
public:
};
hkFreeListArray<hkTaskQueue::GraphInfo,hkHandle<unsigned char,255,hkTaskQueue::GraphIdDiscriminant>,8,hkTaskQueue::GraphInfo::FreeListArrayOperations> m_graphInfos;
hkSemaphore m_graphSignals[8];
hkMinHeap<hkTaskQueue::PrioritizedTask,hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask> > m_queue;
hkMinHeap<hkTaskQueue::PrioritizedTask,hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask> > m_queueSpu;
hkCriticalSection m_queueLock;
hkTaskQueue::EmptyTask m_emptyTask;
int m_numThreadsWaiting;
int m_numRemainingTasks;
hkSemaphore m_taskAvailableSignal;
hkSemaphore m_taskAvailableSignalSpu;
hkBool m_isWaitingSpu;
hkBool m_isQueueOpen;
hkBool m_signalWhenNoTasksRemaining;
};
class hkThreadPool : public hkReferencedObject
{
public:
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpBodyQualityIdBaseDiscriminant
{
};
struct hknpSolverIdDiscriminant
{
};
struct hknpMotionPropertiesIdBaseDiscriminant
{
};
struct hknpImmediateConstraintIdDiscriminant
{
};
struct hkpConstraintAtom
{
enum AtomType {};
hkEnum<hkpConstraintAtom::AtomType,unsigned short> m_type;
};
class hknpCollisionDetector
{
public:
virtual ~hknpCollisionDetector();
unsigned int m_useChildCaches;
};
struct hknpBodyIdPair
{
hknpBodyId m_bodyA;
hknpBodyId m_bodyB;
};
struct hknpCollisionQuery
{
hkPadSpu<hknpCollisionFilter *> m_filter;
hknpQueryFilterData m_filterData;
unsigned char m_levelOfDetail;
};
struct hknpClosestPointsQuery : public hknpCollisionQuery
{
hkPadSpu<hknpShape const *> m_shape;
hkPadSpu<float> m_maxDistance;
hkPadSpu<hknpBody const *> m_body;
};
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
int m_hints;
hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpShapeCastQuery : public hknpCollisionQuery
{
hkPadSpu<hknpShape const *> m_shape;
hkcdRay m_ray;
hkPadSpu<float> m_accuracy;
hkPadSpu<float> m_startTolerance;
hkPadSpu<float> m_hitTolerance;
hkPadSpu<hknpBody const *> m_body;
};
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
public:
};
class hknpDeactivatedIsland
{
public:
struct ActivationInfo;
hknpCollisionCacheRange m_inactiveCaches;
hknpCollisionCacheRange m_inactiveChildCaches;
hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodyIds;
hkArray<hknpDeactivatedIsland::ActivationInfo,hkContainerHeapAllocator> m_activationListeners;
hkArray<hknpBodyIdPair,hkContainerHeapAllocator> m_bodyPairsWithoutCache;
hkHandle<unsigned short,65535,hknpIslandIdDiscriminant> m_islandId;
hkHandle<unsigned short,65535,hknpIslandIdDiscriminant> m_nextConnectedIslandId;
hkHandle<unsigned short,65535,hknpIslandIdDiscriminant> m_headConnectedIslandId;
unsigned short m_garbageIndex;
hkBool m_useExclusiveCacheRanges;
hkBool m_isMarkedForActivation;
};
struct hknpIslandIdDiscriminant
{
};
class hkLocalFrame : public hkReferencedObject
{
public:
};
class hkRefCountedProperties
{
public:
struct Entry;
hkArray<hkRefCountedProperties::Entry,hkContainerHeapAllocator> m_entries;
};
class hknpSurfaceVelocity : public hkReferencedObject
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
class hknpAction : public hkReferencedObject
{
public:
unsigned __int64 m_userData;
};
template<class T0> struct hkbnpRefCountedId : public hkReferencedObject
{
T0 m_id;
hkbnpRefCountedId(T0 id) : m_id(id) {}
};
struct hknpCollisionQueryType
{
enum Enum {};
};
template<> class hkBlockStream<hknpShape::SdfContactPoint> : public hkBlockStreamBase::Stream
{
public:
class Writer;
};
hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > * hkbnpPhysicsInterface::createHandle(hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> constraintId) const
{
    hkReferencedObject::lockAll();
    hknpWorld* world = m_world;
    if (world && constraintId.value() != 0x7fffffff && constraintId.value() < world->m_constraintManager.m_capacity
        && world->m_constraintManager.m_constraintBuffer[constraintId.value()].m_bodyIdA.value() != 0x7fffffff)
    {
        hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >* h = new hkbnpRefCountedId<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >(constraintId);
        const_cast<hkbnpPhysicsInterface*>(this)->m_newConstraintHandles.pushBack(h);
        hkReferencedObject::unlockAll();
        return h;
    }
    hkReferencedObject::unlockAll();
    return 0;
}

}   // namespace ns_hkbnpPhysicsInterface_createHandle_hkHandle
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418d4ac0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:339
namespace ns_hkbnpPhysicsInterface_onBodyDestroyedSignal {
class hknpWorld;
struct BodyUser
{
    uint64_t unk00, unk08;
    hknpBodyId m_id;             // 0x10
};
class hkbnpPhysicsInterface
{
public:
    void onBodyDestroyedSignal(hknpWorld* world, hknpBodyId removedId);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68;
    BodyUser** m_users;           // 0x70
    int m_numUsers;
};

// Subscribed to the signal that a body is destroyed: entries that still use the body forget it.
void hkbnpPhysicsInterface::onBodyDestroyedSignal(hknpWorld*, hknpBodyId bodyId)
{
    for (int i = 0; i < m_numUsers; ++i)
    {
        BodyUser* user = m_users[i];
        if (user->m_id == bodyId)
            user->m_id.m_value = 0x7fffffff;
    }
}
}   // namespace ns_hkbnpPhysicsInterface_onBodyDestroyedSignal

// @f4 0x1418d4b00  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:344
namespace ns_hkbnpPhysicsInterface_onConstraintDestroyedSignal {
class hknpWorld;
struct hknpConstraintId
{
    bool operator==(const hknpConstraintId& other) const { return m_value == other.m_value; }

    unsigned int m_value;       // 0x7fffffff: no constraint
};
struct ConstraintUser
{
    uint64_t unk00, unk08;
    hknpConstraintId m_id;             // 0x10
};
class hkbnpPhysicsInterface
{
public:
    void onConstraintDestroyedSignal(hknpWorld* world, hknpConstraintId removedId);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78;
    ConstraintUser** m_users;           // 0x80
    int m_numUsers;
};

// Subscribed to the signal that a constraint is destroyed: entries that still use the constraint forget it.
void hkbnpPhysicsInterface::onConstraintDestroyedSignal(hknpWorld*, hknpConstraintId constraintId)
{
    for (int i = 0; i < m_numUsers; ++i)
    {
        ConstraintUser* user = m_users[i];
        if (user->m_id == constraintId)
            user->m_id.m_value = 0x7fffffff;
    }
}
}   // namespace ns_hkbnpPhysicsInterface_onConstraintDestroyedSignal

// @f4 0x1418d4d80  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:376
namespace ns_hkbnpPhysicsInterface_createRagdollInterface {
typedef uint64_t vfunc_t(...);

class hkbnpPhysicsInterface;
class hknpPhysicsSystemData;
namespace hknpRagdollUtils { void optimizeInertias(hknpPhysicsSystemData *, float); }
class hkbnpPhysicsInterface {
public:
    virtual hkbRagdollInterface * createRagdollInterface(hkbCharacterSetup const * __formal, hkRootLevelContainer const & rootContainer) const;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hknpRagdollDataClass;

uint8_t hkError_messageWarning(uint64_t, uint8_t *, char *, uint64_t);
uint8_t hkErrStream_ctor(uint8_t *, uint8_t *, int);
void hkErrStream_dtor(uint8_t *);
uint64_t hkbnpRagdollInterface_ctor_hkbnpPhysicsInterface(uint8_t *, uint8_t *, uint8_t *);

uint8_t * hkOstream_operator_shl_char_2(uint8_t *, char *);

extern "C" __declspec(dllimport) uint8_t * __stdcall TlsGetValue(uint32_t);

// src: PC_PDB_2019 0x1418d4d80
hkbRagdollInterface * hkbnpPhysicsInterface::createRagdollInterface(hkbCharacterSetup const * __formal, hkRootLevelContainer const & rootContainer) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)__formal;
    uint8_t * a2 = (uint8_t *)&rootContainer;
    char *v1;
    uint8_t *v2;
    uint8_t * v3;
    uint8_t *this_00;
    uint8_t *hkbnpPhysicsInterface2;

    v1 = ((char *)(((hkClass *)((uint8_t *)&hknpRagdollDataClass))->getName()));
    v2 = ((uint8_t *)(((hkRootLevelContainer *)(a2))->findObjectByType((char const *)(v1), (void const *)((uint8_t *)0x0))));
    if (v2 != (uint8_t *)0x0) {
        hknpRagdollUtils::optimizeInertias((hknpPhysicsSystemData *)(v2), 1.5f);
        v3 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        this_00 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)((int64_t)v3 + 0x58) + 8)))(*(int64_t **)((int64_t)v3 + 0x58),0x60);
        if (this_00 != (uint8_t *)0x0) {
            hkbnpPhysicsInterface2 = (uint8_t *)hkbnpRagdollInterface_ctor_hkbnpPhysicsInterface(this_00,self,v2);
            return (hkbRagdollInterface *)(hkbnpPhysicsInterface2);
        }
    }
    else {
        uint8_t ostr[32];
        uint8_t assertBuf [512];
        hkErrStream_ctor(ostr,assertBuf,0x200);
        hkOstream_operator_shl_char_2(ostr,"Could not find ragdoll data in root level container.");
        hkError_messageWarning(0xabbae4d0,assertBuf,"hkbnpPhysicsInterface.cpp",0x1a9);
        hkErrStream_dtor(ostr);
    }
    return (hkbRagdollInterface *)((uint8_t *)0x0);
}
}   // namespace ns_hkbnpPhysicsInterface_createRagdollInterface

// @f4 0x1418d54a0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:565
namespace ns_hkbnpPhysicsInterface_createRagdollController {
class hkbnpPhysicsInterface;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator
{
    virtual void unk00() = 0;
    virtual void* blockAlloc(uint32_t size) = 0;
};

struct ThreadData
{
    uint8_t unk00[0x58];
    hkMemoryAllocator* unk58;
};

struct hkbRagdollControllerInstanceSetup
{
    uint64_t m_context;
    hkbRagdollInterface* m_ragdollInterface;
};

void* hkbnpRagdollPoweredConstraintController_ctor(void* target, void* item);
void* hkbnpRagdollRigidBodyController_ctor(void* target, void* item);

static inline void* Acquire()
{
    return static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->unk58->blockAlloc(0x18);
}

void* hkbnpPhysicsInterface_createRagdollController(const hkbnpPhysicsInterface* owner, const int8_t* setup, const hkbRagdollControllerInstanceSetup& instanceSetup)
{
    int value = *setup;
    void* item = instanceSetup.m_ragdollInterface;
    switch (value)
    {
    case 2:
    {
        void* target = Acquire();
        if (target)
            return hkbnpRagdollRigidBodyController_ctor(target, item);
        break;
    }
    case 1:
    {
        void* target = Acquire();
        if (target)
            return hkbnpRagdollPoweredConstraintController_ctor(target, item);
        break;
    }
    }
    return 0;
}
}   // namespace ns_hkbnpPhysicsInterface_createRagdollController

// @f4 0x1418d5530  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:584
namespace ns_hkbnpPhysicsInterface_castRay {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkbnpPhysicsInterface;

struct hkbnpPhysicsInterface
{
    virtual void vf0();
    virtual void vf1(void*, void*, void*, int, void*, void*);
};


// src: PC_PDB_2019 names this hkbnpPhysicsInterface::castRay (the overload without a filter); that member name is
// already bound to another overload's address in the shared map, so the placeholder stays
void* hkbnpPhysicsInterface_castRay(hkbnpPhysicsInterface* apArg1, void* apArg2, void* fromWS, void* toWS, void* hitFractionOut, void* normalWSOut)
{
    apArg1->vf1(apArg2, fromWS, toWS, 0, hitFractionOut, normalWSOut);
    return apArg2;
}
}   // namespace ns_hkbnpPhysicsInterface_castRay

// @f4 0x1418d5570  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:590
namespace ns_hkbnpPhysicsInterface_castRay_uint {
extern const float real_7f7fffee;
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
struct hkMonitorStream {
  struct TimerCommand {
    const char *name;
    unsigned ticks;
  };
  char *m_start;
  TimerCommand *m_end;
  char *m_capacity;
  TimerCommand *m_capacityMinus16;
  void timer(const char *name) {
    TimerCommand *entry = m_end;
    if (entry < m_capacityMinus16) {
      entry->name = name;
      entry->ticks = static_cast<unsigned>(__rdtsc());
      m_end = entry + 1;
    }
  }
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
};

static inline void setEndPoints(hkcdRay &ray, const hkVector4f &start,
                                const hkVector4f &end) {
  const __m128 zero = _mm_setzero_ps();
  hkVector4f delta;
  delta.setSub(end, start);
  hkVector4f &dir = delta;
  dir.setXYZ_W(delta, hkVector4f::getConstant<HK_QUADREAL_1>());
  dir.m_quad = _mm_andnot_ps(_mm_cmpeq_ps(dir.m_quad, zero), dir.m_quad);
  ray.m_direction = dir;
  hkVector4f invDirection;
  const __m128 parallel = _mm_cmpeq_ps(dir.m_quad, zero);
  hkVector4f reciprocal;
  reciprocal.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(dir);
  hkVector4f limit;
  limit.setAll(3.40282e+38f);
  limit.setFlipSign(limit, dir);
  invDirection.setSelect(hkVector4fComparison::convert(parallel), limit,
                         reciprocal);
  invDirection.setInt24W(
      int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
  ray.m_invDirection = invDirection;
  ray.m_origin = start;
}
class hknpCollisionFilter;
struct hknpQueryFilterData {
  hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(
            hkHandle<unsigned short, 0xffff, struct MaterialTag>::invalid()),
        m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  unsigned m_flags;
  hknpRayCastQuery(const hkVector4f &from, const hkVector4f &to) : m_flags(0) {
    setEndPoints(m_ray, from, to);
  }
};
struct hknpCollisionResult {
  struct BodyInfo {
    unsigned m_bodyId;
    unsigned short m_shapeMaterialId;
    unsigned m_shapeKey;
    unsigned m_shapeCollisionFilterInfo;
    hkUint64 m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  unsigned m_hitResult;
};
class hknpCollisionQueryCollector {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector {
public:
  virtual void addHit(const hknpCollisionResult &);
  hknpClosestHitCollector() {
    m_hints = 0;
    m_hit.m_queryType = 0;
    m_hit.m_hitResult = 0;
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    m_hit.m_position.setZero();
    m_hit.m_normal.setZero();
    m_hit.m_fraction = real_7f7fffee;
    m_hit.m_queryBodyInfo.m_bodyId = 0x7fffffff;
    m_hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
    m_hit.m_queryBodyInfo.m_shapeMaterialId = 0xffff;
    m_hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hit.m_queryBodyInfo.m_shapeUserData = 0;
    m_hit.m_hitBodyInfo.m_bodyId = 0x7fffffff;
    m_hit.m_hitBodyInfo.m_shapeKey = 0xffffffff;
    m_hit.m_hitBodyInfo.m_shapeMaterialId = 0xffff;
    m_hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hit.m_hitBodyInfo.m_shapeUserData = 0;
    m_hasHit = false;
  }
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
};
class hknpThreadSafetyCheck {
public:
  struct ReadGuard {
    hknpThreadSafetyCheck &check;
    ReadGuard(hknpThreadSafetyCheck &c) : check(c) {
      check.acquireReadAccess();
    }
    ~ReadGuard() { check.releaseReadAccess(); }
  };
  void acquireReadAccess();
  void releaseReadAccess();
};
struct hknpModifierManager {
  char m_modifiers[1512];
  hknpCollisionFilter *m_collisionFilter;
};
class hknpWorld {
public:
  char m_managers[336];
  hknpModifierManager *m_modifierManager;
  char m_simulation[1336];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  void castRay(const hknpRayCastQuery &, hknpCollisionQueryCollector *) const;
  hknpCollisionFilter *getCollisionFilter() const {
    hknpThreadSafetyCheck::ReadGuard guard(m_threadSafetyCheck);
    hknpCollisionFilter *filter = m_modifierManager->m_collisionFilter;
    return filter;
  }
};
class hkbnpPhysicsInterface {
public:
  virtual hkBool castRay(const hkVector4f &, const hkVector4f &, unsigned,
                         float &, hkVector4f &);
  hkRefPtr<hknpWorld> m_world;
};

// src: PC_PDB_2019 0x1418d5570
hkBool hkbnpPhysicsInterface::castRay(const hkVector4f &fromWS,
                                      const hkVector4f &toWS,
                                      unsigned collisionFilterInfo,
                                      float &hitFractionOut,
                                      hkVector4f &normalWSOut) {
  if (!m_world.val())
    return false;
  hkMonitorStream::getInstance().timer("TtcastRay");
  hknpRayCastQuery query(fromWS, toWS);
  query.m_filter = m_world->getCollisionFilter();
  query.m_filterData.m_collisionFilterInfo = collisionFilterInfo;
  hknpClosestHitCollector rayCollector;
  m_world->castRay(query, &rayCollector);
  bool hit = static_cast<bool>(rayCollector.m_hasHit);
  if (hit) {
    normalWSOut = rayCollector.m_hit.m_normal;
    hkSimdFloat32 hitFraction =
        hkSimdFloat32::fromFloat(rayCollector.m_hit.m_fraction);
    hkSimdFloat32 maxFraction = query.m_ray.m_direction.getComponent<3>();
    const __m128 zeroFraction = _mm_cmpeq_ps(
        query.m_ray.m_direction.getComponent<3>().m_real, _mm_setzero_ps());
    hkSimdFloat32 fraction;
    fraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(hitFraction, maxFraction);
    hitFractionOut =
        _mm_cvtss_f32(_mm_andnot_ps(zeroFraction, fraction.m_real));
  }
  hkMonitorStream::getInstance().timer(str_Et);
  return hit;
}
}   // namespace ns_hkbnpPhysicsInterface_castRay_uint

// @f4 0x1418d5ca0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:725
namespace ns_hkbnpPhysicsInterface_isCollisionEnabled {
struct Object;
struct Object2;
struct Object3;
struct hknpCollisionFilter;
struct hknpSphereShape;
struct Object6;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18;
};

struct Object2
{
    uint8_t pad0[0x150];
    Object3* m150;
};

struct Object3
{
    uint8_t pad0[0x5e8];
    hknpCollisionFilter* m5e8;
};

struct hknpCollisionFilter
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void filterBodyPairs();
    virtual unsigned char vf5(int, int, void*, void*);
};

struct hknpSphereShape
{
    virtual void* vf0(int);
};

struct Object6
{
    unsigned char m0;
};

struct StackObj30
{
    unsigned short m0;
    uint8_t pad2[0x2];
    int m4;
    void* m8;
    uint8_t pad10[0x20];
    void* m30;
};

struct StackObj68
{
    unsigned short m0;
    uint8_t pad2[0x2];
    int m4;
    void* m8;
    uint8_t pad10[0x20];
    void* m30;
};

extern "C" hknpSphereShape* hknpSphereShape_createSphereShape(void*, float, int, int);
extern "C" void hkString_memSet(void*, int, int);

extern float real_3f800000;
extern __m128 g_vectorfConstants_2_m128_f32_0;

void* hkbnpPhysicsInterface_isCollisionEnabled(Object* apArg1, Object6* apArg2, int collisionFilterA, int collisionFilterB)
{
    StackObj68 cA;
    StackObj30 cB;
    if (apArg1->m18 != 0 && apArg1->m18->m150->m5e8 != 0)
    {
        hknpSphereShape* result = hknpSphereShape_createSphereShape(&g_vectorfConstants_2_m128_f32_0, real_3f800000, collisionFilterA, collisionFilterB);
        cA.m0 = 0xffff;
        cA.m4 = 0;
        cA.m8 = 0;
        hkString_memSet(&cA, 0, 0x38);
        cA.m30 = result;
        cA.m4 = collisionFilterA;
        cB.m0 = 0xffff;
        cB.m4 = 0;
        cB.m8 = 0;
        hkString_memSet(&cB, 0, 0x38);
        cB.m30 = result;
        cB.m4 = collisionFilterB;
        unsigned char result4 = apArg1->m18->m150->m5e8->vf5(0, 0, &cA, &cB);
        if (result != 0)
        {
            result->vf0(1);
        }
        apArg2->m0 = result4;
    }
    else
    {
        apArg2->m0 = 1;
    }
    return apArg2;
}
}   // namespace ns_hkbnpPhysicsInterface_isCollisionEnabled

// @f4 0x1418d5df0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:756
namespace ns_hkbnpPhysicsInterface_getGravity {
struct hknpWorld { char unk00[0x5b0]; __m128 m_gravity; char unk5c0[0xd0]; hknpThreadSafetyCheck m_check; };
class hkbnpPhysicsInterface
{
public:
    virtual void v0();
    char unk08[0x10];
    hknpWorld* m_world;
    virtual void getGravity(hkVector4f& gravityOut) const;
};
// src: PC_PDB_2019 0x1418d5df0
void hkbnpPhysicsInterface::getGravity(hkVector4f& gravityOut) const
{
    gravityOut.m_quad = _mm_setzero_ps();
    hknpWorld* w = m_world;
    if (w)
    {
        w->m_check.acquireReadAccess();
        w->m_check.releaseReadAccess();
        gravityOut.m_quad = w->m_gravity;
    }
}
}   // namespace ns_hkbnpPhysicsInterface_getGravity

// @f4 0x1418d5e50  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:770
extern "C" void* imp_EnterCriticalSection;
extern "C" void* imp_LeaveCriticalSection;

struct LocalContext {
    void* Section() { return this + 0x88; }
    uint8_t& Flag() { return *(reinterpret_cast<uint8_t*>(this) + 0xd9); }
};

struct LocalListener {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void prepare(LocalContext* context, int mode);
    virtual void unk30();
    virtual void release();
    virtual uint32_t getCount();
};

struct Self {
    void* Manager() { return *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x18); }
    LocalContext* Context() { return *reinterpret_cast<LocalContext**>(reinterpret_cast<char*>(this) + 0x20); }
    LocalListener* Listener() { return *reinterpret_cast<LocalListener**>(reinterpret_cast<char*>(this) + 0x28); }
    void* Source() { return *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x30); }
};

struct Params {
    float value;
    uint32_t unk04;
    void* source;
    union {
        uint64_t combined;
        struct { uint32_t count; uint32_t auxiliaryCount; };
        struct { volatile uint32_t vcount; volatile uint32_t vaux; };
    };
};

struct Result {
    uint64_t unk00;
};

void hknpWorld_stepCollide(void* manager, Params* params, LocalContext* context, Result* result);
void hknpWorld_stepSolve(void* manager, Result* result, LocalContext* context);
void hkTaskQueue_close(LocalContext* context);

// src: PC_PDB_2019 0x1418d5e50
void hkbnpPhysicsInterface_step(Self* self, float value)
{
    if (self->Manager() == 0)
        return;

    uint32_t cleanup;
    LocalContext* context = self->Context();
    if (context != 0 && self->Listener() != 0) {
        cleanup = 1;
        typedef void (__stdcall *LockFn)(void*);
        reinterpret_cast<LockFn>(imp_EnterCriticalSection)(context->Section());
        if (context->Flag() == 0)
            context->Flag() = static_cast<uint8_t>(cleanup);
        reinterpret_cast<LockFn>(imp_LeaveCriticalSection)(context->Section());
        self->Listener()->prepare(self->Context(), 2);
    } else {
        cleanup = 0;
    }

    Params params;
    params.value = value;
    params.combined = 0;
    params.source = self->Source();

    if (cleanup) {
        LocalListener* listener = self->Listener();
        if (listener != 0) {
            uint32_t workers = listener->getCount();
            params.auxiliaryCount = 0;
            params.count = workers + 1;
        } else {
            params.vcount = 1;
            params.vaux = 0;
        }
    } else {
        params.count = 1;
    }

    Result result;
    hknpWorld_stepCollide(self->Manager(), &params, self->Context(), &result);
    hknpWorld_stepSolve(self->Manager(), &result, self->Context());

    if (cleanup) {
        hkTaskQueue_close(self->Context());
        self->Listener()->release();
    }
}

// @f4 0x1418d5f90  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:817
namespace ns_hkbnpPhysicsInterface_endFrame {
class hkbnpPhysicsInterface;
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};


extern int hkMonitorStream_m_instance;
void* hkbnpPhysicsInterface_cleanUpHandles(void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void hkbnpPhysicsInterface_endFrame(hkbnpPhysicsInterface* apArg1)
{
    Object* result = TlsGetValue(hkMonitorStream_m_instance);
    if (result->m8 < result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "TtpEndFrame";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    hkbnpPhysicsInterface_cleanUpHandles(apArg1);
    if (result->m8 < result->m18)
    {
        Object2* value4 = result->m8;
        result->m8->m0 = "Et";
        value4->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value4->m10;
    }
}
}   // namespace ns_hkbnpPhysicsInterface_endFrame

// @f4 0x1418d6020  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:825
namespace ns_hkbnpPhysicsInterface_getRigidBodyCenterOfMassImpl {
struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdDiscriminant;

class hknpBody {
public:
    enum Flag { IS_STATIC = 1, IS_DYNAMIC = 2 };

    void getCenterOfMassLocal(hkVector4f& centerOfMass) const
    {
        const hkSimdFloat32 x = m_transform.getColumn<0>().getComponent<3>();
        const hkSimdFloat32 y = m_transform.getColumn<1>().getComponent<3>();
        const hkSimdFloat32 z = m_transform.getColumn<2>().getComponent<3>();
        centerOfMass.set(x, y, z, z);
    }

    hkTransformf m_transform;
    hkUint32 m_flags;
    unsigned char m_stateBeforeMotionId[0x24];
    hknpMotionId m_motionId;
    unsigned char m_remainingState[0x24];
};

class hknpBodyManager {
public:
    unsigned char m_bodySlots[0x10];
    hkArray<hknpBody> m_bodies;
    unsigned char m_remainingState[0xa8];
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    class ScopedReadAccess {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

private:
    unsigned char m_state[0x40];
};

class hknpWorld : public hkReferencedObject {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return bodyId.value() < static_cast<hkUint32>(m_bodyManager.m_bodies.getCapacity()) &&
               (m_bodyManager.m_bodies[bodyId.value()].m_flags & (hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC));
    }

    const hknpBody& getBody(const hknpBodyId& bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

private:
    hknpBodyManager m_bodyManager;
    unsigned char m_stateBeforeThreadSafetyCheck[0x5b8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};


class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {};

class hkbnpPhysicsInterface : public hkbPhysicsInterface {
protected:
    virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject* handle, hkVector4f& comOut) const;

private:
    hkRefPtr<hknpWorld> m_world;
};

// src: PC_PDB_2019 0x1418d6020
void hkbnpPhysicsInterface::getRigidBodyCenterOfMassImpl(hkReferencedObject* handle, hkVector4f& comOut) const
{
    comOut.setZero();
    const hknpBodyId bodyId = static_cast<hkbnpRefCountedId<hknpBodyId>*>(handle)->m_id;
    if (bodyId.isValid() && (!m_world || m_world->isBodyValid(bodyId)))
        m_world->getBody(bodyId).getCenterOfMassLocal(comOut);
}
}   // namespace ns_hkbnpPhysicsInterface_getRigidBodyCenterOfMassImpl

// @f4 0x1418d6110  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:840
namespace ns_hkbnpPhysicsInterface_setRigidBodyTransformImpl {
namespace hknpActivationBehavior {
    enum Enum {
        KEEP_DEACTIVATED = 0,
        ACTIVATE = 1,
    };
}



struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    void setBodyTransform(hknpBodyId bodyId, const hkTransformf& transform, hknpActivationBehavior::Enum activationBehavior);

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void setRigidBodyTransformImpl(hkReferencedObject* handle, const hkQsTransformf& transform) const;

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d6110
void hkbnpPhysicsInterface::setRigidBodyTransformImpl(hkReferencedObject* handle, const hkQsTransformf& transform) const
{
    if (m_world) {
        const hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (bodyId.isValid() && m_world->isBodyValid(bodyId))
        {
            hkTransformf t;
            transform.copyToTransformNoScale(t);
            m_world->setBodyTransform(bodyId, t, hknpActivationBehavior::ACTIVATE);
        }
    }
}
}   // namespace ns_hkbnpPhysicsInterface_setRigidBodyTransformImpl

// @f4 0x1418d62f0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:882
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbnpPhysicsInterface_getRigidBodyFutureTransformImpl {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

// src: PC_PDB_2019, body IDs and reference-counted handles


// src: reasoned name for a scoped check of world read access
class hknpScopedReadAccess
{
public:
    explicit __forceinline hknpScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    __forceinline ~hknpScopedReadAccess()
    {
        m_check.releaseReadAccess();
    }

private:
    hknpThreadSafetyCheck& m_check;
};

// src: PC_PDB_2019, body type used by the world
class hknpBody
{
public:
    enum FlagsEnum
    {
        IS_STATIC = 1,
        IS_DYNAMIC = 2
    }; // src: reasoned names for the two motion types

    hkTransformf m_transform;
    hkFlags<FlagsEnum, hkUint32> m_flags;
    std::aligned_storage<0x4c, 4>::type m_remainingBodyState;
};

// src: PC_PDB_2019, body management and transform prediction
class hknpWorld : public hkReferencedObject
{
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        if (!bodyId.isValid())
            return false;

        const hknpScopedReadAccess readAccess(m_threadSafetyCheck);
        return bodyId.value() < static_cast<hkUint32>(m_bodies.getCapacity()) &&
               m_bodies[static_cast<int>(bodyId.value())].m_flags.anyIsSet(hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC);
    }

    void predictBodyTransform(hknpBodyId bodyId, float timestep, hkTransformf& futureTransformOut) const;

    std::aligned_storage<0x10, 8>::type m_worldStateBeforeBodies;
    hkArray<hknpBody> m_bodies;
    std::aligned_storage<0x660, 16>::type m_worldStateAfterBodies;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};


// src: PC_PDB_2019 0x1418d62f0
class hkbnpPhysicsInterface : public hkbPhysicsInterface
{
protected:
    virtual void getRigidBodyFutureTransformImpl(hkReferencedObject* handle, float timestep,
                                                 hkQsTransformf& futureTransformOut) const;

    hkRefPtr<hknpWorld> m_world;
};

// src: PC_PDB_2019 0x1418d62f0
void hkbnpPhysicsInterface::getRigidBodyFutureTransformImpl(hkReferencedObject* handle, float timestep,
                                                           hkQsTransformf& futureTransformOut) const
{
    futureTransformOut.setIdentity();

    hknpWorld* world = m_world;
    if (!world)
        return;

    const hknpBodyId bodyId = static_cast<hkbnpRefCountedId<hknpBodyId>*>(handle)->m_id;
    if (world->isBodyValid(bodyId))
    {
        hkTransformf futureTransform;
        m_world->predictBodyTransform(bodyId, timestep, futureTransform);
        futureTransformOut.setFromTransformNoScale(futureTransform);
    }
}
}   // namespace ns_hkbnpPhysicsInterface_getRigidBodyFutureTransformImpl
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1418d63e0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:905
namespace ns_hkbnpPhysicsInterface_getRigidBodyLocalFrameImpl {
class hkReferencedObject;
struct hkbnpPhysicsInterface;
struct Object2;

struct hkbnpPhysicsInterface
{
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual Object2* vf26(void*, void*, int);
};

struct Object2
{
    void* m0; // +0x0
};


void* hkbnpPhysicsInterface_getRigidBodyLocalFrameImpl(hkbnpPhysicsInterface* apArg1, void* handle)
{
    __int64 tmp;
    return (apArg1->vf26(&tmp, handle, 0x1404))->m0;
}
}   // namespace ns_hkbnpPhysicsInterface_getRigidBodyLocalFrameImpl

// @f4 0x1418d6410  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:910
namespace ns_hkbnpPhysicsInterface_setRigidBodyAngularVelocityImpl {


struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    void setBodyAngularVelocity(hknpBodyId bodyId, const hkVector4f& angularVelocity);

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void setRigidBodyAngularVelocityImpl(hkReferencedObject* handle, const hkVector4f& angularVelocity) const;

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d6410
void hkbnpPhysicsInterface::setRigidBodyAngularVelocityImpl(hkReferencedObject* handle, const hkVector4f& angularVelocity) const
{
    if (m_world) {
        const hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (bodyId.isValid() && m_world->isBodyValid(bodyId))
            m_world->setBodyAngularVelocity(bodyId, angularVelocity);
    }
}
}   // namespace ns_hkbnpPhysicsInterface_setRigidBodyAngularVelocityImpl

// @f4 0x1418d64c0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:929
namespace ns_hkbnpPhysicsInterface_getRigidBodyAngularVelocityImpl {


struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    void getBodyAngularVelocity(hknpBodyId bodyId, hkVector4f& angularVelocityOut) const;

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void getRigidBodyAngularVelocityImpl(hkReferencedObject* handle, hkVector4f& angularVelocityOut) const;

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d64c0
void hkbnpPhysicsInterface::getRigidBodyAngularVelocityImpl(hkReferencedObject* handle, hkVector4f& angularVelocityOut) const
{
    angularVelocityOut.setZero();
    if (m_world) {
        const hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (bodyId.isValid() && m_world->isBodyValid(bodyId))
            m_world->getBodyAngularVelocity(bodyId, angularVelocityOut);
    }
}
}   // namespace ns_hkbnpPhysicsInterface_getRigidBodyAngularVelocityImpl

// @f4 0x1418d6570  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:950
namespace ns_hkbnpPhysicsInterface_setRigidBodyLinearVelocityImpl {


struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    void setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity);

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void setRigidBodyLinearVelocityImpl(hkReferencedObject* handle, const hkVector4f& linearVelocity) const;

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d6570
void hkbnpPhysicsInterface::setRigidBodyLinearVelocityImpl(hkReferencedObject* handle, const hkVector4f& linearVelocity) const
{
    if (m_world) {
        const hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (bodyId.isValid() && m_world->isBodyValid(bodyId))
            m_world->setBodyLinearVelocity(bodyId, linearVelocity);
    }
}
}   // namespace ns_hkbnpPhysicsInterface_setRigidBodyLinearVelocityImpl

// @f4 0x1418d6620  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:970
namespace ns_hkbnpPhysicsInterface_getRigidBodyLinearVelocityImpl {

struct hknpBodyId {
    hkUint32 m_serialAndIndex;
};


struct hknpBody {
    hkUint64 unk000;
    hkUint64 unk008;
    hkUint64 unk010;
    hkUint64 unk018;
    hkUint64 unk020;
    hkUint64 unk028;
    hkUint64 unk030;
    hkUint64 unk038;
    hkUint8 m_flags;
    hkUint8 unk41, unk42, unk43;
    hkUint32 unk44;
    hkUint64 unk048;
    hkUint64 unk050;
    hkUint64 unk058;
    hkUint64 unk060;
    hkUint64 unk068;
    hkUint64 unk070;
    hkUint64 unk078;
    hkUint64 unk080;
    hkUint64 unk088;
};

class hknpWorld {
public:
    const hkVector4f& getBodyLinearVelocity(hknpBodyId bodyId) const;
    hkUint64 unk00, unk08, unk10, unk18;
    hknpBody* m_bodies;
    int m_bodiesSize;
    int m_bodiesCapacityAndFlags;
    hkUint64 unk030;
    hkUint64 unk038;
    hkUint64 unk040;
    hkUint64 unk048;
    hkUint64 unk050;
    hkUint64 unk058;
    hkUint64 unk060;
    hkUint64 unk068;
    hkUint64 unk070;
    hkUint64 unk078;
    hkUint64 unk080;
    hkUint64 unk088;
    hkUint64 unk090;
    hkUint64 unk098;
    hkUint64 unk0a0;
    hkUint64 unk0a8;
    hkUint64 unk0b0;
    hkUint64 unk0b8;
    hkUint64 unk0c0;
    hkUint64 unk0c8;
    hkUint64 unk0d0;
    hkUint64 unk0d8;
    hkUint64 unk0e0;
    hkUint64 unk0e8;
    hkUint64 unk0f0;
    hkUint64 unk0f8;
    hkUint64 unk100;
    hkUint64 unk108;
    hkUint64 unk110;
    hkUint64 unk118;
    hkUint64 unk120;
    hkUint64 unk128;
    hkUint64 unk130;
    hkUint64 unk138;
    hkUint64 unk140;
    hkUint64 unk148;
    hkUint64 unk150;
    hkUint64 unk158;
    hkUint64 unk160;
    hkUint64 unk168;
    hkUint64 unk170;
    hkUint64 unk178;
    hkUint64 unk180;
    hkUint64 unk188;
    hkUint64 unk190;
    hkUint64 unk198;
    hkUint64 unk1a0;
    hkUint64 unk1a8;
    hkUint64 unk1b0;
    hkUint64 unk1b8;
    hkUint64 unk1c0;
    hkUint64 unk1c8;
    hkUint64 unk1d0;
    hkUint64 unk1d8;
    hkUint64 unk1e0;
    hkUint64 unk1e8;
    hkUint64 unk1f0;
    hkUint64 unk1f8;
    hkUint64 unk200;
    hkUint64 unk208;
    hkUint64 unk210;
    hkUint64 unk218;
    hkUint64 unk220;
    hkUint64 unk228;
    hkUint64 unk230;
    hkUint64 unk238;
    hkUint64 unk240;
    hkUint64 unk248;
    hkUint64 unk250;
    hkUint64 unk258;
    hkUint64 unk260;
    hkUint64 unk268;
    hkUint64 unk270;
    hkUint64 unk278;
    hkUint64 unk280;
    hkUint64 unk288;
    hkUint64 unk290;
    hkUint64 unk298;
    hkUint64 unk2a0;
    hkUint64 unk2a8;
    hkUint64 unk2b0;
    hkUint64 unk2b8;
    hkUint64 unk2c0;
    hkUint64 unk2c8;
    hkUint64 unk2d0;
    hkUint64 unk2d8;
    hkUint64 unk2e0;
    hkUint64 unk2e8;
    hkUint64 unk2f0;
    hkUint64 unk2f8;
    hkUint64 unk300;
    hkUint64 unk308;
    hkUint64 unk310;
    hkUint64 unk318;
    hkUint64 unk320;
    hkUint64 unk328;
    hkUint64 unk330;
    hkUint64 unk338;
    hkUint64 unk340;
    hkUint64 unk348;
    hkUint64 unk350;
    hkUint64 unk358;
    hkUint64 unk360;
    hkUint64 unk368;
    hkUint64 unk370;
    hkUint64 unk378;
    hkUint64 unk380;
    hkUint64 unk388;
    hkUint64 unk390;
    hkUint64 unk398;
    hkUint64 unk3a0;
    hkUint64 unk3a8;
    hkUint64 unk3b0;
    hkUint64 unk3b8;
    hkUint64 unk3c0;
    hkUint64 unk3c8;
    hkUint64 unk3d0;
    hkUint64 unk3d8;
    hkUint64 unk3e0;
    hkUint64 unk3e8;
    hkUint64 unk3f0;
    hkUint64 unk3f8;
    hkUint64 unk400;
    hkUint64 unk408;
    hkUint64 unk410;
    hkUint64 unk418;
    hkUint64 unk420;
    hkUint64 unk428;
    hkUint64 unk430;
    hkUint64 unk438;
    hkUint64 unk440;
    hkUint64 unk448;
    hkUint64 unk450;
    hkUint64 unk458;
    hkUint64 unk460;
    hkUint64 unk468;
    hkUint64 unk470;
    hkUint64 unk478;
    hkUint64 unk480;
    hkUint64 unk488;
    hkUint64 unk490;
    hkUint64 unk498;
    hkUint64 unk4a0;
    hkUint64 unk4a8;
    hkUint64 unk4b0;
    hkUint64 unk4b8;
    hkUint64 unk4c0;
    hkUint64 unk4c8;
    hkUint64 unk4d0;
    hkUint64 unk4d8;
    hkUint64 unk4e0;
    hkUint64 unk4e8;
    hkUint64 unk4f0;
    hkUint64 unk4f8;
    hkUint64 unk500;
    hkUint64 unk508;
    hkUint64 unk510;
    hkUint64 unk518;
    hkUint64 unk520;
    hkUint64 unk528;
    hkUint64 unk530;
    hkUint64 unk538;
    hkUint64 unk540;
    hkUint64 unk548;
    hkUint64 unk550;
    hkUint64 unk558;
    hkUint64 unk560;
    hkUint64 unk568;
    hkUint64 unk570;
    hkUint64 unk578;
    hkUint64 unk580;
    hkUint64 unk588;
    hkUint64 unk590;
    hkUint64 unk598;
    hkUint64 unk5a0;
    hkUint64 unk5a8;
    hkUint64 unk5b0;
    hkUint64 unk5b8;
    hkUint64 unk5c0;
    hkUint64 unk5c8;
    hkUint64 unk5d0;
    hkUint64 unk5d8;
    hkUint64 unk5e0;
    hkUint64 unk5e8;
    hkUint64 unk5f0;
    hkUint64 unk5f8;
    hkUint64 unk600;
    hkUint64 unk608;
    hkUint64 unk610;
    hkUint64 unk618;
    hkUint64 unk620;
    hkUint64 unk628;
    hkUint64 unk630;
    hkUint64 unk638;
    hkUint64 unk640;
    hkUint64 unk648;
    hkUint64 unk650;
    hkUint64 unk658;
    hkUint64 unk660;
    hkUint64 unk668;
    hkUint64 unk670;
    hkUint64 unk678;
    hkUint64 unk680;
    hkUint64 unk688;
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

struct hkbnpRigidBodyHandle {
    hkUint64 unk00, unk08;
    int m_bodyIndex;
};

class hkbnpPhysicsInterface {
public:
    virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject* handle, hkVector4f& linearVelocityOut) const;
    hkUint64 unk08, unk10;
    hknpWorld* m_world;
};

struct ReadLockRef { hknpThreadSafetyCheck* p; };
// src: PC_PDB_2019 0x1418d6620
void hkbnpPhysicsInterface::getRigidBodyLinearVelocityImpl(hkReferencedObject* handle, hkVector4f& linearVelocityOut) const
{
    linearVelocityOut.setZero();
    hknpWorld* world = m_world;
    if (world) {
        hknpBodyId id = { (hkUint32)reinterpret_cast<hkbnpRigidBodyHandle*>(handle)->m_bodyIndex };
        int bodyIndex = (int)id.m_serialAndIndex;
        if (bodyIndex != 0x7fffffff) {
            ReadLockRef lock = { &world->m_threadSafetyCheck };
            lock.p->acquireReadAccess();
            int valid;
            if ((hkUint32)bodyIndex < (hkUint32)(world->m_bodiesCapacityAndFlags & 0x3fffffff) && (world->m_bodies[bodyIndex].m_flags & 3))
                valid = 1;
            else
                valid = 0;
            lock.p->releaseReadAccess();
            if (valid) {
                linearVelocityOut = m_world->getBodyLinearVelocity(id);
            }
        }
    }
}
}   // namespace ns_hkbnpPhysicsInterface_getRigidBodyLinearVelocityImpl

// @f4 0x1418d66e0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:991
namespace ns_hkbnpPhysicsInterface_getRigidBodyTypeImpl {

typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

namespace hknpModifier
{
    struct ConstraintSolverCallbackInput
    {
        hknpConstraintId m_constraintId;   // 0x00
        uint16_t m_immediateId;    // 0x04
    };
}

struct _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};

class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;
};

struct hknpThreadSafetyCheck
{
    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    State m_state;
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;

    void acquireReadAccess();
    void releaseReadAccess();

    template <int MODE>
    struct Accessor {
        hknpThreadSafetyCheck& m_owner;
        explicit Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
        ~Accessor() { m_owner.releaseReadAccess(); }
    };
};

class hkpConstraintData;
class hkpConstraintAtom;
struct hknpConstraint
{
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    hkpConstraintData* m_data;
    hknpConstraintId m_id;
    unsigned short m_immediateId;
    unsigned char m_flags;
    unsigned char m_type;
    const hkpConstraintAtom* m_atoms;
    unsigned short m_sizeOfAtoms;
    unsigned short m_sizeOfSchemas;
    unsigned char m_numSolverResults;
    unsigned char m_numSolverElemTemps;
    unsigned short m_runtimeSize;
    void* m_runtime;
    unsigned long long m_userData;
};

class hkBlockStreamAllocator;
class hkCommand;

class hkBlockStreamBase
{
public:
    class Block;
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
};

template <class T> class hkBlockStream : public hkBlockStreamBase::Stream {};

struct hknpWorldSignals {
    struct WorldDestroyedSignal : hkSignal {};
    WorldDestroyedSignal m_worldDestroyed;
    struct WorldShiftedSignal : hkSignal {};
    WorldShiftedSignal m_worldShifted;
    struct BodyBufferFullSignal : hkSignal {};
    BodyBufferFullSignal m_bodyBufferFull;
    struct BodyBufferChangedSignal : hkSignal {};
    BodyBufferChangedSignal m_bodyBufferChanged;
    struct BodyCreatedSignal : hkSignal {};
    BodyCreatedSignal m_bodyCreated;
    struct BodyAddedSignal : hkSignal {};
    BodyAddedSignal m_bodyAdded;
    struct BodyRemovedSignal : hkSignal {};
    BodyRemovedSignal m_bodyRemoved;
    struct BodyDestroyedSignal : hkSignal {};
    BodyDestroyedSignal m_bodyDestroyed;
    struct MotionBufferFullSignal : hkSignal {};
    MotionBufferFullSignal m_motionBufferFull;
    struct MotionBufferChangedSignal : hkSignal {};
    MotionBufferChangedSignal m_motionBufferChanged;
    struct MotionCreatedSignal : hkSignal {};
    MotionCreatedSignal m_motionCreated;
    struct MotionDestroyedSignal : hkSignal {};
    MotionDestroyedSignal m_motionDestroyed;
    struct StaticBodyMovedSignal : hkSignal {};
    StaticBodyMovedSignal m_staticBodyMoved;
    struct BodySwitchStaticDynamicSignal : hkSignal {};
    BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
    struct BodyAttachToCompoundSignal : hkSignal {};
    BodyAttachToCompoundSignal m_bodyAttached;
    struct BodyDetachToCompoundSignal : hkSignal {};
    BodyDetachToCompoundSignal m_bodyDetached;
    struct BodyShapeSetSignal : hkSignal {};
    BodyShapeSetSignal m_bodyShapeChanged;
    struct BodyChangedSignal : hkSignal {};
    BodyChangedSignal m_bodyChanged;
    struct ConstraintBufferFullSignal : hkSignal {};
    ConstraintBufferFullSignal m_constraintBufferFull;
    struct ConstraintBufferChangedSignal : hkSignal {};
    ConstraintBufferChangedSignal m_constraintBufferChanged;
    struct ConstraintCreatedSignal : hkSignal {};
    ConstraintCreatedSignal m_constraintCreated;
    struct ConstraintDestroyedSignal : hkSignal {};
    ConstraintDestroyedSignal m_constraintDestroyed;
    struct ConstraintEnabledSignal : hkSignal {};
    ConstraintEnabledSignal m_constraintEnabled;
    struct ConstraintDisabledSignal : hkSignal {};
    ConstraintDisabledSignal m_constraintDisabled;
    struct ImmediateConstraintAddedSignal : hkSignal {};
    ImmediateConstraintAddedSignal m_immediateConstraintAdded;
    struct PreCollideSignal : hkSignal {};
    PreCollideSignal m_preCollide;
    struct PostCollideSignal : hkSignal {};
    PostCollideSignal m_postCollide;
    struct PreSolveSignal : hkSignal {};
    PreSolveSignal m_preSolve;
    struct PostSolveSignal : hkSignal {};
    PostSolveSignal m_postSolve;
};

struct hknpWorld;

struct hknpConstraintManager
{
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    bool m_constraintBufferIsUserOwned;
    unsigned int m_firstDestroyedConstraintId;
    unsigned int m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    unsigned int m_peakConstraintId;
};

class hknpBody;
class hknpBodyIdBaseDiscriminant;
class hknpMotionIdBaseDiscriminant;
class hknpBodyManager;
class hknpMotionManager;

struct hknpMaterialIdBaseDiscriminant;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBody
{
public:
    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(3); }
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
    unsigned char m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    unsigned long long m_userData;
};


class hknpBodyManager
{
public:
    class PropertyBuffer;
    struct ScheduledBodyChange;
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short>, hkContainerHeapAllocator> m_propertyMap;
    unsigned int m_numAllocatedBodies;
    unsigned int m_numMarkedBodies;
    unsigned int m_peakBodyIndex;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_activeBodyIds;
    hkArray<unsigned char, hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<unsigned int, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};

class hknpMotionManager
{
public:
    struct CellData;
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    unsigned int m_numAllocatedMotions;
    unsigned int m_numMarkedMotions;
    unsigned int m_peakMotionIndex;
    hkArray<CellData, hkContainerHeapAllocator> m_activeMotionGrid;
    hkBool m_isLocked;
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

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {};

class hknpShapeManager
{
public:
    struct MutableShapeInfo;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_mutableShapeInfos;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_freeMutableShapeInfos;
    hkBool m_isAnyShapeMutated;
};

class hknpSpaceSplitter;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpContactConstraintSolver;
class hknpConstraintAtomSolver;
class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hknpDeactivationManager;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
class hknpMaterialLibrary;
class hknpMotionPropertiesLibrary;
class hknpBodyQualityLibrary;
class hknpShapeTagCodec;
class hknpNullShapeTagCodec;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpSimulationContext;
class hknpActionManager;
namespace hknpContactSolverType { enum Enum { DEFAULT_SOLVER }; }

struct hknpWorld : public hkReferencedObject
{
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
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned long long m_userData;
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
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    unsigned char m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    unsigned char m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_motionManager.m_motions[static_cast<int>(motionId.m_value)];
    }
};

namespace hkbRigidBodySetup {
    enum Type { INVALID = -1, KEYFRAMED = 0, DYNAMIC = 1, FIXED = 2 };
}

class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {};


extern "C" int hkString_memCmp(const void*, const void*, int);

class hkbnpPhysicsInterface : public hkbPhysicsInterface
{
public:
    virtual hkbRigidBodySetup::Type getRigidBodyTypeImpl(hkReferencedObject* handle) const;
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const { return !m_world || m_world->isBodyValid(bodyId); }
    hkRefPtr<hknpWorld> m_world;
};

// src: PC_PDB_2019 0x1418d66e0
hkbRigidBodySetup::Type hkbnpPhysicsInterface::getRigidBodyTypeImpl(hkReferencedObject* handle) const
{
    const hknpBodyId bodyId = static_cast<hkbnpRefCountedId<hknpBodyId>*>(handle)->m_id;
    if (bodyId.isValid() && isBodyValid(bodyId)) {
        const hknpMotionId motionId = m_world->getBody(bodyId).m_motionId;
        if (motionId.m_value == 0)
            return hkbRigidBodySetup::FIXED;
        const hknpMotion& motion = m_world->getMotion(motionId);
        const hkUint16 zeroInertia[4] = { 0, 0, 0, 0 };
        return hkString_memCmp(motion.m_inverseInertia, zeroInertia, 8) != 0 ? hkbRigidBodySetup::DYNAMIC : hkbRigidBodySetup::KEYFRAMED;
    }
    return hkbRigidBodySetup::INVALID;
}
}   // namespace ns_hkbnpPhysicsInterface_getRigidBodyTypeImpl

// @f4 0x1418d6cf0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:1129
namespace ns_hkbnpPhysicsInterface_getRigidBodyCollisionFilterInfoImpl {


struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;          // 0x00
    hkUint32 m_flags;                  // 0x40
    hkUint32 m_collisionFilterInfo;    // 0x44
    hkUint8 m_rest[0x48];              // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual hkUint32 getRigidBodyCollisionFilterInfoImpl(hkReferencedObject* handle) const;

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const { return !m_world || m_world->isBodyValid(bodyId); }

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d6cf0
hkUint32 hkbnpPhysicsInterface::getRigidBodyCollisionFilterInfoImpl(hkReferencedObject* handle) const
{
    const hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
    if (bodyId.isValid() && isBodyValid(bodyId))
        return m_world->getBody(bodyId).m_collisionFilterInfo;
    return 0;
}
}   // namespace ns_hkbnpPhysicsInterface_getRigidBodyCollisionFilterInfoImpl

// @f4 0x1418d6db0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:1141
namespace ns_hkbnpPhysicsInterface_setRigidBodyCollisionFilterInfoImpl {

struct ReadAccess
{
    ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~ReadAccess() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct hknpBodyId
{
    int m_serialAndIndex;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint32_t m_memSizeAndRefCount;
    uint32_t pad0c;
    hknpBodyId m_id;            // 0x10
};

class hknpBody
{
public:
    char pad00[0x40];
    uint32_t m_flags;           // 0x40
    char pad44[0x90 - 0x44];
};

class hknpWorld
{
public:
    int isBodyValid(hknpBodyId id) const
    {
        return (uint32_t)id.m_serialAndIndex < (m_bodyCapacityAndFlags & 0x3FFFFFFF)
            && (m_bodies[id.m_serialAndIndex].m_flags & 3) != 0;
    }
    enum RebuildCachesMode { REBUILD_NARROW_PHASE, REBUILD_BROAD_PHASE };
    void setBodyCollisionFilterInfo(hknpBodyId id, uint32_t filterInfo, RebuildCachesMode rebuildMode);

    char pad00[0x20];
    hknpBody* m_bodies;                 // 0x20
    char pad28[4];
    uint32_t m_bodyCapacityAndFlags;    // 0x2c
    char pad30[0x690 - 0x30];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

class hkRefPtr_hknpWorld
{
public:
    hknpWorld* m_pntr;
};

class hkbPhysicsInterface
{
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void createRagdollInterface();
    virtual void createCharacterController();
    virtual void createRagdollController();
    virtual void isRigidBodyInWorld();
    virtual void isCollisionEnabled();
    virtual void getGravity();
    virtual void step();
    virtual void endFrame();
    virtual void getRigidBodyCenterOfMassImpl();
    virtual void setRigidBodyTransformImpl();
    virtual void getRigidBodyTransformImpl();
    virtual void getRigidBodyFutureTransformImpl();
    virtual void getRigidBodyLocalFrameImpl();
    virtual void setRigidBodyLinearVelocityImpl();
    virtual void getRigidBodyLinearVelocityImpl();
    virtual void setRigidBodyAngularVelocityImpl();
    virtual void getRigidBodyAngularVelocityImpl();
    virtual void getRigidBodyTypeImpl();
    virtual void setRigidBodyTypeImpl();
    virtual void getRigidBodyCollisionFilterInfoImpl();

protected:
    virtual void setRigidBodyCollisionFilterInfoImpl(hkReferencedObject* handle, unsigned int info) const = 0;
    char pad08[0x18 - 0x08];
};

class hkbnpPhysicsInterface : public hkbPhysicsInterface
{
public:
    hknpWorld* m_world;     // 0x18
protected:
    virtual void setRigidBodyCollisionFilterInfoImpl(hkReferencedObject* handle, unsigned int info) const;
};

// src: PC_PDB_2019 0x1418d6db0
void hkbnpPhysicsInterface::setRigidBodyCollisionFilterInfoImpl(hkReferencedObject* handle, unsigned int info) const
{
    hknpWorld* world = m_world;
    if (world)
    {
        hknpBodyId id = handle->m_id;
        if (id.m_serialAndIndex != 0x7FFFFFFF)
        {
            int valid;
            {
                ReadAccess access(world->m_threadSafetyCheck);
                valid = world->isBodyValid(id);
            }
            if (valid)
                m_world->setBodyCollisionFilterInfo(id, info, hknpWorld::REBUILD_NARROW_PHASE);
        }
    }
}
}   // namespace ns_hkbnpPhysicsInterface_setRigidBodyCollisionFilterInfoImpl

// @f4 0x1418d78d0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:1389
namespace ns_hkbnpPhysicsInterface_removeConstraintImpl {
struct hknpConstraint
{
    uint32_t index;
    uint32_t m_bodyIdB;
    uint64_t m_data;
    uint64_t unk10;
    uint64_t m_atoms;
    uint64_t unk20;
    uint64_t m_runtime;
    uint64_t m_userData;
};

struct hknpWorld
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_bodyManager_m_world;
    uint64_t m_bodyManager_m_motionManager;
    uint64_t m_bodyManager_m_bodies_m_data;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t m_bodyManager_m_previousAabbs_m_data;
    uint64_t unk40;
    uint64_t m_bodyManager_m_bodyNames_m_data;
    uint64_t unk50;
    uint64_t m_bodyManager_m_propertyMap_m_elem;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t m_bodyManager_m_activeBodyIds_m_data;
    uint64_t unk80;
    uint64_t m_bodyManager_m_bodyIdToCellIndexMap_m_data;
    uint64_t unk90;
    uint64_t m_bodyManager_m_scheduledBodyChanges_m_data;
    uint64_t unkA0;
    uint64_t m_bodyManager_m_scheduledBodyChangeIndices_m_data;
    uint64_t unkB0;
    uint64_t m_bodyManager_m_bodiesToAddAsActive_m_data;
    uint64_t unkC0;
    uint64_t m_bodyManager_m_bodiesToAddAsInactive_m_data;
    uint64_t unkD0;
    uint64_t m_motionManager_m_bodyManager;
    uint64_t m_motionManager_m_motions_m_data;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t m_motionManager_m_activeMotionGrid_m_data;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t m_constraintManager_m_world;
    hknpConstraint* elements;
    uint32_t m_constraintManager_m_capacity;
};

struct Request
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t index;
};

struct hkbnpPhysicsInterface
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    hknpWorld* manager;
};

void hknpWorld_destroyConstraints(hknpWorld* manager, uint32_t* index, int flag);

void hkbnpPhysicsInterface_removeConstraintImpl(hkbnpPhysicsInterface* source, const Request* handle)
{
    hknpWorld* manager = source->manager;
    if (manager == 0)
        return;

    uint32_t index = handle->index;
    if (index == 0x7fffffff)
        return;

    if (index >= manager->m_constraintManager_m_capacity)
        return;

    if (manager->elements[index].index == 0x7fffffff)
        return;

    hknpWorld_destroyConstraints(manager, &index, 1);
}
}   // namespace ns_hkbnpPhysicsInterface_removeConstraintImpl

// @f4 0x1418d7930  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:1448
namespace ns_hkbnpPhysicsInterface_lock {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkbnpPhysicsInterface
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010[0x28];
    CRITICAL_SECTION* m_criticalSection;
};

void hkbnpPhysicsInterface_lock(hkbnpPhysicsInterface* object)
{
    if (object->unknown008 != 0)
        EnterCriticalSection(object->m_criticalSection);
}
}   // namespace ns_hkbnpPhysicsInterface_lock

// @f4 0x1418d7950  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:1457
namespace ns_hkbnpPhysicsInterface_unlock {
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

void hkbnpPhysicsInterface_unlock(int64_t self)
{
  if (*(int64_t *)(self + 8) == 0) {
    return;
  }
                     LeaveCriticalSection((void *)(*(uint64_t *)(self + 0x38)));
  return;
}
}   // namespace ns_hkbnpPhysicsInterface_unlock

// @f4 0x1418d7970  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:1470
namespace ns_hkbnpPhysicsInterface_addEntity {
namespace hknpActivationMode {
    enum Enum {
        KEEP_DEACTIVATED = 0,
        ACTIVATE = 1,
    };
}



struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    enum AdditionMode {
        START_DEACTIVATED = 0,
        ADD_ACTIVE = 1,
    };
    enum AdditionFlagsEnum {
        ADDITION_FLAGS_NONE = 0,
    };
    typedef hkFlags<AdditionFlagsEnum, hkUint8> AdditionFlags;

    void addBodies(const hknpBodyId* bodyIds, int numIds, AdditionMode additionMode, AdditionFlags additionFlags);

    __forceinline hkBool32 isBodyAdded(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return bodyId.isValid() && m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void addEntity(hkReferencedObject* handle);

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d7970
void hkbnpPhysicsInterface::addEntity(hkReferencedObject* handle)
{
    hknpWorld* world = m_world;
    if (world && handle) {
        hknpBodyId rbId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (rbId.isValid() && world->isBodyAdded(rbId))
            m_world->addBodies(&rbId, 1, hknpWorld::ADD_ACTIVE, hknpWorld::AdditionFlags(hknpWorld::ADDITION_FLAGS_NONE));
    }
}
}   // namespace ns_hkbnpPhysicsInterface_addEntity

// @f4 0x1418d7a30  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:1489
namespace ns_hkbnpPhysicsInterface_removeEntity {
namespace hknpActivationMode {
    enum Enum {
        KEEP_DEACTIVATED = 0,
        ACTIVATE = 1,
    };
}



struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    void removeBodies(const hknpBodyId* bodyIds, int numIds, hknpActivationMode::Enum activationMode);

    __forceinline hkBool32 isBodyAdded(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return bodyId.isValid() && m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void removeEntity(hkReferencedObject* handle);

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d7a30
void hkbnpPhysicsInterface::removeEntity(hkReferencedObject* handle)
{
    hknpWorld* world = m_world;
    if (world && handle) {
        hknpBodyId rbId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (rbId.isValid() && world->isBodyAdded(rbId))
            m_world->removeBodies(&rbId, 1, hknpActivationMode::ACTIVATE);
    }
}
}   // namespace ns_hkbnpPhysicsInterface_removeEntity

// @f4 0x1418d7af0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:1508
namespace ns_hkbnpPhysicsInterface_destroyEntity {
namespace hknpActivationMode {
    enum Enum {
        KEEP_DEACTIVATED = 0,
        ACTIVATE = 1,
    };
}



struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    void destroyBodies(const hknpBodyId* bodyIds, int numIds, hknpActivationMode::Enum activationMode);

    __forceinline hkBool32 isBodyAdded(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return bodyId.isValid() && m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void destroyEntity(hkReferencedObject* handle);

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d7af0
void hkbnpPhysicsInterface::destroyEntity(hkReferencedObject* handle)
{
    hknpWorld* world = m_world;
    if (world && handle) {
        hknpBodyId rbId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (rbId.isValid() && world->isBodyAdded(rbId))
            m_world->destroyBodies(&rbId, 1, hknpActivationMode::ACTIVATE);
    }
}
}   // namespace ns_hkbnpPhysicsInterface_destroyEntity

// @f4 0x1418d7f10  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:366
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant>
    hknpConstraintId;

class hkbnpPhysicsInterface {
  char physicsState[0x50];
  typedef hkbnpRefCountedId<hknpBodyId> RbHandle;
  typedef hkbnpRefCountedId<hknpConstraintId> ConstraintHandle;
  hkArray<RbHandle *> m_newRbHandles;
  hkArray<ConstraintHandle *> m_newConstraintHandles;
  hkArray<RbHandle *> m_referencedRbHandles;
  hkArray<ConstraintHandle *> m_referencedConstraintHandles;

protected:
  void cleanUpHandles();
};

namespace {
template <class T>
__forceinline void cleanUpHandlesInternal(hkArray<T *> &referencedHandles,
                                          hkArray<T *> &newHandles) {
  for (int i = 0; i < newHandles.getSize(); ++i) {
    if (newHandles[i]->getReferenceCount() > 1) {
      newHandles[i]->addReference();
      referencedHandles.pushBack(newHandles[i]);
    }
  }
  hkReferencedObject::removeReferences(newHandles.begin(),
                                       newHandles.getSize());
  newHandles.clear();
  for (int i = referencedHandles.getSize() - 1; i >= 0; --i) {
    if (referencedHandles[i]->getReferenceCount() <= 1) {
      referencedHandles[i]->removeReference();
      referencedHandles.removeAt(i);
    }
  }
}
} // namespace

// src: PC_PDB_2019 0x1418d7f10
void hkbnpPhysicsInterface::cleanUpHandles() {
  hkReferencedObject::lockAll();
  cleanUpHandlesInternal(m_referencedRbHandles, m_newRbHandles);
  cleanUpHandlesInternal(m_referencedConstraintHandles, m_newConstraintHandles);
  hkReferencedObject::unlockAll();
}

// @f4 0x1418d8190  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:197
namespace ns_hkbnpPhysicsInterface_ctor_hkFinishLoadedObjectFlag {

class hknpWorld;
class hkTaskQueue;
class hkThreadPool;
class hkCriticalSection;

template <typename T>
struct hkRefPtr {
    T* m_pntr;
    hkRefPtr() : m_pntr(nullptr) {}
};


struct hkMultiThreadCheck {
    uint32_t m_threadId;
    int32_t m_stackTraceId;
    uint16_t m_markCount;
    uint16_t m_markBitStack;

    hkMultiThreadCheck() : m_threadId(0xFFFFFFF1u), m_markCount(0x8000u) {}
};



class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {
public:
    hkbPhysicsInterface(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
};

class hkbnpPhysicsInterface : public hkbPhysicsInterface {
public:
    hkRefPtr<hknpWorld> m_world;
    hkRefPtr<hkTaskQueue> m_taskQueue;
    hkRefPtr<hkThreadPool> m_threadPool;
    hkRefPtr<hkBlockStreamAllocator> m_stepLocalAllocator;
    hkMultiThreadCheck m_multiThreadCheck;
    hkCriticalSection* m_criticalSection;
    hkArray<void*> m_newRbHandles;
    hkArray<void*> m_newConstraintHandles;
    hkArray<void*> m_referencedRbHandles;
    hkArray<void*> m_referencedConstraintHandles;
    hkArray<hkRefPtr<const hkReferencedObject>> m_referencedBodiesLocalFrames;

    hkbnpPhysicsInterface(hkFinishLoadedObjectFlag flag);
};

// src: PC_PDB_2019 0x1418d8190
hkbnpPhysicsInterface::hkbnpPhysicsInterface(hkFinishLoadedObjectFlag flag)
    : hkbPhysicsInterface(flag) {}
}   // namespace ns_hkbnpPhysicsInterface_ctor_hkFinishLoadedObjectFlag

// @f4 0x1418d8230  Havok/common/base/types/hkSignalSlots.hxx:23
namespace ns_hkSignal2_Slot_ctor_hkHandle {
struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
};

extern unsigned char hkSlot_vftable[];
extern unsigned char hkSignal2_Slot_vftable_hkHandle[];

Object* hkSignal2_Slot_ctor_hkHandle(Object* apArg1, void* _slots, void* object)
{
    apArg1->m0 = hkSlot_vftable;
    uintptr_t value = *(uintptr_t*)_slots;
    (&apArg1->m8)[0] = (void*)(value & 0xfffffffffffffffc);
    apArg1->m10 = object;
    uintptr_t low = *(uint32_t*)_slots & 3;
    *(uintptr_t*)_slots = low | (uintptr_t)apArg1;
    apArg1->m0 = hkSignal2_Slot_vftable_hkHandle;
    return apArg1;
}
}   // namespace ns_hkSignal2_Slot_ctor_hkHandle

// @f4 0x1418d8270  Havok/common/base/types/hkSignalSlots.hxx:23
namespace ns_hkSignal2_Slot_ctor_hknpBodyId_hkbnpPhysicsInterface {
struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
};

extern unsigned char hkSlot_vftable[];
extern unsigned char hkSignal2_Slot_vftable_hknpBodyId[];

Object* hkSignal2_Slot_ctor_hknpBodyId_hkbnpPhysicsInterface(Object* apArg1, void* _slots, void* object)
{
    apArg1->m0 = hkSlot_vftable;
    uintptr_t value = *(uintptr_t*)_slots;
    (&apArg1->m8)[0] = (void*)(value & 0xfffffffffffffffc);
    apArg1->m10 = object;
    uintptr_t low = *(uint32_t*)_slots & 3;
    *(uintptr_t*)_slots = low | (uintptr_t)apArg1;
    apArg1->m0 = hkSignal2_Slot_vftable_hknpBodyId;
    return apArg1;
}
}   // namespace ns_hkSignal2_Slot_ctor_hknpBodyId_hkbnpPhysicsInterface

// @f4 0x1418d82b0  Havok/common/base/types/hkSignalSlots.hxx:23
namespace ns_hkSignal3_Slot_ctor {
struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
};

extern unsigned char hkSlot_vftable[];
extern unsigned char hkSignal3_Slot_vftable[];

Object* hkSignal3_Slot_ctor(Object* apArg1, void* _slots, void* object)
{
    apArg1->m0 = hkSlot_vftable;
    uintptr_t value = *(uintptr_t*)_slots;
    (&apArg1->m8)[0] = (void*)(value & 0xfffffffffffffffc);
    apArg1->m10 = object;
    uintptr_t low = *(uint32_t*)_slots & 3;
    *(uintptr_t*)_slots = low | (uintptr_t)apArg1;
    apArg1->m0 = hkSignal3_Slot_vftable;
    return apArg1;
}
}   // namespace ns_hkSignal3_Slot_ctor

// @f4 0x1418d82f0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:131
namespace ns_cleanUpHandlesInternal {
struct hknpBodyId { unsigned int m_serialAndIndex; };

template <class T>
class hkbnpRefCountedId : public hkReferencedObject {
public:
    T m_id;
};

typedef hkbnpRefCountedId<hknpBodyId> Handle;

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct HeapAllocator
{
    static hkMemoryAllocator& get(void*) { return hkContainerHeapAllocator_s_alloc; }
};

void cleanUpHandlesInternal(hkArray<Handle*, HeapAllocator>& referencedHandles, hkArray<Handle*, HeapAllocator>& newHandles)
{
    for (int i = 0; i < newHandles.getSize(); ++i) {
        Handle* handle = newHandles[i];
        if (handle->getReferenceCount() > 1) {
            handle->addReference();
            referencedHandles.pushBack(newHandles[i]);
        }
    }
    hkReferencedObject::removeReferences(newHandles.begin(), newHandles.getSize());
    newHandles.clear();
    for (int i = referencedHandles.getSize() - 1; i >= 0; --i) {
        Handle* handle = referencedHandles[i];
        if (handle->getReferenceCount() <= 1) {
            handle->removeReference();
            referencedHandles.removeAt(i);
        }
    }
}
}   // namespace ns_cleanUpHandlesInternal

// @f4 0x1418d8440  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:131
namespace ns_cleanUpHandlesInternal_hkbnpRefCountedId_hknpBodyId {


typedef hkbnpRefCountedId<hknpBodyId> Handle;

// src: PC_PDB_2019 0x1418d8440
void cleanUpHandlesInternal_hkbnpRefCountedId_hknpBodyId(hkArray<Handle*, hkContainerHeapAllocator>& referencedHandles, hkArray<Handle*, hkContainerHeapAllocator>& newHandles)
{
    for (int i = 0; i < newHandles.getSize(); ++i) {
        Handle* handle = newHandles[i];
        if (handle->getReferenceCount() > 1) {
            handle->addReference();
            referencedHandles.pushBack(newHandles[i]);
        }
    }
    hkReferencedObject::removeReferences(newHandles.begin(), newHandles.getSize());
    newHandles.clear();
    for (int i = referencedHandles.getSize() - 1; i >= 0; --i) {
        Handle* handle = referencedHandles[i];
        if (handle->getReferenceCount() <= 1) {
            handle->removeReference();
            referencedHandles.removeAt(i);
        }
    }
}
}   // namespace ns_cleanUpHandlesInternal_hkbnpRefCountedId_hknpBodyId

// @f4 0x1418d87f0  Havok/physics/physics/dynamics/body/hknpBodyManager.inl:276
namespace ns_hknpBodyManager_getProperty_hkLocalFrame {
// src: PC_PDB_2019 0x1418d87f0
struct hknpBodyId { unsigned int m_serial; };

struct PropBufferView {
    char pad0[8];
    unsigned int* m_bits;
    char pad1[8];
    unsigned int m_numBits;
    char pad2[4];
    char* m_data;
};

PropBufferView* hkMapBase_getWithDefault_ushort(void* map, unsigned short key, PropBufferView* def);

class hknpBodyManager {
public:
    char m_pad[0x48];
    char m_propertyMap[16];
public:
    hkLocalFrame** getProperty(hknpBodyId bodyId, unsigned short key) const;
};

hkLocalFrame** hknpBodyManager::getProperty(hknpBodyId bodyId, unsigned short key) const
{
    PropBufferView* buf = hkMapBase_getWithDefault_ushort((void*)m_propertyMap, key, 0);
    unsigned id = bodyId.m_serial;
    if (buf && buf->m_numBits > id) {
        int i = (int)id;
        if ((buf->m_bits[i >> 5] >> (i & 0x1f)) & 1) {
            return (hkLocalFrame**)(buf->m_data + (unsigned long long)id * 8);
        }
    }
    return 0;
}
}   // namespace ns_hknpBodyManager_getProperty_hkLocalFrame

// @f4 0x1418d8850  Havok/physics/physics/dynamics/body/hknpBodyManager.inl:276
namespace ns_hknpBodyManager_getProperty_hkSimplePropertyValue {
// src: PC_PDB_2019 0x1418d8850
struct hknpBodyId { unsigned int m_serial; };

struct PropBufferView {
    char pad0[8];
    unsigned int* m_bits;
    char pad1[8];
    unsigned int m_numBits;
    char pad2[4];
    char* m_data;
};

PropBufferView* hkMapBase_getWithDefault_ushort(void* map, unsigned short key, PropBufferView* def);

class hknpBodyManager {
public:
    char m_pad[0x48];
    char m_propertyMap[16];
public:
    hkSimplePropertyValue** getProperty(hknpBodyId bodyId, unsigned short key) const;
};

hkSimplePropertyValue** hknpBodyManager::getProperty(hknpBodyId bodyId, unsigned short key) const
{
    PropBufferView* buf = hkMapBase_getWithDefault_ushort((void*)m_propertyMap, key, 0);
    unsigned id = bodyId.m_serial;
    if (buf && buf->m_numBits > id) {
        int i = (int)id;
        if ((buf->m_bits[i >> 5] >> (i & 0x1f)) & 1) {
            return (hkSimplePropertyValue**)(buf->m_data + (unsigned long long)id * 8);
        }
    }
    return 0;
}
}   // namespace ns_hknpBodyManager_getProperty_hkSimplePropertyValue

// @f4 0x1418d88b0  Havok/physics/physics/dynamics/body/hknpBodyManager.inl:276
namespace ns_hknpBodyManager_getProperty_hkbnpStoredMotionInfo {
struct hknpBodyId
{
    uint32_t value;
};

struct hkbnpStoredMotionInfo
{
    uint8_t data[12];
};

struct PropertyBuffer
{
    uint8_t pad00[8];
    uint32_t* bits;
    uint8_t pad10[8];
    uint32_t count;
    uint8_t pad1c[4];
    hkbnpStoredMotionInfo* elements;
};

struct hkMapBase;

extern "C" PropertyBuffer* hkMapBase_getWithDefault_ushort(const hkMapBase* map, uint16_t key, PropertyBuffer* defaultValue);

class hknpBodyManager
{
public:
    template <typename T>
    T* getProperty(hknpBodyId bodyId, unsigned short key) const;
};

// src: PC_PDB_2019 0x1418d88b0
template <typename T>
T* hknpBodyManager::getProperty(hknpBodyId bodyId, unsigned short key) const
{
    PropertyBuffer* buffer = hkMapBase_getWithDefault_ushort((const hkMapBase*)(this + 0x48), key, 0);
    if (buffer != 0)
    {
        uint32_t index = bodyId.value;
        if (buffer->count > index)
        {
            uint32_t word = buffer->bits[(int64_t)(int32_t)index >> 5];
            if ((word >> (index & 31)) & 1)
                return &buffer->elements[index];
        }
    }
    return 0;
}

template hkbnpStoredMotionInfo* hknpBodyManager::getProperty<hkbnpStoredMotionInfo>(hknpBodyId bodyId, unsigned short key) const;
}   // namespace ns_hknpBodyManager_getProperty_hkbnpStoredMotionInfo

// @f4 0x1418d8910  Havok/physics/physics/dynamics/world/hknpWorldSignals.h:49
namespace ns_hknpWorldSignals_BodyCreatedSignal_implicitSubscribe {
struct Functor
{
    void (*unk00)();
    uint32_t unk08;
};

void hkbnpPhysicsInterface_onBodyCreatedSignal();
void hkSignal3_subscribe_hknpBodyCinfo(void* arg1, void* arg2, Functor functor, void* arg3);

void hknpWorldSignals_BodyCreatedSignal_implicitSubscribe(void* self, void* instance, void* slotname)
{
    Functor functor;
    functor.unk08 = 0;
    functor.unk00 = hkbnpPhysicsInterface_onBodyCreatedSignal;
    hkSignal3_subscribe_hknpBodyCinfo(self, instance, functor, slotname);
}
}   // namespace ns_hknpWorldSignals_BodyCreatedSignal_implicitSubscribe

// @f4 0x1418d8950  Havok/physics/physics/dynamics/world/hknpWorldSignals.h:61
namespace ns_hknpWorldSignals_BodyDestroyedSignal_implicitSubscribe {
extern uint8_t hkbnpPhysicsInterface_onBodyDestroyedSignal;

struct Context {
    void* data;
    uint32_t count;
};

void hkSignal2_subscribe_hknpBodyId_hkbnpPhysicsInterface(void* arg1, void* arg2, Context context, void* arg3);

void hknpWorldSignals_BodyDestroyedSignal_implicitSubscribe(void* self, void* instance, void* slotname)
{
    Context context;
    context.count = 0;
    context.data = &hkbnpPhysicsInterface_onBodyDestroyedSignal;
    hkSignal2_subscribe_hknpBodyId_hkbnpPhysicsInterface(self, instance, context, slotname);
}
}   // namespace ns_hknpWorldSignals_BodyDestroyedSignal_implicitSubscribe

// @f4 0x1418d8990  Havok/physics/physics/dynamics/world/hknpWorldSignals.h:121
namespace ns_hknpWorldSignals_ConstraintDestroyedSignal_implicitSubscribe {
struct ArgStruct {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern uint8_t hkbnpPhysicsInterface_onConstraintDestroyedSignal;

extern void hkSignal2_subscribe_hkHandle_hkbnpPhysicsInterface(void* first, void* second, ArgStruct third, void* fourth);

void hknpWorldSignals_ConstraintDestroyedSignal_implicitSubscribe(void* first, void* instance, void* slotname)
{
    ArgStruct arg;
    arg.unk08 = 0;
    arg.unk00 = &hkbnpPhysicsInterface_onConstraintDestroyedSignal;
    hkSignal2_subscribe_hkHandle_hkbnpPhysicsInterface(first, instance, arg, slotname);
}
}   // namespace ns_hknpWorldSignals_ConstraintDestroyedSignal_implicitSubscribe

// @f4 0x1418d89d0  Havok/common/serialize/util/hkSerializeUtil.inl:11
namespace ns_hkSerializeUtil_loadObject_hkLocalFrame {
struct StreamReader;
struct ErrorDetails;
struct Class;
struct LocalFrame;

struct LoadOptions {
    uint32_t m_storage;
    uint64_t m_classNameReg;
    uint64_t m_typeInfoReg;
};

struct hkObjectResource;

struct ResourceVTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void (*unk18)(hkObjectResource* resource);
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    LocalFrame* (*unk48)(hkObjectResource* resource, const char* name, void* context);
};

struct RefCount {
    uint16_t count;
    uint16_t flags;
};

struct hkObjectResource {
    ResourceVTable* vtable;
    RefCount refCount;
};

struct GlobalObject;

struct GlobalVTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* (*unk20)(GlobalObject* global);
};

struct GlobalObject {
    GlobalVTable* vtable;
};

extern GlobalObject* hkSingleton_hkBuiltinTypeRegistry_s_instance;

hkObjectResource* hkSerializeUtil_loadOnHeap_hkStreamReader(StreamReader* reader, ErrorDetails* errorOut, LoadOptions options);
Class const& hkLocalFrame_staticClass();
char const* hkClass_getName(Class const* cls);

// src: PC_PDB_2019 0x1418d89d0
LocalFrame* hkSerializeUtil_loadObject_hkLocalFrame(StreamReader* reader, ErrorDetails* errorOut)
{
    LocalFrame* object = 0;
    LoadOptions options;
    options.m_storage = 0;
    options.m_classNameReg = 0;
    options.m_typeInfoReg = 0;

    hkObjectResource* resource = hkSerializeUtil_loadOnHeap_hkStreamReader(reader, errorOut, options);
    if (resource != 0) {
        GlobalObject* global = hkSingleton_hkBuiltinTypeRegistry_s_instance;
        void* context = global->vtable->unk20(global);
        ResourceVTable* vtable = resource->vtable;
        char const* name = hkClass_getName(&hkLocalFrame_staticClass());
        object = vtable->unk48(resource, name, context);

        if (resource->refCount.flags != 0) {
            uint32_t oldCount;
            uint32_t newCount;
            do {
                oldCount = *(uint32_t*)&resource->refCount;
                newCount = (oldCount & 0xffff0000u) | ((oldCount - 1u) & 0xffffu);
            } while (_InterlockedCompareExchange((long*)&resource->refCount, (long)newCount, (long)oldCount) != (long)oldCount);

            if ((uint16_t)newCount == 0)
                resource->vtable->unk18(resource);
        }
    }
    return object;
}
}   // namespace ns_hkSerializeUtil_loadObject_hkLocalFrame

// @f4 0x1418d8b20  Havok/physics/physics/dynamics/world/hknpWorld.inl:431
namespace ns_hknpWorld_setBodyProperty_hkSimplePropertyValue {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0


struct hknpThreadSafetyCheck {
    uint8_t unk00[8];
};

struct hknpBodyManager {
    uint8_t unk00[0x680];
};

void hknpThreadSafetyCheck_acquireWriteAccess(hknpThreadSafetyCheck* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(hknpThreadSafetyCheck* check) throw();
void hknpBodyManager_setProperty_hkSimplePropertyValue(hknpBodyManager* manager, hknpBodyId id, unsigned short key, const float& value) throw();

struct hknpWorld {
    uint8_t unk00[0x10];
    hknpBodyManager m_bodyManager;
    hknpThreadSafetyCheck m_threadSafetyCheck;
    void hknpWorld_setBodyProperty_hkSimplePropertyValue(hknpBodyId bodyId, unsigned short key, const float& value);
};

struct WriteGuard {
    hknpThreadSafetyCheck& check;
    WriteGuard(hknpThreadSafetyCheck& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

void hknpWorld::hknpWorld_setBodyProperty_hkSimplePropertyValue(hknpBodyId bodyId, unsigned short key, const float& value)
{
    WriteGuard guard(m_threadSafetyCheck);
    hknpBodyManager_setProperty_hkSimplePropertyValue(&m_bodyManager, bodyId, key, value);
}
}   // namespace ns_hknpWorld_setBodyProperty_hkSimplePropertyValue

// @f4 0x1418d8b90  Havok/physics/physics/dynamics/world/hknpWorld.inl:431
namespace ns_hknpWorld_setBodyProperty_hkbnpStoredMotionInfo {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0


struct hknpThreadSafetyCheck {
    uint8_t unk00[8];
};

struct hknpBodyManager {
    uint8_t unk00[0x680];
};

void hknpThreadSafetyCheck_acquireWriteAccess(hknpThreadSafetyCheck* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(hknpThreadSafetyCheck* check) throw();
void hknpBodyManager_setProperty_hkbnpStoredMotionInfo(hknpBodyManager* manager, hknpBodyId id, unsigned short key, const float& value) throw();

struct hknpWorld {
    uint8_t unk00[0x10];
    hknpBodyManager m_bodyManager;
    hknpThreadSafetyCheck m_threadSafetyCheck;
    void hknpWorld_setBodyProperty_hkbnpStoredMotionInfo(hknpBodyId bodyId, unsigned short key, const float& value);
};

struct WriteGuard {
    hknpThreadSafetyCheck& check;
    WriteGuard(hknpThreadSafetyCheck& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

void hknpWorld::hknpWorld_setBodyProperty_hkbnpStoredMotionInfo(hknpBodyId bodyId, unsigned short key, const float& value)
{
    WriteGuard guard(m_threadSafetyCheck);
    hknpBodyManager_setProperty_hkbnpStoredMotionInfo(&m_bodyManager, bodyId, key, value);
}
}   // namespace ns_hknpWorld_setBodyProperty_hkbnpStoredMotionInfo

// @f4 0x1418d8c00  Havok/physics/physics/dynamics/body/hknpBodyManager.inl:244
namespace ns_hknpBodyManager_setProperty_hkLocalFrame {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;
typedef unsigned int hkBool32;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

class hkBitField
{
public:
    void set(int index) { m_words.m_data[index >> 5] |= 1 << (index & 31); }

    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};





struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkLocalFrame : public hkReferencedObject
{
};

struct hkSimplePropertyValue
{
    hkUint64 m_data;
};

class hknpBody;
class hknpWorld;
class hknpMotionManager;

class hknpBodyManager
{
public:
    // Per-body property storage of one property key: occupancy bits + one value slot per body.
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    // Sets property `key` of body `id`, growing (or creating) the key's buffer as needed.
    // src: PC_PDB_2019 0x1418d8c00
    template<typename T>
    void setProperty(hknpBodyId bodyId, hkUint16 key, const T& value)
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
        {
            buffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), 0);
            m_propertyMap.insert(key, buffer);
        }
        else if (bodyId.value() >= static_cast<unsigned int>(buffer->m_occupancy.m_numBits))
        {
            PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), buffer);
            PropertyBuffer::destruct(buffer);
            buffer = newBuffer;
            m_propertyMap.insert(key, buffer);
        }
        buffer->m_occupancy.set(bodyId.value());
        static_cast<T*>(buffer->m_properties)[bodyId.value()] = value;
    }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    char m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<int, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<void*, hkContainerHeapAllocator> m_bodyNames;
    hkMap<hkUint16, PropertyBuffer*> m_propertyMap;
};

template void hknpBodyManager::setProperty<hkLocalFrame*>(hknpBodyId id, hkUint16 key, hkLocalFrame* const& value);
}   // namespace ns_hknpBodyManager_setProperty_hkLocalFrame

// @f4 0x1418d8ce0  Havok/physics/physics/dynamics/body/hknpBodyManager.inl:244
namespace ns_hknpBodyManager_setProperty_hkSimplePropertyValue {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;
typedef unsigned int hkBool32;



template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

class hkBitField
{
public:
    void set(int index) { m_words.m_data[index >> 5] |= 1 << (index & 31); }

    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};





struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};


struct hkSimplePropertyValue
{
    hkUint64 m_data;
};

class hknpBody;
class hknpWorld;
class hknpMotionManager;

class hknpBodyManager
{
public:
    // Per-body property storage of one property key: occupancy bits + one value slot per body.
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    // Sets property `key` of body `id`, growing (or creating) the key's buffer as needed.
    // src: PC_PDB_2019 0x1418d8ce0
    template<typename T>
    void setProperty(hknpBodyId bodyId, hkUint16 key, const T& value)
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
        {
            buffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), 0);
            m_propertyMap.insert(key, buffer);
        }
        else if (bodyId.value() >= static_cast<unsigned int>(buffer->m_occupancy.m_numBits))
        {
            PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), buffer);
            PropertyBuffer::destruct(buffer);
            buffer = newBuffer;
            m_propertyMap.insert(key, buffer);
        }
        buffer->m_occupancy.set(bodyId.value());
        static_cast<T*>(buffer->m_properties)[bodyId.value()] = value;
    }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    char m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<int, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<void*, hkContainerHeapAllocator> m_bodyNames;
    hkMap<hkUint16, PropertyBuffer*> m_propertyMap;
};

template void hknpBodyManager::setProperty<hkSimplePropertyValue>(hknpBodyId id, hkUint16 key, const hkSimplePropertyValue& value);
}   // namespace ns_hknpBodyManager_setProperty_hkSimplePropertyValue

// @f4 0x1418d8dc0  Havok/physics/physics/dynamics/body/hknpBodyManager.inl:244
namespace ns_hknpBodyManager_setProperty_hkbnpStoredMotionInfo {
// src: PC_PDB_2019 0x1418d8dc0
class hkMemoryAllocator { public: virtual void v0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hknpBodyManager;
#pragma pack(push, 2)
struct hkbnpStoredMotionInfo {
    unsigned char a;
    unsigned char pad;
    unsigned short b, c, d, e, f;
};
#pragma pack(pop)
template<class K, class V, class Ops> class hkMapBase {
public:
    V getWithDefault(K key, V def) const;
    unsigned int insert(hkMemoryAllocator& a, K key, V v);
};

class hknpBodyManager {
public:
    struct PropertyBuffer {
        static PropertyBuffer* construct(int elemSize, int capacity, const PropertyBuffer* old);
        static void destruct(PropertyBuffer* p);
        char pad0[8];
        unsigned int* bitmap;
        char pad1[8];
        unsigned int count;
        char pad2[4];
        hkbnpStoredMotionInfo* data;
    };
    char pad0[0x1c];
    unsigned int bodiesCap;
    char pad1[0x48 - 0x20];
    hkMapBase<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short> > propertyMap;
};
typedef hknpBodyManager::PropertyBuffer PropertyBuffer;

void hknpBodyManager_setProperty_hkbnpStoredMotionInfo(hknpBodyManager* self, hknpBodyId bodyId, unsigned short key, const hkbnpStoredMotionInfo* value)
{
    PropertyBuffer* pb = self->propertyMap.getWithDefault(key, 0);
    if (!pb) {
        pb = PropertyBuffer::construct(12, self->bodiesCap & 0x3fffffff, 0);
        self->propertyMap.insert(hkContainerHeapAllocator_s_alloc, key, pb);
    } else if (bodyId.m_value >= pb->count) {
        PropertyBuffer* n = PropertyBuffer::construct(12, self->bodiesCap & 0x3fffffff, pb);
        PropertyBuffer::destruct(pb);
        pb = n;
        self->propertyMap.insert(hkContainerHeapAllocator_s_alloc, key, pb);
    }
    int id = (int)bodyId.m_value;
    pb->bitmap[id >> 5] |= 1u << (id & 31);
    hkbnpStoredMotionInfo* dst = &pb->data[bodyId.m_value];
    dst->a = value->a;
    dst->b = value->b;
    dst->c = value->c;
    dst->d = value->d;
    dst->e = value->e;
    dst->f = value->f;
}
}   // namespace ns_hknpBodyManager_setProperty_hkbnpStoredMotionInfo

// @f4 0x1418d8ed0  Havok/common/serialize/resource/hkObjectResource.h:43
namespace ns_hkObjectResource_stealContents_hkLocalFrame {
struct hkBuiltinTypeRegistry;
struct hkObjectResource;
struct Object3;

struct hkBuiltinTypeRegistry
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void* getTypeInfoRegistry();
};

struct hkObjectResource
{
    Object3* m0; // +0x0
    void stealContents();
};

struct Object3
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};

extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;
void* hkClass_getName(void*);
void* hkLocalFrame_staticClass();

void hkObjectResource::stealContents()
{
    void* result = hkSingleton_hkBuiltinTypeRegistry_s_instance->getTypeInfoRegistry();
    Object3* value2 = m0;
    void* result2 = hkLocalFrame_staticClass();
    void* result3 = hkClass_getName(result2);
    ((void (*)(void*, void*, void*))value2->m48)(this, result3, result);
}
}   // namespace ns_hkObjectResource_stealContents_hkLocalFrame

// @f4 0x1418d8f30  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal3_subscribe_hknpBodyCinfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkSlot_vftable[];
extern unsigned char hkSignal3_MemberSlot_vftable_hknpBodyCinfo[];

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;


struct hkUptr2 { hkUptr x; hkUptr y; };

struct hkMemberSlotStub {
    void** m_vft;
    hkUptr m_objRef;
    hkUptr volatile m_member;
    float m_event[4];
};

void* hkSignal3_subscribe_hknpBodyCinfo(void* owner, hkUptr object, hkUptr2 const& method)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x28));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        __m128 ev = _mm_loadu_ps(reinterpret_cast<float const*>(&method));
        p->m_vft = reinterpret_cast<void**>(hkSlot_vftable);
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);
        p->m_objRef = objRef;
        p->m_member = object;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_vft = reinterpret_cast<void**>(hkSignal3_MemberSlot_vftable_hknpBodyCinfo);
        _mm_storeu_ps(p->m_event, ev);
        return p;
    }
    return 0;
}
}   // namespace ns_hkSignal3_subscribe_hknpBodyCinfo

// @f4 0x1418d8fc0  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_hkHandle_hkbnpPhysicsInterface {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkSlot_vftable[];
extern unsigned char hkSignal2_MemberSlot_vftable_hknpWorld_hkHandle_uint_2_hknpConstraintIdDiscriminant_hkbnpPhysicsInterface[];

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;


struct hkUptr2 { hkUptr x; hkUptr y; };

struct hkMemberSlotStub {
    void** m_vft;
    hkUptr m_objRef;
    hkUptr volatile m_member;
    float m_event[4];
};

void* hkSignal2_subscribe_hkHandle_hkbnpPhysicsInterface(void* owner, hkUptr object, hkUptr2 const& method)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x28));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        __m128 ev = _mm_loadu_ps(reinterpret_cast<float const*>(&method));
        p->m_vft = reinterpret_cast<void**>(hkSlot_vftable);
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);
        p->m_objRef = objRef;
        p->m_member = object;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_vft = reinterpret_cast<void**>(hkSignal2_MemberSlot_vftable_hknpWorld_hkHandle_uint_2_hknpConstraintIdDiscriminant_hkbnpPhysicsInterface);
        _mm_storeu_ps(p->m_event, ev);
        return p;
    }
    return 0;
}
}   // namespace ns_hkSignal2_subscribe_hkHandle_hkbnpPhysicsInterface

// @f4 0x1418d9050  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_hknpBodyId_hkbnpPhysicsInterface {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkSlot_vftable[];
extern unsigned char hkSignal2_MemberSlot_vftable_hknpBodyId_hkbnpPhysicsInterface[];

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;


struct hkUptr2 { hkUptr x; hkUptr y; };

struct hkMemberSlotStub {
    void** m_vft;
    hkUptr m_objRef;
    hkUptr volatile m_member;
    float m_event[4];
};

void* hkSignal2_subscribe_hknpBodyId_hkbnpPhysicsInterface(void* owner, hkUptr object, hkUptr2 const& method)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x28));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        __m128 ev = _mm_loadu_ps(reinterpret_cast<float const*>(&method));
        p->m_vft = reinterpret_cast<void**>(hkSlot_vftable);
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);
        p->m_objRef = objRef;
        p->m_member = object;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_vft = reinterpret_cast<void**>(hkSignal2_MemberSlot_vftable_hknpBodyId_hkbnpPhysicsInterface);
        _mm_storeu_ps(p->m_event, ev);
        return p;
    }
    return 0;
}
}   // namespace ns_hkSignal2_subscribe_hknpBodyId_hkbnpPhysicsInterface

// @f4 0x1418d92e0  Havok/physics/physics/collide/filter/group/hknpGroupCollisionFilter.inl:13
namespace ns_hknpGroupCollisionFilterBase_ctor_hkbnpPhysicsInterface {
extern uint8_t hknpGroupCollisionFilterBase_vftable;

uint8_t * hknpGroupCollisionFilterBase_ctor_hkbnpPhysicsInterface(uint8_t *self)
{
    int64_t v1;
    uint8_t *v2;

    *(uint32_t *)(self + 8) = 0xffff0001;
    self[0x10] = (uint8_t)0x0;
    *(uint32_t *)(self + 0x20) = 0;
    *(uint8_t ***)self = (uint8_t **)(&hknpGroupCollisionFilterBase_vftable);
    v2 = self + 0x24;
    for (v1 = 0x20; v1 != 0; v1 = v1 + -1) {
        *(uint32_t *)v2 = 0xffffffff;
        v2 = v2 + 4;
    }
    return self;
}
}   // namespace ns_hknpGroupCollisionFilterBase_ctor_hkbnpPhysicsInterface

// @f4 0x1418d93b0
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpCharacterProxyCinfo_ctor_hkbnpPhysicsInterface {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;



class hknpWorld;

// The settings a character proxy is made from.  src: PC_PDB_2019 (class name, field names and types of 0x1418d93b0)
class hknpCharacterProxyCinfo : public hkReferencedObject {
public:
    // The game's copy is the one the compiler writes: every member in order.  src: PC_PDB_2019 0x1418d93b0
    hknpCharacterProxyCinfo(const hknpCharacterProxyCinfo& other);

    hkVector4f m_position;                    // +10
    hkQuaternionf m_orientation;              // +20
    hkVector4f m_velocity;                    // +30
    float m_dynamicFriction;                  // +40
    float m_staticFriction;                   // +44
    float m_keepContactTolerance;             // +48
    hkVector4f m_up;                          // +50
    const hknpShape* m_shape;                 // +60
    unsigned __int64 m_userData;              // +68
    hknpWorld* m_world;                       // +70
    unsigned int m_collisionFilterInfo;       // +78
    float m_keepDistance;                     // +7C
    float m_contactAngleSensitivity;          // +80
    unsigned int m_userPlanes;                // +84
    float m_maxCharacterSpeedForSolver;       // +88
    float m_characterStrength;                // +8C
    float m_characterMass;                    // +90
    float m_maxSlope;                         // +94
    float m_penetrationRecoverySpeed;         // +98
    int m_maxCastIterations;                  // +9C
    hkBool m_refreshManifoldInCheckSupport;   // +A0
    hkBool m_presenceInWorld;                 // +A1
};

// src: PC_PDB_2019 0x1418d93b0
hknpCharacterProxyCinfo::hknpCharacterProxyCinfo(const hknpCharacterProxyCinfo& other) :
    hkReferencedObject(other), m_position(other.m_position), m_orientation(other.m_orientation),
    m_velocity(other.m_velocity), m_dynamicFriction(other.m_dynamicFriction), m_staticFriction(other.m_staticFriction),
    m_keepContactTolerance(other.m_keepContactTolerance), m_up(other.m_up), m_shape(other.m_shape),
    m_userData(other.m_userData), m_world(other.m_world), m_collisionFilterInfo(other.m_collisionFilterInfo),
    m_keepDistance(other.m_keepDistance), m_contactAngleSensitivity(other.m_contactAngleSensitivity),
    m_userPlanes(other.m_userPlanes), m_maxCharacterSpeedForSolver(other.m_maxCharacterSpeedForSolver),
    m_characterStrength(other.m_characterStrength), m_characterMass(other.m_characterMass), m_maxSlope(other.m_maxSlope),
    m_penetrationRecoverySpeed(other.m_penetrationRecoverySpeed), m_maxCastIterations(other.m_maxCastIterations),
    m_refreshManifoldInCheckSupport(other.m_refreshManifoldInCheckSupport), m_presenceInWorld(other.m_presenceInWorld)
{
}
}   // namespace ns_hknpCharacterProxyCinfo_ctor_hkbnpPhysicsInterface
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1418d94a0
struct Cinfo {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30[0x10];
    uint8_t unk40[0x10];
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint8_t unk64;
    uint8_t unk65;
    uint8_t unk66[0xa];
    uint8_t unk70[0x10];
    uint32_t unk80;
    uint32_t unk84;
    uint32_t unk88;
    uint32_t unk8c;
    uint32_t unk90;
};

extern void* hknpCharacterRigidBodyCinfo_vftable;

Cinfo* hknpCharacterRigidBodyCinfo_ctor_hkbnpPhysicsInterface(Cinfo* self, const Cinfo* src)
{
    self->unk08 = 0xffff0001;
    self->vtable = &hknpCharacterRigidBodyCinfo_vftable;
    self->unk10 = src->unk10;
    self->unk18 = src->unk18;
    self->unk20 = src->unk20;
    __m128 v0 = _mm_load_ps((const float*)&src->unk30[0]);
    _mm_storeu_ps((float*)&self->unk30[0], v0);
    __m128 v1 = _mm_load_ps((const float*)&src->unk40[0]);
    _mm_storeu_ps((float*)&self->unk40[0], v1);
    self->unk50 = src->unk50;
    self->unk54 = src->unk54;
    self->unk58 = src->unk58;
    self->unk5c = src->unk5c;
    self->unk60 = src->unk60;
    self->unk64 = src->unk64;
    self->unk65 = src->unk65;
    __m128 v2 = _mm_load_ps((const float*)&src->unk70[0]);
    _mm_storeu_ps((float*)&self->unk70[0], v2);
    self->unk80 = src->unk80;
    self->unk84 = src->unk84;
    self->unk88 = src->unk88;
    self->unk8c = src->unk8c;
    self->unk90 = src->unk90;
    return self;
}

// @f4 0x1418d9550  Havok/physics/physics/collide/filter/group/hknpGroupCollisionFilter.h:165
namespace ns_hknpGroupCollisionFilter_ctor_hkbnpPhysicsInterface {
struct hknpGroupCollisionFilter;

struct hknpGroupCollisionFilter
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m_type; // +0x10
};

extern unsigned char hknpGroupCollisionFilter_vftable[];
void hknpGroupCollisionFilterBase_ctor_hkbnpPhysicsInterface(void*);

void* hknpGroupCollisionFilter_ctor_hkbnpPhysicsInterface(hknpGroupCollisionFilter* apArg1)
{
    hknpGroupCollisionFilterBase_ctor_hkbnpPhysicsInterface(apArg1);
    apArg1->m0 = hknpGroupCollisionFilter_vftable;
    apArg1->m_type = 2;
    return apArg1;
}
}   // namespace ns_hknpGroupCollisionFilter_ctor_hkbnpPhysicsInterface

// @f4 0x1418d95d0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkbnpRefCountedId {
// src: PC_PDB_2019 0x140060630 (twin 0x1418d95d0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkbnpRefCountedId

// @f4 0x1418d9630  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbnpRefCountedId_hknpBodyId_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418d9630)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbnpRefCountedId_hknpBodyId_hkContainerHeapAllocator_dtor

// @f4 0x1418d96b0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkTaskQueue_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkTaskQueue_dtor

// @f4 0x1418d9710  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkThreadPool_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkThreadPool_dtor

// @f4 0x1418d9770  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpGroupCollisionFilter_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hknpGroupCollisionFilter_dtor

// @f4 0x1418d9880  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal3_MemberSlot_operator_new_hknpBodyCinfo {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkSignal3_MemberSlot_operator_new_hknpBodyCinfo(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace ns_hkSignal3_MemberSlot_operator_new_hknpBodyCinfo

// @f4 0x1418d98b0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_hkHandle_hkbnpPhysicsInterface {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkSignal2_MemberSlot_operator_new_hkHandle_hkbnpPhysicsInterface(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_hkHandle_hkbnpPhysicsInterface

// @f4 0x1418d98e0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_hknpBodyId_hkbnpPhysicsInterface {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkSignal2_MemberSlot_operator_new_hknpBodyId_hkbnpPhysicsInterface(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_hknpBodyId_hkbnpPhysicsInterface

// @f4 0x1418d9910  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.h:29
namespace ns_hkbnpRefCountedId_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbnpRefCountedId_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbnpRefCountedId_operator_new

// @f4 0x1418d9940  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.h:29
namespace ns_hkbnpRefCountedId_hknpBodyId_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbnpRefCountedId_hknpBodyId_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbnpRefCountedId_hknpBodyId_operator_new

// @f4 0x1418d9970  Havok/common/base/container/blockstream/allocator/fixed/hkFixedBlockStreamAllocator.h:21
namespace ns_hkFixedBlockStreamAllocator_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkFixedBlockStreamAllocator_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkFixedBlockStreamAllocator_operator_new

// @f4 0x1418d99a0  Havok/behavior/physicsbridge/charactercontroller/proxy/hkbnpCharacterProxyController.h:20
namespace ns_hkbnpCharacterProxyController_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbnpCharacterProxyController_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbnpCharacterProxyController_operator_new

// @f4 0x1418d99d0  Havok/behavior/physicsbridge/charactercontroller/rigidbody/hkbnpCharacterRigidBodyController.h:20
namespace ns_hkbnpCharacterRigidBodyController_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbnpCharacterRigidBodyController_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbnpCharacterRigidBodyController_operator_new

// @f4 0x1418d9a00  Havok/behavior/physicsbridge/ragdollcontroller/powered/hkbnpRagdollPoweredConstraintController.h:25
namespace ns_hkbnpRagdollPoweredConstraintController_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbnpRagdollPoweredConstraintController_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbnpRagdollPoweredConstraintController_operator_new

// @f4 0x1418d9a30  Havok/behavior/physicsbridge/ragdollcontroller/rigidbody/hkbnpRagdollRigidBodyController.h:23
namespace ns_hkbnpRagdollRigidBodyController_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbnpRagdollRigidBodyController_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbnpRagdollRigidBodyController_operator_new

// @f4 0x1418d9a60  Havok/physics/physics/collide/filter/group/hknpGroupCollisionFilter.h:162
namespace ns_hknpGroupCollisionFilter_operator_new_hkbnpPhysicsInterface {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hknpGroupCollisionFilter_operator_new_hkbnpPhysicsInterface(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hknpGroupCollisionFilter_operator_new_hkbnpPhysicsInterface

// @f4 0x1418d9a90  Havok/physics/physics/dynamics/world/hknpWorld.h:137
namespace ns_hknpWorld_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hknpWorld_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hknpWorld_operator_new

// @f4 0x1418d9ac0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal3_MemberSlot_operator_delete_hknpBodyCinfo {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

void hkSignal3_MemberSlot_operator_delete_hknpBodyCinfo(void* p)
{
    if (p != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, p, 0x28);
    }
}
}   // namespace ns_hkSignal3_MemberSlot_operator_delete_hknpBodyCinfo

// @f4 0x1418d9b00  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_hkHandle_hkbnpPhysicsInterface {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

void hkSignal2_MemberSlot_operator_delete_hkHandle_hkbnpPhysicsInterface(void* p)
{
    if (p != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, p, 0x28);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_hkHandle_hkbnpPhysicsInterface

// @f4 0x1418d9b40  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_hknpBodyId_hkbnpPhysicsInterface {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

void hkSignal2_MemberSlot_operator_delete_hknpBodyId_hkbnpPhysicsInterface(void* p)
{
    if (p != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, p, 0x28);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_hknpBodyId_hkbnpPhysicsInterface

// @f4 0x1418d9b80  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.h:29
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbnpRefCountedId_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418d9bd0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.h:29
namespace ns_hkbnpRefCountedId_hknpBodyId_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbnpRefCountedId_hknpBodyId_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbnpRefCountedId_hknpBodyId_operator_delete

// @f4 0x1418d9c20  Havok/physics/physics/collide/filter/group/hknpGroupCollisionFilter.h:87
namespace ns_hknpGroupCollisionFilterBase_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpGroupCollisionFilterBase_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hknpGroupCollisionFilterBase_operator_delete

// @f4 0x1418d9c70  Havok/common/base/types/hkSignalSlots.hxx:19
namespace ns_hkSignal3_Slot_operator_delete_hknpBodyCinfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void hkSignal3_Slot_operator_delete_hknpBodyCinfo(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSignal3_Slot_operator_delete_hknpBodyCinfo

// @f4 0x1418d9cb0  Havok/behavior/utilities/physics/interface/hkbPhysicsInterface.h:33
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbPhysicsInterface_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418d9d00  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.h:54
namespace ns_hkbnpPhysicsInterface_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbnpPhysicsInterface_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbnpPhysicsInterface_operator_delete

// @f4 0x1418d9d50  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxyCinfo.h:26
namespace ns_hknpCharacterProxyCinfo_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpCharacterProxyCinfo_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hknpCharacterProxyCinfo_operator_delete

// @f4 0x1418d9da0  Havok/physics/physics/extensions/charactercontrol/rigidbody/hknpCharacterRigidBodyCinfo.h:24
namespace ns_hknpCharacterRigidBodyCinfo_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpCharacterRigidBodyCinfo_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hknpCharacterRigidBodyCinfo_operator_delete

// @f4 0x1418d9df0  Havok/physics/physics/collide/filter/group/hknpGroupCollisionFilter.h:162
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpGroupCollisionFilter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418d9e40  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkTaskQueue_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418d9e40
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkTaskQueue_operator_assign

// @f4 0x1418d9ed0  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkThreadPool_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418d9ed0
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkThreadPool_operator_assign

// @f4 0x1418d9f60  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hknpWorld_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418d9f60
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hknpWorld_operator_assign

// @f4 0x1418da120
namespace ns_hkSignal3_MemberSlot_scalar_deleting_dtor_hknpBodyCinfo {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhkbnpPhysicsInterface; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhkbnpPhysicsInterface(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal3_MemberSlot_scalar_deleting_dtor_hknpBodyCinfo

// @f4 0x1418da160
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hkHandle_hkbnpPhysicsInterface {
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
void* hkSignal2_MemberSlot_scalar_deleting_dtor_hkbnpPhysicsInterface(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x28);
    }
    return self;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hkHandle_hkbnpPhysicsInterface

// @f4 0x1418da1a0
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpBodyId_hkbnpPhysicsInterface {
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
void* hkSignal2_MemberSlot_scalar_deleting_dtor_hknpBodyId_hkbnpPhysicsInterface(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x28);
    }
    return self;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpBodyId_hkbnpPhysicsInterface

// @f4 0x1418da1e0
namespace ns_hkbnpRefCountedId_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // memory router TLS slot





class RefCountedId : public hkReferencedObject
{
public:
    ~RefCountedId() { uint32_t* p = &id; *p = 0x7fffffff; }
    void* hkbnpRefCountedId_scalar_deleting_dtor(uint32_t flags);
    uint32_t id;            // 0x10
};

void* RefCountedId::hkbnpRefCountedId_scalar_deleting_dtor(uint32_t flags)
{
    this->RefCountedId::~RefCountedId();
    if (flags & 1)
        operator delete(this, sizeof(RefCountedId));
    return this;
}
}   // namespace ns_hkbnpRefCountedId_scalar_deleting_dtor

// @f4 0x1418da250
namespace ns_hkbnpRefCountedId_hknpBodyId_scalar_deleting_dtor {
struct Object;
struct Object2;
struct hkMemoryAllocator;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int, unsigned char);

Object* hkbnpRefCountedId_hknpBodyId_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m10 = 0x7fffffff;
    (&apArg1->m0)[0] = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        int value = 0x18;
        if (apArg1->ma != 0xffff)
        {
            value = apArg1->ma;
        }
        ((TlsGetValue(hkMemoryRouter_s_memoryRouter, apArg2))->m58)->blockFree(apArg1, value);
    }
    return apArg1;
}
}   // namespace ns_hkbnpRefCountedId_hknpBodyId_scalar_deleting_dtor

// @f4 0x1418da2c0
namespace ns_hknpGroupCollisionFilterBase_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpGroupCollisionFilterBase_scalar_deleting_dtor

// @f4 0x1418da320
namespace ns_hkSignal3_Slot_scalar_deleting_dtor_hknpBodyCinfo {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal3HknpWorldHknpBodyCinfoConstHknpBodyIdSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal3HknpWorldHknpBodyCinfoConstHknpBodyIdSlot(void* object, uint32_t flags) {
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
}   // namespace ns_hkSignal3_Slot_scalar_deleting_dtor_hknpBodyCinfo

// @f4 0x1418da360
namespace ns_hkbPhysicsInterface_scalar_deleting_dtor {
extern void* hkaRaycastInterface_vftable;
extern void* hkBaseObject_vftable;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (__stdcall* imp_TlsGetValue)(DWORD);

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t size);
};

struct TlsData
{
    char pad00[0x58];
    hkMemoryAllocator* allocator58;
};

struct hkbPhysicsInterface
{
    void* vtable00;
    uint16_t unk08;
    uint16_t size0a;
    uint32_t unk0c;
    void* vtable10;
};

hkbPhysicsInterface* hkbPhysicsInterface_scalar_deleting_dtor(hkbPhysicsInterface* object, uint8_t shouldFree)
{
    object->vtable10 = &hkaRaycastInterface_vftable;
    object->vtable00 = &hkBaseObject_vftable;

    if (shouldFree & 1)
    {
        uint32_t size = 0x18;
        if (object->size0a != 0xffff)
            size = object->size0a;

        TlsData* tls = (TlsData*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->allocator58->blockFree(object, size);
    }

    return object;
}
}   // namespace ns_hkbPhysicsInterface_scalar_deleting_dtor

// @f4 0x1418da3d0
namespace ns_hkbnpPhysicsInterface_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbnpPhysicsInterface_dtor(void* self);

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
    hkbnpPhysicsInterface_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbnpPhysicsInterface_scalar_deleting_dtor

// @f4 0x1418da430
namespace ns_hknpCharacterProxyCinfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpCharacterProxyCinfo_scalar_deleting_dtor

// @f4 0x1418da490
namespace ns_hknpCharacterRigidBodyCinfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpCharacterRigidBodyCinfo_scalar_deleting_dtor

// @f4 0x1418da4f0
namespace ns_hknpGroupCollisionFilter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpGroupCollisionFilter_scalar_deleting_dtor

// @f4 0x1418da550  Havok/common/base/container/array/hkarray.inl:169
struct HavokAllocator
{
    virtual ~HavokAllocator();
    virtual void* BlockAllocate(int size);
    virtual void* BufferAllocate(int& size);
    virtual void BufferFree(void* buffer, int size);
    virtual void BlockFree(void* block, int size);
};

struct HavokPointerArray
{
    void** data;
    int32_t size;
    int32_t capacityAndFlags;

    void hkArrayBase_clearAndDeallocate_hkbnpRefCountedId(HavokAllocator& allocator);
};

void HavokPointerArray::hkArrayBase_clearAndDeallocate_hkbnpRefCountedId(HavokAllocator& allocator)
{
    const int32_t flags = capacityAndFlags;
    size = 0;
    if (flags >= 0)
        allocator.BlockFree(data, (flags & 0x3fffffff) * sizeof(*data));

    data = 0;
    capacityAndFlags = INT32_MIN;
}

// @f4 0x1418da5b0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbnpRefCountedId_hknpBodyId_clearAndDeallocate {

// Havok array of pointers (hkArray<T*>).
struct hkPointerArray
{
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void** m_data;
    int m_size;               // 0x08
    int m_capacityAndFlags;   // 0x0c

    void hkArrayBase_hkbnpRefCountedId_hknpBodyId_clearAndDeallocate(hkMemoryAllocator& allocator);
};

// Empties the array and returns its buffer to the allocator unless the buffer is not owned.
void hkPointerArray::hkArrayBase_hkbnpRefCountedId_hknpBodyId_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * (int)sizeof(void*));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkbnpRefCountedId_hknpBodyId_clearAndDeallocate

// @f4 0x1418da670  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_pushBack_hkbnpRefCountedId {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack_hkbnpRefCountedId(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack_hkbnpRefCountedId(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_pushBack_hkbnpRefCountedId

// @f4 0x1418da6c0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbnpRefCountedId_hknpBodyId_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkbnpRefCountedId_hknpBodyId_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkbnpRefCountedId_hknpBodyId_pushBack(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_hkbnpRefCountedId_hknpBodyId_pushBack

// @f4 0x1418da730  Havok/physics/physics/dynamics/world/hknpStepInput.inl:19
class DispatchInterface_14 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};

void hknpStepInput_calcNumberOfThreads(uint64_t self, uint64_t threadPool)
{
    if (!(threadPool == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(threadPool);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface_14*>(threadPool)->Invoke();
        *reinterpret_cast<uint32_t*>(self + 0x14) = 0;
        *reinterpret_cast<uint32_t*>(self + 0x10) = (static_cast<uint32_t>(callResult1) + 1);
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 0x10) = 1;
    return;
}

// @f4 0x1418da770  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal3_MemberSlot_call_hknpBodyCinfo {
// Fires a signal slot that is bound to a member of hkbnpPhysicsInterface. This
// pack's RTTI owner string (src: RTTI) puts it at virtual function slot 2 of the
// member slot of the three argument signal carrying a world pointer, a body
// construction info pointer and a body identifier, so this is what a listener's
// slot does when the physics interface reports a body.
//
// What the 23 bytes of this function evidence about the slot:
//   +0x10  a pointer that a signed count is added to: the bound object.
//   +0x18  the address actually called, taken straight out of memory. A call
//          through the object's own table would read the table first, so this is a
//          per slot callable - which is why the pack lists no callees.
//   +0x20  a signed 32 bit value, sign extended before the add: the adjustment
//          applied to the bound object, so the callable is entered with the
//          adjusted address rather than with this object.
//   +0x08  is never read here, so only that something sits between the table
//          pointer and the bound object is implied, not what it holds.
// The slot holds three separate fields rather than one pointer to member: that
// representation keeps the adjustment below the function address, and here the
// adjustment sits above it.
//
// The frame is 32 bytes of call home space and nothing else, and the callable is
// entered with a real call rather than the tail jump this body would otherwise
// allow. That is the by value handle: a class typed argument of register size keeps
// the call a call while the value itself never leaves its register. The owner string
// names that argument as a struct type, and the frame is where even that shows.
//
// The callable's later arguments, and so this function's own, are entered in the
// registers they arrived in - nothing here reads or writes them - so their types
// come from the signal the owner string names, and the bytes pin only that each is
// passed in a register and unread here. They are spelled as that string spells them,
// a class for the world and a struct for the body identifier and the construction
// info, which is a claim about the signature rather than about the code: the two
// spellings compile alike here.
//
// Nothing about hkbnpPhysicsInterface enters this function: the bound object is
// reached through the slot and never cast, and the payload is only forwarded. A slot
// bound to any other class, fired with the same payload, is the same function.

class hknpWorld;
struct hknpBodyCinfo;


// A three argument signal slot. The bound object's address is held as bytes because
// the value above the callable is a signed byte adjustment applied to it.
struct hkSignalMemberSlot3
{
    typedef void (*hkSignalSlotFn)(void* object, hknpWorld* world, const hknpBodyCinfo* cinfo,
                                   hknpBodyId bodyId);

    void hkSignal3_MemberSlot_call_hknpBodyCinfo(hknpWorld* world, const hknpBodyCinfo* cinfo, hknpBodyId bodyId);

    void* m_table;              // +0x00  where this slot's own table pointer sits: the owner string
                                //        puts this function at virtual function slot 2
    void* m_next;               // +0x08  not touched by this function
    char* m_object;             // +0x10  the bound object
    hkSignalSlotFn m_function;  // +0x18  the callable
    int m_offset;               // +0x20  signed adjustment to m_object
};

void hkSignalMemberSlot3::hkSignal3_MemberSlot_call_hknpBodyCinfo(hknpWorld* p0, const hknpBodyCinfo* p1, hknpBodyId p2)
{
    m_function(m_object + m_offset, p0, p1, p2);
}
}   // namespace ns_hkSignal3_MemberSlot_call_hknpBodyCinfo

// @f4 0x1418da790  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_hkHandle_hkbnpPhysicsInterface {
// Fires a signal slot that is bound to a member of hkbnpPhysicsInterface. This
// pack's RTTI owner string (src: RTTI) puts it at virtual function slot 2 of the
// member slot of the two argument signal carrying a world pointer and a constraint
// identifier, so this is what a listener's slot does when the physics interface
// reports a constraint.
//
// The slot, as evidenced by these 23 bytes:
//   +0x10  a pointer that a signed count is added to: the bound object.
//   +0x18  the address actually called, taken straight out of memory. A call
//          through the object's own table would read the table first, so this is a
//          per slot callable - which is why the pack lists no callees.
//   +0x20  a signed 32 bit value, sign extended before the add: the adjustment
//          applied to the bound object, so the callable is entered with the
//          adjusted address rather than with this object.
//   +0x08  is never read here, so only that something sits between the table
//          pointer and the bound object is implied, not what it holds.
// The slot holds three separate fields rather than one pointer to member: that
// representation keeps the adjustment below the function address, and here the
// adjustment sits above it.
//
// The frame is 32 bytes of call home space and nothing else, and the callable is
// entered with a real call rather than the tail jump this body would otherwise
// allow. That is the by value handle: a class typed argument of register size keeps
// the call a call while the value itself never leaves its register. The owner string
// names that argument as a struct template over a single unsigned integer and a
// constraint identifier discriminant; only "a struct of register size, passed by
// value, unread here" is evidenced, and the frame is where even that shows.
//
// Nothing about the receiving class enters this function - the bound object is
// reached through the slot, never cast - which is what lets one shape of code serve
// slots bound to different classes. The world pointer is spelled a class and the
// handle a struct because that is how the owner string encodes them, which is a
// claim about the signature rather than about the code: the two spellings compile
// alike here.

class hknpWorld;

// The constraint identifier the signal carries: one unsigned integer, named for the
// discriminant the handle in the owner string is specialised on.
struct hknpConstraintId
{
    unsigned int value;
};

// A two argument signal slot bound to a member of hkbnpPhysicsInterface.
struct hkPhysicsConstraintSlot2
{
    typedef void (*hkSignalSlotFn)(void* object, hknpWorld* world, hknpConstraintId constraintId);

    void hkSignal2_MemberSlot_call_hkHandle_hkbnpPhysicsInterface(hknpWorld* world, hknpConstraintId constraintId);

    void* m_table;              // +0x00  where this slot's own table pointer sits: the owner string
                                //        puts this function at virtual function slot 2
    void* m_next;               // +0x08  not touched by this function
    char* m_object;             // +0x10  the bound object
    hkSignalSlotFn m_function;  // +0x18  the callable
    int m_offset;               // +0x20  signed adjustment to m_object
};

void hkPhysicsConstraintSlot2::hkSignal2_MemberSlot_call_hkHandle_hkbnpPhysicsInterface(hknpWorld* p0, hknpConstraintId p1)
{
    m_function(m_object + m_offset, p0, p1);
}
}   // namespace ns_hkSignal2_MemberSlot_call_hkHandle_hkbnpPhysicsInterface

// @f4 0x1418da7b0  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_hknpBodyId_hkbnpPhysicsInterface {
// Fires a signal slot that is bound to a member of hkbnpPhysicsInterface. This
// pack's RTTI owner string (src: RTTI) puts it at virtual function slot 2 of the
// member slot of the two argument signal carrying a world pointer and a body
// identifier, so this is what a listener's slot does when the physics interface
// reports a body.
//
// The slot, as evidenced by these 23 bytes:
//   +0x10  a pointer that a signed count is added to: the bound object.
//   +0x18  the address actually called, taken straight out of memory. A call
//          through the object's own table would read the table first, so this is a
//          per slot callable - which is why the pack lists no callees.
//   +0x20  a signed 32 bit value, sign extended before the add: the adjustment
//          applied to the bound object, so the callable is entered with the
//          adjusted address rather than with this object.
//   +0x08  is never read here, so only that something sits between the table
//          pointer and the bound object is implied, not what it holds.
// The slot holds three separate fields rather than one pointer to member: that
// representation keeps the adjustment below the function address, and here the
// adjustment sits above it.
//
// The frame is 32 bytes of call home space and nothing else, and the callable is
// entered with a real call rather than the tail jump this body would otherwise
// allow. That is the by value handle: a class typed argument of register size keeps
// the call a call while the value itself never leaves its register. The owner string
// names that argument as a struct type, and the frame is where even that shows;
// nothing here reads it, so its layout is not evidenced beyond being a struct of
// register size passed by value.
//
// Nothing about the receiving class enters this function - the bound object is
// reached through the slot, never cast, and the payload is only forwarded - so the
// code a slot bound to a physics interface emits is the code a slot bound to any
// other class emits with the same payload. The world pointer is spelled a class and
// the body identifier a struct because that is how the owner string encodes them,
// which is a claim about the signature rather than about the code: the two spellings
// compile alike here.

class hknpWorld;


// A two argument signal slot bound to a member of hkbnpPhysicsInterface.
struct hkPhysicsBodySlot2
{
    typedef void (*hkSignalSlotFn)(void* object, hknpWorld* world, hknpBodyId bodyId);

    void hkSignal2_MemberSlot_call_hknpBodyId_hkbnpPhysicsInterface(hknpWorld* world, hknpBodyId bodyId);

    void* m_table;              // +0x00  where this slot's own table pointer sits: the owner string
                                //        puts this function at virtual function slot 2
    void* m_next;               // +0x08  not touched by this function
    char* m_object;             // +0x10  the bound object
    hkSignalSlotFn m_function;  // +0x18  the callable
    int m_offset;               // +0x20  signed adjustment to m_object
};

void hkPhysicsBodySlot2::hkSignal2_MemberSlot_call_hknpBodyId_hkbnpPhysicsInterface(hknpWorld* p0, hknpBodyId p1)
{
    m_function(m_object + m_offset, p0, p1);
}
}   // namespace ns_hkSignal2_MemberSlot_call_hknpBodyId_hkbnpPhysicsInterface

// @f4 0x1418da7f0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbnpRefCountedId_2147483647 {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_hknpConstraintIdDiscriminant();
};

void BufferStub::hkArray_clearAndDeallocate_hknpConstraintIdDiscriminant()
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
}   // namespace ns_hkArray_clearAndDeallocate_hkbnpRefCountedId_2147483647

// @f4 0x1418da850  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpBodyId {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_hknpBodyId();
};

void BufferStub::hkArray_clearAndDeallocate_hknpBodyId()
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
}   // namespace ns_hkArray_clearAndDeallocate_hknpBodyId

// @f4 0x1418da910  Havok/behavior/utilities/physics/interface/hkbPhysicsInterface.h:86
namespace ns_hkbPhysicsInterface_endFrame {
// src: PC_PDB_2019 (hkbPhysicsInterface), 24 bytes
class hkbPhysicsInterface {
public:
    virtual void endFrame();
};

// The base physics interface has nothing to finish.
// src: PC_PDB_2019 0x1418da910
void hkbPhysicsInterface::endFrame()
{
}
}   // namespace ns_hkbPhysicsInterface_endFrame

// @f4 0x1418dab00  Havok/behavior/utilities/physics/interface/hkbPhysicsInterface.h:237
namespace ns_hkbPhysicsInterface_getRigidBodyFutureTransformImpl {
class hkReferencedObject;
struct hkbPhysicsInterface;

struct hkbPhysicsInterface
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void createRagdollInterface();
    virtual void createCharacterController();
    virtual void createRagdollController();
    virtual void isRigidBodyInWorld();
    virtual void isCollisionEnabled();
    virtual void getGravity();
    virtual void step();
    virtual void endFrame();
    virtual void getRigidBodyCenterOfMassImpl();
    virtual void setRigidBodyTransformImpl();
    virtual void getRigidBodyTransformImpl(void*, void*, void*);
};


void hkbPhysicsInterface_getRigidBodyFutureTransformImpl(hkbPhysicsInterface* apArg1, void* rigidBody, void* timestep, void* futureTransformOut)
{
    apArg1->getRigidBodyTransformImpl(rigidBody, futureTransformOut, futureTransformOut);
}
}   // namespace ns_hkbPhysicsInterface_getRigidBodyFutureTransformImpl

// @f4 0x1418dab10  Havok/behavior/utilities/physics/interface/hkbPhysicsInterface.h:239


// The base physics interface has no local frame for a rigid body.
// src: PC_PDB_2019 0x1418dab10
const hkLocalFrame* hkbPhysicsInterface::getRigidBodyLocalFrameImpl(hkReferencedObject* rigidBody) const
{
    return NULL;
}

// @f4 0x1418dab20  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_getSize_hkbnpRefCountedId {
// src: PC_PDB_2019 0x1418dab20  int hkArrayBase<hkbnpRefCountedId<hknpBodyId>*>::getSize() const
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
}   // namespace ns_hkArrayBase_getSize_hkbnpRefCountedId

// @f4 0x1418dab30  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkbnpRefCountedId_hknpBodyId_getSize {
// src: PC_PDB_2019 0x1418dab30  int hkArrayBase<hkbnpRefCountedId<hknpBodyId>*>::getSize() const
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
}   // namespace ns_hkArrayBase_hkbnpRefCountedId_hknpBodyId_getSize

// @f4 0x1418dacc0  Havok/physics/physics/collide/filter/group/hknpGroupCollisionFilter.inl:59
// The grouped collision filter defers to the type-specific filter.
// src: PC_PDB_2019 0x1418dacc0
extern "C" bool hknpGroupCollisionFilterBase_isCollisionEnabled_uchar()
{
    return true;
}

// @f4 0x1418dacd0  Havok/physics/physics/collide/filter/group/hknpGroupCollisionFilter.inl:69
// The grouped collision filter defers to the type-specific filter.
// src: PC_PDB_2019 0x1418dacd0
extern "C" bool hknpGroupCollisionFilterBase_isCollisionEnabled_hknpBodyId()
{
    return true;
}

// @f4 0x1418dad50  Havok/physics/physics/dynamics/motion/hknpMotionManager.inl:73
namespace ns_hknpMotionManager_isMotionValid {

struct hknpMotion {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t m_inverseInertia;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint16_t m_maxRotationToPreventTunneling_m_value;
    uint8_t m_cellIndex;
    uint8_t m_isAllocated;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};


class hknpBodyManager;
class hknpMotionManager {
public:
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
    uint8_t m_motionBufferIsUserOwned;
    uint8_t pad19;
    uint16_t pad1A;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    uint32_t m_numAllocatedMotions;
    uint32_t m_numMarkedMotions;
    uint32_t m_peakMotionIndex;

    unsigned int isMotionValid(hknpMotionId id) const;
};

// src: PC_PDB_2019 0x1418dad50
unsigned int hknpMotionManager::isMotionValid(hknpMotionId id) const {
    if (id.value() <= m_peakMotionIndex) {
        if (m_motions[static_cast<int32_t>(id.value())].m_isAllocated != 0) {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hknpMotionManager_isMotionValid

// @f4 0x1418dad80  Havok/common/base/types/hkSignalSlots.hxx:61
namespace ns_hkSignal3_MemberSlot_matchMethod_hknpBodyCinfo {
struct hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int hkSignal3_MemberSlot_matchMethod_hknpBodyCinfo(hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Self* self, hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Arg2* methodData, uint32_t methodLength)
{
    uint8_t typeMatch = (methodLength == 0x10);
    uint64_t value = methodData->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || methodData->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace ns_hkSignal3_MemberSlot_matchMethod_hknpBodyCinfo

// @f4 0x1418dadc0  Havok/common/base/types/hkSignalSlots.hxx:61
namespace ns_hkSignal2_MemberSlot_matchMethod_hkHandle_hkbnpPhysicsInterface {
struct hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int hkSignal2_MemberSlot_matchMethod_hkHandle_hkbnpPhysicsInterface(hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Self* self, hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Arg2* methodData, uint32_t methodLength)
{
    uint8_t typeMatch = (methodLength == 0x10);
    uint64_t value = methodData->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || methodData->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_hkHandle_hkbnpPhysicsInterface

// @f4 0x1418dae00  Havok/common/base/types/hkSignalSlots.hxx:61
namespace ns_hkSignal2_MemberSlot_matchMethod_hknpBodyId_hkbnpPhysicsInterface {
struct hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int hkSignal2_MemberSlot_matchMethod_hknpBodyId_hkbnpPhysicsInterface(hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Self* self, hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Arg2* methodData, uint32_t methodLength)
{
    uint8_t typeMatch = (methodLength == 0x10);
    uint64_t value = methodData->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || methodData->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_hknpBodyId_hkbnpPhysicsInterface

// @f4 0x1418dae40  Havok/common/base/thread/task/hkTaskQueue.inl:83
namespace ns_hkTaskQueue_open {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

struct hkTaskQueue {
    uint8_t unk00[0x88];
    uint8_t critSection[0x50];
    uint8_t m_isWaitingSpu;
    uint8_t m_isQueueOpen;
};

extern "C" bool hkTaskQueue_open(hkTaskQueue* self)
{
    EnterCriticalSection(&self->critSection);
    uint8_t v = self->m_isQueueOpen;
    bool result = (v == 0);
    if (v == 0) {
        self->m_isQueueOpen = 1;
    }
    LeaveCriticalSection(&self->critSection);
    return result;
}
}   // namespace ns_hkTaskQueue_open

// @f4 0x1418daea0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkbnpRefCountedId {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_pushBack_hkbnpRefCountedId

// @f4 0x1418daf00  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbnpRefCountedId_hknpBodyId_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbnpRefCountedId_hknpBodyId_hkContainerHeapAllocator_pushBack

// @f4 0x1418dafc0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hknpShape_setAndDontIncrementRefCount_hkbnpPhysicsInterface {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hknpShape_setAndDontIncrementRefCount(hknpShape** slot, hknpShape* e)
{
    hknpShape* old = *slot;
    if (old && old != e && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = e;
}
}   // namespace ns_hkRefPtr_hknpShape_setAndDontIncrementRefCount_hkbnpPhysicsInterface

// @f4 0x1418db030  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkBlockStreamAllocator_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hkBlockStreamAllocator
{
public:
    virtual ~hkBlockStreamAllocator();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkBlockStreamAllocator_setAndDontIncrementRefCount(hkBlockStreamAllocator** slot, hkBlockStreamAllocator* e)
{
    hkBlockStreamAllocator* old = *slot;
    if (old && old != e && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = e;
}
}   // namespace ns_hkRefPtr_hkBlockStreamAllocator_setAndDontIncrementRefCount

// @f4 0x1418db0a0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hknpGroupCollisionFilter_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hknpGroupCollisionFilter
{
public:
    virtual ~hknpGroupCollisionFilter();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hknpGroupCollisionFilter_setAndDontIncrementRefCount(hknpGroupCollisionFilter** slot, hknpGroupCollisionFilter* e)
{
    hknpGroupCollisionFilter* old = *slot;
    if (old && old != e && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = e;
}
}   // namespace ns_hkRefPtr_hknpGroupCollisionFilter_setAndDontIncrementRefCount
