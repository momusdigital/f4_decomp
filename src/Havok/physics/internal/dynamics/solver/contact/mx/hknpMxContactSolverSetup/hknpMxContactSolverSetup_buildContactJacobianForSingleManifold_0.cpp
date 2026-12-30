#define HKMASKALIGN_SPECIAL_MEMBERS 1
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS 1
#define HK_DISABLE_MATH_CONSTRUCTORS 1
#define HK_DISABLE_OLD_VECTOR4_INTERFACE 1
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION 1
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpMxContactSolverSetup
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hkAabb16.h"
#include "havok_base.h"

// Local and helper names absent from the debug symbols are ours.
// The private collision types include the post-contact callback at virtual slot five.
extern const hkVector4f hknpContactJacobianSetupLinearErrorRecoveryVelocity;
extern const hkVector4f hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg;

struct hknpCollisionFlags : public hkFlags<void, int>
{
    inline hknpCollisionFlags() {}
    inline explicit hknpCollisionFlags(int v) : hkFlags<void, int>(v) {}
};
struct hknpBodyIdBaseDiscriminant {};
struct hknpMotionIdBaseDiscriminant {};
struct hknpMotionPropertiesIdDiscriminant {};
struct hknpMaterialIdDiscriminant {};
struct hknpSolverIdDiscriminant {};

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    inline hknpBodyId() { m_value = InvalidValue; }
    inline explicit hknpBodyId(unsigned int v) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>((int)v) {}
};
typedef hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant> hknpMotionId;
typedef hkHandle<unsigned short, 65535, hknpMotionPropertiesIdDiscriminant> hknpMotionPropertiesId;
typedef hkHandle<unsigned short, 65535, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> hknpSolverId;

struct hknpSpaceSplitter
{
    static inline hkUint8 isLinkFlipped(hkUint8 cellA, hkUint8 cellB)
    {
        return (hkUint8)((hkUint32)((int)cellB - (int)cellA) >> 31);
    }
};

class hknpBodyQuality;
struct hknpShape;
struct hknpMotionProperties;
struct hknpContactJacobian;
struct hknpManifold;
struct hknpManifoldCollisionCache;
class hknpSimulationThreadContext;
struct hknpCdBodyBase;

class hknpBody
{
public:
    hkTransformf m_transform;  // 0x00
    hknpCollisionFlags m_flags;  // 0x40
    unsigned int m_collisionFilterInfo;  // 0x44
    const hknpShape* m_shape;  // 0x48
    hkAabb16 m_aabb;  // 0x50
    hknpBodyId m_id;  // 0x60
    hknpBodyId m_nextAttachedBodyId;  // 0x64
    hknpMotionId m_motionId;  // 0x68
    unsigned int m_broadPhaseId;  // 0x6c
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;  // 0x00
    hkQuaternionf m_orientation;  // 0x10
    hkHalf m_inverseInertia[4];  // 0x20
    hknpBodyId m_firstAttachedBodyId;  // 0x28
    hknpSolverId m_solverId;  // 0x2c
    hkHalf m_linearVelocityCage[3];  // 0x30
    hkHalf m_integrationFactor;  // 0x36
    hknpMotionPropertiesId m_motionPropertiesId;  // 0x38
    hkHalf m_maxLinearAccelerationDistancePerStep;  // 0x3a
    hkHalf m_maxRotationToPreventTunneling;  // 0x3c
    unsigned char m_cellIndex;  // 0x3e
    unsigned char m_spaceSplitterWeight;  // 0x3f
    hkVector4f m_linearVelocity;  // 0x40
    hkVector4f m_angularVelocity;  // 0x50
    hkVector4f m_previousStepLinearVelocity;  // 0x60
    hkVector4f m_previousStepAngularVelocity;  // 0x70

    // Q14: Read both previous velocities and each center of mass through const reference accessors.
    inline const hkVector4f& getPreviousStepAngularVelocity() const { return m_previousStepAngularVelocity; }

    inline const hkVector4f& getPreviousStepLinearVelocity() const { return m_previousStepLinearVelocity; }

    inline const hkVector4f& getCenterOfMassInWorld() const { return m_centerOfMassAndMassFactor; }

    inline void getInverseInertiaLocal(hkVector4f& invInertiaOut) const
    {
        invInertiaOut.load<4>(m_inverseInertia);
    }
};

class hknpMaterial
{
public:
    hkStringPtr m_name;  // 0x00
    unsigned int m_isExclusive;  // 0x08
    hknpCollisionFlags m_flags;  // 0x0c
};

struct hknpCdBodyBase
{
    const hknpBody* m_body;  // 0x00
    const hknpBodyQuality* m_quality;  // 0x08
    const hknpMotion* m_motion;  // 0x10
    const hknpShape* m_rootShape;  // 0x18
    const hknpMaterial* m_material;  // 0x20
    unsigned int m_shapeKey;  // 0x28
};

struct hknpCdBody : public hknpCdBodyBase
{
    const hknpShape* m_leafShape;                                  // 0x30
    const hkTransformf* m_transform;                               // 0x38
};

class hknpSolverSumVelocity
{
public:
    float m_linearVelocity[3];
    float m_angularVelocity[3];
    hknpMotionId m_originalMotionId;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_angularSpeedLimit;

    inline void getLinearVelocity(hkVector4f& velOut) const
    {
        velOut.load<4, HK_IO_SIMD_ALIGNED>(m_linearVelocity);
    }

    inline void getAngularVelocity(hkVector4f& velOut) const
    {
        velOut.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
        velOut.zeroComponent<3>();
    }
};

struct hknpContactPointSolverProperties
{
    float m_impulsesAppliedBuffer[4];
    float m_distanceOffset[4];
    float m_prevFrameRhs[4];

    static inline int getSizeOfBuffer(int numContactPoints)
    {
        return ((numContactPoints + 3) & ~3) * (int)sizeof(float);
    }

    inline float* getImpulsesApplied()
    {
        return reinterpret_cast<float*>(this);
    }

    inline float* getDistanceOffsets(int numContactPoints)
    {
        return hkAddByteOffset(reinterpret_cast<float*>(this), getSizeOfBuffer(numContactPoints));
    }

    inline float* getPrevFrameRhs(int numContactPoints)
    {
        return hkAddByteOffset(reinterpret_cast<float*>(this), getSizeOfBuffer(numContactPoints) * 2);
    }
};

struct hknpCollisionCache
{
    hknpBodyId m_bodyA;  // 0x00
    hknpBodyId m_bodyB;  // 0x04
    unsigned char m_type;  // 0x08
    unsigned char m_sizeDiv16;  // 0x09
    union
    {
        unsigned short m_scratchWord;
        struct
        {
            unsigned char m_scratch0;
            unsigned char m_propertiesStartOffset;
        };
    };  // 0x0a
    unsigned short m_linearTim;  // 0x0c
    unsigned short m_qualityFlagsOrTriggerFlags;  // 0x0e
};

namespace hkcdGsk
{
struct Cache
{
    unsigned char m_vertexIds[4];
    unsigned char m_dimAb;
};
}

struct hknpGskCollisionCache : public hknpCollisionCache
{
    hkcdGsk::Cache m_gskCache;  // 0x10
    unsigned char m_propertyKeysUsed;  // 0x15
    hknpMaterialId m_shapeBmaterialId;  // 0x16
    unsigned int m_propertyOffsets;  // 0x18
    unsigned int m_separatingNormal;  // 0x1c

    inline hknpManifoldCollisionCache* promoteTo();
};

struct hknpManifoldSolverInfo
{
    hkHalf m_frictionRhsMultiplier;
    unsigned char m_manifoldIndex;
    unsigned char m_flags;
};

struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
    hknpManifoldSolverInfo m_manifoldSolverInfo;  // 0x20
    hknpCollisionFlags m_collisionFlags;  // 0x24
    void* m_contactJacobianBlock;  // 0x28
    unsigned short m_contactJacobianOffset;  // 0x30
    hkHalf m_friction;  // 0x32
    hkHalf m_staticFrictionExtra;  // 0x34
    hkHalf m_restitution;  // 0x36
    hkHalf m_maxImpulse;  // 0x38
    unsigned char m_fractionOfClippedImpulseToApply;  // 0x3a
    unsigned char m_numContactPoints;  // 0x3b
    unsigned int m_scratch2;  // 0x3c
    hkVector4f m_integratedFrictionRhs;  // 0x40

    inline int getPropertiesBufferOffset() const
    {
        return int(m_propertiesStartOffset) << 4;
    }

    inline int getPropertyOffset(unsigned char key) const
    {
        return ((m_propertyOffsets >> (key * 4)) & 0xf) * 4;
    }

    inline int getModifierPropertiesSize() const
    {
        int key0Used = m_propertyKeysUsed & 1;
        return (1 - key0Used) * ((getPropertyOffset(0) + 15) & ~15) + (key0Used << 6);
    }

    inline int getSolverPropertiesBufferOffset() const
    {
        return getPropertiesBufferOffset() + getModifierPropertiesSize();
    }

    inline hknpContactPointSolverProperties* getSolverProperties() const
    {
        return (hknpContactPointSolverProperties*)hkAddByteOffset(this, getSolverPropertiesBufferOffset());
    }

    inline float* getImpulsesApplied() const
    {
        return getSolverProperties()->getImpulsesApplied();
    }

    inline float* getDistanceOffsets() const
    {
        return getSolverProperties()->getDistanceOffsets(m_numContactPoints);
    }

    inline float* getPreviousFrameRhs() const
    {
        return getSolverProperties()->getPrevFrameRhs(m_numContactPoints);
    }
};

inline hknpManifoldCollisionCache* hknpGskCollisionCache::promoteTo()
{
    hknpManifoldCollisionCache* mc = (hknpManifoldCollisionCache*)this;
    // Q14: Set the cache size, clear the solver storage, then write the clipped fraction before the property offsets.
    mc->m_sizeDiv16 = 5;
    hkString::memClear16(&mc->m_manifoldSolverInfo, 7);
    mc->m_fractionOfClippedImpulseToApply = 0xff;
    mc->m_propertiesStartOffset = 5;
    mc->m_propertyOffsets = 0xaaa00;
    mc->m_maxImpulse.setMax();
    return mc;
}

struct hkcdManifold4
{
    int m_numPoints;  // 0x00
    float m_minimumDistance;  // 0x04
    hkVector4f m_normal;  // 0x10
    hkVector4f m_weldNormal;  // 0x20
    float m_distances[4];  // 0x30
    hkVector4f m_positions[4];  // 0x40

    inline hkSimdFloat32 getDistance(int i) const
    {
        hkSimdFloat32 d;
        d.load<1>(&m_distances[i]);
        return d;
    }

    inline hkSimdFloat32 getMinimumDistance() const
    {
        return hkSimdFloat32::fromFloat(m_minimumDistance);
    }
};

struct hknpManifoldBase : public hkcdManifold4
{
    enum ManifoldType
    {
        TYPE_NORMAL = 0,
        TYPE_TRIGGER = 1,
        TYPE_TOI = 2,
        TYPE_DISABLED = 3
    };
};

template <int PADDING>
struct hknpPaddedManifold : public hknpManifoldBase
{
    hkVector4f m_gskPosition;  // 0x80
    hkEnum<ManifoldType, unsigned char> m_manifoldType;  // 0x90
    unsigned char m_useIncreasedIterations;  // 0x91
    unsigned char m_isNewSurface;  // 0x92
    unsigned char m_isNewManifold;  // 0x93
    int m_numVerticesOfQuad;  // 0x94
    const hknpMaterial* m_materialB;  // 0x98
    unsigned int m_shapeKeyA;  // 0xa0
    unsigned int m_shapeKeyB;  // 0xa4
    hknpManifoldCollisionCache* m_collisionCache;  // 0xa8
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;  // 0xb0
    hkVector4f m_comAOffset;  // 0xc0
    hkVector4f m_comBOffset;  // 0xd0
    hkVector4f m_invInertiaAndMassFactorA;  // 0xe0
    hkVector4f m_invInertiaAndMassFactorB;  // 0xf0
};

struct hknpManifold : public hknpPaddedManifold<0> {};

class hknpModifier
{
public:
    enum FunctionType
    {
        FUNCTION_MANIFOLD_CREATED_OR_DESTROYED = 0,
        FUNCTION_MANIFOLD_PROCESS = 1,
        FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 2,
        FUNCTION_POST_CONTACT_JACOBIAN_REUSED = 3,
        FUNCTION_POST_CONTACT_SOLVE = 4,
        FUNCTION_POST_CONTACT_IMPULSE_CLIPPED = 5,
        FUNCTION_POST_CONSTRAINT_EXPORT = 6,
        FUNCTION_POST_COMPOSITE_QUERY_AABB = 7,
        FUNCTION_MODIFY_MOTION_GRAVITY = 8,
        FUNCTION_CACHE_DEACTIVATED_OR_REACTIVATED = 9,
        FUNCTION_MAX = 10
    };

    virtual ~hknpModifier();
    virtual int getEnabledFunctions();
    virtual void manifoldCreatedCallback();
    virtual void manifoldProcessCallback();
    virtual void manifoldDestroyedCallback();
    virtual void postContactJacobianSetup(
        const hknpSimulationThreadContext& tl,
        const hknpSolverInfo& solverInfo,
        const hknpCdBodyBase& cdBodyA,
        const hknpCdBodyBase& cdBodyB,
        const hknpManifoldCollisionCache* cache,
        const hknpManifold* manifold,
        hknpContactJacobian* jacobian,
        int manifoldIndex);
};

class hknpCollisionFilter;
class hknpModifierManager
{
public:
    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags;
        hknpModifier* m_modifier;
    };
    struct ModifierEntries
    {
        hknpCollisionFlags m_allEnablingFlags;
        int m_numModifiers;
        ModifierEntry m_entries[8];
    };

    ModifierEntries m_modifiersPerFunction[10];  // 0x000
    void* m_weldingModifiers[3];  // 0x550
    void* m_constraintSolvers[8];  // 0x568
    void* m_collisionDetectors[8];  // 0x5a8
    hknpCollisionFilter* m_collisionFilter;  // 0x5e8
    hknpCollisionFlags m_globalBodyFlags;  // 0x5f0

    inline unsigned int isFunctionRegistered(hknpModifier::FunctionType fn, hknpCollisionFlags bodyFlags) const
    {
        return m_modifiersPerFunction[fn].m_allEnablingFlags.get() & bodyFlags.get();
    }

    // Q14: Bind each material pointer immediately before reading its flags.
    // Q14: Merge the body flags into the material pair before adding the global flags.
    // materialFlags is our name.
    __forceinline hknpCollisionFlags getCombinedBodyFlagsSafe(const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB) const
    {
        // Q14: Read both body masks as integers before constructing the combined flags.
        // bodyFlagsA, bodyFlagsB, materialPtrA, materialPtrB, materialFlagsA and materialFlagsB are our names.
        const int bodyFlagsA = bodyA.m_body ? bodyA.m_body->m_flags.get() : 0;
        const int bodyFlagsB = bodyB.m_body ? bodyB.m_body->m_flags.get() : 0;
        const hkFlags<void, int> flags(bodyFlagsA | bodyFlagsB);
        const hknpMaterial* materialPtrA = bodyA.m_material;
        const int materialFlagsA = materialPtrA ? materialPtrA->m_flags.get() : 0;
        const hknpMaterial* materialPtrB = bodyB.m_material;
        const int materialFlagsB = materialPtrB ? materialPtrB->m_flags.get() : 0;
        int materialFlags = materialFlagsA | materialFlagsB;
        materialFlags |= flags.get();
        return hknpCollisionFlags(m_globalBodyFlags.get() | materialFlags);
    }
};

class hknpSimulationThreadContext
{
public:
    hkPadSpu<void*> m_world;  // 0x00
    hkPadSpu<const void*> m_qualities;  // 0x08
    hkPadSpu<unsigned int> m_numQualities;  // 0x10
    hkPadSpu<const void*> m_materials;  // 0x18
    hkPadSpu<unsigned int> m_numMaterials;  // 0x20
    hkPadSpu<const hknpMotionProperties*> m_motionProperties;  // 0x28
    hkPadSpu<hknpModifierManager*> m_modifierManager;  // 0x30
};

namespace hknpContactJacobianTypes
{
struct HeaderData
{
    unsigned int m_solverVelIdA;  // 0x00
    unsigned int m_solverVelIdB;  // 0x04
    hknpBodyId m_bodyIdA;  // 0x08
    hknpBodyId m_bodyIdB;  // 0x0c
    unsigned int m_shapeKeyA;  // 0x10
    unsigned int m_shapeKeyB;  // 0x14
    unsigned char m_cellIndexA;  // 0x18
    unsigned char m_cellIndexB;  // 0x19
    unsigned char m_manifoldType;  // 0x1a
    unsigned char m_isLinkFlipped;  // 0x1b
    unsigned char m_numContactPoints;  // 0x1c
    unsigned char m_frictionEnabled;  // 0x1d
    unsigned char m_fractionOfClippedImpulseToApply;  // 0x1e
    unsigned char m_padding[1];  // 0x1f
    hknpCollisionFlags m_enabledModifiers;  // 0x20
    float m_contactPointMinusComA_DotNormal;  // 0x24
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;  // 0x28
};

template <int M>
struct __declspec(align(16)) ContactPointData
{
    hkHalf m_angular[8 * M];  // 0x00
    float m_effectiveMass[M];  // 0x10
    float m_rhs[M];  // 0x14
};
}

struct hknpContactFrictionJacobian
{
    float m_frictionEffMass[3];  // 0x00
    float m_frictionRadius[1];  // 0x0c
    float m_frictionRhs[3];  // 0x10
    float m_maxFrictionImpulse[1];  // 0x1c
    hkHalf m_deltaFictionRhs[3];  // 0x20
    hkHalf m_padding;  // 0x26
    __declspec(align(16)) hkHalf m_friction01Lin0[8];  // 0x30
    hkHalf m_friction0Ang01[8];  // 0x40
    hkHalf m_friction1Ang01[8];  // 0x50
    hkHalf m_frictionAngularAng01[8];  // 0x60
};

template <int M>
struct hknpMxContactJacobianBase
{
    hknpContactJacobianTypes::HeaderData m_manifoldData[M];  // 0x00
    unsigned char m_disableNegImpulseClip;  // 0x30
    unsigned char m_useIncreasedIterations;  // 0x31
    unsigned char m_maxNumContactPoints;  // 0x32
    unsigned char m_executeLastIterationOnly;  // 0x33
    float m_maxImpulsePerStep[M];  // 0x34
    __declspec(align(16)) float m_massChangerData[M];  // 0x40
    hkVector4f m_linear0[M];  // 0x50
    hknpContactJacobianTypes::ContactPointData<M> m_contactPointData[4]; // 0x60
    hknpContactFrictionJacobian m_friction[M];  // 0xe0

    inline void packManifoldAngular(int cpIdx, const hkMxVectorf<M>& ang0, const hkMxVectorf<M>& ang1)
    {
        hkMxHalf8<M> packed;
        packed.pack(ang0, ang1);
        packed.scatter<32>(m_contactPointData[cpIdx].m_angular);
    }

    inline void unpackManifoldAngular(int idx, hkMxVectorf<4>* ang0, hkMxVectorf<4>* ang1) const
    {
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(&m_contactPointData[0].m_angular[idx * 8], &ang0->m_vec.v[0], &ang1->m_vec.v[0]);
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(&m_contactPointData[1].m_angular[idx * 8], &ang0->m_vec.v[1], &ang1->m_vec.v[1]);
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(&m_contactPointData[2].m_angular[idx * 8], &ang0->m_vec.v[2], &ang1->m_vec.v[2]);
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(&m_contactPointData[3].m_angular[idx * 8], &ang0->m_vec.v[3], &ang1->m_vec.v[3]);
    }
};

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
extern const hkVector4f hknpMxContactJacobian_vectorMask[8];

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand : public Command
    {
        unsigned int m_time0;
        unsigned int m_time1;
        inline void setTime()
        {
            // Q14: Read the whole counter before storing the low word. ticks is our name.
            const hkUint64 ticks = __rdtsc();
            m_time0 = static_cast<unsigned int>(ticks);
        }
    };

    static inline hkMonitorStream& __cdecl getInstance()
    {
        return *hkMonitorStream__m_instance.getData();
    }

    inline hkBool memoryAvailable() const
    {
        return m_end.val() < m_capacityMinus16.val();
    }

    // Q14: Read the cursor through the reference accessor.
    inline char* getEnd() const { return m_end.ref(); }
    inline void setEnd(char* p) { m_end = p; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

class hknpMxContactSolverSetup
{
public:
    enum BuildJacConfig
    {
        BUILD_USING_CACHE = 0,
        BUILD_NO_CACHE = 1,
        REBUILD_WITH_CACHE = 2,
        REBUILD_LINEAR_ONLY_WITH_CACHE = 3
    };

    struct BuildConfig
    {
        hkRotationf m_wRmotionA;  // 0x00
        hkRotationf m_wRmotionB;  // 0x30
        unsigned int m_mergeFriction;  // 0x60
        int m_numPoints;  // 0x64
        float m_previousImpulses;  // 0x68
        hkVector4f m_contactAvgPosition;  // 0x70
        hkVector4f m_contactAvgNormal;  // 0x80
        hkVector4f m_M2;  // 0x90

        inline void _resetAvgPoint()
        {
            m_numPoints = 1;
            m_previousImpulses = 0.0f;
            m_contactAvgPosition.setZero();
            m_M2.setZero();
            m_contactAvgNormal.setZero();
        }
    };

    template <int MODE>
    static void __cdecl buildContactJacobianForSingleManifold(
        const hknpSimulationThreadContext* tl,
        const hknpSolverInfo& solverInfo,
        const hknpManifoldCollisionCache* collisionCache,
        const hknpManifold* manifold,
        BuildConfig* __restrict buildConfig,
        const hknpCdBody& cdBodyA,
        const hknpSolverSumVelocity* solverSumVelAStream,
        const hknpCdBody& cdBodyB,
        const hknpSolverSumVelocity* solverSumVelBStream,
        hknpMxContactJacobianBase<1>* __restrict mxJacobian,
        hknpMxContactJacobianBase<1>* __restrict mxJacobianOnPpu,
        int indexOfManifoldInJacobian);

    template <int MODE>
    static void __cdecl _buildContactJacobianForSingleManifold(
        const hknpSimulationThreadContext* tl,
        const hknpSolverInfo& solverInfo,
        const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly,
        const hknpManifold* manifold,
        BuildConfig* __restrict buildConfig,
        const hknpCdBodyBase& cdBodyA,
        const hknpSolverSumVelocity* solverSumVelAStream,
        const hknpCdBodyBase& cdBodyB,
        const hknpSolverSumVelocity* solverSumVelBStream,
        hknpMxContactJacobianBase<1>* __restrict mxJacobian,
        hknpMxContactJacobianBase<1>* __restrict mxJacobianOnPpu,
        int indexOfManifoldInJacobian);

};

static inline void __cdecl hknpCalculateCorrectedDistances(
    hkVector4fParameter velocities,
    hkVector4fParameter distance,
    hkVector4f& distanceOffset,
    hkVector4f& prevFrameRhs,
    const hknpSolverInfo& solverInfo,
    int addToPrevFrameRhs)
{
    // distanceMinusRecovery, distanceMinusOffset, adjustedOffset and correction are our names.
    hkVector4f linearRecoveryDist;
    // Q14: Scale the linear recovery coefficient by the unit scale and then by the time step in place.
    linearRecoveryDist.setMul(hknpContactJacobianSetupLinearErrorRecoveryVelocity, solverInfo.m_unitScale);
    linearRecoveryDist.mul(solverInfo.m_deltaTime);

    // Q14: Share a reference to zero. Keep the estimated RHS separate until the offset correction is complete.
    const hkVector4f& zero = hkVector4f::getConstant<HK_QUADREAL_0>();
    hkVector4f recoveryDist;
    hkVector4f estimatedRhs;
    // Q14: Use setMul with the distance first for both exponential terms. Clamp recoveryDist in place.
    if (addToPrevFrameRhs)
    {
        // Q14: Estimate the RHS before computing exponential recovery.
        estimatedRhs.setAddMul(prevFrameRhs, velocities, solverInfo.m_deltaTime);
        recoveryDist.setMul(distanceOffset, hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg);
        recoveryDist.setMin(recoveryDist, linearRecoveryDist);
    }
    else
    {
        recoveryDist.setMul(distance, hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg);
        recoveryDist.setMin(recoveryDist, linearRecoveryDist);
        recoveryDist.setMax(zero, recoveryDist);
        estimatedRhs.setZero();
    }

    hkVector4f negEstimatedRhs;
    negEstimatedRhs.setMin(estimatedRhs, zero);
    hkVector4f distanceMinusRecovery;
    distanceMinusRecovery.setSub(distance, recoveryDist);
    hkVector4f secondOrderThreshold;
    secondOrderThreshold.setMul(recoveryDist, hkVector4f::getConstant<HK_QUADREAL_2>());
    secondOrderThreshold.add(linearRecoveryDist);

    hkVector4f distanceMinusOffset;
    distanceMinusOffset.setSub(distance, distanceOffset);
    hkVector4f adjustedOffset;
    adjustedOffset.setAdd(recoveryDist, distanceOffset);
    hkVector4f secondOrderError;
    secondOrderError.setSub(negEstimatedRhs, distanceMinusOffset);
    hkVector4f RHS;
    RHS.setSub(distanceMinusOffset, recoveryDist);

    hkVector4fComparison comp = secondOrderError.greater(secondOrderThreshold);
    hkVector4f correction;
    correction.setSelect(comp, secondOrderError, zero);

    hkVector4f negEps;
    negEps.setNeg<4>(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    adjustedOffset.sub(correction);
    RHS.add(correction);
    adjustedOffset.setMax(adjustedOffset, distanceMinusRecovery);
    adjustedOffset.setMin(adjustedOffset, negEps);

    distanceOffset = adjustedOffset;
    prevFrameRhs = RHS;
}

template <int N, int M>
static inline void __cdecl hknpContactSolverSetup_setRhsSubLastVelocity(
    const hkVector4f& linear0,
    const hkMxVectorf<N>& angular0,
    const hkMxVectorf<N>& angular1,
    const hkVector4f& mALastLinearVelocity,
    const hkVector4f& mBLastLinearVelocity,
    const hkVector4f& mALastAngularVelocity,
    const hkVector4f& mBLastAngularVelocity,
    hkVector4f& rhs,
    hkVector4f& updatedRhs)
{
    hkVector4f relLinVel;
    relLinVel.setSub(mALastLinearVelocity, mBLastLinearVelocity);
    hkMxSinglef<N> sAngVel0;
    sAngVel0.setVector(mALastAngularVelocity);
    hkMxSinglef<N> sAngVel1;
    sAngVel1.setVector(mBLastAngularVelocity);
    hkMxVectorf<N> t;
    t.setMul(angular1, sAngVel1);
    hkMxVectorf<N> dotTerms;
    dotTerms.setAddMul(t, angular0, sAngVel0);
    hkMxSinglef<N> sLin0;
    sLin0.setVector(linear0);
    hkMxSinglef<N> sRelLinVel;
    sRelLinVel.setVector(relLinVel);
    dotTerms.addMul(sLin0, sRelLinVel);
    hkVector4f velDot;
    dotTerms.horizontalAdd<3>(velDot);
    updatedRhs.setAdd(rhs, velDot);
}

// Q14: Inline the friction calculation into the single-manifold worker.
template <int MODE>
static __forceinline void __cdecl hknpContactSolverSetup_buildFrictionJacobian(
    const hknpSolverInfo& solverInfo,
    const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly,
    const hknpManifold* manifold,
    char* manifoldCacheBuffer,
    const hknpMxContactSolverSetup::BuildConfig& buildConfig,
    hknpMxContactJacobianBase<1>* __restrict mxJacobian,
    hknpMxContactJacobianBase<1>* __restrict mxJacobianOnPpu,
    int indexOfManifoldInJacobian,
    const hknpMotion& motionA,
    const hknpMotion& motionB,
    const hkVector4f& avgPosition,
    const hkVector4f& avgNormalInWorld,
    const hkSimdFloat32& contactRadius,
    const hkSimdFloat32& previousNormalImpulse)
{
    // frictionJac, jac, weightedB, inertiaA, inertiaB and damping are our names.
    // Q14: Bind the header before the friction Jacobian and set the friction flag through that reference.
    hknpContactJacobianTypes::HeaderData& header = mxJacobian->m_manifoldData[0];
    hknpContactFrictionJacobian* frictionJac = &mxJacobian->m_friction[0];

    hkVector4f friction0Lin0;
    hkVector4f friction1Lin0;
    hkVector4fUtil::calculatePerpendicularNormalizedVectors<false>(avgNormalInWorld, friction0Lin0, friction1Lin0);

    hkVector4f invInertia;
    motionA.getInverseInertiaLocal(invInertia);
    hkVector4f invInertiaB;
    motionB.getInverseInertiaLocal(invInertiaB);

    hknpManifoldCollisionCache* manifoldCache = manifold->m_collisionCache;
    {
        hkSimdFloat32 friction;
        if (manifoldCache)
        {
            if (MODE == hknpMxContactSolverSetup::BUILD_USING_CACHE)
            {
                // Q14: Read the multiplier, friction and static increment before calculating the impulse per step.
                // Q14: Expand the half to a scalar first and broadcast it after the impulse calculation.
                // multiplier, invNumMicroSteps and invNumSteps are our names.
                hkFloat32 multiplier;
                manifoldCache->m_manifoldSolverInfo.m_frictionRhsMultiplier.store(&multiplier);
                friction.load<1>(&manifoldCache->m_friction);
                hkSimdFloat32 extraStatic;
                extraStatic.load<1>(&manifoldCache->m_staticFrictionExtra);
                // Q14: Use fromFloat for the microstep reciprocal, then setFromFloat for the step reciprocal.
                const hkSimdFloat32 invNumMicroSteps = hkSimdFloat32::fromFloat(solverInfo.m_invNumMicroSteps);
                hkSimdFloat32 invNumSteps;
                invNumSteps.setFromFloat(solverInfo.m_invNumSteps);
                const hkSimdFloat32 prevImpulsePerStep = invNumSteps * invNumMicroSteps * previousNormalImpulse;
                hkSimdFloat32 frictionRhsMultiplier;
                frictionRhsMultiplier.setFromFloat(multiplier);
                friction = (friction + extraStatic * frictionRhsMultiplier) * prevImpulsePerStep;
            }
            else
            {
                friction.setZero();
            }
        }
        else
        {
            hkVector4f sumInvInertia;
            sumInvInertia.setAdd(invInertia, invInertiaB);
            hkSimdFloat32 effMass;
            effMass.setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(sumInvInertia.getW());
            hkSimdFloat32 accPerSubStep;
            accPerSubStep.setMul(hkSimdFloat32::fromFloat(solverInfo.m_nominalGravityLength), solverInfo.m_subStepDeltaTime);
            if (cdCacheForFrictionAndRestitutionOnly)
            {
                friction.load<1>(&cdCacheForFrictionAndRestitutionOnly->m_friction);
            }
            else
            {
                friction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
            }
            friction.mul(accPerSubStep * effMass);
            manifoldCache = reinterpret_cast<hknpManifoldCollisionCache*>(manifoldCacheBuffer);
        }
        friction.store<1>(frictionJac->m_maxFrictionImpulse);
    }

    const hkSimdFloat32 minDistance = manifold->getMinimumDistance();
    // Q14: Add the offset to the world center with setAdd, passing the offset first.
    hkVector4f comA;
    comA.setAdd(manifold->m_comAOffset, motionA.getCenterOfMassInWorld());
    hkVector4f massCenterRelative0;
    massCenterRelative0.setSub(avgPosition, comA);
    massCenterRelative0.addMul(minDistance, manifold->m_normal);
    hkVector4f comB;
    comB.setAdd(manifold->m_comBOffset, motionB.getCenterOfMassInWorld());
    hkVector4f massCenterRelative1;
    massCenterRelative1.setSub(avgPosition, comB);

    // Q14: Store the radius after forming both lever arms.
    contactRadius.store<1>(frictionJac->m_frictionRadius);
    // Q14: Fill one array. Load the first triple before computing the second, using load<4> for both.
    hkVector4f frictionTorqueDirections[6];
    frictionTorqueDirections[0].setCross(massCenterRelative0, friction0Lin0);
    frictionTorqueDirections[1].setCross(massCenterRelative0, friction1Lin0);
    frictionTorqueDirections[2] = avgNormalInWorld;
    // Q14: Keep one torque triple per manifold on each side of the single-manifold Jacobian.
    // torqueA and torqueB are our names.
    hkMxVectorf<3> torqueA[1];
    torqueA[0].load<4>((const hkFloat32*)&frictionTorqueDirections[0]);

    frictionTorqueDirections[3].setCross(friction0Lin0, massCenterRelative1);
    frictionTorqueDirections[4].setCross(friction1Lin0, massCenterRelative1);
    frictionTorqueDirections[5].setNeg<4>(avgNormalInWorld);

    hkMxVectorf<3> torqueB[1];
    torqueB[0].load<4>((const hkFloat32*)&frictionTorqueDirections[3]);

    // Q14: Keep separate mode blocks for the cached and uncached friction calculations.
    if (MODE == hknpMxContactSolverSetup::BUILD_USING_CACHE)
    {
        hkMxVectorf<3> angA;
        hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionA), torqueA[0], angA);
        hkMxVectorf<3> angB;
        hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionB), torqueB[0], angB);
        angA.zeroComponent<3>();
        angB.zeroComponent<3>();

        {
            hkMxHalf8<3> frictionAng;
            frictionAng.pack(angA, angB);
            frictionAng.scatter<16>(frictionJac->m_friction0Ang01);
        }

        header.m_frictionEnabled = 1;

        {
            // Q14: Pack the linear pair directly into the Jacobian.
            hkHalf8Util::pack<HK_ROUND_TRUNCATE, HK_IO_SIMD_ALIGNED>(friction0Lin0, friction1Lin0, frictionJac->m_friction01Lin0);
        }

        // Q14: In both modes weight each squared torque separately, add them, then sum the inverse inertias.
        hkMxVectorf<3> jac;
        jac.setMul(angA, angA);
        hkMxSinglef<3> inertiaA;
        inertiaA.setVector(invInertia);
        jac.mul(inertiaA);
        hkMxVectorf<3> weightedB;
        weightedB.setMul(angB, angB);
        hkMxSinglef<3> inertiaB;
        inertiaB.setVector(invInertiaB);
        weightedB.mul(inertiaB);
        jac.add(weightedB);
        hkVector4f sumInvInertia;
        sumInvInertia.setAdd(invInertia, invInertiaB);
        jac.m_vec.v[0].setW(sumInvInertia);
        jac.m_vec.v[1].setW(sumInvInertia);
        jac.m_vec.v[2].zeroComponent<3>();
        jac.m_vec.v[2].mul(contactRadius);
        hkVector4f jacDiag;
        jac.horizontalAdd<4>(jacDiag);
        jacDiag.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        hkVector4f frictionEffMass;
        // Q14: Reuse the damping vector for the change in velocity.
        hkVector4f t;
        t.setAll(solverInfo.m_damping);
        frictionEffMass.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(t, jacDiag);

        // Q14: Read the integrated RHS after dividing damping by the diagonal.
        hkVector4f frictionRhs = manifoldCache->m_integratedFrictionRhs;
        hkSimdFloat32 frictionAngularRhs = frictionRhs.getW();
        // Q14: Rotate both previous angular velocities before computing the linear difference.
        hkVector4f prevStepAngularVelocityInWorldA;
        prevStepAngularVelocityInWorldA._setRotatedDir(buildConfig.m_wRmotionA, motionA.getPreviousStepAngularVelocity());
        hkVector4f prevStepAngularVelocityInWorldB;
        prevStepAngularVelocityInWorldB._setRotatedDir(buildConfig.m_wRmotionB, motionB.getPreviousStepAngularVelocity());
        t.setSub(motionA.getPreviousStepLinearVelocity(), motionB.getPreviousStepLinearVelocity());
        // Q14: Accumulate each torque term immediately.
        hkVector4f tmp0;
        tmp0.setCross(prevStepAngularVelocityInWorldA, massCenterRelative0);
        t.add(tmp0);
        hkVector4f tmp1;
        tmp1.setCross(prevStepAngularVelocityInWorldB, massCenterRelative1);
        t.sub(tmp1);
        // Q14: Scale the velocity change before loading the multiplier, then add it separately.
        t.mul(solverInfo.m_deltaTime);
        hkSimdFloat32 frictionRhsMultiplier;
        frictionRhsMultiplier.setFromHalf(manifoldCache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
        // Q14: Add the velocity change to the integrated RHS and scale the sum before projecting.
        frictionRhs.add(t);
        frictionRhs.mul(frictionRhsMultiplier);
        // normalComponent is our name.
        hkVector4f normalComponent;
        normalComponent.setMul(frictionRhs.dot<3>(avgNormalInWorld), avgNormalInWorld);
        // Q14: Keep the tangent separate until the angular component is ready.
        // tangent is our name.
        hkVector4f tangent;
        tangent.setSub(frictionRhs, normalComponent);
        const hkSimdFloat32 frictionRhsForSolver0 = tangent.dot<3>(friction0Lin0) * solverInfo.m_frictionRhsFactor;
        const hkSimdFloat32 frictionRhsForSolver1 = tangent.dot<3>(friction1Lin0) * solverInfo.m_frictionRhsFactor;
        // Q14: Subtract the angular velocities after projecting both linear components.
        hkVector4f diffAngularVelocity;
        diffAngularVelocity.setSub(prevStepAngularVelocityInWorldA, prevStepAngularVelocityInWorldB);
        frictionAngularRhs = (frictionAngularRhs + diffAngularVelocity.dot<3>(avgNormalInWorld) * solverInfo.m_deltaTime) * frictionRhsMultiplier;
        // Q14: Set the angular component before scaling its solver RHS.
        frictionRhs.setXYZ_W(tangent, frictionAngularRhs);
        const hkSimdFloat32 frictionRhsForSolver2 = frictionAngularRhs * solverInfo.m_frictionRhsFactor;
        frictionEffMass.store<3>(frictionJac->m_frictionEffMass);
        frictionRhsForSolver0.store<1>(&frictionJac->m_frictionRhs[0]);
        frictionRhsForSolver1.store<1>(&frictionJac->m_frictionRhs[1]);
        frictionRhsForSolver2.store<1>(&frictionJac->m_frictionRhs[2]);
        manifoldCache->m_integratedFrictionRhs = frictionRhs;
    }
    else
    {
        hkMxVectorf<3> angA;
        hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionA), torqueA[0], angA);
        hkMxVectorf<3> angB;
        hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionB), torqueB[0], angB);
        angA.zeroComponent<3>();
        angB.zeroComponent<3>();

        {
            hkMxHalf8<3> frictionAng;
            frictionAng.pack(angA, angB);
            frictionAng.scatter<16>(frictionJac->m_friction0Ang01);
        }

        header.m_frictionEnabled = 1;

        // Q14: Pack the linear pair directly into the Jacobian.
        hkHalf8Util::pack<HK_ROUND_TRUNCATE, HK_IO_SIMD_ALIGNED>(friction0Lin0, friction1Lin0, frictionJac->m_friction01Lin0);

        hkMxVectorf<3> jac;
        jac.setMul(angA, angA);
        hkMxSinglef<3> inertiaA;
        inertiaA.setVector(invInertia);
        jac.mul(inertiaA);
        hkMxVectorf<3> weightedB;
        weightedB.setMul(angB, angB);
        hkMxSinglef<3> inertiaB;
        inertiaB.setVector(invInertiaB);
        weightedB.mul(inertiaB);
        jac.add(weightedB);
        hkVector4f sumInvInertia;
        sumInvInertia.setAdd(invInertia, invInertiaB);
        jac.m_vec.v[0].setW(sumInvInertia);
        jac.m_vec.v[1].setW(sumInvInertia);
        jac.m_vec.v[2].zeroComponent<3>();
        jac.m_vec.v[2].mul(contactRadius);
        hkVector4f jacDiag;
        jac.horizontalAdd<4>(jacDiag);
        jacDiag.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        hkVector4f frictionEffMass;
        hkVector4f damping;
        damping.setAll(solverInfo.m_damping);
        frictionEffMass.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(damping, jacDiag);

        hkVector4f frictionRhs = manifoldCache->m_integratedFrictionRhs;
        const hkSimdFloat32 frictionAngularRhs = frictionRhs.getW();
        hkVector4f t;
        t.setMul(frictionRhs.dot<3>(avgNormalInWorld), avgNormalInWorld);
        frictionRhs.sub(t);
        const hkSimdFloat32 frictionRhsForSolver2 = frictionAngularRhs * solverInfo.m_frictionRhsFactor;
        const hkSimdFloat32 frictionRhsForSolver0 = frictionRhs.dot<3>(friction0Lin0) * solverInfo.m_frictionRhsFactor;
        const hkSimdFloat32 frictionRhsForSolver1 = frictionRhs.dot<3>(friction1Lin0) * solverInfo.m_frictionRhsFactor;
        frictionEffMass.store<3>(frictionJac->m_frictionEffMass);
        frictionRhsForSolver0.store<1>(&frictionJac->m_frictionRhs[0]);
        frictionRhsForSolver1.store<1>(&frictionJac->m_frictionRhs[1]);
        frictionRhsForSolver2.store<1>(&frictionJac->m_frictionRhs[2]);
    }
}

// Q14: Inline the single-manifold worker as recorded for this caller.
template <int MODE>
__forceinline void __cdecl hknpMxContactSolverSetup::_buildContactJacobianForSingleManifold(
    const hknpSimulationThreadContext* tl,
    const hknpSolverInfo& solverInfo,
    const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly,
    const hknpManifold* manifold,
    BuildConfig* __restrict buildConfig,
    const hknpCdBodyBase& cdBodyA,
    const hknpSolverSumVelocity* solverSumVelAStream,
    const hknpCdBodyBase& cdBodyB,
    const hknpSolverSumVelocity* solverSumVelBStream,
    hknpMxContactJacobianBase<1>* __restrict mxJacobian,
    hknpMxContactJacobianBase<1>* __restrict mxJacobianOnPpu,
    int indexOfManifoldInJacobian)
{
    // Q14: Test the point count in the worker and read it again after setting up both inverse inertias.
    if (manifold->m_numPoints == 0)
    {
        return;
    }

    // Q14: Read the mass factors directly for the difference and for each inertia product.
    // The two mass factor member names and header are ours.
    // fraction, bodyIndexB, negativeThreshold and damp are our names.
    // Q14: Use the header for the fallback fraction, point count, body IDs, cells, shape keys and link.
    // Q14: Bind the header and the main-memory pointer by reference before reading the writable cache.
    hknpContactJacobianTypes::HeaderData& header = mxJacobian->m_manifoldData[0];
    hknpManifoldCollisionCache* const& manifoldCacheOnPpu = manifold->m_collisionCacheInMainMemory;
    // Q14: Use the writable manifold cache directly for the index and final multiplier.
    hknpManifoldCollisionCache* manifoldCache = manifold->m_collisionCache;
    // Q14: Align the fallback buffer and reserve space for modifier and solver properties.
    __declspec(align(16)) char manifoldCacheBuffer[sizeof(hknpManifoldCollisionCache) + 64 + sizeof(hknpContactPointSolverProperties)];
    if (manifoldCache)
    {
        if (MODE == BUILD_USING_CACHE)
        {
            // Q14: Write the main-memory pointer through the Jacobian before clearing the cache index.
            mxJacobian->m_manifoldData[0].m_collisionCacheInMainMemory = manifoldCacheOnPpu;
            manifoldCache->m_manifoldSolverInfo.m_manifoldIndex = 0;
            // Q14: Construct the impulse limit with fromHalf on both cache paths.
            // Q14: Read the maximum impulse before computing the mass difference. Store the mass correction first.
            const hkSimdFloat32 maxImpulse = hkSimdFloat32::fromHalf(manifoldCache->m_maxImpulse);
            hkVector4f massDiff;
            massDiff.setSub(manifold->m_invInertiaAndMassFactorA, manifold->m_invInertiaAndMassFactorB);
            mxJacobian->m_massChangerData[0] = (massDiff.getComponent<3>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>()).getReal();
            maxImpulse.store<1>(&mxJacobian->m_maxImpulsePerStep[0]);
            mxJacobian->m_manifoldData[0].m_fractionOfClippedImpulseToApply = manifoldCache->m_fractionOfClippedImpulseToApply;
        }
        else if (MODE == BUILD_NO_CACHE)
        {
            mxJacobian->m_manifoldData[0].m_collisionCacheInMainMemory = 0;
        }
    }
    else
    {
        hkString::memSet16<sizeof(manifoldCacheBuffer)>(manifoldCacheBuffer, &hkVector4f::getConstant<HK_QUADREAL_0>());
        manifoldCache = ((hknpGskCollisionCache*)manifoldCacheBuffer)->promoteTo();

        if (MODE == BUILD_USING_CACHE || MODE == BUILD_NO_CACHE)
        {
            hkSimdFloat32 maxImpulse;
            hkUint8 fraction;
            if (cdCacheForFrictionAndRestitutionOnly)
            {
                maxImpulse = hkSimdFloat32::fromHalf(cdCacheForFrictionAndRestitutionOnly->m_maxImpulse);
                fraction = cdCacheForFrictionAndRestitutionOnly->m_fractionOfClippedImpulseToApply;
            }
            else
            {
                maxImpulse = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
                fraction = 0xff;
            }
            hkVector4f massDiff;
            massDiff.setSub(manifold->m_invInertiaAndMassFactorA, manifold->m_invInertiaAndMassFactorB);
            const hkSimdFloat32 averageFactor = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            hkSimdFloat32 massChangerData = massDiff.getComponent<3>() * averageFactor;
            maxImpulse.store<1>(&mxJacobian->m_maxImpulsePerStep[0]);
            header.m_fractionOfClippedImpulseToApply = fraction;
            massChangerData.store<1>(&mxJacobian->m_massChangerData[0]);
            mxJacobian->m_manifoldData[0].m_collisionCacheInMainMemory = 0;
        }
    }

    const hkVector4f normalInWorld = manifold->m_normal;
    mxJacobian->m_useIncreasedIterations |= manifold->m_useIncreasedIterations;

    const hknpMotion* motionA = cdBodyA.m_motion;
    const hknpMotion* motionB = cdBodyB.m_motion;
    hkVector4f invInertiaA;
    motionA->getInverseInertiaLocal(invInertiaA);
    invInertiaA.mul(manifold->m_invInertiaAndMassFactorA);
    hkVector4f invInertiaB;
    motionB->getInverseInertiaLocal(invInertiaB);
    invInertiaB.mul(manifold->m_invInertiaAndMassFactorB);

    // Q14: Compute the byte maximum first, then store the count and the maximum.
    // maxNumPoints is our name.
    const int numPoints = manifold->m_numPoints;
    const hkUint8 maxNumPoints = hkMath::max2(mxJacobian->m_maxNumContactPoints, (hkUint8)numPoints);
    header.m_numContactPoints = (hkUint8)numPoints;
    mxJacobian->m_maxNumContactPoints = maxNumPoints;

    if (MODE == BUILD_USING_CACHE || MODE == BUILD_NO_CACHE)
    {
        const hknpSolverId solverIdA = motionA->m_solverId;
        const hknpSolverId solverIdB = motionB->m_solverId;
        const hknpBodyId bodyIndexA = cdBodyA.m_body ? cdBodyA.m_body->m_id : hknpBodyId();
        const hknpBodyId bodyIndexB = cdBodyB.m_body ? cdBodyB.m_body->m_id : hknpBodyId();
        const hkUint8 cellIndexA = motionA->m_cellIndex;
        const hkUint8 cellIndexB = motionB->m_cellIndex;

        // Q14: Write both solver IDs directly to the Jacobian.
        mxJacobian->m_manifoldData[0].m_solverVelIdA = solverIdA.value();
        mxJacobian->m_manifoldData[0].m_solverVelIdB = solverIdB.value();
        header.m_bodyIdA = bodyIndexA;
        header.m_bodyIdB = bodyIndexB;
        header.m_cellIndexA = cellIndexA;
        header.m_cellIndexB = cellIndexB;
        header.m_shapeKeyA = manifold->m_shapeKeyA;
        header.m_shapeKeyB = manifold->m_shapeKeyB;
        header.m_isLinkFlipped = hknpSpaceSplitter::isLinkFlipped(cellIndexA, cellIndexB);
    }

    // Q14: Use setAdd with the world center first. Recompute center A at each point.
    hkVector4f comA;
    comA.setAdd(motionA->getCenterOfMassInWorld(), manifold->m_comAOffset);
    // Q14: Read the manifold normal for the dot product before storing the linear row.
    hkVector4f pos0minusCom;
    pos0minusCom.setSub(manifold->m_positions[0], comA);
    pos0minusCom.dot<3>(manifold->m_normal).store<1>(&mxJacobian->m_manifoldData[0].m_contactPointMinusComA_DotNormal);

    mxJacobian->m_linear0[0] = normalInWorld;
    hkVector4f jacInvMass;
    hkVector4f deltaRhs;
    deltaRhs.setZero();
    hkVector4f deltaRhsLinOnly;
    if (MODE == BUILD_USING_CACHE)
    {
        hkVector4f deltaLin;
        deltaLin.setSub(motionA->getPreviousStepLinearVelocity(), motionB->getPreviousStepLinearVelocity());
        deltaRhsLinOnly.setAll(deltaLin.dot<3>(normalInWorld));
    }

    hkBool32 delayFriction = buildConfig->m_mergeFriction;
    for (int i = 0; i < numPoints; i++)
    {
        // Q14: Keep the threshold inside the point loop. Use moveLoad for the weight and the position.
        const hkSimdFloat32 negativeThreshold = -hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>();
        hkMxSinglef<1> nrm;
        nrm.setVector(normalInWorld);
        hkMxVectorf<1> tmpMul;
        tmpMul.moveLoad(hknpMxContactJacobian_vectorMask + 4 - numPoints + i);
        hkMxVectorf<1> normalInWorldMx;
        normalInWorldMx.setMul(tmpMul, nrm);
        hkMxVectorf<1> position;
        position.moveLoad(&manifold->m_positions[i]);

        delayFriction &= manifold->getDistance(i).isGreater(negativeThreshold);

        if (buildConfig->m_numPoints == 1)
        {
            // Q14: Store each accumulated impulse as a scalar before writing the normal.
            buildConfig->m_contactAvgPosition = position.getVector<0>();
            buildConfig->m_numPoints = 2;
            hkSimdFloat32 previousImpulses;
            previousImpulses.load<1>(&manifoldCache->getImpulsesApplied()[i]);
            previousImpulses.store<1>(&buildConfig->m_previousImpulses);
            buildConfig->m_contactAvgNormal = normalInWorldMx.getVector<0>();
        }
        else
        {
            // Q14: Save the second moment, normal, impulse and position before taking the reciprocal.
            // previousM2 and previousPos are our names.
            const hkVector4f previousM2 = buildConfig->m_M2;
            hkVector4f previousNormal = buildConfig->m_contactAvgNormal;
            hkSimdFloat32 previousImpulses;
            previousImpulses.load<1>(&buildConfig->m_previousImpulses);
            const hkVector4f previousPos = buildConfig->m_contactAvgPosition;
            hkSimdFloat32 numPointsSr;
            numPointsSr.setFromInt32(buildConfig->m_numPoints);
            // Q14: Convert the point count directly and take its reciprocal before incrementing it.
            hkSimdFloat32 invNum;
            invNum.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(numPointsSr);
            buildConfig->m_numPoints++;
            // Q14: Accumulate the previous normal in place.
            previousNormal.add(normalInWorldMx.getVector<0>());
            hkVector4f delta;
            delta.setSub(position.getVector<0>(), previousPos);
            // Q14: Update the mean directly from the saved position.
            buildConfig->m_contactAvgPosition.setAddMul(previousPos, delta, invNum);
            hkVector4f delta_1;
            delta_1.setSub(position.getVector<0>(), buildConfig->m_contactAvgPosition);
            // Q14: Form the second moment with setAddMul before writing it back.
            hkVector4f m2;
            m2.setAddMul(previousM2, delta, delta_1);
            buildConfig->m_M2 = m2;
            hkSimdFloat32 previousImpulses2;
            previousImpulses2.load<1>(&manifoldCache->getImpulsesApplied()[i]);
            previousImpulses2.add(previousImpulses);
            previousImpulses2.store<1>(&buildConfig->m_previousImpulses);
            buildConfig->m_contactAvgNormal = previousNormal;
        }

        comA.setAdd(motionA->getCenterOfMassInWorld(), manifold->m_comAOffset);
        hkMxSinglef<1> mxComA;
        mxComA.setVector(comA);
        hkVector4f comB;
        comB.setAdd(manifold->m_comBOffset, motionB->getCenterOfMassInWorld());
        hkMxSinglef<1> mxComB;
        mxComB.setVector(comB);

        // Q14: Subtract both centers before computing the two cross products, A first.
        hkMxVectorf<1> massCenterRelative0;
        massCenterRelative0.setSub(position, mxComA);
        hkMxVectorf<1> massCenterRelative1;
        massCenterRelative1.setSub(position, mxComB);

        hkMxVectorf<1> cross0;
        cross0.setCross(massCenterRelative0, normalInWorldMx);
        hkMxVectorf<1> cross1;
        cross1.setCross(normalInWorldMx, massCenterRelative1);

        hkMxVectorf<1> angular0;
        hkMxVectorUtil::rotateInverseDirection((const hkMxTransformf&)buildConfig->m_wRmotionA, cross0, angular0);
        hkMxVectorf<1> angular1;
        hkMxVectorUtil::rotateInverseDirection((const hkMxTransformf&)buildConfig->m_wRmotionB, cross1, angular1);
        angular0.zeroComponent<3>();
        angular1.zeroComponent<3>();

        if (MODE == BUILD_USING_CACHE)
        {
            hkMxSinglef<1> lastAng0;
            lastAng0.setVector(motionA->getPreviousStepAngularVelocity());
            hkMxSinglef<1> lastAng1;
            lastAng1.setVector(motionB->getPreviousStepAngularVelocity());
            // Q14: Form both angular products separately and add the linear term after the horizontal sum.
            hkMxVectorf<1> mulA;
            mulA.setMul(angular0, lastAng0);
            hkMxVectorf<1> mulB;
            mulB.setMul(angular1, lastAng1);
            mulA.add(mulB);
            hkVector4f drhs;
            mulA.horizontalAdd<3>(drhs);
            drhs.add(deltaRhsLinOnly);
            drhs.store<1>(&deltaRhs(i));
        }
        mxJacobian->packManifoldAngular(i, angular0, angular1);

        // Q14: Reduce both angular vectors after packing. Square and weight each in place before summing.
        hkMxHalf8<1>::reducePrecision(angular0);
        hkMxHalf8<1>::reducePrecision(angular1);

        hkMxSinglef<1> iia;
        iia.setVector(invInertiaA);
        hkMxSinglef<1> iib;
        iib.setVector(invInertiaB);

        angular0.mul(angular0);
        angular1.mul(angular1);
        angular0.mul(iia);
        angular1.mul(iib);
        angular0.add(angular1);

        hkVector4f sumInvInertia;
        sumInvInertia.setAdd(invInertiaA, invInertiaB);
        hkMxSinglef<1> sumi;
        sumi.setVector(sumInvInertia);
        angular0.setW(sumi);

        hkVector4f vInvMass;
        angular0.horizontalAdd<4>(vInvMass);
        vInvMass.store<1>(&jacInvMass(i));
    }

    hkVector4fComparison numPointsFilter;
    numPointsFilter.set((hkVector4ComparisonMask::Mask)(0xf >> (4 - numPoints)));
    numPointsFilter.setNot(numPointsFilter);
    hkVector4fComparison ignorePoint = jacInvMass.equalZero();
    ignorePoint.setOr(numPointsFilter, ignorePoint);

    hkVector4f effMass;
    hkVector4f damp;
    // Q14: Divide damping by inverse mass in the point and friction paths.
    damp.setAll(solverInfo.m_damping);
    effMass.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(damp, jacInvMass);
    effMass.zeroIfTrue(ignorePoint);

    effMass.getComponent<0>().store<1>(&mxJacobian->m_contactPointData[0].m_effectiveMass[0]);
    effMass.getComponent<1>().store<1>(&mxJacobian->m_contactPointData[1].m_effectiveMass[0]);
    effMass.getComponent<2>().store<1>(&mxJacobian->m_contactPointData[2].m_effectiveMass[0]);
    effMass.getComponent<3>().store<1>(&mxJacobian->m_contactPointData[3].m_effectiveMass[0]);

    hkVector4f distances;
    distances.load<4>(manifold->m_distances);
    hkVector4f rhs;
    // Q14: Put the rebuild path before the cache correction.
    if (MODE == REBUILD_WITH_CACHE || MODE == REBUILD_LINEAR_ONLY_WITH_CACHE)
    {
        hkVector4f distanceOffset;
        distanceOffset.load<4>(manifoldCache->getDistanceOffsets());
        // Q14: Rebuild from a copy of the distances and subtract the offsets in place.
        hkVector4f updatedRhs = distances;
        updatedRhs.sub(distanceOffset);
        updatedRhs.mul(-solverInfo.m_rhsFactor);
        const hknpSolverSumVelocity* solverSumVelA = mxJacobian->m_manifoldData[0].m_isLinkFlipped
            ? &solverSumVelBStream[motionA->m_solverId.value()]
            : &solverSumVelAStream[motionA->m_solverId.value()];
        const hknpSolverSumVelocity* solverSumVelB = mxJacobian->m_manifoldData[0].m_isLinkFlipped
            ? &solverSumVelAStream[motionB->m_solverId.value()]
            : &solverSumVelBStream[motionB->m_solverId.value()];
        hkVector4f solverSumVelALin;
        hkVector4f solverSumVelBLin;
        hkVector4f solverSumVelAAng;
        hkVector4f solverSumVelBAng;
        solverSumVelA->getLinearVelocity(solverSumVelALin);
        solverSumVelB->getLinearVelocity(solverSumVelBLin);
        solverSumVelA->getAngularVelocity(solverSumVelAAng);
        solverSumVelB->getAngularVelocity(solverSumVelBAng);
        hkMxVectorf<4> angular0Mx;
        hkMxVectorf<4> angular1Mx;
        mxJacobian->unpackManifoldAngular(0, &angular0Mx, &angular1Mx);
        hknpContactSolverSetup_setRhsSubLastVelocity<4, 1>(
            normalInWorld, angular0Mx, angular1Mx, solverSumVelALin, solverSumVelBLin, solverSumVelAAng, solverSumVelBAng, updatedRhs, rhs);
    }
    else if (MODE == BUILD_USING_CACHE)
    {
        // Q14: Load offsets before the previous RHS. Pass one minus the new-surface flag, then reuse distances for the corrected RHS.
        float* distanceOffsets = manifoldCache->getDistanceOffsets();
        float* prevFrameRhss = manifoldCache->getPreviousFrameRhs();
        hkVector4f distanceOffset;
        distanceOffset.load<4>(distanceOffsets);
        hkVector4f prevFrameRhs;
        prevFrameRhs.load<4>(prevFrameRhss);
        hknpCalculateCorrectedDistances(deltaRhs, distances, distanceOffset, prevFrameRhs, solverInfo, 1 - manifold->m_isNewSurface);
        distanceOffset.store<4>(distanceOffsets);
        prevFrameRhs.store<4>(prevFrameRhss);
        distances = prevFrameRhs;
        rhs.setMul(-solverInfo.m_rhsFactor, distances);
    }
    else
    {
        rhs.setMul(-solverInfo.m_rhsFactor, distances);
    }

    rhs.getComponent<0>().store<1>(&mxJacobian->m_contactPointData[0].m_rhs[0]);
    rhs.getComponent<1>().store<1>(&mxJacobian->m_contactPointData[1].m_rhs[0]);
    rhs.getComponent<2>().store<1>(&mxJacobian->m_contactPointData[2].m_rhs[0]);
    rhs.getComponent<3>().store<1>(&mxJacobian->m_contactPointData[3].m_rhs[0]);

    if (MODE != REBUILD_LINEAR_ONLY_WITH_CACHE)
    {
        if (manifold->m_manifoldType == hknpManifoldBase::TYPE_NORMAL)
        {
            if (!delayFriction)
            {
                // Q14: Copy the position and normal by value before resetting the running averages.
                const hkVector4f avgPosition = buildConfig->m_contactAvgPosition;
                const hkVector4f normal = manifold->m_normal;

                hkSimdFloat32 numPointsSr;
                numPointsSr.setFromInt32(buildConfig->m_numPoints);
                numPointsSr = numPointsSr - hkSimdFloat32::getConstant<HK_QUADREAL_1>();
                hkSimdFloat32 invNum;
                invNum.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(numPointsSr);

                // Q14: Form the variance with the reciprocal first and sum its first three components before taking the root.
                hkVector4f variance;
                variance.setMul(invNum, buildConfig->m_M2);
                hkSimdFloat32 contactRadiusSquared = variance.horizontalAdd<3>();
                hkSimdFloat32 contactRadius = contactRadiusSquared.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

                hkSimdFloat32 previousNormalImpulse;
                if (MODE == BUILD_USING_CACHE)
                {
                    previousNormalImpulse.load<1>(&buildConfig->m_previousImpulses);
                }
                else
                {
                    previousNormalImpulse.setZero();
                }

                hkSimdFloat32 sqrLength = buildConfig->m_contactAvgNormal.lengthSquared<3>();
                hkVector4fComparison isConflictingNormal = sqrLength.less(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
                hkVector4f contactAvgNormal;
                contactAvgNormal.setMul(buildConfig->m_contactAvgNormal, sqrLength.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>());
                contactAvgNormal.setSelect(isConflictingNormal, normal, contactAvgNormal);

                buildConfig->_resetAvgPoint();

                hknpContactSolverSetup_buildFrictionJacobian<MODE>(
                    solverInfo, cdCacheForFrictionAndRestitutionOnly, manifold, manifoldCacheBuffer, *buildConfig,
                    mxJacobian, mxJacobianOnPpu, indexOfManifoldInJacobian, *motionA, *motionB,
                    avgPosition, contactAvgNormal, contactRadius, previousNormalImpulse);
            }
        }
        else
        {
            mxJacobian->m_manifoldData[0].m_manifoldType = manifold->m_manifoldType;
            mxJacobian->m_maxImpulsePerStep[0] = 0.0f;
            header.m_fractionOfClippedImpulseToApply = 0xff;
            mxJacobian->m_executeLastIterationOnly |= 1;
        }
    }

    if (MODE == BUILD_USING_CACHE || MODE == BUILD_NO_CACHE)
    {
        hknpCollisionFlags combinedBodyFlags = tl->m_modifierManager->getCombinedBodyFlagsSafe(cdBodyA, cdBodyB);
        mxJacobian->m_manifoldData[0].m_enabledModifiers = combinedBodyFlags;

        if (manifold->m_collisionCache &&
            tl->m_modifierManager->isFunctionRegistered(hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP, combinedBodyFlags))
        {
            hkMonitorStream& mStream = hkMonitorStream::getInstance();
            // Q14: Reuse the command pointer for both timing records.
            hkMonitorStream::TimerCommand* h;
            if (mStream.memoryAvailable())
            {
                h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
                h->m_commandAndMonitor = "StFirePostJacSetup";
                h->setTime();
                mStream.setEnd(reinterpret_cast<char*>(h + 1));
            }
            // Q14: Look up the modifier entries through the manager pointer by reference.
            const hknpModifierManager::ModifierEntries& modifiersPerFunction =
                tl->m_modifierManager.ref()->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
            int uniqueIterator = 0;
            do
            {
                // Q14: Test each entry with anyIsSet.
                if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.anyIsSet(combinedBodyFlags.get()))
                {
                    hknpModifier* modifier = modifiersPerFunction.m_entries[uniqueIterator].m_modifier;
                    modifier->postContactJacobianSetup(
                        *tl, solverInfo, cdBodyA, cdBodyB, manifoldCache,
                        manifold, (hknpContactJacobian*)mxJacobian, 0);
                }
            } while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
            if (mStream.memoryAvailable())
            {
                h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
                h->m_commandAndMonitor = "StBuildJac";
                h->setTime();
                mStream.setEnd(reinterpret_cast<char*>(h + 1));
            }
        }
    }

    if (MODE == BUILD_USING_CACHE)
    {
        manifoldCache->m_manifoldSolverInfo.m_frictionRhsMultiplier.setOne();
    }
}

// Q14: The PDB lists all four modes of this template. The arms of the other modes are never taken here, and the
// compiler removes them. This function runs every mode 0 arm. Dropping them changes the size, so they stay. The
// contents of the arms for modes 1 to 3 come from the sibling instances or are inferred.
// src: PC_PDB_2019 0x141926a70
template <int MODE>
void __cdecl hknpMxContactSolverSetup::buildContactJacobianForSingleManifold(
    const hknpSimulationThreadContext* tl,
    const hknpSolverInfo& solverInfo,
    const hknpManifoldCollisionCache* collisionCache,
    const hknpManifold* manifold,
    BuildConfig* __restrict buildConfig,
    const hknpCdBody& cdBodyA,
    const hknpSolverSumVelocity* solverSumVelAStream,
    const hknpCdBody& cdBodyB,
    const hknpSolverSumVelocity* solverSumVelBStream,
    hknpMxContactJacobianBase<1>* __restrict mxJacobian,
    hknpMxContactJacobianBase<1>* __restrict mxJacobianOnPpu,
    int indexOfManifoldInJacobian)
{
    _buildContactJacobianForSingleManifold<MODE>(
        tl, solverInfo, collisionCache, manifold, buildConfig,
        cdBodyA, solverSumVelAStream, cdBodyB, solverSumVelBStream,
        mxJacobian, mxJacobianOnPpu, indexOfManifoldInJacobian);
}

template void __cdecl hknpMxContactSolverSetup::buildContactJacobianForSingleManifold<0>(
    const hknpSimulationThreadContext*,
    const hknpSolverInfo&,
    const hknpManifoldCollisionCache*,
    const hknpManifold*,
    BuildConfig* __restrict,
    const hknpCdBody&,
    const hknpSolverSumVelocity*,
    const hknpCdBody&,
    const hknpSolverSumVelocity*,
    hknpMxContactJacobianBase<1>* __restrict,
    hknpMxContactJacobianBase<1>* __restrict,
    int);
