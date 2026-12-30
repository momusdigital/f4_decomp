#pragma once
// Proposed shared header for Havok hknp/hkcd 2D collision & manifold types + inlined helpers.
// hknpCollisionTypes.h: PC_PDB_2019-verified hknp/hkcdGsk/hkBlockStreamBase collision types (63 types, 341 static_asserts)
// Base math/monitor structs follow hkPlanarPrelude.h (hkcdGskData.h, hkMonitorStream.h); all hknp* layouts from PC_PDB_2019.
// Compatible with f4_common.h, hkPlanarPrelude.h, havok_base.h, hkAabb16.h, hknpSolverInfo.h.

#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"


class hknpShapeSignals;
class hkClass;
struct hknpShapeType
{
    // src: PC_PDB_2019 hknpShapeType::Enum
    enum Enum
    {
        CONVEX = 0,
        CONVEX_POLYTOPE = 1,
        SPHERE = 2,
        CAPSULE = 3,
        TRIANGLE = 4,
        COMPRESSED_MESH = 5,
        EXTERN_MESH = 6,
        STATIC_COMPOUND = 7,
        DYNAMIC_COMPOUND = 8,
        HEIGHT_FIELD = 9,
        COMPRESSED_HEIGHT_FIELD = 10,
        SCALED_CONVEX = 11,
        MASKED = 12,
        MASKED_COMPOUND = 13,
        LOD = 14,
        DUMMY = 15,
        USER_0 = 16,
        USER_1 = 17,
        USER_2 = 18,
        USER_3 = 19,
        NUM_SHAPE_TYPES = 20,
        INVALID = 21
    };

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};
template<class T0> class hkBlockStream;
template<class T0> class hkRelArray;
template<class T0> class hknpGrid;
template<int V0> struct hknpPaddedManifold;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
    struct Block;
    class LinkedRange;
    class Range;
    class Stream;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkMonitorStream;
struct hkPackedUnitVector8;
class hkRefCountedProperties;
class hkThreadLocalBlockStreamAllocator;
namespace hkcdGsk {
    struct Cache;
    struct GetClosestPointInput;
    struct GetClosestPointOutput;
}
struct hkcdManifold4;
class hkcdVertex;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpCdBody;
struct hknpCdBodyBase;
class hknpCollision2DFastProcessUtil;
struct hknpCollisionCache;
struct hknpCollisionCacheDestructReason;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCommandGrid;
class hknpConstraintSolver;
struct hknpContactSolverType;
class hknpConvexPolytopeShape;
class hknpConvexShape;
struct hknpCsContactJacInjector;
struct hknpCvxCvxCollideTimers;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
struct hknpGskCollisionCache;
struct hknpIdxRange;
class hknpInplaceTriangleShape;
struct hknpManifold;
struct hknpManifoldBase;
struct hknpManifoldCollisionCache;
struct hknpManifoldSolverInfo;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpModifier;
class hknpModifierManager;
class hknpModifierSharedData;
class hknpMotion;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpShape;
class hknpShapeTagCodec;
class hknpSimulationThreadContext;
struct hknpSolverIdDiscriminant;
class hknpSolverStepInfo;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
class hknpSurfaceVelocity;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
namespace hkcdGsk {
// Base math/monitor structs follow hkPlanarPrelude.h (hkcdGskData.h, hkMonitorStream.h); all hknp* layouts from PC_PDB_2019.
    enum GetClosestPointStatus
    {
        STATUS_OK_NOT_PENTRATING = 0,
        STATUS_OK_PENETRATING = 1,
        STATUS_PD_HEURISTIC_SAMPLING,
        STATUS_PD_OUT_OF_MEMORY,
        STATUS_OK_FLAG,
        STATUS_PD_DISTANCE_TOO_BIG,
        STATUS_PENETRATING,
        STATUS_PD_UNSOLVABLE
    };
}
// Havok/physics/internal/collide/agent/processcollision2dfast/hknpcollision2dfastprocessutil.h:21  (size 0x1)
class hkTransformf;
class hknpCollision2DFastProcessUtil
{
public:
    static int collide(hknpSimulationThreadContext const & tl, hknpCvxCvxCollideTimers * __restrict collideTimers,
        hknpModifierSharedData const & sharedData, hkTransformf const & aTb, unsigned int delayProcessCallback,
        hknpCdBody const & cdBodyA, hknpCdBody const & cdBodyB, hknpGskCollisionCache * __restrict cache,
        hknpGskCollisionCache * __restrict cacheOnPpu, hknpManifold * __restrict manifoldOut);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static int collideWithInteriorTriangle(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hkTransformf &, unsigned int, const hknpCdBody &, const hknpCdBody &, hknpGskCollisionCache *, hknpGskCollisionCache *, hknpManifold *);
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
// havok/source/common/base/container/blockstream/hkblockstream.h:26  (size 0x100)
template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
public:
};
namespace hkBlockStreamBase {
    // havok/source/common/base/container/blockstream/hkblockstreambaserange.h:23  (size 0x10)
    class Range
    {
    public:
        // src: Havok 2014.1 SDK hkBlockStreamBaseRange.h:66 HK_ALIGN16
        __declspec(align(16)) hkBlockStreamBase::Block* m_startBlock;   // 0x0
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
    };
}
// havok/source/physics/physics/hknptypes.h:234  (size 0x1)
struct hknpContactSolverType
{
    // src: PC_PDB_2019 hknpContactSolverType::Enum
    enum Enum
    {
        STREAM = 0,
        MX = 1,
        NUM_TYPES = 2
    };
};
// havok/source/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h:115  (size 0xf0)
class hknpInplaceTriangleShape
{
public:
    // src: PC_PDB_2019 hknpSimulationThreadContext triangle prototypes at 0x50 and 0x140
    __declspec(align(16)) unsigned char m_buffer[240];   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hknpTriangleShape *getTriangleShape() const;
};
// havok/source/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h:41  (size 0x3e0)
class hkPrimaryCommandDispatcher;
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

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void init(hknpWorld *, hknpCommandGrid *, hkBlockStreamAllocator *, int, bool, bool);
    void dispatchCommands(hkPrimaryCommandDispatcher *);
    void shutdownThreadContext(hkThreadLocalBlockStreamAllocator *, hkThreadLocalBlockStreamAllocator *);
    void resetCommandStreamAndWriter(hkThreadLocalBlockStreamAllocator *, hkThreadLocalBlockStreamAllocator *);
    void beginCommands(int) const;
    void execCommand(const hkCommand &) const;
    hkCommand *beginCommand(int) const;
    void endCommands(int) const;
    void endCommandsManual(void *) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void appendCommands(void *);
};
// havok/source/physics/physics/dynamics/body/hknpbodyid.h:18  (size 0x4)
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
    hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) :
        hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/dynamics/motion/hknpmotionid.h:18  (size 0x4)
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
    hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) :
        hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/dynamics/body/hknpbodyquality.h:19  (size 0x10)
class hknpBodyQuality
{
public:
    // src: PC_PDB_2019 hknpBodyQuality::FlagsEnum
    enum FlagsEnum
    {
        DROP_MANIFOLD_CACHE = 0x1,
        FORCE_GSK_EXECUTION = 0x2,
        FORCE_GSK_SINGLE_POINT_MANIFOLD = 0x4,
        ALLOW_INTERIOR_TRIANGLE_COLLISIONS = 0x8,
        ENABLE_SILHOUETTE_MANIFOLDS = 0x10,
        USE_HIGHER_QUALITY_CONTACT_SOLVING = 0x40,
        ENABLE_NEIGHBOR_WELDING = 0x80,
        ENABLE_MOTION_WELDING = 0x100,
        ENABLE_TRIANGLE_WELDING = 0x200,
        ANY_WELDING = 0x380,
        ENABLE_CONTACT_CACHING = 0x400,
        REQUEST_LINEAR_ONLY_COLLISION_LOOK_AHEAD = 0x800,
        FORCE_LINEAR_ONLY_COLLISION_LOOK_AHEAD = 0x1000,
        ENABLE_FRICTION_ESTIMATION = 0x2000,
        FIRST_NON_CACHABLE_FLAG = 0x10000,
        CLIP_ANGULAR_VELOCITY = 0x10000,
        USE_DISCRETE_AABB_EXPANSION = 0x20000,
        MERGE_FRICTION_JACOBIANS = 0x40000
    };
    int m_priority;   // 0x0
    hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_supportedFlags;   // 0x4
    hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_requestedFlags;   // 0x8
    float m_contactCachingRelativeMovementThreshold;   // 0xc
    // src: PC_PDB_2019 (hknpBodyQuality::combineBodyQualities, hknpbodyquality.inl:17-28, 0x141786560)
    static __forceinline const hknpBodyQuality* combineBodyQualities(const hknpBodyQuality* qA,
        const hknpBodyQuality* qB, hkFlags<hknpBodyQuality::FlagsEnum, unsigned int>* flagsOut)
    {
        if (qA->m_priority >= qB->m_priority)
        {
            flagsOut->setAll(qB->m_supportedFlags.get() & qA->m_requestedFlags.get());
            return qA;
        }
        else
        {
            flagsOut->setAll(qB->m_requestedFlags.get() & qA->m_supportedFlags.get());
            return qB;
        }
    }

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void initialize(float);
};
// havok/source/physics/physics/collide/hknpcollisionflags.h:20  (size 0x4)
struct hknpCollisionFlags : public hkFlags<void,int>
{
    // src: PC_PDB_2019 (hknpcollisionflags.h:156)
    __forceinline hknpCollisionFlags() {}
    __forceinline explicit hknpCollisionFlags(const int& f) : hkFlags<void,int>(f) {}
};
// havok/source/physics/physics/dynamics/material/hknpmaterial.h:28  (size 0x50)
class hkSimdFloat32;
class hknpMaterial
{
public:
    // src: PC_PDB_2019 hknpMaterial::CombinePolicy
    enum CombinePolicy
    {
        COMBINE_AVG = 0,
        COMBINE_MIN = 1,
        COMBINE_MAX = 2
    };
    // src: PC_PDB_2019 hknpMaterial::MassChangerCategory
    enum MassChangerCategory
    {
        MASS_CHANGER_IGNORE = 0,
        MASS_CHANGER_DEBRIS = 1,
        MASS_CHANGER_HEAVY = 2
    };
    // src: PC_PDB_2019 hknpMaterial::TriggerType
    enum TriggerType
    {
        TRIGGER_TYPE_NONE = 0,
        TRIGGER_TYPE_BROAD_PHASE = 1,
        TRIGGER_TYPE_NARROW_PHASE = 2,
        TRIGGER_TYPE_CONTACT_SOLVER = 3
    };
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

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void synchronizeFlags();
    void mergeWith(const hknpMaterial &);
    static hkSimdFloat32 getCombinedDynamicFriction(const hknpMaterial &, const hknpMaterial &);
    static hkSimdFloat32 getCombinedRestitution(const hknpMaterial &, const hknpMaterial &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static hkSimdFloat32 getCombinedStaticFriction(const hknpMaterial &, const hknpMaterial &);
};
// havok/source/physics/physics/dynamics/motion/hknpmotionproperties.h:34  (size 0x40)
class hknpMotionProperties
{
public:
    // src: PC_PDB_2019 hknpMotionProperties::FlagsEnum
    enum FlagsEnum
    {
        NEVER_REBUILD_MASS_PROPERTIES = 0x2,
        ENABLE_GRAVITY_MODIFICATION = 0x20000000,
        ENABLE_TIME_FACTOR = 0x40000000,
        FLAGS_MASK = -0x20000000,
        AUTO_FLAGS_MASK = 0x3f00000
    };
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

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void setPreset(int, float, float);
    void setSolverStabilization(int, float);
    void setDeactivationParameters(float, float, int);
    void setAdvancedDeactivationParameters(float, float, float, unsigned char, float);
    void mergeWith(const hknpMotionProperties &);
};
// havok/source/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h:30  (size 0x618)
class hknpModifierManager
{
public:
    // src: PC_PDB_2019
    enum Priority
    {
        PRIORITY_HIGHER,
        PRIORITY_LOWER,
    };

    struct ModifierEntries;
    struct ModifierEntry;
    // havok/source/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h:44  (size 0x10)
    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags;   // 0x0
        hknpModifier* m_modifier;   // 0x8
    };
    // havok/source/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h:53  (size 0x88)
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
    // src: PC_PDB_2019 (hknpModifierManager::getCombinedBodyFlags, hknpmodifiermanager.inl:73-84, 0x141915230)
    // src: PC_PDB_2019 (hknpModifierManager::isFunctionRegistered, hknpmodifiermanager.inl:12-15, 0x1416d5d80)
    __forceinline hkUint32 isFunctionRegistered(int functionType, hknpCollisionFlags filter) const
    {
        return m_modifiersPerFunction[functionType].m_allEnablingFlags & filter.get();
    }
    // src: PC_PDB_2019 (hknpModifierManager::getCombinedBodyFlags, hknpmodifiermanager.inl:45, 73-84, 0x141915230)
    __forceinline hknpCollisionFlags getCombinedBodyFlags(const hknpCdBodyBase& cdBodyA,
        const hknpCdBodyBase& cdBodyB) const;
    __forceinline hknpCollisionFlags getCombinedBodyFlags(const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
        const hknpMotionProperties* motionProperties) const;
    // src: PC_PDB_2019 (hknpModifierManager::fireWeldingModifier, hknpmodifiermanager.inl:118-150, 0x141786580)
    __forceinline void fireWeldingModifier(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> flags,
        const hknpCdBody& cdBodyA, hknpCdBody* cdBodyB, hknpManifold* manifolds, int numManifolds);
    unsigned char m_globalBodyFlagCounts[32];   // 0x5f4

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void addModifier(hknpCollisionFlags, hknpModifier *, unsigned int, int);
    void addModifier(hknpCollisionFlags, hknpModifier *, int);
    void removeModifier(hknpModifier *);
    hknpCollisionFlags getCombinedBodyFlagsSafe(const hknpCdBodyBase &, const hknpCdBodyBase &) const;
    hknpCollisionFlags getCombinedBodyRootFlags(const hknpMaterial *, const hknpCdBodyBase &, const hknpCdBodyBase &, const hknpMotionProperties *) const;
    hknpCollisionFlags getCombinedBodyRootFlags(const hknpMaterial *, const hknpCdBodyBase &, const hknpCdBodyBase &) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void setSolver(int, hknpConstraintSolver *);
    void setCollisionDetector(int, hknpCollisionDetector *);
};
// havok/source/common/base/container/relarray/hkrelarray.h:13  (size 0x4)
template<class T0> class hkRelArray
{
public:
    __forceinline const T0& operator[](int index) const
    {
        const T0* ptr = reinterpret_cast<const T0*>(reinterpret_cast<const char*>(this) + m_offset);
        return ptr[index];
    }
    __forceinline const T0* begin() const
    {
        return reinterpret_cast<const T0*>(reinterpret_cast<const char*>(this) + m_offset);
    }
    unsigned short m_size;   // 0x0
    unsigned short m_offset;   // 0x2
};
// havok/source/geometry/internal/types/hkcdvertex.h:14  (size 0x10)
class hkVector4f;
class hkcdVertex : public hkVector4f
{
public:

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void assign(const hkVector4f &);
    int getId() const;
};
// havok/source/physics/physics/collide/shape/hknpshapetype.h:62  (size 0x1)
struct hknpCollisionDispatchType
{
    // src: PC_PDB_2019 hknpCollisionDispatchType::Enum
    enum Enum
    {
        NONE = 0,
        CONVEX = 1,
        COMPOSITE = 2,
        DISTANCE_FIELD = 3,
        USER = 4,
        NUM_TYPES = 5
    };

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};
// havok/source/physics/physics/collide/shape/hknpshape.h:45  (size 0x30)
// src: CommonLibF4 RE/H/hknpShape.h:42 alignas(0x10), PC_PDB_2019 hknpShape size 0x30
struct hkDiagonalizedMassProperties;
struct hkMassProperties;
class hkReferencedObject;
struct hkResult;
class hknpCompositeShape;
class hknpShape : public hkReferencedObject
{
public:
    // src: PC_PDB_2019
    enum ScaleMode
    {
        SCALE_SURFACE,
        SCALE_VERTICES,
    };

    // src: PC_PDB_2019 hknpShape::FlagsEnum
    enum FlagsEnum
    {
        IS_CONVEX_SHAPE = 0x1,
        IS_CONVEX_POLYTOPE_SHAPE = 0x2,
        IS_COMPOSITE_SHAPE = 0x4,
        IS_HEIGHT_FIELD_SHAPE = 0x8,
        USE_SINGLE_POINT_MANIFOLD = 0x10,
        IS_INTERIOR_TRIANGLE = 0x20,
        SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES = 0x40,
        USE_NORMAL_TO_FIND_SUPPORT_PLANE = 0x80,
        USE_SMALL_FACE_INDICES = 0x100,
        NO_GET_SHAPE_KEYS_ON_SPU = 0x200,
        SHAPE_NOT_SUPPORTED_ON_SPU = 0x400,
        IS_TRIANGLE_OR_QUAD_SHAPE = 0x800,
        IS_QUAD_SHAPE = 0x1000
    };
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const & transform, hkAabb & aabbOut) const;
    virtual hknpShapeSignals * getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const * getSupportVertices(hkcdVertex * vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4f const & direction, hkcdVertex * vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(unsigned char const * ids, int numIds, hkcdVertex * verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f & planeOut, int & minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f & planeOut, hkcdVertex * vertexBufferOut) const;
    virtual int getSupportingFace(hkVector4f const & surfacePoint, hkVector4f const & direction,
        hkcdGsk::Cache const * gskCache, bool useB, unsigned int prevFaceId, hkVector4f & planeOut,
        int & minAngleOut) const;
    // src: PC_PDB_2019 (hknpShape::getFlags, 0x1414b8d80)
    __forceinline hkFlags<hknpShape::FlagsEnum,unsigned short> getFlags() const { return m_flags; }
    // Put the shape alignment on its first member so the derived vertices begin at 0x30 in VC2012.
    __declspec(align(16)) hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;   // 0x10
    unsigned char m_numShapeKeyBits;   // 0x12
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;   // 0x13
    float m_convexRadius;   // 0x14
    unsigned __int64 m_userData;   // 0x18
    hkRefCountedProperties* m_properties;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void setProperty(unsigned short, hkReferencedObject *);
    hkReferencedObject *getProperty(unsigned short) const;
    void setMassProperties(const hkDiagonalizedMassProperties &);
    hkResult getMassProperties(hkMassProperties &) const;
    hkResult getMassProperties(hkDiagonalizedMassProperties &) const;
    unsigned char getNumShapeKeyBits() const;
    const hknpConvexShape *asConvexShape() const;
    const hknpConvexPolytopeShape *asConvexPolytopeShape() const;
    const hknpCompositeShape *asCompositeShape() const;
    void init(int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
    bool isMutable() const;
};
// havok/source/physics/physics/collide/shape/convex/hknpconvexshape.h:27  (size 0x40)
class hkAabb;
class hknpConvexShape : public hknpShape
{
public:
    // src: PC_PDB_2019 (hknpConvexShape::getVertices, 0x1400690d0)
    __forceinline const hkRelArray<hkcdVertex>& getVertices() const { return m_vertices; }
    hkRelArray<hkcdVertex> m_vertices;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static hknpConvexShape *createInPlace(int, float, unsigned char *, int, int);
    hkRelArray<hkcdVertex> &accessVertices();
    void calcAabbNoRadius(const hkTransformf &, hkAabb &) const;
    void calcAabbNoRadius(hkAabb &) const;
    void init(int, float, int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void getSupportingVertexRef(const hkVector4f &, hkcdVertex &) const;
    static void *allocateConvexShape(int, int, int &);
};
// havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h:20  (size 0x50)
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face;
    // havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h:33  (size 0x4)
    struct Face
    {
        unsigned short m_firstIndex;   // 0x0
        unsigned char m_numIndices;   // 0x2
        unsigned char m_minHalfAngle;   // 0x3
    };
    // src: PC_PDB_2019 (hknpConvexPolytopeShape::getFaceInfo, inlined at 0x141910a00)
    inline void getFaceInfo(int faceId, hkVector4f & planeOut, int & minAngleOut) const
    {
        planeOut = m_planes[faceId];
        minAngleOut = m_faces[faceId].m_minHalfAngle;
    }
    // src: PC_PDB_2019 (hknpConvexPolytopeShape::getPlanes, hknpconvexpolytopeshape.h:65)
    __forceinline const hkVector4f* getPlanes() const { return m_planes.begin(); }
    hkRelArray<hkVector4f> m_planes;   // 0x40
    hkRelArray<hknpConvexPolytopeShape::Face> m_faces;   // 0x44
    hkRelArray<unsigned char> m_indices;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int getNumPlanes() const;
    hkRelArray<hkVector4f> &accessPlanes();
    static int calcConvexPolytopeShapeSize(int, int, int, int);
    void init(int, int, int, int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void *allocateConvexPolytopeShape(int, int, int, int, int &);
};
// havok/source/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h:29  (size 0x50)
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    // src: PC_PDB_2019 (hknpTriangleShape::getNumVerticesOfQuad, 0x1419152b0)
    __forceinline int getNumVerticesOfQuad() const
    {
        return (static_cast<hkUint16>(getVertices()[3].getInt16W()) >> 1) + 3;
    }

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static hknpTriangleShape *createEmptyTriangleShape(float);
    static hknpTriangleShape *createTriangleShape(const hkVector4f &, const hkVector4f &, const hkVector4f &, float);
    void setVertices(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setVertices(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void _setVertices(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void _setVertices(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void convertToSingleTriangle();
    bool isQuad() const;
};
// havok/source/common/base/monitor/hkmonitorstream.h:54  (size 0x28)
class hkBool;
class hkMonitorStream
{
public:
    struct Command;
    struct MultiTimerCommand;
    struct TimerCommand;
    // havok/source/common/base/monitor/hkmonitorstream.h:148  (size 0x8)
    struct Command
    {
        const char* m_commandAndMonitor;   // 0x0
    };
    // havok/source/common/base/monitor/hkmonitorstream.h:159  (size 0x10)
    struct TimerCommand : public hkMonitorStream::Command
    {
        // src: Havok 2014.1.0 SDK (hkMonitorStream.h:164-184, hkMonitorStream.inl:36-88); the wrap-around arm of subtract follows the listing (sub, dec)
        __forceinline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
        static __forceinline hkUint32 subtract(hkUint32 a, hkUint32 b)
        {
            if (b > a)
            {
                return a - b - 1;
            }
            else
            {
                return a - b;
            }
        }
        __forceinline TimerCommand& operator+=(const TimerCommand& rhs)
        {
            m_time0 += rhs.m_time0;
            m_time1 += rhs.m_time1;
            return *this;
        }
        unsigned int m_time0;   // 0x8
        unsigned int m_time1;   // 0xc
    };
    // havok/source/common/base/monitor/hkmonitorstream.h:195  (size 0x18)
    struct MultiTimerCommand
    {
        hkMonitorStream::TimerCommand m_timerCommand;   // 0x0
        unsigned int m_callCount;   // 0x10
    };
    hkPadSpu<char *> m_start;   // 0x0
    hkPadSpu<char *> m_end;   // 0x8
    hkPadSpu<char *> m_capacity;   // 0x10
    hkPadSpu<char *> m_capacityMinus16;   // 0x18
    hkBool m_isBufferAllocatedOnTheHeap;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static hkMonitorStream *getInstancePtr();
    static hkMonitorStream &getInstance();
    void resize(int);
    char *getStart();
    char *getEnd();
    char *getCapacityMinus16();
    char *getCapacity();
    hkBool memoryAvailable();
    void *expandby(int);
    void setEnd(char *);
    void clear();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void setStaticBuffer(char *, int, bool);
    static void init();
    void quit();
};
// havok/source/physics/physics/collide/narrowphase/hknpcollidetimers.h:15  (size 0x38)
struct hknpCvxCvxCollideTimers
{
    hkMonitorStream::MultiTimerCommand m_CvxCvx;   // 0x0
    hkMonitorStream::MultiTimerCommand m_Gsk;   // 0x18
    hkPadSpu<unsigned int> m_rerunGskBecauseOfNormal;   // 0x30
    hkPadSpu<unsigned int> m_skippedSinceNoPredictedHit;   // 0x34
};
// havok/source/physics/physics/collide/hknpcollideshareddata.h:25  (size 0x30)
class hknpModifierSharedData
{
public:
    hkPadSpu<hkBlockStream<char> *> m_lastFrameContactData;   // 0x0
    hkPadSpu<hknpSpaceSplitter *> m_spaceSplitter;   // 0x8
    hkPadSpu<unsigned int> m_spaceSplitterSize;   // 0x10
    hkPadSpu<hknpSolverInfo const *> m_solverInfo;   // 0x18
    hkSimdFloat32 m_collisionTolerance;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void initSt(hknpWorld *);
};
// havok/source/physics/physics/collide/hknpcdbody.h:18  (size 0x30)
struct hknpCdBodyBase
{
    const hknpBody* m_body;   // 0x0
    const hknpBodyQuality* m_quality;   // 0x8
    const hknpMotion* m_motion;   // 0x10
    const hknpShape* m_rootShape;   // 0x18
    const hknpMaterial* m_material;   // 0x20
    unsigned int m_shapeKey;   // 0x28
};
// havok/source/physics/physics/collide/hknpcdbody.h:29  (size 0x40)
struct hknpCdBody : public hknpCdBodyBase
{
    const hknpShape* m_leafShape;   // 0x30
    const hkTransformf* m_transform;   // 0x38
};
// havok/source/physics/physics/dynamics/body/hknpbodyqualityid.h:18  (size 0x1)
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
    hknpBodyQualityId() {}
    explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
    hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) :
        hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/dynamics/material/hknpmaterialid.h:18  (size 0x2)
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) :
        hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/dynamics/body/hknpbody.h:33  (size 0x90)
struct hkQTransform;
class hkQuaternionf;
struct hknpBodyCinfo;
class hknpBody
{
public:
    // src: PC_PDB_2019 hknpBody::SpuFlagsEnum
    enum SpuFlagsEnum
    {
        FORCE_NARROW_PHASE_PPU = 0x1
    };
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

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int isValid() const;
    unsigned int isAddedToWorld() const;
    unsigned int isStatic() const;
    unsigned int isDynamic() const;
    unsigned int isKeyframed() const;
    unsigned int isStaticOrKeyframed() const;
    unsigned int isActive() const;
    unsigned int isInactive() const;
    const hkTransformf &getTransform() const;
    const float &getCollisionLookAheadDistance() const;
    void getCenterOfMassLocal(hkVector4f &) const;
    void initialize(hknpBodyId, const hknpBodyCinfo &);
    void setShape(const hknpShape *);
    void setTransform(const hkTransformf &);
    void setBodyToMotionTranslation(const hkVector4f &);
    void getBodyToMotionTransform(hkQTransform &) const;
    void updateMotionToBodyTransform(const hknpMotion &, const hkQuaternionf *);
    void updateComCenteredBoundingRadius(const hknpMotion &);
    void syncStaticMotionToBodyTransform();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};
// havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h:18  (size 0x2)
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
    // src: PC_PDB_2019
    enum Preset
    {
        INVALID = 0xffff,
        PRESET_STATIC = 0,
        PRESET_DYNAMIC,
        PRESET_KEYFRAMED,
        PRESET_FROZEN,
        PRESET_DEBRIS,
        NUM_PRESETS,
    };

    hknpMotionPropertiesId() {}
    explicit hknpMotionPropertiesId(int value) :
        hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
    hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) :
        hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/dynamics/motion/hknpmotion.h:39  (size 0x80)
class hkMatrix3f;
class hknpMotion
{
public:
    // src: PC_PDB_2019 (hknpMotion::_getPointVelocity, hknpmotion.inl:42-47, 0x14174f880)
    __forceinline void _getPointVelocity(const hkVector4f& position, hkVector4f& velOut) const
    {
        hkVector4f relPos;
        relPos.setSub(position, m_centerOfMassAndMassFactor);
        hkVector4f angVelWs;
        angVelWs._setRotatedDir(m_orientation, m_angularVelocity);
        velOut.setCross(angVelWs, relPos);
        velOut.add(m_linearVelocity);
    }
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

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool isStatic() const;
    unsigned int isDynamic() const;
    bool isActive() const;
    bool hasInfiniteMass() const;
    void setInverseMass(const hkSimdFloat32 &);
    void setFromMassProperties(const hkMassProperties &, const hkTransformf &);
    const hkVector4f &getCenterOfMassInWorld() const;
    hkSimdFloat32 getInverseMass() const;
    hkSimdFloat32 getMass() const;
    void getInverseInertiaLocal(hkVector4f &) const;
    void getInverseInertiaWorld(hkMatrix3f &) const;
    void getInertiaWorld(hkMatrix3f &) const;
    void setMassFactor(const hkSimdFloat32 &);
    const hkVector4f &getLinearVelocity() const;
    void getAngularVelocity(hkVector4f &) const;
    void _getAngularVelocity(hkVector4f &) const;
    void getPointVelocity(const hkVector4f &, hkVector4f &) const;
    void applyPointImpulse(const hkVector4f &, const hkVector4f &);
    void _applyPointImpulse(const hkVector4f &, const hkVector4f &);
    void applyAngularImpulse(const hkVector4f &);
    void _applyAngularImpulse(const hkVector4f &);
    void setPointVelocity(const hkVector4f &, const hkVector4f &);
    void setAngularVelocity(const hkVector4f &);
    void _setAngularVelocity(const hkVector4f &);
    void setVelocities(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setPreviousStepVelocities(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void reintegrate(const hkSimdFloat32 &, const hkSimdFloat32 &);
    void buildEffMassMatrixAt(const hkVector4f &, hkMatrix3f &) const;
    void reduceKineticEnergy(const hkSimdFloat32 &);
};
// havok/source/common/base/math/vector/hkpackedvector3.h:317  (size 0x4)
struct hkPackedUnitVector8
{
    unsigned int m_packed;   // 0x0
};
namespace hkcdGsk {
    // havok/source/geometry/internal/algorithms/gsk/hkcdgskdata.h:21  (size 0x5)
    struct Cache
    {
        unsigned char m_vertexIds[4];   // 0x0
        unsigned char m_dimAb;   // 0x4
    };
}
// havok/source/physics/physics/hknptypes.h:355  (size 0x1)
struct hknpCollisionCacheType
{
    // src: PC_PDB_2019 hknpCollisionCacheType::Enum
    enum Enum
    {
        TRIGGER = 0,
        GSK = 1,
        SET_SHAPE_KEY_A = 2,
        COMPOSITE_BASE = 3,
        CONVEX_COMPOSITE = 3,
        COMPOSITE_COMPOSITE = 4,
        DISTANCE_FIELD = 5,
        SHAPE_KEY_ARRAY = 6,
        USER = 7,
        NUM_TYPES = 8
    };
};
// havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h:51  (size 0x10)
class hknpCollisionCacheStream;
class hknpCollisionCacheWriter;
struct hknpCollisionCache
{
    hknpBodyId m_bodyA;   // 0x0
    hknpBodyId m_bodyB;   // 0x4
    hkEnum<hknpCollisionCacheType::Enum,unsigned char> m_type;   // 0x8
    unsigned char m_sizeDiv16;   // 0x9
#if defined(HKNP_COLLISION_CACHE_UNIONS)   // opt-in (22 Dec 2026, kit 2026-12-22.1; RedWatchWanderer, who read the members in PC_PDB_2019): the unnamed union itself
    union
    {
        struct { unsigned char m_edgeWeldingInfo; unsigned char m_propertiesStartOffset; } m_gsk;
        struct { unsigned char m_state; } m_trigger;
        unsigned short m_data16;
    } m_scratch;   // 0xa
#else
    __declspec(align(2)) unsigned char m_scratch[0x2];   // 0xa: unnamed type in the PDB (no record); its bytes up to the next field
#endif
    unsigned short m_linearTim;   // 0xc
    hkFlags<hknpBodyQuality::FlagsEnum,unsigned short> m_qualityFlagsOrTriggerFlags;   // 0xe

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int getSizeInBytes() const;
    void destructAndKillJacobian(const hknpSimulationThreadContext &, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpBodyId, hknpBodyId, int);
    void moveChildCachesWithoutConsuming(const hknpSimulationThreadContext &, hknpCollisionCacheWriter *);
    unsigned int getShapeKey() const;
    void init(int, int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void destruct(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, int);
};
// havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h:27  (size 0x20)
struct hknpJacobianConsumer;
struct hknpSolverInfo;
struct hknpGskCollisionCache : public hknpCollisionCache
{
    // src: PC_PDB_2019 (hknpGskCollisionCache::hasManifoldData, hknpconvexconvexcollisioncache.inl:57-59, 0x14175a6c0)
    __forceinline bool hasManifoldData() const { return m_sizeDiv16 > 2; }
    hkcdGsk::Cache m_gskCache;   // 0x10
    unsigned char m_propertyKeysUsed;   // 0x15
    hknpMaterialId m_shapeBmaterialId;   // 0x16
    unsigned int m_propertyOffsets;   // 0x18
    hkPackedUnitVector8 m_separatingNormal;   // 0x1c
    // src: PC_PDB_2019 (hknpGskCollisionCache::promoteTo, 0x141911e90)
    template<typename T>
    __forceinline T* promoteTo(int sizeOfT)
    {
        T* dst = static_cast<T*>(this);
        hkString::memClear16(&dst->m_manifoldSolverInfo,
            static_cast<int>((sizeOfT + 0x40 - sizeof(hknpGskCollisionCache)) >> 4));
        dst->m_maxImpulse.setMax();
        dst->m_fractionOfClippedImpulseToApply = 0xff;
        dst->m_sizeDiv16 = static_cast<hkUint8>(sizeOfT >> 4);
#if defined(HKNP_COLLISION_CACHE_UNIONS)   // opt-in (22 Dec 2026, kit 2026-12-22.1; RedWatchWanderer, who read the members in PC_PDB_2019): the unnamed union itself
        dst->m_scratch.m_gsk.m_propertiesStartOffset = static_cast<hkUint8>(sizeOfT >> 4);
#else
        dst->m_scratch[1] = static_cast<hkUint8>(sizeOfT >> 4);
#endif
        dst->m_propertyOffsets = 0xaaa00;
        return dst;
    }

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void construct(const hknpWorld &, const hknpBody &, const hknpBody &, hknpCollisionCacheWriter *);
    void init();
    void _destructCollisionCacheImpl(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpJacobianConsumer *, const hknpCdBodyBase &, const hknpCdBodyBase &, int) const;
    void setQuality(const hknpSolverInfo &, const hknpBody &, const hknpBodyQuality *, const hknpMaterial &, const hknpShape &, const hknpBody &, const hknpBodyQuality *, const hknpMaterial &, const hknpShape &);
};
// havok/source/geometry/internal/types/hkcdmanifold4.h:19  (size 0x80)
struct hkcdManifold4
{
    int m_numPoints;   // 0x0
    float m_minimumDistance;   // 0x4
    hkVector4f m_normal;   // 0x10
    hkVector4f m_weldNormal;   // 0x20
    float m_distances[4];   // 0x30
    hkVector4f m_positions[4];   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hkSimdFloat32 getDistance(int) const;
    hkSimdFloat32 getMinimumDistance() const;
};
// havok/source/physics/physics/collide/narrowphase/hknpmanifold.h:17  (size 0x80)
struct hknpManifoldBase : public hkcdManifold4
{
    // src: PC_PDB_2019 hknpManifoldBase::ManifoldType
    enum ManifoldType
    {
        TYPE_NORMAL = 0,
        TYPE_TRIGGER = 1,
        TYPE_TOI = 2,
        TYPE_DISABLED = 3
    };
};
// havok/source/physics/physics/collide/narrowphase/hknpmanifold.h:39  (size 0x100)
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
// havok/source/physics/physics/collide/narrowphase/hknpmanifold.h:124  (size 0x100)
struct hknpManifold : public hknpPaddedManifold<0>
{
};
// havok/source/physics/physics/hknptypes.h:379  (size 0x1)
struct hknpCollisionCacheDestructReason
{
    // src: PC_PDB_2019 hknpCollisionCacheDestructReason::Enum
    enum Enum
    {
        AABBS_DONT_OVERLAP = 0,
        OBJECTS_TOO_FAR = 1,
        BODY_IS_INVALID = 2,
        SHAPE_TAG_CHANGED = 3,
        CACHE_DISABLED = 4,
        CACHE_DEACTIVATED = 5,
        CACHE_DELETED_BY_USER = 6,
        CACHE_DUPLICATED_ENTRY_FOUND = 7,
        BODY_MOTION_CHANGED = 8
    };
};
// havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h:145  (size 0x4)
struct hknpManifoldSolverInfo
{
    // src: PC_PDB_2019 hknpManifoldSolverInfo::FlagsEnum
    enum FlagsEnum
    {
        WAS_CONTACT_IMPULSE_APPLIED = 0x1,
        RAISE_CONTACT_IMPULSE_CONTINUED_EVENTS = 0x2,
        RAISE_CONTACT_IMPULSE_FINISHED_EVENTS = 0x4,
        WAS_TRIGGER_ENTERED = 0x8,
        WAS_TRIGGER_PENETRATING = 0x10,
        USER_FLAG_0 = 0x20,
        USER_FLAG_1 = 0x40,
        USER_FLAG_2 = 0x80
    };
    hkHalf m_frictionRhsMultiplier;   // 0x0
    unsigned char m_manifoldIndex;   // 0x2
    hkFlags<hknpManifoldSolverInfo::FlagsEnum,unsigned char> m_flags;   // 0x3
};
// src: PC_PDB_2019 (hknpContactPointSolverProperties, hknpconvexconvexcollisioncache.inl:369-390: n contact points, rounded up to 4, of
// impulses, then distance offsets, then previous-frame right-hand sides)
struct hknpContactPointSolverProperties
{
    float m_impulsesAppliedBuffer[4];   // 0x0
    float m_distanceOffset[4];          // 0x10
    float m_prevFrameRhs[4];            // 0x20

    static __forceinline int getSizeOfBuffer(int numContactPoints)
    {
        return static_cast<int>(HK_NEXT_MULTIPLE_OF(4, numContactPoints) * sizeof(float));
    }
    static __forceinline int getTotalSize(int numContactPoints)
    {
        return 3 * getSizeOfBuffer(numContactPoints);
    }
    // src: PC_PDB_2019 (hknpContactPointSolverProperties::getImpulsesApplied, 0x1416d4f00)
    __forceinline float* getImpulsesApplied() { return reinterpret_cast<float*>(this); }
    __forceinline float* getDistanceOffsets(int numContactPoints)
    {
        return hkAddByteOffset(reinterpret_cast<float*>(this), getSizeOfBuffer(numContactPoints));
    }
    __forceinline float* getPrevFrameRhs(int numContactPoints)
    {
        return hkAddByteOffset(reinterpret_cast<float*>(this), 2 * getSizeOfBuffer(numContactPoints));
    }
    __forceinline void clear(int numContactPoints)
    {
        hkString::memClear16(this, getTotalSize(numContactPoints) >> 4);
    }

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void relocate(int, int);
};
// havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h:182  (size 0x50)
class hknpCsContactJacWriter;
struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
    // src: PC_PDB_2019 (hknpconvexconvexcollisioncache.inl:119-300)
    __forceinline int getNumContactPoints() const { return m_numContactPoints; }
    __forceinline void setNumContactPointsAssumingSameCacheSize(int numContactPoints)
    {
        m_numContactPoints = static_cast<hkUint8>(numContactPoints);
    }
    __forceinline int getPropertyOffset(hkUint8 key) const
    {
        int index = (m_propertyOffsets >> (key << 2)) & 0xf;
        return index * 4;
    }
#if defined(HKNP_COLLISION_CACHE_UNIONS)   // opt-in (22 Dec 2026, kit 2026-12-22.1; RedWatchWanderer, who read the members in PC_PDB_2019): the unnamed union itself
    __forceinline int getPropertiesBufferOffset() const { return m_scratch.m_gsk.m_propertiesStartOffset << 4; }
#else
    __forceinline int getPropertiesBufferOffset() const { return m_scratch[1] << 4; }
#endif
    __forceinline int getModifierPropertiesSize() const
    {
        int isFull = m_propertyKeysUsed & 1;
        int sizeIfNotFull = HK_NEXT_MULTIPLE_OF(16, getPropertyOffset(0));
        return sizeIfNotFull * (1 - isFull) + (isFull << 6);
    }
    __forceinline int getSolverPropertiesBufferOffset() const
    {
        return getPropertiesBufferOffset() + getModifierPropertiesSize();
    }
    __forceinline int getSolverPropertiesSize() const
    {
        return hknpContactPointSolverProperties::getTotalSize(getNumContactPoints());
    }
    // src: PC_PDB_2019 0x1416d52f0 (hknpManifoldCollisionCache::getSolverProperties is const and returns a mutable pointer)
    __forceinline hknpContactPointSolverProperties* getSolverProperties() const
    {
        return reinterpret_cast<hknpContactPointSolverProperties*>(hkAddByteOffset(const_cast<hknpManifoldCollisionCache*>(this),
            getSolverPropertiesBufferOffset()));
    }
    __forceinline float* getImpulsesApplied() const
    {
        return getSolverProperties()->getImpulsesApplied();
    }
    __forceinline float* getDistanceOffsets() const
    {
        return getSolverProperties()->getDistanceOffsets(m_numContactPoints);
    }
    __forceinline float* getPreviousFrameRhs() const
    {
        return getSolverProperties()->getPrevFrameRhs(m_numContactPoints);
    }
    // src: PC_PDB_2019 (isNew :113-115 0x141915b90, copySolverProperties :243-245 0x141913850, demoteToCvxCvxCache :146-153 0x1419139b0)
    __forceinline bool isNew() const { return m_propertyOffsets == 0xaaa00; }
    __forceinline void copySolverProperties(void* dst)
    {
        hkString::memCpy16NonEmpty(dst, getSolverProperties(), getSolverPropertiesSize() >> 4);
    }
    __forceinline void demoteToCvxCvxCache()
    {
        m_propertyKeysUsed = 0;
        m_propertyOffsets = 0;
#if defined(HKNP_COLLISION_CACHE_UNIONS)   // opt-in (22 Dec 2026, kit 2026-12-22.1; RedWatchWanderer, who read the members in PC_PDB_2019): the unnamed union itself
        m_scratch.m_gsk.m_propertiesStartOffset = 0;
#else
        m_scratch[1] = 0;
#endif
        m_sizeDiv16 = 2;
    }
    __forceinline void clearSolverProperties() { getSolverProperties()->clear(getNumContactPoints()); }
    __forceinline void setNumContactPoints(int numContactPoints, bool keepImpulses)
    {
        if (keepImpulses)
        {
            const int oldNumContactPoints = m_numContactPoints;
            m_numContactPoints = static_cast<hkUint8>(numContactPoints);
            if (numContactPoints > oldNumContactPoints)
            {
                hkString::memSet4(getImpulsesApplied() + oldNumContactPoints, 0,
                    numContactPoints - oldNumContactPoints);
            }
            hkString::memClear16(getDistanceOffsets(), (HK_NEXT_MULTIPLE_OF(4, numContactPoints) * 8) >> 4);
        }
        else
        {
            m_numContactPoints = static_cast<hkUint8>(numContactPoints);
            clearSolverProperties();
        }
        unsigned int newSize = static_cast<unsigned int>(getSolverPropertiesBufferOffset() +
            getSolverPropertiesSize());
        m_sizeDiv16 = static_cast<hkUint8>(newSize >> 4);
    }
    void setFrictionAndRestitution(hknpMaterial const & x, hknpMaterial const & y);   // callee 0x1418eb400
    void fireManifoldDestroyed(hknpSimulationThreadContext const & tl, hknpModifierSharedData const & sharedData, hknpCdBodyBase const & cdBodyA, hknpCdBodyBase const & cdBodyB, hknpCollisionCacheDestructReason::Enum reason);   // callee 0x1418eb550
    // src: PC_PDB_2019 (hknpManifoldCollisionCache::_fireManifoldDestroyed, hknpconvexconvexcollisioncache.inl:162-186, 0x141787380)
    __forceinline void _fireManifoldDestroyed(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
        hknpCollisionCacheDestructReason::Enum reason);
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
#if defined(HKNP_COLLISION_CACHE_UNIONS)   // opt-in (22 Dec 2026, kit 2026-12-22.1; RedWatchWanderer, who read the members in PC_PDB_2019): the unnamed union itself
    union
    {
        struct { unsigned short m_contactCacheLinearTim; unsigned char m_contactCacheMaxAngTim; } m_cvxCvx;
        unsigned int m_generic;
    } m_scratch2;   // 0x3c
#else
    __declspec(align(4)) unsigned char m_scratch2[0x4];   // 0x3c: unnamed type in the PDB (no record); its bytes up to the next field
#endif
    hkVector4f m_integratedFrictionRhs;   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void setContactJacobian(hknpCsContactJacWriter *, void *);
    void getPointIds(unsigned int *) const;
    void *allocateProperty(int, unsigned int, unsigned int);
    int getModifierPropertiesOffset() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void setPropertyOffset(unsigned char, unsigned int);
};
hkcdGsk::GetClosestPointStatus hknpConvexConvexShapeBaseInterfaceGetClosestPoint(void const * shapeA, void const * shapeB, hkcdGsk::GetClosestPointInput const & input, hkcdGsk::Cache * __restrict cache, hkcdGsk::GetClosestPointOutput & output);   // callee 0x141901bb0

// Base math/monitor structs follow hkPlanarPrelude.h (hkcdGskData.h, hkMonitorStream.h); all hknp* layouts from PC_PDB_2019.
namespace hkcdGsk {
    struct GetClosestPointInput
    {
        GetClosestPointInput()
            :   m_handlePenetration(true)
            ,   m_terminationGrowthRate(1.4f)
        {
            m_coreCollisionTolerance = hkSimdFloat32::getConstant(HK_QUADREAL_MAX);
        }

        hkTransformf m_aTb;
        hkPadSpu<hkUint32> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<hkFloat32> m_terminationGrowthRate;
    };
    struct GetClosestPointOutput
    {
// Base math/monitor structs follow hkPlanarPrelude.h (hkcdGskData.h, hkMonitorStream.h); all hknp* layouts from PC_PDB_2019.
        __forceinline hkSimdFloat32 getDistance() { return m_distance; }
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
}
// src: PC_PDB_2019 (hknpconvexconvexcollisioncache.h)
struct hknpConvexConvexManifoldCollisionCache : public hknpManifoldCollisionCache
{
    // src: PC_PDB_2019 (hknpConvexConvexManifoldCollisionCache::setFaceIndices, 0x141915d00)
    __forceinline void setFaceIndices(int faceA, int faceB)
    {
        m_faceIndices = static_cast<hkUint16>((faceA << 8) | faceB);
    }
    hkPackedUnitVector<3> m_normal;   // 0x50
    unsigned short m_faceIndices;   // 0x56
    // src: PC_PDB_2019 (hknpConvexConvexManifoldCollisionCache::getVertexMask, 0x1419154a0)
    __forceinline int* getVertexMask() { return reinterpret_cast<int*>(m_bestQuad); }
    unsigned char m_bestQuad[4];   // 0x58
    unsigned char m_angularTim;   // 0x5c
    unsigned char m_angularTimPadding[1];   // 0x5d
    unsigned char m_startPointIndex;   // 0x5e
    unsigned short m_contactCacheLinearTim;   // 0x60

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void getPointIds(unsigned int *) const;
};
// src: PC_PDB_2019 (hknpconvexconvexcollisioncache.h)
struct hknpConvexConvexManifoldCollisionCacheWithFaceIndex : public hknpConvexConvexManifoldCollisionCache
{
    unsigned int m_faceIdA;   // 0x70
    unsigned int m_faceIdB;   // 0x74
    unsigned char m_padding5[8];   // 0x78
};

// src: Havok 2014.1.0 SDK (hkMonitorStream.inl:284-320)
__forceinline void hkAppendScopeToMultiTimer(hkMonitorStream::MultiTimerCommand* __restrict multiTimer,
    const hkMonitorStream::TimerCommand* scopeTime)
{
    multiTimer->m_timerCommand += *scopeTime;
    ++multiTimer->m_callCount;
}

class hkMultiTimerScopeHelper
{
public:
    __forceinline hkMultiTimerScopeHelper(hkMonitorStream::MultiTimerCommand* __restrict timer)
    : m_timer(timer)
    {
        if (m_timer->m_timerCommand.m_time1 == 0)
        {
            m_scopeTime.setTime();
        }
    }

    __forceinline ~hkMultiTimerScopeHelper()
    {
        if (m_timer->m_timerCommand.m_time1 == 0)
        {
            hkMonitorStream::TimerCommand curTime;
            curTime.setTime();
            curTime.m_time0 = hkMonitorStream::TimerCommand::subtract(curTime.m_time0, m_scopeTime.m_time0);
            curTime.m_time1 = 0;
            hkAppendScopeToMultiTimer(m_timer, &curTime);
        }
    }

    hkMonitorStream::MultiTimerCommand* __restrict m_timer;
    hkMonitorStream::TimerCommand m_scopeTime;
};

// src: PC_PDB_2019 (hknpmodifier.h; virtual order from the PDB)
class hknpModifier
{
public:
    struct ManifoldCreatedCallbackInput
    {
        hknpManifoldCollisionCache* m_collisionCache;   // 0x0
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory;   // 0x8
        hknpManifold* m_manifold;   // 0x10
    };
    virtual ~hknpModifier();
    virtual int getEnabledFunctions() = 0;
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
        ManifoldCreatedCallbackInput* info);
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
        hknpManifold* manifold);
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
        hknpManifoldCollisionCache* cache, hknpCollisionCacheDestructReason::Enum reason);
};
// src: PC_PDB_2019 (hknpweldingmodifier.h; virtual order from the PDB)
class hknpWeldingModifier
{
public:
    struct WeldingInfo
    {
        hkFlags<hknpBodyQuality::FlagsEnum, hkUint32> m_qualityFlags;   // 0x0
    };
    virtual ~hknpWeldingModifier();
    virtual void postMeshCollideCallback(const hknpSimulationThreadContext& tl,
        const hknpModifierSharedData& sharedData, const WeldingInfo& wInfo, const hknpCdBody& cdBodyA,
        const hknpCdBodyBase& cdBodyB, hknpManifold* manifolds, int numManifolds) = 0;
};

// Shared declarations for the hknpFullManifoldUtil / 2D fast-process manifold helpers.
// src: PC_PDB_2019 (hknpfullmanifoldutil.h:27, hknpfullmanifoldutil.inl:545-630; layout and signatures from the PDB)
struct hknpManifoldUtilVertices
{
    // src: PC_PDB_2019 (hknpManifoldUtilVertices::ctor, 0x141911fb0)
    __forceinline hknpManifoldUtilVertices() {}
    // src: PC_PDB_2019 (hknpManifoldUtilVertices::getDistance, 0x141915290)
    __forceinline hkSimdFloat32 getDistance(int index) const
    {
        return hkSimdFloat32::fromFloat(m_distancesABB[index]);
    }
    __forceinline void getVertexWs(int index, hkVector4f& vertexOut) const
    {
        hkSimdFloat32 u;
        u.load<1>(&m_verticesABB_u[index]);
        hkSimdFloat32 v;
        v.load<1>(&m_verticesABB_v[index]);
        vertexOut.setAddMul(m_pos0Ws, m_uAxisWs, u);
        vertexOut.addMul(m_vAxisWs, v);
    }
    __forceinline void set4VerticesAbb(int index, const hk4xVector2f& v)
    {
        v.m_x.store<4>(&m_verticesABB_u[index]);
        v.m_y.store<4>(&m_verticesABB_v[index]);
    }
    __forceinline void get4VerticesAbb(int index, hk4xVector2f& v)
    {
        v.m_x.load<4>(&m_verticesABB_u[index]);
        v.m_y.load<4>(&m_verticesABB_v[index]);
    }
    __forceinline hkSimdFloat32 distanceBetweenSqrd(int indexA, int indexB) const
    {
        hkSimdFloat32 uB;
        uB.load<1>(&m_verticesABB_u[indexB]);
        hkSimdFloat32 uA;
        uA.load<1>(&m_verticesABB_u[indexA]);
        hkSimdFloat32 vA;
        vA.load<1>(&m_verticesABB_v[indexA]);
        hkSimdFloat32 du;
        du.setSub(uA, uB);
        hkSimdFloat32 vB;
        vB.load<1>(&m_verticesABB_v[indexB]);
        hkSimdFloat32 dv;
        dv.setSub(vA, vB);
        return dv * dv + du * du;
    }
    // src: PC_PDB_2019 (hknpManifoldUtilVertices::vertexIsValid, 0x141915f00; hkAddByteOffsetConst<hkVector4fComparison> 0x141911e70)
    // src: PC_PDB_2019 (0x141911e70, hkAddByteOffsetConst)
    __forceinline int vertexIsValid(int index) const
    {
        return *reinterpret_cast<const int*>(hkAddByteOffsetConst(m_isValid, index * sizeof(int)));
    }

    hkVector4f m_normalWs;   // 0x0
    hkVector4f m_uAxisWs;   // 0x10
    hkVector4f m_vAxisWs;   // 0x20
    hkVector4f m_pos0Ws;   // 0x30
    hkSimdFloat32 m_minDistance;   // 0x40
    hkVector4f m_distancesB[5];   // 0x50
    hkVector4fComparison m_isValid[12];   // 0xa0
    __declspec(align(16)) float m_distancesABB[48];   // 0x160
    hk4xVector2f m_verticesB[5];   // 0x220
    __declspec(align(16)) float m_verticesABB_u[48];   // 0x2c0
    __declspec(align(16)) float m_verticesABB_v[48];   // 0x380
    hkDebugOnlyMember<int> m_debugNumContactPoints;   // 0x440
};

// src: PC_PDB_2019 (hknpfullmanifoldutil.inl; signatures of the out-of-line copies 0x141912080, 0x141913010, 0x141913060, 0x141913b40, 0x141914210)
struct hknpFullManifoldUtil
{
    static __forceinline void build2dVertices(const hkTransformf& aTb, const hkTransformf& wTa,
        const hkVector4f& gskNormalInAIn,
        const hkVector4f* __restrict const vA, const hkSimdFloat32& radiusA, const int numVerticesA,
            const hkVector4f& planeA, const hkVector4f& normalA,
        const hkVector4f* __restrict const vB, const hkSimdFloat32& radiusB, const int numVerticesB,
            const hkVector4f& planeB, const hkVector4f& normalB,
        hknpManifoldUtilVertices* __restrict vOut);
    static __forceinline hkSimdFloat32 closestDistanceOf4Points(const float* distances, int i0, int i1, int i2,
        int i3);
    static __forceinline void closestDistanceOfActivePoints(const float* distances, int numVerts,
        const hkVector4fComparison* activePoints, hkSimdFloat32& distanceOut);
    static __forceinline void faceFaceIntersect_2D(hknpManifoldUtilVertices* __restrict verts, const int numVerticesA,
        const int numVerticesB);
    // src: PC_PDB_2019 0x141914210 public signature, type 0xdf897
    static __forceinline void faceFaceIntersect_2D_4(hknpManifoldUtilVertices* verts);
};

// src: PC_PDB_2019 (hknpgskutil.h:19, hknpgskutil.h:246; signature of 0x1419146d0)
struct hknpGskUtil
{
    // src: PC_PDB_2019 (hknpGskUtil::vertexIsValid, hknpgskutil.h:226)
    static __forceinline hkUint32 vertexIsValid(const hkVector4fComparison* activePoints, int i)
    {
        return reinterpret_cast<const hkUint32*>(activePoints)[i] & 0x80000000;
    }

    static __forceinline int findBestQuad2D_isNotFlat2(const float* __restrict contacts_u,
        const float* __restrict contacts_v, int numContacts,
        const hkVector4fComparison* activePoints, const float* distances, const hkSimdFloat32& collisionAccuracy,
        int* __restrict const quadOut, int* totalNumberOfValidPoints);
};

// Small helpers of hknpcollision2dfastprocessutil.inl.

// src: PC_PDB_2019 (hknpfullmanifoldutil.inl:838, 0x141913010)

// Layout verification (341 PC_PDB_2019 sizeof/offsetof static_asserts)
#include <stddef.h>
static_assert(sizeof(hknpConvexConvexManifoldCollisionCache) == 0x70, "sizeof(hknpConvexConvexManifoldCollisionCache)");
static_assert(offsetof(hknpConvexConvexManifoldCollisionCache, m_angularTim) == 0x5c, "offsetof(hknpConvexConvexManifoldCollisionCache, m_angularTim)");
static_assert(sizeof(hknpConvexConvexManifoldCollisionCacheWithFaceIndex) == 0x80, "sizeof(hknpConvexConvexManifoldCollisionCacheWithFaceIndex)");
static_assert(offsetof(hknpConvexConvexManifoldCollisionCacheWithFaceIndex, m_faceIdA) == 0x70, "offsetof(hknpConvexConvexManifoldCollisionCacheWithFaceIndex, m_faceIdA)");
static_assert(offsetof(hknpConvexConvexManifoldCollisionCacheWithFaceIndex, m_faceIdB) == 0x74, "offsetof(hknpConvexConvexManifoldCollisionCacheWithFaceIndex, m_faceIdB)");
static_assert(sizeof(hkcdGsk::GetClosestPointInput) == 0x70, "sizeof(hkcdGsk::GetClosestPointInput)");
static_assert(sizeof(hknpManifoldUtilVertices) == 0x450, "sizeof(hknpManifoldUtilVertices)");
static_assert(offsetof(hknpManifoldUtilVertices, m_isValid) == 0xa0, "offsetof(hknpManifoldUtilVertices, m_isValid)");
static_assert(offsetof(hknpManifoldUtilVertices, m_distancesABB) == 0x160, "offsetof(hknpManifoldUtilVertices, m_distancesABB)");
static_assert(offsetof(hknpManifoldUtilVertices, m_verticesB) == 0x220, "offsetof(hknpManifoldUtilVertices, m_verticesB)");
static_assert(offsetof(hknpManifoldUtilVertices, m_verticesABB_u) == 0x2c0, "offsetof(hknpManifoldUtilVertices, m_verticesABB_u)");
static_assert(offsetof(hknpManifoldUtilVertices, m_verticesABB_v) == 0x380, "offsetof(hknpManifoldUtilVertices, m_verticesABB_v)");
static_assert(sizeof(hknpCollision2DFastProcessUtil) == 1, "sizeof(hknpCollision2DFastProcessUtil)");
static_assert(sizeof(hknpSimulationThreadContext) == 992, "sizeof(hknpSimulationThreadContext)");
static_assert(offsetof(hknpSimulationThreadContext, m_world) == 0, "offsetof(hknpSimulationThreadContext, m_world)");
static_assert(offsetof(hknpSimulationThreadContext, m_qualities) == 8, "offsetof(hknpSimulationThreadContext, m_qualities)");
static_assert(offsetof(hknpSimulationThreadContext, m_numQualities) == 16, "offsetof(hknpSimulationThreadContext, m_numQualities)");
static_assert(offsetof(hknpSimulationThreadContext, m_materials) == 24, "offsetof(hknpSimulationThreadContext, m_materials)");
static_assert(offsetof(hknpSimulationThreadContext, m_numMaterials) == 32, "offsetof(hknpSimulationThreadContext, m_numMaterials)");
static_assert(offsetof(hknpSimulationThreadContext, m_motionProperties) == 40, "offsetof(hknpSimulationThreadContext, m_motionProperties)");
static_assert(offsetof(hknpSimulationThreadContext, m_modifierManager) == 48, "offsetof(hknpSimulationThreadContext, m_modifierManager)");
static_assert(offsetof(hknpSimulationThreadContext, m_shapeTagCodec) == 56, "offsetof(hknpSimulationThreadContext, m_shapeTagCodec)");
static_assert(offsetof(hknpSimulationThreadContext, m_contactSolverType) == 64, "offsetof(hknpSimulationThreadContext, m_contactSolverType)");
static_assert(offsetof(hknpSimulationThreadContext, m_triangleShapePrototype0) == 80, "offsetof(hknpSimulationThreadContext, m_triangleShapePrototype0)");
static_assert(offsetof(hknpSimulationThreadContext, m_triangleShapePrototype1) == 320, "offsetof(hknpSimulationThreadContext, m_triangleShapePrototype1)");
static_assert(offsetof(hknpSimulationThreadContext, m_triangleShapePrototypes) == 560, "offsetof(hknpSimulationThreadContext, m_triangleShapePrototypes)");
static_assert(offsetof(hknpSimulationThreadContext, m_deactivationData) == 576, "offsetof(hknpSimulationThreadContext, m_deactivationData)");
static_assert(offsetof(hknpSimulationThreadContext, m_solverStepInfo) == 584, "offsetof(hknpSimulationThreadContext, m_solverStepInfo)");
static_assert(offsetof(hknpSimulationThreadContext, m_deactivationStepInfo) == 592, "offsetof(hknpSimulationThreadContext, m_deactivationStepInfo)");
static_assert(offsetof(hknpSimulationThreadContext, m_cellIdxToGlobalSolverId) == 600, "offsetof(hknpSimulationThreadContext, m_cellIdxToGlobalSolverId)");
static_assert(offsetof(hknpSimulationThreadContext, m_spaceSplitterData) == 608, "offsetof(hknpSimulationThreadContext, m_spaceSplitterData)");
static_assert(offsetof(hknpSimulationThreadContext, m_useHeapMemoryForJacobians) == 616, "offsetof(hknpSimulationThreadContext, m_useHeapMemoryForJacobians)");
static_assert(offsetof(hknpSimulationThreadContext, m_tempAllocator) == 624, "offsetof(hknpSimulationThreadContext, m_tempAllocator)");
static_assert(offsetof(hknpSimulationThreadContext, m_heapAllocator) == 632, "offsetof(hknpSimulationThreadContext, m_heapAllocator)");
static_assert(offsetof(hknpSimulationThreadContext, m_jacobianAllocator) == 640, "offsetof(hknpSimulationThreadContext, m_jacobianAllocator)");
static_assert(offsetof(hknpSimulationThreadContext, m_jacInjectors) == 648, "offsetof(hknpSimulationThreadContext, m_jacInjectors)");
static_assert(offsetof(hknpSimulationThreadContext, m_commandBlockStream) == 672, "offsetof(hknpSimulationThreadContext, m_commandBlockStream)");
static_assert(offsetof(hknpSimulationThreadContext, m_commandWriter) == 928, "offsetof(hknpSimulationThreadContext, m_commandWriter)");
static_assert(offsetof(hknpSimulationThreadContext, m_commandGrid) == 936, "offsetof(hknpSimulationThreadContext, m_commandGrid)");
static_assert(offsetof(hknpSimulationThreadContext, m_currentGridEntryRange) == 944, "offsetof(hknpSimulationThreadContext, m_currentGridEntryRange)");
static_assert(offsetof(hknpSimulationThreadContext, m_currentGridEntryDebug) == 976, "offsetof(hknpSimulationThreadContext, m_currentGridEntryDebug)");
static_assert(sizeof(hknpBodyId) == 4, "sizeof(hknpBodyId)");
static_assert(sizeof(hknpMotionId) == 4, "sizeof(hknpMotionId)");
static_assert(sizeof(hkBlockStreamBase::Stream) == 256, "sizeof(hkBlockStreamBase::Stream)");
static_assert(offsetof(hkBlockStreamBase::Stream, m_allocator) == 0, "offsetof(hkBlockStreamBase::Stream, m_allocator)");
static_assert(offsetof(hkBlockStreamBase::Stream, m_numTotalElements) == 8, "offsetof(hkBlockStreamBase::Stream, m_numTotalElements)");
static_assert(offsetof(hkBlockStreamBase::Stream, m_blockStreamPpu) == 16, "offsetof(hkBlockStreamBase::Stream, m_blockStreamPpu)");
static_assert(offsetof(hkBlockStreamBase::Stream, m_partiallyFreed) == 24, "offsetof(hkBlockStreamBase::Stream, m_partiallyFreed)");
static_assert(offsetof(hkBlockStreamBase::Stream, m_zeroNewBlocks) == 25, "offsetof(hkBlockStreamBase::Stream, m_zeroNewBlocks)");
static_assert(offsetof(hkBlockStreamBase::Stream, m_isLocked) == 26, "offsetof(hkBlockStreamBase::Stream, m_isLocked)");
static_assert(offsetof(hkBlockStreamBase::Stream, m_spuWronglySentConsumedBlockStreamBack) == 27, "offsetof(hkBlockStreamBase::Stream, m_spuWronglySentConsumedBlockStreamBack)");
static_assert(offsetof(hkBlockStreamBase::Stream, m_blocks) == 32, "offsetof(hkBlockStreamBase::Stream, m_blocks)");
static_assert(sizeof(hknpContactSolverType) == 1, "sizeof(hknpContactSolverType)");
static_assert(sizeof(hknpBodyQuality) == 16, "sizeof(hknpBodyQuality)");
static_assert(offsetof(hknpBodyQuality, m_priority) == 0, "offsetof(hknpBodyQuality, m_priority)");
static_assert(offsetof(hknpBodyQuality, m_supportedFlags) == 4, "offsetof(hknpBodyQuality, m_supportedFlags)");
static_assert(offsetof(hknpBodyQuality, m_requestedFlags) == 8, "offsetof(hknpBodyQuality, m_requestedFlags)");
static_assert(offsetof(hknpBodyQuality, m_contactCachingRelativeMovementThreshold) == 12, "offsetof(hknpBodyQuality, m_contactCachingRelativeMovementThreshold)");
static_assert(sizeof(hknpMaterial) == 80, "sizeof(hknpMaterial)");
static_assert(offsetof(hknpMaterial, m_name) == 0, "offsetof(hknpMaterial, m_name)");
static_assert(offsetof(hknpMaterial, m_isExclusive) == 8, "offsetof(hknpMaterial, m_isExclusive)");
static_assert(offsetof(hknpMaterial, m_flags) == 12, "offsetof(hknpMaterial, m_flags)");
static_assert(offsetof(hknpMaterial, m_triggerType) == 16, "offsetof(hknpMaterial, m_triggerType)");
static_assert(offsetof(hknpMaterial, m_triggerManifoldTolerance) == 17, "offsetof(hknpMaterial, m_triggerManifoldTolerance)");
static_assert(offsetof(hknpMaterial, m_dynamicFriction) == 18, "offsetof(hknpMaterial, m_dynamicFriction)");
static_assert(offsetof(hknpMaterial, m_staticFriction) == 20, "offsetof(hknpMaterial, m_staticFriction)");
static_assert(offsetof(hknpMaterial, m_restitution) == 22, "offsetof(hknpMaterial, m_restitution)");
static_assert(offsetof(hknpMaterial, m_frictionCombinePolicy) == 24, "offsetof(hknpMaterial, m_frictionCombinePolicy)");
static_assert(offsetof(hknpMaterial, m_restitutionCombinePolicy) == 25, "offsetof(hknpMaterial, m_restitutionCombinePolicy)");
static_assert(offsetof(hknpMaterial, m_weldingTolerance) == 26, "offsetof(hknpMaterial, m_weldingTolerance)");
static_assert(offsetof(hknpMaterial, m_maxContactImpulse) == 28, "offsetof(hknpMaterial, m_maxContactImpulse)");
static_assert(offsetof(hknpMaterial, m_fractionOfClippedImpulseToApply) == 32, "offsetof(hknpMaterial, m_fractionOfClippedImpulseToApply)");
static_assert(offsetof(hknpMaterial, m_massChangerCategory) == 36, "offsetof(hknpMaterial, m_massChangerCategory)");
static_assert(offsetof(hknpMaterial, m_massChangerHeavyObjectFactor) == 38, "offsetof(hknpMaterial, m_massChangerHeavyObjectFactor)");
static_assert(offsetof(hknpMaterial, m_softContactForceFactor) == 40, "offsetof(hknpMaterial, m_softContactForceFactor)");
static_assert(offsetof(hknpMaterial, m_softContactDampFactor) == 42, "offsetof(hknpMaterial, m_softContactDampFactor)");
static_assert(offsetof(hknpMaterial, m_softContactSeperationVelocity) == 44, "offsetof(hknpMaterial, m_softContactSeperationVelocity)");
static_assert(offsetof(hknpMaterial, m_surfaceVelocity) == 48, "offsetof(hknpMaterial, m_surfaceVelocity)");
static_assert(offsetof(hknpMaterial, m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance) == 56, "offsetof(hknpMaterial, m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance)");
static_assert(offsetof(hknpMaterial, m_userData) == 64, "offsetof(hknpMaterial, m_userData)");
static_assert(offsetof(hknpMaterial, m_isShared) == 72, "offsetof(hknpMaterial, m_isShared)");
static_assert(sizeof(hknpCollisionFlags) == 4, "sizeof(hknpCollisionFlags)");
static_assert(sizeof(hknpMotionProperties) == 64, "sizeof(hknpMotionProperties)");
static_assert(offsetof(hknpMotionProperties, m_isExclusive) == 0, "offsetof(hknpMotionProperties, m_isExclusive)");
static_assert(offsetof(hknpMotionProperties, m_flags) == 4, "offsetof(hknpMotionProperties, m_flags)");
static_assert(offsetof(hknpMotionProperties, m_gravityFactor) == 8, "offsetof(hknpMotionProperties, m_gravityFactor)");
static_assert(offsetof(hknpMotionProperties, m_timeFactor) == 12, "offsetof(hknpMotionProperties, m_timeFactor)");
static_assert(offsetof(hknpMotionProperties, m_maxLinearSpeed) == 16, "offsetof(hknpMotionProperties, m_maxLinearSpeed)");
static_assert(offsetof(hknpMotionProperties, m_maxAngularSpeed) == 20, "offsetof(hknpMotionProperties, m_maxAngularSpeed)");
static_assert(offsetof(hknpMotionProperties, m_linearDamping) == 24, "offsetof(hknpMotionProperties, m_linearDamping)");
static_assert(offsetof(hknpMotionProperties, m_angularDamping) == 28, "offsetof(hknpMotionProperties, m_angularDamping)");
static_assert(offsetof(hknpMotionProperties, m_solverStabilizationSpeedThreshold) == 32, "offsetof(hknpMotionProperties, m_solverStabilizationSpeedThreshold)");
static_assert(offsetof(hknpMotionProperties, m_solverStabilizationSpeedReduction) == 36, "offsetof(hknpMotionProperties, m_solverStabilizationSpeedReduction)");
static_assert(offsetof(hknpMotionProperties, m_maxDistSqrd) == 40, "offsetof(hknpMotionProperties, m_maxDistSqrd)");
static_assert(offsetof(hknpMotionProperties, m_maxRotSqrd) == 44, "offsetof(hknpMotionProperties, m_maxRotSqrd)");
static_assert(offsetof(hknpMotionProperties, m_invBlockSize) == 48, "offsetof(hknpMotionProperties, m_invBlockSize)");
static_assert(offsetof(hknpMotionProperties, m_pathingUpperThreshold) == 52, "offsetof(hknpMotionProperties, m_pathingUpperThreshold)");
static_assert(offsetof(hknpMotionProperties, m_pathingLowerThreshold) == 54, "offsetof(hknpMotionProperties, m_pathingLowerThreshold)");
static_assert(offsetof(hknpMotionProperties, m_numDeactivationFrequencyPasses) == 56, "offsetof(hknpMotionProperties, m_numDeactivationFrequencyPasses)");
static_assert(offsetof(hknpMotionProperties, m_deactivationVelocityScaleSquare) == 57, "offsetof(hknpMotionProperties, m_deactivationVelocityScaleSquare)");
static_assert(offsetof(hknpMotionProperties, m_minimumPathingVelocityScaleSquare) == 58, "offsetof(hknpMotionProperties, m_minimumPathingVelocityScaleSquare)");
static_assert(offsetof(hknpMotionProperties, m_spikingVelocityScaleThresholdSquared) == 59, "offsetof(hknpMotionProperties, m_spikingVelocityScaleThresholdSquared)");
static_assert(offsetof(hknpMotionProperties, m_minimumSpikingVelocityScaleSquared) == 60, "offsetof(hknpMotionProperties, m_minimumSpikingVelocityScaleSquared)");
static_assert(sizeof(hknpModifierManager) == 1560, "sizeof(hknpModifierManager)");
static_assert(offsetof(hknpModifierManager, m_modifiersPerFunction) == 0, "offsetof(hknpModifierManager, m_modifiersPerFunction)");
static_assert(offsetof(hknpModifierManager, m_neighborWeldingModifier) == 1360, "offsetof(hknpModifierManager, m_neighborWeldingModifier)");
static_assert(offsetof(hknpModifierManager, m_motionWeldingModifier) == 1368, "offsetof(hknpModifierManager, m_motionWeldingModifier)");
static_assert(offsetof(hknpModifierManager, m_triangleWeldingModifier) == 1376, "offsetof(hknpModifierManager, m_triangleWeldingModifier)");
static_assert(offsetof(hknpModifierManager, m_constraintSolvers) == 1384, "offsetof(hknpModifierManager, m_constraintSolvers)");
static_assert(offsetof(hknpModifierManager, m_collisionDetectors) == 1448, "offsetof(hknpModifierManager, m_collisionDetectors)");
static_assert(offsetof(hknpModifierManager, m_collisionFilter) == 1512, "offsetof(hknpModifierManager, m_collisionFilter)");
static_assert(offsetof(hknpModifierManager, m_globalBodyFlags) == 1520, "offsetof(hknpModifierManager, m_globalBodyFlags)");
static_assert(offsetof(hknpModifierManager, m_globalBodyFlagCounts) == 1524, "offsetof(hknpModifierManager, m_globalBodyFlagCounts)");
static_assert(sizeof(hknpModifierManager::ModifierEntries) == 136, "sizeof(hknpModifierManager::ModifierEntries)");
static_assert(offsetof(hknpModifierManager::ModifierEntries, m_allEnablingFlags) == 0, "offsetof(hknpModifierManager::ModifierEntries, m_allEnablingFlags)");
static_assert(offsetof(hknpModifierManager::ModifierEntries, m_numModifiers) == 4, "offsetof(hknpModifierManager::ModifierEntries, m_numModifiers)");
static_assert(offsetof(hknpModifierManager::ModifierEntries, m_entries) == 8, "offsetof(hknpModifierManager::ModifierEntries, m_entries)");
static_assert(sizeof(hknpModifierManager::ModifierEntry) == 16, "sizeof(hknpModifierManager::ModifierEntry)");
static_assert(offsetof(hknpModifierManager::ModifierEntry, m_enablingFlags) == 0, "offsetof(hknpModifierManager::ModifierEntry, m_enablingFlags)");
static_assert(offsetof(hknpModifierManager::ModifierEntry, m_modifier) == 8, "offsetof(hknpModifierManager::ModifierEntry, m_modifier)");
static_assert(sizeof(hknpInplaceTriangleShape) == 240, "sizeof(hknpInplaceTriangleShape)");
static_assert(offsetof(hknpInplaceTriangleShape, m_buffer) == 0, "offsetof(hknpInplaceTriangleShape, m_buffer)");
static_assert(sizeof(hknpTriangleShape) == 80, "sizeof(hknpTriangleShape)");
static_assert(sizeof(hknpConvexPolytopeShape) == 80, "sizeof(hknpConvexPolytopeShape)");
static_assert(offsetof(hknpConvexPolytopeShape, m_planes) == 64, "offsetof(hknpConvexPolytopeShape, m_planes)");
static_assert(offsetof(hknpConvexPolytopeShape, m_faces) == 68, "offsetof(hknpConvexPolytopeShape, m_faces)");
static_assert(offsetof(hknpConvexPolytopeShape, m_indices) == 72, "offsetof(hknpConvexPolytopeShape, m_indices)");
static_assert(sizeof(hknpConvexShape) == 64, "sizeof(hknpConvexShape)");
static_assert(offsetof(hknpConvexShape, m_vertices) == 48, "offsetof(hknpConvexShape, m_vertices)");
static_assert(sizeof(hknpShape) == 48, "sizeof(hknpShape)");
static_assert(offsetof(hknpShape, m_flags) == 16, "offsetof(hknpShape, m_flags)");
static_assert(offsetof(hknpShape, m_numShapeKeyBits) == 18, "offsetof(hknpShape, m_numShapeKeyBits)");
static_assert(offsetof(hknpShape, m_dispatchType) == 19, "offsetof(hknpShape, m_dispatchType)");
static_assert(offsetof(hknpShape, m_convexRadius) == 20, "offsetof(hknpShape, m_convexRadius)");
static_assert(offsetof(hknpShape, m_userData) == 24, "offsetof(hknpShape, m_userData)");
static_assert(offsetof(hknpShape, m_properties) == 32, "offsetof(hknpShape, m_properties)");
static_assert(sizeof(hknpCollisionDispatchType) == 1, "sizeof(hknpCollisionDispatchType)");
static_assert(sizeof(hkcdVertex) == 16, "sizeof(hkcdVertex)");
static_assert(sizeof(hkRelArray<hkcdVertex>) == 4, "sizeof(hkRelArray<hkcdVertex>)");
static_assert(offsetof(hkRelArray<hkcdVertex>, m_size) == 0, "offsetof(hkRelArray<hkcdVertex>, m_size)");
static_assert(offsetof(hkRelArray<hkcdVertex>, m_offset) == 2, "offsetof(hkRelArray<hkcdVertex>, m_offset)");
static_assert(sizeof(hkRelArray<hkVector4f>) == 4, "sizeof(hkRelArray<hkVector4f>)");
static_assert(offsetof(hkRelArray<hkVector4f>, m_size) == 0, "offsetof(hkRelArray<hkVector4f>, m_size)");
static_assert(offsetof(hkRelArray<hkVector4f>, m_offset) == 2, "offsetof(hkRelArray<hkVector4f>, m_offset)");
static_assert(sizeof(hknpConvexPolytopeShape::Face) == 4, "sizeof(hknpConvexPolytopeShape::Face)");
static_assert(offsetof(hknpConvexPolytopeShape::Face, m_firstIndex) == 0, "offsetof(hknpConvexPolytopeShape::Face, m_firstIndex)");
static_assert(offsetof(hknpConvexPolytopeShape::Face, m_numIndices) == 2, "offsetof(hknpConvexPolytopeShape::Face, m_numIndices)");
static_assert(offsetof(hknpConvexPolytopeShape::Face, m_minHalfAngle) == 3, "offsetof(hknpConvexPolytopeShape::Face, m_minHalfAngle)");
static_assert(sizeof(hkRelArray<hknpConvexPolytopeShape::Face>) == 4, "sizeof(hkRelArray<hknpConvexPolytopeShape::Face>)");
static_assert(offsetof(hkRelArray<hknpConvexPolytopeShape::Face>, m_size) == 0, "offsetof(hkRelArray<hknpConvexPolytopeShape::Face>, m_size)");
static_assert(offsetof(hkRelArray<hknpConvexPolytopeShape::Face>, m_offset) == 2, "offsetof(hkRelArray<hknpConvexPolytopeShape::Face>, m_offset)");
static_assert(sizeof(hkRelArray<unsigned char>) == 4, "sizeof(hkRelArray<unsigned char>)");
static_assert(offsetof(hkRelArray<unsigned char>, m_size) == 0, "offsetof(hkRelArray<unsigned char>, m_size)");
static_assert(offsetof(hkRelArray<unsigned char>, m_offset) == 2, "offsetof(hkRelArray<unsigned char>, m_offset)");
static_assert(sizeof(hkBlockStream<hkCommand>) == 256, "sizeof(hkBlockStream<hkCommand>)");
static_assert(sizeof(hkBlockStreamBase::LinkedRange) == 32, "sizeof(hkBlockStreamBase::LinkedRange)");
static_assert(offsetof(hkBlockStreamBase::LinkedRange, m_next) == 16, "offsetof(hkBlockStreamBase::LinkedRange, m_next)");
static_assert(sizeof(hkBlockStreamBase::Range) == 16, "sizeof(hkBlockStreamBase::Range)");
static_assert(offsetof(hkBlockStreamBase::Range, m_startBlock) == 0, "offsetof(hkBlockStreamBase::Range, m_startBlock)");
static_assert(offsetof(hkBlockStreamBase::Range, m_startByteLocation) == 8, "offsetof(hkBlockStreamBase::Range, m_startByteLocation)");
static_assert(offsetof(hkBlockStreamBase::Range, m_startBlockNumElements) == 10, "offsetof(hkBlockStreamBase::Range, m_startBlockNumElements)");
static_assert(offsetof(hkBlockStreamBase::Range, m_numElements) == 12, "offsetof(hkBlockStreamBase::Range, m_numElements)");
static_assert(sizeof(hknpCvxCvxCollideTimers) == 56, "sizeof(hknpCvxCvxCollideTimers)");
static_assert(offsetof(hknpCvxCvxCollideTimers, m_CvxCvx) == 0, "offsetof(hknpCvxCvxCollideTimers, m_CvxCvx)");
static_assert(offsetof(hknpCvxCvxCollideTimers, m_Gsk) == 24, "offsetof(hknpCvxCvxCollideTimers, m_Gsk)");
static_assert(offsetof(hknpCvxCvxCollideTimers, m_rerunGskBecauseOfNormal) == 48, "offsetof(hknpCvxCvxCollideTimers, m_rerunGskBecauseOfNormal)");
static_assert(offsetof(hknpCvxCvxCollideTimers, m_skippedSinceNoPredictedHit) == 52, "offsetof(hknpCvxCvxCollideTimers, m_skippedSinceNoPredictedHit)");
static_assert(sizeof(hkMonitorStream::MultiTimerCommand) == 24, "sizeof(hkMonitorStream::MultiTimerCommand)");
static_assert(offsetof(hkMonitorStream::MultiTimerCommand, m_timerCommand) == 0, "offsetof(hkMonitorStream::MultiTimerCommand, m_timerCommand)");
static_assert(offsetof(hkMonitorStream::MultiTimerCommand, m_callCount) == 16, "offsetof(hkMonitorStream::MultiTimerCommand, m_callCount)");
static_assert(sizeof(hkMonitorStream) == 40, "sizeof(hkMonitorStream)");
static_assert(offsetof(hkMonitorStream, m_start) == 0, "offsetof(hkMonitorStream, m_start)");
static_assert(offsetof(hkMonitorStream, m_end) == 8, "offsetof(hkMonitorStream, m_end)");
static_assert(offsetof(hkMonitorStream, m_capacity) == 16, "offsetof(hkMonitorStream, m_capacity)");
static_assert(offsetof(hkMonitorStream, m_capacityMinus16) == 24, "offsetof(hkMonitorStream, m_capacityMinus16)");
static_assert(offsetof(hkMonitorStream, m_isBufferAllocatedOnTheHeap) == 32, "offsetof(hkMonitorStream, m_isBufferAllocatedOnTheHeap)");
static_assert(sizeof(hkMonitorStream::TimerCommand) == 16, "sizeof(hkMonitorStream::TimerCommand)");
static_assert(offsetof(hkMonitorStream::TimerCommand, m_time0) == 8, "offsetof(hkMonitorStream::TimerCommand, m_time0)");
static_assert(offsetof(hkMonitorStream::TimerCommand, m_time1) == 12, "offsetof(hkMonitorStream::TimerCommand, m_time1)");
static_assert(sizeof(hkMonitorStream::Command) == 8, "sizeof(hkMonitorStream::Command)");
static_assert(offsetof(hkMonitorStream::Command, m_commandAndMonitor) == 0, "offsetof(hkMonitorStream::Command, m_commandAndMonitor)");
static_assert(sizeof(hknpModifierSharedData) == 48, "sizeof(hknpModifierSharedData)");
static_assert(offsetof(hknpModifierSharedData, m_lastFrameContactData) == 0, "offsetof(hknpModifierSharedData, m_lastFrameContactData)");
static_assert(offsetof(hknpModifierSharedData, m_spaceSplitter) == 8, "offsetof(hknpModifierSharedData, m_spaceSplitter)");
static_assert(offsetof(hknpModifierSharedData, m_spaceSplitterSize) == 16, "offsetof(hknpModifierSharedData, m_spaceSplitterSize)");
static_assert(offsetof(hknpModifierSharedData, m_solverInfo) == 24, "offsetof(hknpModifierSharedData, m_solverInfo)");
static_assert(offsetof(hknpModifierSharedData, m_collisionTolerance) == 32, "offsetof(hknpModifierSharedData, m_collisionTolerance)");
static_assert(sizeof(hknpCdBody) == 64, "sizeof(hknpCdBody)");
static_assert(offsetof(hknpCdBody, m_leafShape) == 48, "offsetof(hknpCdBody, m_leafShape)");
static_assert(offsetof(hknpCdBody, m_transform) == 56, "offsetof(hknpCdBody, m_transform)");
static_assert(sizeof(hknpCdBodyBase) == 48, "sizeof(hknpCdBodyBase)");
static_assert(offsetof(hknpCdBodyBase, m_body) == 0, "offsetof(hknpCdBodyBase, m_body)");
static_assert(offsetof(hknpCdBodyBase, m_quality) == 8, "offsetof(hknpCdBodyBase, m_quality)");
static_assert(offsetof(hknpCdBodyBase, m_motion) == 16, "offsetof(hknpCdBodyBase, m_motion)");
static_assert(offsetof(hknpCdBodyBase, m_rootShape) == 24, "offsetof(hknpCdBodyBase, m_rootShape)");
static_assert(offsetof(hknpCdBodyBase, m_material) == 32, "offsetof(hknpCdBodyBase, m_material)");
static_assert(offsetof(hknpCdBodyBase, m_shapeKey) == 40, "offsetof(hknpCdBodyBase, m_shapeKey)");
static_assert(sizeof(hknpBody) == 144, "sizeof(hknpBody)");
static_assert(offsetof(hknpBody, m_transform) == 0, "offsetof(hknpBody, m_transform)");
static_assert(offsetof(hknpBody, m_flags) == 64, "offsetof(hknpBody, m_flags)");
static_assert(offsetof(hknpBody, m_collisionFilterInfo) == 68, "offsetof(hknpBody, m_collisionFilterInfo)");
static_assert(offsetof(hknpBody, m_shape) == 72, "offsetof(hknpBody, m_shape)");
static_assert(offsetof(hknpBody, m_aabb) == 80, "offsetof(hknpBody, m_aabb)");
static_assert(offsetof(hknpBody, m_id) == 96, "offsetof(hknpBody, m_id)");
static_assert(offsetof(hknpBody, m_nextAttachedBodyId) == 100, "offsetof(hknpBody, m_nextAttachedBodyId)");
static_assert(offsetof(hknpBody, m_motionId) == 104, "offsetof(hknpBody, m_motionId)");
static_assert(offsetof(hknpBody, m_broadPhaseId) == 108, "offsetof(hknpBody, m_broadPhaseId)");
static_assert(offsetof(hknpBody, m_materialId) == 112, "offsetof(hknpBody, m_materialId)");
static_assert(offsetof(hknpBody, m_qualityId) == 114, "offsetof(hknpBody, m_qualityId)");
static_assert(offsetof(hknpBody, m_timAngle) == 115, "offsetof(hknpBody, m_timAngle)");
static_assert(offsetof(hknpBody, m_maxTimDistance) == 116, "offsetof(hknpBody, m_maxTimDistance)");
static_assert(offsetof(hknpBody, m_maxContactDistance) == 118, "offsetof(hknpBody, m_maxContactDistance)");
static_assert(offsetof(hknpBody, m_indexIntoActiveListOrDeactivatedIslandId) == 120, "offsetof(hknpBody, m_indexIntoActiveListOrDeactivatedIslandId)");
static_assert(offsetof(hknpBody, m_radiusOfComCenteredBoundingSphere) == 124, "offsetof(hknpBody, m_radiusOfComCenteredBoundingSphere)");
static_assert(offsetof(hknpBody, m_spuFlags) == 126, "offsetof(hknpBody, m_spuFlags)");
static_assert(offsetof(hknpBody, m_shapeSizeDiv16) == 127, "offsetof(hknpBody, m_shapeSizeDiv16)");
static_assert(offsetof(hknpBody, m_motionToBodyRotation) == 128, "offsetof(hknpBody, m_motionToBodyRotation)");
static_assert(offsetof(hknpBody, m_userData) == 136, "offsetof(hknpBody, m_userData)");
static_assert(sizeof(hknpMaterialId) == 2, "sizeof(hknpMaterialId)");
static_assert(sizeof(hknpBodyQualityId) == 1, "sizeof(hknpBodyQualityId)");
static_assert(sizeof(hknpMotion) == 128, "sizeof(hknpMotion)");
static_assert(offsetof(hknpMotion, m_centerOfMassAndMassFactor) == 0, "offsetof(hknpMotion, m_centerOfMassAndMassFactor)");
static_assert(offsetof(hknpMotion, m_orientation) == 16, "offsetof(hknpMotion, m_orientation)");
static_assert(offsetof(hknpMotion, m_inverseInertia) == 32, "offsetof(hknpMotion, m_inverseInertia)");
static_assert(offsetof(hknpMotion, m_firstAttachedBodyId) == 40, "offsetof(hknpMotion, m_firstAttachedBodyId)");
static_assert(offsetof(hknpMotion, m_solverId) == 44, "offsetof(hknpMotion, m_solverId)");
static_assert(offsetof(hknpMotion, m_linearVelocityCage) == 48, "offsetof(hknpMotion, m_linearVelocityCage)");
static_assert(offsetof(hknpMotion, m_integrationFactor) == 54, "offsetof(hknpMotion, m_integrationFactor)");
static_assert(offsetof(hknpMotion, m_motionPropertiesId) == 56, "offsetof(hknpMotion, m_motionPropertiesId)");
static_assert(offsetof(hknpMotion, m_maxLinearAccelerationDistancePerStep) == 58, "offsetof(hknpMotion, m_maxLinearAccelerationDistancePerStep)");
static_assert(offsetof(hknpMotion, m_maxRotationToPreventTunneling) == 60, "offsetof(hknpMotion, m_maxRotationToPreventTunneling)");
static_assert(offsetof(hknpMotion, m_cellIndex) == 62, "offsetof(hknpMotion, m_cellIndex)");
static_assert(offsetof(hknpMotion, m_spaceSplitterWeight) == 63, "offsetof(hknpMotion, m_spaceSplitterWeight)");
static_assert(offsetof(hknpMotion, m_linearVelocity) == 64, "offsetof(hknpMotion, m_linearVelocity)");
static_assert(offsetof(hknpMotion, m_angularVelocity) == 80, "offsetof(hknpMotion, m_angularVelocity)");
static_assert(offsetof(hknpMotion, m_previousStepLinearVelocity) == 96, "offsetof(hknpMotion, m_previousStepLinearVelocity)");
static_assert(offsetof(hknpMotion, m_previousStepAngularVelocity) == 112, "offsetof(hknpMotion, m_previousStepAngularVelocity)");
static_assert(sizeof(hknpMotionPropertiesId) == 2, "sizeof(hknpMotionPropertiesId)");
static_assert(sizeof(hknpGskCollisionCache) == 32, "sizeof(hknpGskCollisionCache)");
static_assert(offsetof(hknpGskCollisionCache, m_gskCache) == 16, "offsetof(hknpGskCollisionCache, m_gskCache)");
static_assert(offsetof(hknpGskCollisionCache, m_propertyKeysUsed) == 21, "offsetof(hknpGskCollisionCache, m_propertyKeysUsed)");
static_assert(offsetof(hknpGskCollisionCache, m_shapeBmaterialId) == 22, "offsetof(hknpGskCollisionCache, m_shapeBmaterialId)");
static_assert(offsetof(hknpGskCollisionCache, m_propertyOffsets) == 24, "offsetof(hknpGskCollisionCache, m_propertyOffsets)");
static_assert(offsetof(hknpGskCollisionCache, m_separatingNormal) == 28, "offsetof(hknpGskCollisionCache, m_separatingNormal)");
static_assert(sizeof(hknpCollisionCache) == 16, "sizeof(hknpCollisionCache)");
static_assert(offsetof(hknpCollisionCache, m_bodyA) == 0, "offsetof(hknpCollisionCache, m_bodyA)");
static_assert(offsetof(hknpCollisionCache, m_bodyB) == 4, "offsetof(hknpCollisionCache, m_bodyB)");
static_assert(offsetof(hknpCollisionCache, m_type) == 8, "offsetof(hknpCollisionCache, m_type)");
static_assert(offsetof(hknpCollisionCache, m_sizeDiv16) == 9, "offsetof(hknpCollisionCache, m_sizeDiv16)");
static_assert(offsetof(hknpCollisionCache, m_scratch) == 10, "offsetof(hknpCollisionCache, m_scratch)");
static_assert(offsetof(hknpCollisionCache, m_linearTim) == 12, "offsetof(hknpCollisionCache, m_linearTim)");
static_assert(offsetof(hknpCollisionCache, m_qualityFlagsOrTriggerFlags) == 14, "offsetof(hknpCollisionCache, m_qualityFlagsOrTriggerFlags)");
static_assert(sizeof(hknpCollisionCacheType) == 1, "sizeof(hknpCollisionCacheType)");
static_assert(sizeof(hkcdGsk::Cache) == 5, "sizeof(hkcdGsk::Cache)");
static_assert(offsetof(hkcdGsk::Cache, m_vertexIds) == 0, "offsetof(hkcdGsk::Cache, m_vertexIds)");
static_assert(offsetof(hkcdGsk::Cache, m_dimAb) == 4, "offsetof(hkcdGsk::Cache, m_dimAb)");
static_assert(sizeof(hkPackedUnitVector8) == 4, "sizeof(hkPackedUnitVector8)");
static_assert(offsetof(hkPackedUnitVector8, m_packed) == 0, "offsetof(hkPackedUnitVector8, m_packed)");
static_assert(sizeof(hknpManifold) == 256, "sizeof(hknpManifold)");
static_assert(sizeof(hknpPaddedManifold<0>) == 256, "sizeof(hknpPaddedManifold<0>)");
static_assert(offsetof(hknpPaddedManifold<0>, m_gskPosition) == 128, "offsetof(hknpPaddedManifold<0>, m_gskPosition)");
static_assert(offsetof(hknpPaddedManifold<0>, m_manifoldType) == 144, "offsetof(hknpPaddedManifold<0>, m_manifoldType)");
static_assert(offsetof(hknpPaddedManifold<0>, m_useIncreasedIterations) == 145, "offsetof(hknpPaddedManifold<0>, m_useIncreasedIterations)");
static_assert(offsetof(hknpPaddedManifold<0>, m_isNewSurface) == 146, "offsetof(hknpPaddedManifold<0>, m_isNewSurface)");
static_assert(offsetof(hknpPaddedManifold<0>, m_isNewManifold) == 147, "offsetof(hknpPaddedManifold<0>, m_isNewManifold)");
static_assert(offsetof(hknpPaddedManifold<0>, m_numVerticesOfQuad) == 148, "offsetof(hknpPaddedManifold<0>, m_numVerticesOfQuad)");
static_assert(offsetof(hknpPaddedManifold<0>, m_materialB) == 152, "offsetof(hknpPaddedManifold<0>, m_materialB)");
static_assert(offsetof(hknpPaddedManifold<0>, m_shapeKeyA) == 160, "offsetof(hknpPaddedManifold<0>, m_shapeKeyA)");
static_assert(offsetof(hknpPaddedManifold<0>, m_shapeKeyB) == 164, "offsetof(hknpPaddedManifold<0>, m_shapeKeyB)");
static_assert(offsetof(hknpPaddedManifold<0>, m_collisionCache) == 168, "offsetof(hknpPaddedManifold<0>, m_collisionCache)");
static_assert(offsetof(hknpPaddedManifold<0>, m_collisionCacheInMainMemory) == 176, "offsetof(hknpPaddedManifold<0>, m_collisionCacheInMainMemory)");
static_assert(offsetof(hknpPaddedManifold<0>, m_comAOffset) == 192, "offsetof(hknpPaddedManifold<0>, m_comAOffset)");
static_assert(offsetof(hknpPaddedManifold<0>, m_comBOffset) == 208, "offsetof(hknpPaddedManifold<0>, m_comBOffset)");
static_assert(offsetof(hknpPaddedManifold<0>, m_invInertiaAndMassFactorA) == 224, "offsetof(hknpPaddedManifold<0>, m_invInertiaAndMassFactorA)");
static_assert(offsetof(hknpPaddedManifold<0>, m_invInertiaAndMassFactorB) == 240, "offsetof(hknpPaddedManifold<0>, m_invInertiaAndMassFactorB)");
static_assert(sizeof(hknpManifoldBase) == 128, "sizeof(hknpManifoldBase)");
static_assert(sizeof(hkcdManifold4) == 128, "sizeof(hkcdManifold4)");
static_assert(offsetof(hkcdManifold4, m_numPoints) == 0, "offsetof(hkcdManifold4, m_numPoints)");
static_assert(offsetof(hkcdManifold4, m_minimumDistance) == 4, "offsetof(hkcdManifold4, m_minimumDistance)");
static_assert(offsetof(hkcdManifold4, m_normal) == 16, "offsetof(hkcdManifold4, m_normal)");
static_assert(offsetof(hkcdManifold4, m_weldNormal) == 32, "offsetof(hkcdManifold4, m_weldNormal)");
static_assert(offsetof(hkcdManifold4, m_distances) == 48, "offsetof(hkcdManifold4, m_distances)");
static_assert(offsetof(hkcdManifold4, m_positions) == 64, "offsetof(hkcdManifold4, m_positions)");
static_assert(sizeof(hknpManifoldCollisionCache) == 80, "sizeof(hknpManifoldCollisionCache)");
static_assert(offsetof(hknpManifoldCollisionCache, m_manifoldSolverInfo) == 32, "offsetof(hknpManifoldCollisionCache, m_manifoldSolverInfo)");
static_assert(offsetof(hknpManifoldCollisionCache, m_collisionFlags) == 36, "offsetof(hknpManifoldCollisionCache, m_collisionFlags)");
static_assert(offsetof(hknpManifoldCollisionCache, m_contactJacobianBlock) == 40, "offsetof(hknpManifoldCollisionCache, m_contactJacobianBlock)");
static_assert(offsetof(hknpManifoldCollisionCache, m_contactJacobianOffset) == 48, "offsetof(hknpManifoldCollisionCache, m_contactJacobianOffset)");
static_assert(offsetof(hknpManifoldCollisionCache, m_friction) == 50, "offsetof(hknpManifoldCollisionCache, m_friction)");
static_assert(offsetof(hknpManifoldCollisionCache, m_staticFrictionExtra) == 52, "offsetof(hknpManifoldCollisionCache, m_staticFrictionExtra)");
static_assert(offsetof(hknpManifoldCollisionCache, m_restitution) == 54, "offsetof(hknpManifoldCollisionCache, m_restitution)");
static_assert(offsetof(hknpManifoldCollisionCache, m_maxImpulse) == 56, "offsetof(hknpManifoldCollisionCache, m_maxImpulse)");
static_assert(offsetof(hknpManifoldCollisionCache, m_fractionOfClippedImpulseToApply) == 58, "offsetof(hknpManifoldCollisionCache, m_fractionOfClippedImpulseToApply)");
static_assert(offsetof(hknpManifoldCollisionCache, m_numContactPoints) == 59, "offsetof(hknpManifoldCollisionCache, m_numContactPoints)");
static_assert(offsetof(hknpManifoldCollisionCache, m_scratch2) == 60, "offsetof(hknpManifoldCollisionCache, m_scratch2)");
static_assert(offsetof(hknpManifoldCollisionCache, m_integratedFrictionRhs) == 64, "offsetof(hknpManifoldCollisionCache, m_integratedFrictionRhs)");
static_assert(sizeof(hknpManifoldSolverInfo) == 4, "sizeof(hknpManifoldSolverInfo)");
static_assert(offsetof(hknpManifoldSolverInfo, m_frictionRhsMultiplier) == 0, "offsetof(hknpManifoldSolverInfo, m_frictionRhsMultiplier)");
static_assert(offsetof(hknpManifoldSolverInfo, m_manifoldIndex) == 2, "offsetof(hknpManifoldSolverInfo, m_manifoldIndex)");
static_assert(offsetof(hknpManifoldSolverInfo, m_flags) == 3, "offsetof(hknpManifoldSolverInfo, m_flags)");
static_assert(sizeof(hknpCollisionCacheDestructReason) == 1, "sizeof(hknpCollisionCacheDestructReason)");
static_assert(sizeof(hkMultiTimerScopeHelper) == 0x18, "sizeof(hkMultiTimerScopeHelper)");
static_assert(offsetof(hkMultiTimerScopeHelper, m_timer) == 0x0, "offsetof(hkMultiTimerScopeHelper, m_timer)");
static_assert(offsetof(hkMultiTimerScopeHelper, m_scopeTime) == 0x8, "offsetof(hkMultiTimerScopeHelper, m_scopeTime)");
static_assert(offsetof(hkcdGsk::GetClosestPointInput, m_aTb) == 0x0, "offsetof(hkcdGsk::GetClosestPointInput, m_aTb)");
static_assert(offsetof(hkcdGsk::GetClosestPointInput, m_handlePenetration) == 0x40, "offsetof(hkcdGsk::GetClosestPointInput, m_handlePenetration)");
static_assert(offsetof(hkcdGsk::GetClosestPointInput, m_coreCollisionTolerance) == 0x50, "offsetof(hkcdGsk::GetClosestPointInput, m_coreCollisionTolerance)");
static_assert(offsetof(hkcdGsk::GetClosestPointInput, m_terminationGrowthRate) == 0x60, "offsetof(hkcdGsk::GetClosestPointInput, m_terminationGrowthRate)");
static_assert(sizeof(hkcdGsk::GetClosestPointOutput) == 0x30, "sizeof(hkcdGsk::GetClosestPointOutput)");
static_assert(offsetof(hkcdGsk::GetClosestPointOutput, m_distance) == 0x0, "offsetof(hkcdGsk::GetClosestPointOutput, m_distance)");
static_assert(offsetof(hkcdGsk::GetClosestPointOutput, m_normalInA) == 0x10, "offsetof(hkcdGsk::GetClosestPointOutput, m_normalInA)");
static_assert(offsetof(hkcdGsk::GetClosestPointOutput, m_pointAinA) == 0x20, "offsetof(hkcdGsk::GetClosestPointOutput, m_pointAinA)");
static_assert(sizeof(hknpContactPointSolverProperties) == 0x30, "sizeof(hknpContactPointSolverProperties)");
static_assert(offsetof(hknpContactPointSolverProperties, m_impulsesAppliedBuffer) == 0x0, "offsetof(hknpContactPointSolverProperties, m_impulsesAppliedBuffer)");
static_assert(offsetof(hknpContactPointSolverProperties, m_distanceOffset) == 0x10, "offsetof(hknpContactPointSolverProperties, m_distanceOffset)");
static_assert(offsetof(hknpContactPointSolverProperties, m_prevFrameRhs) == 0x20, "offsetof(hknpContactPointSolverProperties, m_prevFrameRhs)");
static_assert(offsetof(hknpConvexConvexManifoldCollisionCache, m_normal) == 0x50, "offsetof(hknpConvexConvexManifoldCollisionCache, m_normal)");
static_assert(offsetof(hknpConvexConvexManifoldCollisionCache, m_faceIndices) == 0x56, "offsetof(hknpConvexConvexManifoldCollisionCache, m_faceIndices)");
static_assert(offsetof(hknpConvexConvexManifoldCollisionCache, m_bestQuad) == 0x58, "offsetof(hknpConvexConvexManifoldCollisionCache, m_bestQuad)");
static_assert(offsetof(hknpConvexConvexManifoldCollisionCache, m_angularTimPadding) == 0x5d, "offsetof(hknpConvexConvexManifoldCollisionCache, m_angularTimPadding)");
static_assert(offsetof(hknpConvexConvexManifoldCollisionCache, m_startPointIndex) == 0x5e, "offsetof(hknpConvexConvexManifoldCollisionCache, m_startPointIndex)");
static_assert(offsetof(hknpConvexConvexManifoldCollisionCache, m_contactCacheLinearTim) == 0x60, "offsetof(hknpConvexConvexManifoldCollisionCache, m_contactCacheLinearTim)");
static_assert(offsetof(hknpConvexConvexManifoldCollisionCacheWithFaceIndex, m_padding5) == 0x78, "offsetof(hknpConvexConvexManifoldCollisionCacheWithFaceIndex, m_padding5)");
static_assert(sizeof(hknpFullManifoldUtil) == 0x1, "sizeof(hknpFullManifoldUtil)");
static_assert(sizeof(hknpGskUtil) == 0x1, "sizeof(hknpGskUtil)");
static_assert(offsetof(hknpManifoldUtilVertices, m_normalWs) == 0x0, "offsetof(hknpManifoldUtilVertices, m_normalWs)");
static_assert(offsetof(hknpManifoldUtilVertices, m_uAxisWs) == 0x10, "offsetof(hknpManifoldUtilVertices, m_uAxisWs)");
static_assert(offsetof(hknpManifoldUtilVertices, m_vAxisWs) == 0x20, "offsetof(hknpManifoldUtilVertices, m_vAxisWs)");
static_assert(offsetof(hknpManifoldUtilVertices, m_pos0Ws) == 0x30, "offsetof(hknpManifoldUtilVertices, m_pos0Ws)");
static_assert(offsetof(hknpManifoldUtilVertices, m_minDistance) == 0x40, "offsetof(hknpManifoldUtilVertices, m_minDistance)");
static_assert(offsetof(hknpManifoldUtilVertices, m_distancesB) == 0x50, "offsetof(hknpManifoldUtilVertices, m_distancesB)");
static_assert(offsetof(hknpManifoldUtilVertices, m_debugNumContactPoints) == 0x440, "offsetof(hknpManifoldUtilVertices, m_debugNumContactPoints)");
static_assert(sizeof(hknpModifier) == 0x8, "sizeof(hknpModifier)");
static_assert(sizeof(hknpModifier::ManifoldCreatedCallbackInput) == 0x18, "sizeof(hknpModifier::ManifoldCreatedCallbackInput)");
static_assert(offsetof(hknpModifier::ManifoldCreatedCallbackInput, m_collisionCache) == 0x0, "offsetof(hknpModifier::ManifoldCreatedCallbackInput, m_collisionCache)");
static_assert(offsetof(hknpModifier::ManifoldCreatedCallbackInput, m_collisionCacheInMainMemory) == 0x8, "offsetof(hknpModifier::ManifoldCreatedCallbackInput, m_collisionCacheInMainMemory)");
static_assert(offsetof(hknpModifier::ManifoldCreatedCallbackInput, m_manifold) == 0x10, "offsetof(hknpModifier::ManifoldCreatedCallbackInput, m_manifold)");
static_assert(sizeof(hknpShapeType) == 0x1, "sizeof(hknpShapeType)");
static_assert(sizeof(hknpWeldingModifier) == 0x8, "sizeof(hknpWeldingModifier)");
static_assert(sizeof(hknpWeldingModifier::WeldingInfo) == 0x4, "sizeof(hknpWeldingModifier::WeldingInfo)");
static_assert(offsetof(hknpWeldingModifier::WeldingInfo, m_qualityFlags) == 0x0, "offsetof(hknpWeldingModifier::WeldingInfo, m_qualityFlags)");
