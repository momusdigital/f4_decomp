// Functions of Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolverSetup in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpMxContactSolverSetup
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hkAabb16.h"
#include "havok_base.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "hknpCollisionTypes.h"
#include "types/hknpBodyIdBaseDiscriminant.h"

// @f4 0x14191e1c0  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolverSetup.cpp:170
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
namespace ns_hknpMxContactSolverSetup_buildContactJacobianWithCache {
#define HKMASKALIGN_SPECIAL_MEMBERS 1
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS 1
#define HK_DISABLE_MATH_CONSTRUCTORS 1
#define HK_DISABLE_OLD_VECTOR4_INTERFACE 1
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION 1
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpMxContactSolverSetup

// Local and helper names absent from the debug symbols are ours.
// The private collision types include the post-contact callback at virtual slot five.
extern const float real_3f800000;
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
    // Q14: Publish the cache size before clearing the solver and modifier data.
    mc->m_sizeDiv16 = 5;
    hkString::memClear16(&mc->m_manifoldSolverInfo, 7);
    mc->m_propertiesStartOffset = 5;
    mc->m_propertyOffsets = 0xaaa00;
    mc->m_maxImpulse.setMax();
    mc->m_fractionOfClippedImpulseToApply = 0xff;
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

    // Q14: Read body and material pointers directly in the inline flag lookup.
    // Q14: Merge the body flags into the material pair before adding the global flags.
    // materialFlags is our name.
    __forceinline hknpCollisionFlags getCombinedBodyFlagsSafe(const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB) const
    {
        // Q14: Read the first body mask into a scalar before constructing the pair.
        // bodyFlagsA is our name.
        const int bodyFlagsA = bodyA.m_body ? bodyA.m_body->m_flags.get() : 0;
        const hkFlags<void, int> flags(bodyFlagsA | (bodyB.m_body ? bodyB.m_body->m_flags.get() : 0));
        int materialFlags = (bodyA.m_material ? bodyA.m_material->m_flags.get() : 0)
                          | (bodyB.m_material ? bodyB.m_material->m_flags.get() : 0);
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

    static void __cdecl buildContactJacobianWithCache(
        const hknpSimulationThreadContext* tl,
        const hknpManifold& manifold,
        const hknpSolverInfo& solverInfo,
        BuildConfig* __restrict buildConfig,
        const hknpBody* __restrict bodyA,
        const hknpMotion* motionA,
        const hknpMaterial* childMaterialA,
        const hknpBody* __restrict bodyB,
        const hknpMotion* motionB,
        const hknpMaterial* childMaterialB,
        hknpMxContactJacobianBase<1>* __restrict mxJacobianOut,
        hknpMxContactJacobianBase<1>* __restrict mxJacobianOnPpuOut,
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
    hkVector4f linearRecoveryVel;
    linearRecoveryVel.setMul(hknpContactJacobianSetupLinearErrorRecoveryVelocity, solverInfo.m_unitScale);
    hkVector4f linearRecoveryDist;
    linearRecoveryDist.setMul(linearRecoveryVel, solverInfo.m_deltaTime);

    // Q14: Share a reference to zero. Keep the estimated RHS separate until the offset correction is complete.
    const hkVector4f& zero = hkVector4f::getConstant<HK_QUADREAL_0>();
    hkVector4f recoveryDist;
    hkVector4f estimatedRhs;
    // Q14: Start the exponential recovery from the coefficient and multiply in place.
    if (addToPrevFrameRhs)
    {
        // Q14: Estimate the RHS before computing exponential recovery.
        estimatedRhs.setAddMul(prevFrameRhs, velocities, solverInfo.m_deltaTime);
        hkVector4f expRecoveryDist = hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg;
        expRecoveryDist.mul(distanceOffset);
        recoveryDist.setMin(expRecoveryDist, linearRecoveryDist);
    }
    else
    {
        hkVector4f expRecoveryDist = hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg;
        expRecoveryDist.mul(distance);
        recoveryDist.setMin(expRecoveryDist, linearRecoveryDist);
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
                // Q14: Read the multiplier before friction and the static increment after the per-step impulse.
                // Q14: Expand the half to a float first. Broadcast it after loading extraStatic.
                // multiplier is our name.
                hkFloat32 multiplier;
                manifoldCache->m_manifoldSolverInfo.m_frictionRhsMultiplier.store(&multiplier);
                friction.load<1>(&manifoldCache->m_friction);
                const hkSimdFloat32 prevImpulsePerStep = hkSimdFloat32::fromFloat(solverInfo.m_invNumSteps)
                    * hkSimdFloat32::fromFloat(solverInfo.m_invNumMicroSteps) * previousNormalImpulse;
                hkSimdFloat32 extraStatic;
                extraStatic.load<1>(&manifoldCache->m_staticFrictionExtra);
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
    // Q14: Start center A from its offset and add the world center in place.
    hkVector4f comA = manifold->m_comAOffset;
    comA.add(motionA.getCenterOfMassInWorld());
    hkVector4f massCenterRelative0;
    massCenterRelative0.setSub(avgPosition, comA);
    massCenterRelative0.addMul(minDistance, manifold->m_normal);
    hkVector4f comB;
    comB.setAdd(manifold->m_comBOffset, motionB.getCenterOfMassInWorld());
    hkVector4f massCenterRelative1;
    massCenterRelative1.setSub(avgPosition, comB);

    // Q14: Store the radius after forming both lever arms.
    contactRadius.store<1>(frictionJac->m_frictionRadius);
    // Q14: Fill one flat array with both triples before loading the torque directions.
    hkVector4f frictionTorqueDirections[6];
    frictionTorqueDirections[0].setCross(massCenterRelative0, friction0Lin0);
    frictionTorqueDirections[1].setCross(massCenterRelative0, friction1Lin0);
    frictionTorqueDirections[2] = avgNormalInWorld;
    frictionTorqueDirections[3].setCross(friction0Lin0, massCenterRelative1);
    frictionTorqueDirections[4].setCross(friction1Lin0, massCenterRelative1);
    frictionTorqueDirections[5].setNeg<4>(avgNormalInWorld);

    // Q14: Keep one torque triple per manifold on each side of the single-manifold Jacobian.
    // torqueA and torqueB are our names.
    hkMxVectorf<3> torqueA[1];
    torqueA[0].load<4>((const hkFloat32*)&frictionTorqueDirections[0]);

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

        mxJacobian->m_manifoldData[0].m_frictionEnabled = 1;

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

        mxJacobian->m_manifoldData[0].m_frictionEnabled = 1;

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
    // Q14: Read the point count again after setting up the cache and both inverse inertias.
    if (manifold->m_numPoints == 0)
    {
        return;
    }

    // Q14: Bind both mass factors by reference for the difference and the inertia scaling.
    // massScaleA and massScaleB are our names.
    const hkVector4f& massScaleA = manifold->m_invInertiaAndMassFactorA;
    const hkVector4f& massScaleB = manifold->m_invInertiaAndMassFactorB;
    // fraction, bodyIndexB, negativeThreshold and damp are our names.
    // Q14: Use the writable manifold cache directly for the index and final multiplier.
    hknpManifoldCollisionCache* manifoldCache = manifold->m_collisionCache;
    // Q14: Align both fallback buffers. Only the worker needs modifier and solver property storage.
    __declspec(align(16)) char manifoldCacheBuffer[sizeof(hknpManifoldCollisionCache) + 64 + sizeof(hknpContactPointSolverProperties)];
    // Q14: Use the header for fractions, point count, body IDs, cells, shape keys and link. Store solver IDs directly.
    // header is our name.
    hknpContactJacobianTypes::HeaderData& header = mxJacobian->m_manifoldData[0];
    if (manifoldCache)
    {
        if (MODE == BUILD_USING_CACHE)
        {
            // Q14: Save the main-memory pointer before the index store. Load the impulse limit before massDiff.
            hknpManifoldCollisionCache* manifoldCacheOnPpu = manifold->m_collisionCacheInMainMemory;
            manifoldCache->m_manifoldSolverInfo.m_manifoldIndex = 0;
            mxJacobian->m_manifoldData[0].m_collisionCacheInMainMemory = manifoldCacheOnPpu;
            // Q14: Construct the impulse limit with fromHalf on both cache paths.
            const hkSimdFloat32 maxImpulse = hkSimdFloat32::fromHalf(manifoldCache->m_maxImpulse);
            hkVector4f massDiff;
            massDiff.setSub(massScaleA, massScaleB);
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
            massDiff.setSub(massScaleA, massScaleB);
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
    invInertiaA.mul(massScaleA);
    hkVector4f invInertiaB;
    motionB->getInverseInertiaLocal(invInertiaB);
    invInertiaB.mul(massScaleB);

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

    // Q14: Start center A from its offset and add the world center in place.
    hkVector4f comA = manifold->m_comAOffset;
    comA.add(motionA->getCenterOfMassInWorld());
    // Q14: Reuse center A in the loop. Read the normal from the manifold for the dot product before storing the linear row.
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
            // Q14: Save the previous normal, impulse and position before taking the reciprocal.
            // previousPos is our name.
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
            m2.setAddMul(buildConfig->m_M2, delta, delta_1);
            buildConfig->m_M2 = m2;
            hkSimdFloat32 previousImpulses2;
            previousImpulses2.load<1>(&manifoldCache->getImpulsesApplied()[i]);
            previousImpulses2.add(previousImpulses);
            previousImpulses2.store<1>(&buildConfig->m_previousImpulses);
            buildConfig->m_contactAvgNormal = previousNormal;
        }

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

                // Q14: Start the variance with the second moment and scale it in place.
                hkVector4f variance = buildConfig->m_M2;
                variance.mul(invNum);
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
// src: PC_PDB_2019 0x14191e1c0
void __cdecl hknpMxContactSolverSetup::buildContactJacobianWithCache(
    const hknpSimulationThreadContext* tl,
    const hknpManifold& manifold,
    const hknpSolverInfo& solverInfo,
    BuildConfig* __restrict buildConfig,
    const hknpBody* __restrict bodyA,
    const hknpMotion* motionA,
    const hknpMaterial* childMaterialA,
    const hknpBody* __restrict bodyB,
    const hknpMotion* motionB,
    const hknpMaterial* childMaterialB,
    hknpMxContactJacobianBase<1>* __restrict mxJacobianOut,
    hknpMxContactJacobianBase<1>* __restrict mxJacobianOnPpuOut,
    int indexOfManifoldInJacobian)
{
    hknpManifoldCollisionCache* masterCache = manifold.m_collisionCache;
    __declspec(align(16)) char manifoldCacheBuffer[sizeof(hknpManifoldCollisionCache)];
    if (!masterCache)
    {
        masterCache = reinterpret_cast<hknpManifoldCollisionCache*>(manifoldCacheBuffer);
        masterCache->m_friction.setReal<false>(real_3f800000);
        masterCache->m_maxImpulse.setMax();
        masterCache->m_fractionOfClippedImpulseToApply = 0xff;
    }
    // Q14: Clear each root shape before its quality pointer.
    hknpCdBodyBase cdBodyA;
    cdBodyA.m_body = bodyA;
    cdBodyA.m_rootShape = 0;
    cdBodyA.m_quality = 0;
    cdBodyA.m_motion = motionA;
    cdBodyA.m_material = childMaterialA;
    cdBodyA.m_shapeKey = manifold.m_shapeKeyA;
    hknpCdBodyBase cdBodyB;
    cdBodyB.m_body = bodyB;
    cdBodyB.m_rootShape = 0;
    cdBodyB.m_quality = 0;
    cdBodyB.m_motion = motionB;
    cdBodyB.m_material = childMaterialB;
    cdBodyB.m_shapeKey = manifold.m_shapeKeyB;
    _buildContactJacobianForSingleManifold<BUILD_USING_CACHE>(tl, solverInfo, masterCache, &manifold, buildConfig,
        cdBodyA, 0, cdBodyB, 0, mxJacobianOut, mxJacobianOnPpuOut, indexOfManifoldInJacobian);
}
}   // namespace ns_hknpMxContactSolverSetup_buildContactJacobianWithCache
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")

// @f4 0x141921510  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolverSetup.inl:430
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpMxContactSolverSetup_buildContactJacobianForSingleManifold_1_hknpCdBodyBase {
// src: PC_PDB_2019 0x141921510 (hknpMxContactSolverSetup::_buildContactJacobianForSingleManifold<1>)
// Sets up the contact Jacobian of one contact manifold: masses, right hand sides and angular parts of its points, then its friction part.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_MASKTOCMP_F
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpMxContactSolverSetup	// hkVector4fComparison_maskToComparison
#endif

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;	// hkMonitorStream::m_instance

// src: Havok 2014.1.0 SDK hkMonitorStream.h, hkMonitorStream.inl
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        __forceinline void setTime()
        {
            hkUint64 ticks = __rdtsc();
            m_time0 = static_cast<hkUint32>(ticks);
        }
    };

    __forceinline static hkMonitorStream& getInstance()
    {
        return *hkMonitorStream__m_instance.getData();
    }

    __forceinline hkBool memoryAvailable() const
    {
        return m_end.val() < m_capacityMinus16.val();
    }

    __forceinline char* getEnd() const { return m_end.val(); }
    __forceinline void setEnd(char* p) { m_end = p; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

class hkBlockStreamBase
{
public:
    struct Block;
};

struct hknpMotionIdBaseDiscriminant {};
struct hknpMotionPropertiesIdBaseDiscriminant {};
struct hknpMaterialIdBaseDiscriminant {};
struct hknpSolverIdDiscriminant {};

class hknpShape;
class hknpWorld;
class hknpMotionProperties;
class hknpModifierManager;
class hknpWeldingModifier;
class hknpConstraintSolver;
class hknpCollisionDetector;
class hknpCollisionFilter;


struct hknpMotionId : public hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>
{
    __forceinline hknpMotionId() {}
    explicit __forceinline hknpMotionId(int value) : hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>(value) {}
};

struct hknpMotionPropertiesId : public hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>
{
    __forceinline hknpMotionPropertiesId() {}
    explicit __forceinline hknpMotionPropertiesId(int value) : hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>(value) {}
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    __forceinline hknpMaterialId() {}
    explicit __forceinline hknpMaterialId(int value) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(value) {}
};

struct hknpCollisionFlags : public hkFlags<void, int>
{
    __forceinline hknpCollisionFlags() {}
    __forceinline explicit hknpCollisionFlags(const int& flags) : hkFlags<void, int>(flags) {}
};

namespace hkcdGsk
{
    struct Cache
    {
        unsigned char m_vertexIds[4];
        unsigned char m_dimAb;
    };
}


struct hknpCollisionCacheType
{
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

struct hknpCollisionCache
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkEnum<hknpCollisionCacheType::Enum, unsigned char> m_type;
    unsigned char m_sizeDiv16;
    union
    {
        struct { unsigned char m_edgeWeldingInfo; unsigned char m_propertiesStartOffset; } m_gsk;
        struct { unsigned char m_state; } m_trigger;
        unsigned short m_data16;
    } m_scratch;
    unsigned short m_linearTim;
    hkFlags<hknpBodyQuality::FlagsEnum, unsigned short> m_qualityFlagsOrTriggerFlags;
};

struct hknpGskCollisionCache : public hknpCollisionCache
{
    hkcdGsk::Cache m_gskCache;
    unsigned char m_propertyKeysUsed;
    hknpMaterialId m_shapeBmaterialId;
    unsigned int m_propertyOffsets;
    hkPackedUnitVector8 m_separatingNormal;

    // src: PC_PDB_2019 0x141911e90
    template <typename T>
    __forceinline T* promoteTo(int sizeOfT);
};

struct hknpManifoldSolverInfo
{
    enum FlagsEnum {};
    hkHalf m_frictionRhsMultiplier;
    unsigned char m_manifoldIndex;
    hkFlags<hknpManifoldSolverInfo::FlagsEnum, unsigned char> m_flags;
};

struct hknpContactPointSolverProperties
{
    float m_impulsesAppliedBuffer[4];
    float m_distanceOffset[4];
    float m_prevFrameRhs[4];

    static __forceinline int getSizeOfBuffer(int numPoints)
    {
        return ((numPoints + 3) & ~3) * static_cast<int>(sizeof(float));
    }

    __forceinline float* getImpulsesApplied()
    {
        return m_impulsesAppliedBuffer;
    }

    __forceinline float* getDistanceOffsets(int numPoints)
    {
        return hkAddByteOffset(m_impulsesAppliedBuffer, getSizeOfBuffer(numPoints));
    }

    __forceinline float* getPrevFrameRhs(int numPoints)
    {
        return hkAddByteOffset(m_impulsesAppliedBuffer, getSizeOfBuffer(numPoints) * 2);
    }
};

struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
    hknpManifoldSolverInfo m_manifoldSolverInfo;
    hknpCollisionFlags m_collisionFlags;
    hkBlockStreamBase::Block* m_contactJacobianBlock;
    unsigned short m_contactJacobianOffset;
    hkHalf m_friction;
    hkHalf m_staticFrictionExtra;
    hkHalf m_restitution;
    hkHalf m_maxImpulse;
    unsigned char m_fractionOfClippedImpulseToApply;
    unsigned char m_numContactPoints;
    __declspec(align(4)) unsigned char m_scratch2[4];
    hkVector4f m_integratedFrictionRhs;

    __forceinline int getPropertiesBufferOffset() const
    {
        return m_scratch.m_gsk.m_propertiesStartOffset << 4;
    }

    __forceinline int getPropertyOffset(unsigned char key) const
    {
        int index = (m_propertyOffsets >> (key * 4)) & 0xf;
        return index * 4;
    }

    __forceinline int getModifierPropertiesSize() const
    {
        int isFull = m_propertyKeysUsed & 1;
        int sizeIfNotFull = (getPropertyOffset(0) + 15) & ~15;
        return isFull * 64 + (1 - isFull) * sizeIfNotFull;
    }

    __forceinline hknpContactPointSolverProperties* getSolverProperties() const
    {
        return hkAddByteOffset(
            reinterpret_cast<hknpContactPointSolverProperties*>(const_cast<hknpManifoldCollisionCache*>(this)),
            getPropertiesBufferOffset() + getModifierPropertiesSize());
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
};

// Turns the cache into one of type T with cleared manifold data; the properties of the contact points start right after it.
template <typename T>
__forceinline T* hknpGskCollisionCache::promoteTo(int sizeOfT)
{
    T* cache = static_cast<T*>(this);
    hkString::memClear16(&cache->m_manifoldSolverInfo, static_cast<int>((sizeOfT + 64 - sizeof(hknpGskCollisionCache)) >> 4));
    cache->m_maxImpulse.setMax();
    cache->m_fractionOfClippedImpulseToApply = 0xff;
    cache->m_sizeDiv16 = static_cast<hkUint8>(sizeOfT >> 4);
    cache->m_scratch.m_gsk.m_propertiesStartOffset = static_cast<hkUint8>(sizeOfT >> 4);
    cache->m_propertyOffsets = 0xaaa00;
    return cache;
}

class hknpMaterial
{
public:
    const char* m_name;
    unsigned int m_isExclusive;
    hknpCollisionFlags m_flags;
    unsigned char pad_0010[0x40];
};


struct hkcdManifold4
{
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];

    __forceinline hkSimdFloat32 getDistance(int i) const
    {
        hkSimdFloat32 r;
        r.load<1>(&m_distances[i]);
        return r;
    }

    __forceinline hkSimdFloat32 getMinimumDistance() const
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

template <int P>
struct hknpPaddedManifold : public hknpManifoldBase
{
    hkVector4f m_gskPosition;
    hkEnum<hknpManifoldBase::ManifoldType, unsigned char> m_manifoldType;
    unsigned char m_useIncreasedIterations;
    unsigned char m_isNewSurface;
    unsigned char m_isNewManifold;
    int m_numVerticesOfQuad;
    const hknpMaterial* m_materialB;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    hknpManifoldCollisionCache* m_collisionCache;
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset;
    hkVector4f m_comBOffset;
    hkVector4f m_invInertiaAndMassFactorA;
    hkVector4f m_invInertiaAndMassFactorB;
};

struct hknpManifold : public hknpPaddedManifold<0> {};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> m_solverId;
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

    __forceinline const hkVector4f& getCenterOfMassInWorld() const { return m_centerOfMassAndMassFactor; }
    __forceinline void getInverseInertiaLocal(hkVector4f& out) const
    {
        out.load<4>(m_inverseInertia);
    }
};

struct hknpCdBodyBase
{
    const hknpBody* m_body;
    const hknpBodyQuality* m_quality;
    const hknpMotion* m_motion;
    const hknpShape* m_rootShape;
    const hknpMaterial* m_material;
    unsigned int m_shapeKey;
};

class __declspec(align(16)) hknpSolverSumVelocity
{
public:
    float m_linearVelocity[3];
    float m_angularVelocity[3];
    hknpMotionId m_originalMotionId;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_angularSpeedLimit;

    __forceinline void getLinearVelocity(hkVector4f& out) const
    {
        out = *reinterpret_cast<const hkVector4f*>(m_linearVelocity);
    }
    __forceinline void getAngularVelocity(hkVector4f& out) const
    {
        out.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
        out.zeroComponent<3>();
    }
};

struct hknpContactFrictionJacobian
{
    float m_frictionEffMass[3];
    float m_frictionRadius;
    float m_frictionRhs[3];
    float m_maxFrictionImpulse;
    hkHalf m_deltaFrictionRhs[4];
    unsigned char m_padding[8];
    hkHalf m_friction01Lin0[8];
    hkHalf m_friction0Ang01[8];
    hkHalf m_friction1Ang01[8];
    hkHalf m_frictionAngularAng01[8];
};

struct hknpContactJacobianTypes
{
    struct HeaderData
    {
        unsigned int m_solverVelIdA;
        unsigned int m_solverVelIdB;
        hknpBodyId m_bodyIdA;
        hknpBodyId m_bodyIdB;
        unsigned int m_shapeKeyA;
        unsigned int m_shapeKeyB;
        unsigned char m_cellIndexA;
        unsigned char m_cellIndexB;
        unsigned char m_manifoldType;
        unsigned char m_isLinkFlipped;
        unsigned char m_numContactPoints;
        unsigned char m_enableFriction;
        unsigned char m_fractionOfClippedImpulseToApply;
        unsigned char m_padding[1];
        hknpCollisionFlags m_enabledModifiers;
        float m_contactPointMinusComA_DotNormal;
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
    };

    template <int N>
    struct ContactPointData
    {
        hkHalf m_angular[N][8];
        float m_effectiveMass[N];
        float m_rhs[N];
        float m_padding[2 * N];
    };
};

namespace hknpMxContactJacobianPacking
{
    // Q14: INFERRED: packs the angular parts of one contact point of manifold column into three rows (x, y, z) that four manifolds share, one lane each.
    // This never runs, because the game only instantiates MXLENGTH = 1 (one manifold in a Jacobian); this text is not read from the game.
    template <hkMathRoundingMode R>
    __forceinline void pack(const hkVector4f& v0, const hkVector4f& v1, hkVector4f* __restrict rows, int column)
    {
        hkVector4f packed; hkHalf8Util::packInterleaved<R>(v0, v1, packed);
        packed.getComponent<0>().store<1>(&rows[0](column));
        packed.getComponent<1>().store<1>(&rows[1](column));
        packed.getComponent<2>().store<1>(&rows[2](column));
    }

    // Q14: INFERRED: the reverse of pack.
    // This never runs, because the game only instantiates MXLENGTH = 1 (one manifold in a Jacobian); this text is not read from the game.
    __forceinline void unpack(const hkVector4f* __restrict rows, hkVector4f* __restrict v0, hkVector4f* __restrict v1, int column)
    {
        // Q14: three declarations with an assignment each; initializing them directly would say the same.
        hkSimdFloat32 x; x = hkSimdFloat32::fromFloat(rows[0](column));
        hkSimdFloat32 y; y = hkSimdFloat32::fromFloat(rows[1](column));
        hkSimdFloat32 z; z = hkSimdFloat32::fromFloat(rows[2](column));
        hkVector4f packed; packed.set(x, y, z, z);	// the fourth component repeats z; the caller only uses three
        hkHalf8Util::unpackInterleaved(packed, v0, v1);
    }
}

template <int N>
struct hknpMxContactJacobianBase
{
    hknpContactJacobianTypes::HeaderData m_manifoldData[N];
    unsigned char m_disableNegImpulseClip;
    unsigned char m_useIncreasedIterations;
    unsigned char m_maxNumContactPoints;
    unsigned char m_executeLastIterationOnly;
    float m_maxImpulsePerStep[N];
    __declspec(align(16)) float m_massChangerData[N];
    hkVector4f m_linear0[N];
    hknpContactJacobianTypes::ContactPointData<N> m_contactPointData[4];
    hknpContactFrictionJacobian m_friction[N];

    template <int M>
    __forceinline void packManifoldAngular(int manifoldIdx, int contactIdx, const hkMxVector<M>& angular0, const hkMxVector<M>& angular1)
    {
        if (N == 1)
        {
            hkMxHalf8<M> packedAngularJac;
            packedAngularJac.pack(angular0, angular1);
            packedAngularJac.template scatter<sizeof(hknpContactJacobianTypes::ContactPointData<N>)>(m_contactPointData[contactIdx].m_angular[manifoldIdx]);
        }
        else
        {
            // Q14: INFERRED: a Jacobian of several manifolds. This never runs, because the game only instantiates MXLENGTH = 1 (N here); this text is not read from the game.
            for (int i = 0; i < M; i++)
            {
                const hkVector4f& v0 = angular0.m_vec.v[i];
                const hkVector4f& v1 = angular1.m_vec.v[i];
                const int point = contactIdx + i;
                hkVector4f* __restrict rows = reinterpret_cast<hkVector4f*>(m_contactPointData[point].m_angular);
                hknpMxContactJacobianPacking::pack<HK_ROUND_TRUNCATE>(v0, v1, rows, manifoldIdx);
            }
        }
    }

    __forceinline void unpackManifoldAngular(int manifoldIdx, hkMxVector<4>* angular0, hkMxVector<4>* angular1) const
    {
        if (N == 1)
        {
            hkVector4f* __restrict v0 = angular0->m_vec.v;
            hkVector4f* __restrict v1 = angular1->m_vec.v;
            hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(m_contactPointData[0].m_angular[manifoldIdx], &v0[0], &v1[0]);
            hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(m_contactPointData[1].m_angular[manifoldIdx], &v0[1], &v1[1]);
            hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(m_contactPointData[2].m_angular[manifoldIdx], &v0[2], &v1[2]);
            hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(m_contactPointData[3].m_angular[manifoldIdx], &v0[3], &v1[3]);
        }
        else
        {
            // Q14: INFERRED: a Jacobian of several manifolds. This never runs, because the game only instantiates MXLENGTH = 1 (N here); this text is not read from the game.
            hknpMxContactJacobianPacking::unpack(reinterpret_cast<const hkVector4f*>(m_contactPointData[0].m_angular), &angular0->m_vec.v[0], &angular1->m_vec.v[0], manifoldIdx);
            hknpMxContactJacobianPacking::unpack(reinterpret_cast<const hkVector4f*>(m_contactPointData[1].m_angular), &angular0->m_vec.v[1], &angular1->m_vec.v[1], manifoldIdx);
            hknpMxContactJacobianPacking::unpack(reinterpret_cast<const hkVector4f*>(m_contactPointData[2].m_angular), &angular0->m_vec.v[2], &angular1->m_vec.v[2], manifoldIdx);
            hknpMxContactJacobianPacking::unpack(reinterpret_cast<const hkVector4f*>(m_contactPointData[3].m_angular), &angular0->m_vec.v[3], &angular1->m_vec.v[3], manifoldIdx);
        }
    }
};

struct hknpContactJacobian;

struct hknpMxContactJacobian : public hknpMxContactJacobianBase<1> {};

class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld*> m_world;
    hkPadSpu<const hknpBodyQuality*> m_qualities;
    hkPadSpu<unsigned int> m_numQualities;
    hkPadSpu<const hknpMaterial*> m_materials;
    hkPadSpu<unsigned int> m_numMaterials;
    hkPadSpu<const hknpMotionProperties*> m_motionProperties;
    hkPadSpu<hknpModifierManager*> m_modifierManager;
};

class hknpModifier
{
public:
    enum FunctionType
    {
        FUNCTION_MANIFOLD_CREATED_OR_DESTROYED = 0,
        FUNCTION_MANIFOLD_PROCESS = 1,
        FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 2,
        FUNCTION_MAX = 10
    };

    virtual ~hknpModifier();
    // Only the table slots of the next four matter here: their parameters are left out.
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

// src: PC_PDB_2019 0x141923f80
// Q14: INFERRED: the name; hknpModifierManager::getCombinedBodyFlagsSafe adds the global flags to this result.
// Q14: the flags pass through objects of their own on the way; how the original wrote it is not known
template <typename CDBODY>
static __forceinline hknpCollisionFlags _getCombinedBodyFlags(const CDBODY& a, const CDBODY& b)
{
    const hkFlags<void, int> bodyFlags((a.m_body ? a.m_body->m_flags.get() : 0) | (b.m_body ? b.m_body->m_flags.get() : 0));
    const hkFlags<void, int> materialFlags((a.m_material ? a.m_material->m_flags.get() : 0) | (b.m_material ? b.m_material->m_flags.get() : 0));
    hknpCollisionFlags flags;
    flags.setAll(bodyFlags.get() | materialFlags.get());
    return flags;
}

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
        int m_allEnablingFlags;
        int m_numModifiers;
        ModifierEntry m_entries[8];
    };

    ModifierEntries m_modifiersPerFunction[10];
    hknpWeldingModifier* m_neighborWeldingModifier;
    hknpWeldingModifier* m_motionWeldingModifier;
    hknpWeldingModifier* m_triangleWeldingModifier;
    hknpConstraintSolver* m_constraintSolvers[8];
    hknpCollisionDetector* m_collisionDetectors[8];
    hknpCollisionFilter* m_collisionFilter;
    hknpCollisionFlags m_globalBodyFlags;
    unsigned char m_globalBodyFlagCounts[32];

    __forceinline unsigned int isFunctionRegistered(hknpModifier::FunctionType fn, hknpCollisionFlags flags) const
    {
        return m_modifiersPerFunction[fn].m_allEnablingFlags & flags.get();
    }

    // Q14: the flags pass through objects of their own on the way; how the original wrote it is not known
    __forceinline hknpCollisionFlags getCombinedBodyFlagsSafe(const hknpCdBodyBase& a, const hknpCdBodyBase& b) const
    {
        hknpCollisionFlags flags;
        flags.setAll(_getCombinedBodyFlags(a, b).get() | m_globalBodyFlags.get());
        return flags;
    }
};

class hknpSpaceSplitter
{
public:
    // src: PC_PDB_2019 0x1416d5db0
    static __forceinline hkUint32 isLinkFlipped(int cellIndexA, int cellIndexB)
    {
        return static_cast<hkUint32>(cellIndexB - cellIndexA) >> 31;
    }
};

namespace
{
    struct AngFrictionTempStruct
    {
        hkVector4f m_friction0cross0;
        hkVector4f m_friction1cross0;
        hkVector4f m_normal0;
        hkVector4f m_friction0cross1;
        hkVector4f m_friction1cross1;
        hkVector4f m_normal1;
    };
}

class hknpMxContactSolverSetup
{
public:
    struct BuildConfig
    {
        hkRotationf m_wRmotionA;
        hkRotationf m_wRmotionB;
        unsigned int m_mergeFriction;
        int m_numPoints;
        float m_previousImpulses;
        hkVector4f m_contactAvgPosition;
        hkVector4f m_contactAvgNormal;
        hkVector4f m_M2;

        __forceinline void _resetAvgPoint()
        {
            m_numPoints = 1;
            m_previousImpulses = 0.0f;
            m_contactAvgPosition.setZero();
            m_M2.setZero();
            m_contactAvgNormal.setZero();
        }
    };

    template <int MODE>
    static __forceinline void _buildContactJacobianForSingleManifold(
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

// Four vectors of ones, then four of zeros: from element 4 - n on, vector k is one for the first n contact points and zero after them.
extern const hkVector4f hknpMxContactJacobian_vectorMask[8];
// Element n: component k is 1 for the first n contact points and 0 after them.
// Q14: INFERRED: only the branch for MXLENGTH == 4 below uses this table. That branch never runs in this build, and this use of the table is not read from the game.
extern const hkVector4f hknpMxContactJacobian_filterVirtMassMask[8];
extern const hkVector4f hknpContactJacobianSetupLinearErrorRecoveryVelocity;
extern const hkVector4f hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg;

// src: PC_PDB_2019 0x14191f7e0
static __forceinline void __cdecl hknpCalculateCorrectedDistances(
    const hkVector4f& velocities,
    const hkVector4f& distance,
    hkVector4f& distanceOffset,
    hkVector4f& prevFrameRhs,
    const hknpSolverInfo* solverInfo,
    int addToPrevFrameRhs)
{
    const hkVector4f& zero = hkVector4f::getConstant<HK_QUADREAL_0>();
    hkVector4f maxPen;
    maxPen.setMul(solverInfo->m_unitScale, hknpContactJacobianSetupLinearErrorRecoveryVelocity);
    maxPen.mul(solverInfo->m_deltaTime);
    hkVector4f clamped;
    hkVector4f newRhs;
    if (addToPrevFrameRhs)
    {
        clamped.setMul(distanceOffset, hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg);
        clamped.setMin(clamped, maxPen);
        newRhs.setMul(velocities, solverInfo->m_deltaTime);
        newRhs.add(prevFrameRhs);
    }
    else
    {
        clamped.setMul(distance, hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg);
        clamped.setMin(clamped, maxPen);
        clamped.setMax(zero, clamped);
        newRhs.setZero();
    }
    newRhs.setMin(newRhs, zero);
    hkVector4f diff;
    // Q14: this copy is not needed for the result: distanceOffset still has the same value here and could be used directly.
    const hkVector4f prevOffset = distanceOffset;
    diff.setSub(distance, prevOffset);
    distanceOffset.add(clamped);
    hkVector4f delta;
    delta.setSub(newRhs, diff);
    diff.sub(clamped);
    hkVector4f thresh;
    thresh.setMul(clamped, hkVector4f::getConstant<HK_QUADREAL_2>());
    thresh.add(maxPen);
    hkVector4fComparison cmp = thresh.less(delta);
    hkVector4f sel;
    sel.setSelect(cmp, delta, zero);
    distanceOffset.sub(sel);
    diff.add(sel);
    hkVector4f minOffset;
    minOffset.setSub(distance, clamped);
    distanceOffset.setMax(distanceOffset, minOffset);
    hkVector4f negEps;
    negEps.setNeg<4>(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    distanceOffset.setMin(distanceOffset, negEps);
    prevFrameRhs = diff;
}

// src: PC_PDB_2019 0x14191f8f0
template <int NUM_POINTS, int MODE>
static __forceinline void hknpContactSolverSetup_setRhsSubLastVelocity(
    const hkVector4f& linear0,
    const hkMxVectorf<NUM_POINTS>& angular0,
    const hkMxVectorf<NUM_POINTS>& angular1,
    const hkVector4f& mALastLinearVelocity,
    const hkVector4f& mBLastLinearVelocity,
    const hkVector4f& mALastAngularVelocity,
    const hkVector4f& mBLastAngularVelocity,
    const hkVector4f& rhs,
    hkVector4f& updatedRhs)
{
    hkVector4f c;
    c.setSub(mALastLinearVelocity, mBLastLinearVelocity);
    hkMxSingle<NUM_POINTS> aLast; aLast.setVector(mALastAngularVelocity);
    hkMxSingle<NUM_POINTS> bLast; bLast.setVector(mBLastAngularVelocity);
    hkMxVector<NUM_POINTS> b;
    b.setMul(angular1, bLast);
    hkMxVector<NUM_POINTS> a;
    a.setAddMul(b, angular0, aLast);
    hkMxSingle<NUM_POINTS> sc; sc.setVector(c);
    hkMxSingle<NUM_POINTS> l0; l0.setVector(linear0);
    a.addMul(l0, sc);
    hkVector4f vel;
    a.template horizontalAdd<3>(vel);
    updatedRhs.setAdd(rhs, vel);
}

// src: PC_PDB_2019 0x14191f9e0, 0x141920040, 0x141920850, 0x141920eb0
// Builds the friction part of the Jacobian at the average contact point. mxJacobianOnPpu and indexOfManifoldInJacobian are parameters of the original function; it does not use them.
// Q14: the game also has this function as separate copies (the addresses above); this text does the same operations as the one for mode 1, but a few of them in another order.
template <int MODE>
static __forceinline void hknpContactSolverSetup_buildFrictionJacobian(
    const hknpSolverInfo& solverInfo,
    const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly,
    const hknpManifold* manifold,
    char* manifoldCacheBuffer,
    const hknpMxContactSolverSetup::BuildConfig& buildConfig,
    hknpMxContactJacobian* __restrict mxJacobian,
    hknpMxContactJacobian* mxJacobianOnPpu,
    int indexOfManifoldInJacobian,
    const hknpMotion& motionA,
    const hknpMotion& motionB,
    const hkVector4f& avgPosition,
    const hkVector4f& avgNormalInWorld,
    const hkSimdFloat32& contactRadius,
    const hkSimdFloat32& previousNormalImpulse)
{
    hkVector4f friction0Lin0;
    hkVector4f friction1Lin0;
    hkVector4fUtil::calculatePerpendicularNormalizedVectors<false>(avgNormalInWorld, friction0Lin0, friction1Lin0);
    hknpContactFrictionJacobian* __restrict frictionJac = &mxJacobian->m_friction[0];

    hkVector4f invInertia;
    motionA.getInverseInertiaLocal(invInertia);
    hkVector4f invInertiaB;
    motionB.getInverseInertiaLocal(invInertiaB);

    hknpManifoldCollisionCache* manifoldCache = manifold->m_collisionCache;
    {
        hkSimdFloat32 friction;
        if (manifoldCache)
        {
            if (MODE == 0)
            {
                hkSimdFloat32 frictionRhsMultiplier;
                frictionRhsMultiplier.setFromHalf(manifoldCache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
                friction.load<1>(&manifoldCache->m_friction);
                const hkSimdFloat32 prevImpulsePerStep = hkSimdFloat32::fromFloat(solverInfo.m_invNumSteps) * hkSimdFloat32::fromFloat(solverInfo.m_invNumMicroSteps) * previousNormalImpulse;
                hkSimdFloat32 extraStatic;
                extraStatic.load<1>(&manifoldCache->m_staticFrictionExtra);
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
            hkSimdFloat32 accPerSubStep; accPerSubStep.load<1>(&solverInfo.m_nominalGravityLength);
            accPerSubStep.mul(solverInfo.m_subStepDeltaTime);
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
        friction.store<1>(&frictionJac->m_maxFrictionImpulse);
    }

    const hkSimdFloat32 minDistance = manifold->getMinimumDistance();
    hkVector4f comA;
    comA.setAdd(manifold->m_comAOffset, motionA.m_centerOfMassAndMassFactor);
    hkVector4f massCenterRelative0;
    massCenterRelative0.setSub(avgPosition, comA);
    massCenterRelative0.addMul(minDistance, manifold->m_normal);
    hkVector4f comB;
    comB.setAdd(manifold->m_comBOffset, motionB.m_centerOfMassAndMassFactor);
    hkVector4f massCenterRelative1;
    massCenterRelative1.setSub(avgPosition, comB);
    contactRadius.store<1>(&frictionJac->m_frictionRadius);

    AngFrictionTempStruct frictionTorqueDirections;
    frictionTorqueDirections.m_friction0cross0.setCross(massCenterRelative0, friction0Lin0);
    frictionTorqueDirections.m_friction1cross0.setCross(massCenterRelative0, friction1Lin0);
    frictionTorqueDirections.m_normal0 = avgNormalInWorld;
    frictionTorqueDirections.m_friction0cross1.setCross(friction0Lin0, massCenterRelative1);
    frictionTorqueDirections.m_friction1cross1.setCross(friction1Lin0, massCenterRelative1);
    frictionTorqueDirections.m_normal1.setNeg<4>(avgNormalInWorld);
    hkMxVector<3> dirsA; dirsA.moveLoad(&frictionTorqueDirections.m_friction0cross0);
    hkMxVector<3> dirsB; dirsB.moveLoad(&frictionTorqueDirections.m_friction0cross1);
    hkMxVector<3> angA;
    hkMxVector<3> angB;
    hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionA), dirsA, angA);
    hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionB), dirsB, angB);
    angA.zeroComponent<3>();
    angB.zeroComponent<3>();

    hkMxHalf8<3> frictionAng;
    frictionAng.pack(angA, angB);
    frictionAng.scatter<16>(frictionJac->m_friction0Ang01);

    hknpContactJacobianTypes::HeaderData& manifoldData = mxJacobian->m_manifoldData[0];
    manifoldData.m_enableFriction = 1;

    hkHalf8Util::pack<HK_ROUND_TRUNCATE, HK_IO_SIMD_ALIGNED>(friction0Lin0, friction1Lin0, frictionJac->m_friction01Lin0);
    hkMxVector<3> jac;
    jac.setMul(angA, angA);
    jac.mul(hkMxSinglef<3>(invInertia));
    hkMxVector<3> jacB;
    jacB.setMul(angB, angB);
    jacB.mul(hkMxSinglef<3>(invInertiaB));
    hkVector4f sumInvInertia;
    sumInvInertia.setAdd(invInertia, invInertiaB);
    jac.add(jacB);
    {
        hkVector4f d;
        d.setXYZ_W(jac.getVector<0>(), sumInvInertia); jac.setVector<0>(d);
        d.setXYZ_W(jac.getVector<1>(), sumInvInertia); jac.setVector<1>(d);
        d = jac.getVector<2>(); d.zeroComponent<3>(); d.mul(contactRadius); jac.setVector<2>(d);
    }
    hkVector4f jacDiag;
    jac.horizontalAdd<4>(jacDiag);
    jacDiag.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    hkVector4f frictionEffMass;
    frictionEffMass.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(jacDiag);
    frictionEffMass.mul(solverInfo.m_damping);

    // Q14: declared first and assigned after it; initializing it directly would say the same.
    hkVector4f frictionRhs;
    frictionRhs = manifoldCache->m_integratedFrictionRhs;
    hkSimdFloat32 frictionAngularRhs = frictionRhs.getW();
    hkVector4f diffAngularVelocity;
    hkSimdFloat32 frictionRhsMultiplier;
    if (MODE == 0)
    {
        hkVector4f angVelA; angVelA._setRotatedDir(buildConfig.m_wRmotionA, motionA.m_previousStepAngularVelocity);
        hkVector4f angVelB; angVelB._setRotatedDir(buildConfig.m_wRmotionB, motionB.m_previousStepAngularVelocity);
        hkVector4f deltaRhs; deltaRhs.setSub(motionA.m_previousStepLinearVelocity, motionB.m_previousStepLinearVelocity);
        hkVector4f tmp0; tmp0.setCross(angVelA, massCenterRelative0);
        deltaRhs.add(tmp0);
        hkVector4f tmp1; tmp1.setCross(angVelB, massCenterRelative1);
        deltaRhs.sub(tmp1);
        frictionRhs.addMul(deltaRhs, solverInfo.m_deltaTime);
        frictionRhsMultiplier.setFromHalf(manifoldCache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
        frictionRhs.mul(frictionRhsMultiplier);
        diffAngularVelocity.setSub(angVelA, angVelB);
    }
    frictionRhs.subMul(frictionRhs.dot<3>(avgNormalInWorld), avgNormalInWorld);
    const hkSimdFloat32 frictionRhsForSolver0 = frictionRhs.dot<3>(friction0Lin0) * solverInfo.m_frictionRhsFactor;
    const hkSimdFloat32 frictionRhsForSolver1 = frictionRhs.dot<3>(friction1Lin0) * solverInfo.m_frictionRhsFactor;
    if (MODE == 0)
    {
        frictionAngularRhs.addMul(diffAngularVelocity.dot<3>(avgNormalInWorld), solverInfo.m_deltaTime);
        frictionAngularRhs.mul(frictionRhsMultiplier);
        frictionRhs.setXYZ_W(frictionRhs, frictionAngularRhs);
    }
    frictionAngularRhs.mul(solverInfo.m_frictionRhsFactor);
    frictionEffMass.store<3>(frictionJac->m_frictionEffMass);
    frictionRhsForSolver0.store<1>(&frictionJac->m_frictionRhs[0]);
    // Q14: written as a float; store<1> as for the other two would say the same.
    frictionJac->m_frictionRhs[1] = frictionRhsForSolver1.getReal();
    frictionAngularRhs.store<1>(&frictionJac->m_frictionRhs[2]);
    if (MODE == 0)
    {
        manifoldCache->m_integratedFrictionRhs = frictionRhs;
    }
}

// src: PC_PDB_2019 0x141921510
// Only mode 0 uses the velocities of the last step and writes to the collision cache.
// mxJacobianOnPpu and indexOfManifoldInJacobian are parameters of the original function; it does not use them (one manifold in a Jacobian).
template <int MODE>
__forceinline void hknpMxContactSolverSetup::_buildContactJacobianForSingleManifold(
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
    if (manifold->m_numPoints == 0)
    {
        return;
    }

    hknpContactJacobianTypes::HeaderData* __restrict header = &mxJacobian->m_manifoldData[0];

    hknpManifoldCollisionCache* __restrict manifoldCache = manifold->m_collisionCache;
    hknpManifoldCollisionCache* __restrict manifoldCacheOnPpu = manifold->m_collisionCacheInMainMemory;
    __declspec(align(16)) char manifoldCacheBuffer[192];
    if (manifoldCache)
    {
        if (MODE == 0)
        {
            header->m_collisionCacheInMainMemory = manifoldCacheOnPpu;
            manifoldCache->m_manifoldSolverInfo.m_manifoldIndex = 0;
            hkVector4f averageFactor;
            averageFactor.setSub(manifold->m_invInertiaAndMassFactorA, manifold->m_invInertiaAndMassFactorB);
            hkSimdFloat32 massChangerData = averageFactor.getComponent<3>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            hkSimdFloat32 maxImpulse;
            maxImpulse.setFromHalf(manifoldCache->m_maxImpulse);
            massChangerData.store<1>(&mxJacobian->m_massChangerData[0]);
            maxImpulse.store<1>(&mxJacobian->m_maxImpulsePerStep[0]);
            mxJacobian->m_manifoldData[0].m_fractionOfClippedImpulseToApply = manifoldCache->m_fractionOfClippedImpulseToApply;
        }
        else if (MODE == 1)
        {
            header->m_collisionCacheInMainMemory = 0;
        }
    }
    else
    {
        hkString::memSet16<192>(manifoldCacheBuffer, &hkVector4f::getZero());
        manifoldCache = reinterpret_cast<hknpManifoldCollisionCache*>(manifoldCacheBuffer);
        manifoldCache->promoteTo<hknpManifoldCollisionCache>(sizeof(hknpManifoldCollisionCache));
        if (MODE == 0 || MODE == 1)
        {
            hkSimdFloat32 maxImpulse;
            unsigned char fractionOfClippedImpulseToApply;
            if (cdCacheForFrictionAndRestitutionOnly)
            {
                maxImpulse.setFromHalf(cdCacheForFrictionAndRestitutionOnly->m_maxImpulse);
                fractionOfClippedImpulseToApply = cdCacheForFrictionAndRestitutionOnly->m_fractionOfClippedImpulseToApply;
            }
            else
            {
                maxImpulse = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
                fractionOfClippedImpulseToApply = 0xff;
            }
            hkVector4f averageFactor;
            averageFactor.setSub(manifold->m_invInertiaAndMassFactorA, manifold->m_invInertiaAndMassFactorB);
            hkSimdFloat32 massChangerData = averageFactor.getComponent<3>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            maxImpulse.store<1>(&mxJacobian->m_maxImpulsePerStep[0]);
            mxJacobian->m_manifoldData[0].m_fractionOfClippedImpulseToApply = fractionOfClippedImpulseToApply;
            massChangerData.store<1>(&mxJacobian->m_massChangerData[0]);
            header->m_collisionCacheInMainMemory = 0;
        }
    }

    hkVector4f invInertiaA;
    hkVector4f invInertiaB;
    hkVector4f normalInWorld = manifold->m_normal;
    mxJacobian->m_useIncreasedIterations |= manifold->m_useIncreasedIterations;

    const hknpMotion& motionA = *cdBodyA.m_motion;
    const hknpMotion& motionB = *cdBodyB.m_motion;
    const int numPoints = manifold->m_numPoints;

    motionA.getInverseInertiaLocal(invInertiaA);
    motionB.getInverseInertiaLocal(invInertiaB);

    hkSimdFloat32 contactRadius;
    contactRadius.setZero();	// Q14: this value is never read; it is overwritten below before contactRadius is used.

    invInertiaA.mul(manifold->m_invInertiaAndMassFactorA);
    invInertiaB.mul(manifold->m_invInertiaAndMassFactorB);

    const hkUint8 maxNum = hkMath::max2(mxJacobian->m_maxNumContactPoints, static_cast<hkUint8>(numPoints));
    header->m_numContactPoints = static_cast<hkUint8>(numPoints);
    mxJacobian->m_maxNumContactPoints = maxNum;

    if (MODE == 0 || MODE == 1)
    {
        const hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> solverIdA = motionA.m_solverId;
        const hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> solverIdB = motionB.m_solverId;
        const hknpBodyId bodyIndexA = cdBodyA.m_body ? cdBodyA.m_body->m_id : hknpBodyId(hknpBodyId::InvalidValue);
        const hknpBodyId bodyIndexB = cdBodyB.m_body ? cdBodyB.m_body->m_id : hknpBodyId(hknpBodyId::InvalidValue);
        const unsigned char cellIndexA = motionA.m_cellIndex;
        const unsigned char cellIndexB = motionB.m_cellIndex;
        header->m_solverVelIdA = solverIdA.value();
        header->m_solverVelIdB = solverIdB.value();
        header->m_bodyIdA = bodyIndexA;
        header->m_bodyIdB = bodyIndexB;
        header->m_cellIndexA = cellIndexA;
        header->m_cellIndexB = cellIndexB;
        header->m_shapeKeyA = manifold->m_shapeKeyA;
        header->m_shapeKeyB = manifold->m_shapeKeyB;
        header->m_isLinkFlipped = static_cast<unsigned char>(hknpSpaceSplitter::isLinkFlipped(cellIndexA, cellIndexB));
    }

    {
        hkVector4f comA;
        comA.setAdd(motionA.getCenterOfMassInWorld(), manifold->m_comAOffset);
        hkVector4f pos0minusCom;
        pos0minusCom.setSub(manifold->m_positions[0], comA);
        pos0minusCom.dot<3>(manifold->m_normal).store<1>(&header->m_contactPointMinusComA_DotNormal);
        mxJacobian->m_linear0[0] = normalInWorld;
    }

    hkVector4f jacInvMass;
    hkVector4f deltaRhs;
    deltaRhs.setZero();

    hkVector4f deltaRhsLinOnly;
    if (MODE == 0)
    {
        hkVector4f deltaLin;
        deltaLin.setSub(motionA.m_previousStepLinearVelocity, motionB.m_previousStepLinearVelocity);
        deltaRhsLinOnly.setAll(deltaLin.dot<3>(normalInWorld));
    }

    unsigned int delayFriction = 0;
    if (MODE != 3)
    {
        delayFriction = buildConfig->m_mergeFriction;
    }

    enum { MXLENGTH = 1 };	// contact points handled in one step of the loop
    for (int i = 0; i < numPoints; i += MXLENGTH)
    {
        hkMxSingle<MXLENGTH> nrm;
        nrm.setVector(normalInWorld);
        hkMxVector<MXLENGTH> tmpMul;
        tmpMul.moveLoad(&hknpMxContactJacobian_vectorMask[4 - numPoints + i]);
        hkMxVector<MXLENGTH> normalInWorldMx;
        normalInWorldMx.setMul(tmpMul, nrm);
        {
            hkMxVector<MXLENGTH> position;
            position.moveLoad(&manifold->m_positions[i]);

            if (MXLENGTH == 4)
            {
                // Q14: INFERRED: adds the up to four contact points of the manifold to the average in one step; the other branch adds one point per step.
                // This never runs, because the game only instantiates MXLENGTH = 1; this text is not read from the game.
                // Component k of weights is 1 if the manifold has a point k, else 0.
                const hkVector4f& weights = hknpMxContactJacobian_filterVirtMassMask[numPoints];
                const hkSimdFloat32 weight0 = weights.getComponent<0>();
                const hkSimdFloat32 weight1 = weights.getComponent<1>();
                const hkSimdFloat32 weight2 = weights.getComponent<2>();
                const hkSimdFloat32 weight3 = weights.getComponent<3>();

                if (MODE != 3)
                {
                    const hkSimdFloat32 threshold = -hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>();
                    delayFriction &= (weight0 * manifold->getDistance(0)).isGreater(threshold);
                    delayFriction &= (weight1 * manifold->getDistance(1)).isGreater(threshold);
                    delayFriction &= (weight2 * manifold->getDistance(2)).isGreater(threshold);
                    delayFriction &= (weight3 * manifold->getDistance(3)).isGreater(threshold);
                }

                hkVector4f weighted0;
                weighted0.setMul(weight0, manifold->m_positions[0]);
                hkVector4f weighted1;
                weighted1.setMul(weight1, manifold->m_positions[1]);
                hkVector4f weighted2;
                weighted2.setMul(weight2, manifold->m_positions[2]);
                hkVector4f weighted3;
                weighted3.setMul(weight3, manifold->m_positions[3]);
                hkVector4f sum;
                sum.setAdd(weighted0, weighted1);
                sum.add(weighted2);
                sum.add(weighted3);
                const hkSimdFloat32 numAdded = hkSimdFloat32::fromInt32(numPoints);
                hkSimdFloat32 invNumAdded;
                invNumAdded.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(numAdded);
                hkVector4f mean;
                mean.setMul(sum, invNumAdded);

                hkVector4f offset0;
                offset0.setSub(manifold->m_positions[0], mean);
                hkVector4f offset1;
                offset1.setSub(manifold->m_positions[1], mean);
                hkVector4f offset2;
                offset2.setSub(manifold->m_positions[2], mean);
                hkVector4f offset3;
                offset3.setSub(manifold->m_positions[3], mean);
                const hkSimdFloat32 distanceSqr0 = weight0 * offset0.lengthSquared<3>();
                const hkSimdFloat32 distanceSqr1 = weight1 * offset1.lengthSquared<3>();
                const hkSimdFloat32 distanceSqr2 = weight2 * offset2.lengthSquared<3>();
                const hkSimdFloat32 distanceSqr3 = weight3 * offset3.lengthSquared<3>();
                const hkSimdFloat32 sumSqr = distanceSqr0 + distanceSqr1 + distanceSqr2 + distanceSqr3;

                // merge with the points that are averaged already
                const int num = buildConfig->m_numPoints;
                const hkSimdFloat32 numPrevious = hkSimdFloat32::fromInt32(num - 1);
                hkSimdFloat32 invNum;
                invNum.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(numPrevious + numAdded);
                hkVector4f delta;
                delta.setSub(mean, buildConfig->m_contactAvgPosition);
                hkVector4f mu = buildConfig->m_contactAvgPosition;
                mu.addMul(numAdded * invNum, delta);
                // Component 0 of m_M2 takes the sum of the squares of all three axes, where the other branch keeps one sum per axis; only the total is used.
                const hkSimdFloat32 meanShift = numPrevious * numAdded * invNum * delta.lengthSquared<3>();
                hkVector4f m2 = buildConfig->m_M2;
                m2.setComponent<0>(m2.getComponent<0>() + sumSqr + meanShift);

                hkSimdFloat32 previousImpulses = hkSimdFloat32::fromFloat(buildConfig->m_previousImpulses);
                const float* impulsesApplied = manifoldCache->getImpulsesApplied();
                previousImpulses.add(weight0 * hkSimdFloat32::fromFloat(impulsesApplied[0]));
                previousImpulses.add(weight1 * hkSimdFloat32::fromFloat(impulsesApplied[1]));
                previousImpulses.add(weight2 * hkSimdFloat32::fromFloat(impulsesApplied[2]));
                previousImpulses.add(weight3 * hkSimdFloat32::fromFloat(impulsesApplied[3]));
                hkVector4f previousNormal = buildConfig->m_contactAvgNormal;
                hkVector4f normalSum;
                normalSum.setMul(numAdded, normalInWorld);
                previousNormal.add(normalSum);

                buildConfig->m_numPoints = num + numPoints;
                buildConfig->m_contactAvgPosition = mu;
                buildConfig->m_M2 = m2;
                previousImpulses.store<1>(&buildConfig->m_previousImpulses);
                buildConfig->m_contactAvgNormal = previousNormal;
            }
            else
            {
                if (MODE != 3)
                {
                    delayFriction &= manifold->getDistance(i).isGreater(-hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
                }

                hkVector4f posVec;
                position.getVector<0>(posVec);
                hkVector4f normal;
                normalInWorldMx.getVector<0>(normal);

                if (buildConfig->m_numPoints == 1)
                {
                    hkSimdFloat32 prevImp;
                    prevImp.load<1>(&manifoldCache->getImpulsesApplied()[i]);
                    buildConfig->m_contactAvgPosition = posVec;
                    buildConfig->m_numPoints = 2;
                    prevImp.store<1>(&buildConfig->m_previousImpulses);
                    buildConfig->m_contactAvgNormal = normal;
                }
                else
                {
                    int num = buildConfig->m_numPoints;
                    hkSimdFloat32 previousImpulses;
                    previousImpulses.load<1>(&buildConfig->m_previousImpulses);
                    hkSimdFloat32 previousImpulses2;
                    previousImpulses2.load<1>(&manifoldCache->getImpulsesApplied()[i]);
                    hkVector4f previousNormal = buildConfig->m_contactAvgNormal;
                    const hkVector4f previousPos = buildConfig->m_contactAvgPosition;
                    hkSimdFloat32 numPointsSr;
                    numPointsSr.setFromInt32(num);
                    hkSimdFloat32 invNum;
                    invNum.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(numPointsSr);
                    num++;
                    hkVector4f delta_1;
                    delta_1.setSub(posVec, previousPos);
                    hkVector4f mu;
                    mu.setAddMul(previousPos, delta_1, invNum);
                    hkVector4f delta;
                    delta.setSub(posVec, mu);
                    hkVector4f m2;
                    m2.setAddMul(buildConfig->m_M2, delta_1, delta);
                    previousImpulses.add(previousImpulses2);
                    previousNormal.add(normal);

                    buildConfig->m_numPoints = num;
                    buildConfig->m_contactAvgPosition = mu;
                    buildConfig->m_M2 = m2;
                    previousImpulses.store<1>(&buildConfig->m_previousImpulses);
                    buildConfig->m_contactAvgNormal = previousNormal;
                }
            }

            hkMxVector<MXLENGTH> massCenterRelative0;
            hkMxVector<MXLENGTH> massCenterRelative1;
            {
                hkVector4f comA;
                hkVector4f comB;
                hkMxSingle<MXLENGTH> mxComA;
                hkMxSingle<MXLENGTH> mxComB;
                comA.setAdd(motionA.getCenterOfMassInWorld(), manifold->m_comAOffset);
                comB.setAdd(motionB.getCenterOfMassInWorld(), manifold->m_comBOffset);
                mxComA.setVector(comA);
                mxComB.setVector(comB);
                massCenterRelative0.setSub(position, mxComA);
                massCenterRelative1.setSub(position, mxComB);
            }

            hkMxVector<MXLENGTH> cross0;
            hkMxVector<MXLENGTH> cross1;
            cross0.setCross(massCenterRelative0, normalInWorldMx);
            cross1.setCross(normalInWorldMx, massCenterRelative1);

            hkMxVector<MXLENGTH> angular0;
            hkMxVector<MXLENGTH> angular1;
            hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig->m_wRmotionA), cross0, angular0);
            hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig->m_wRmotionB), cross1, angular1);

            angular0.zeroComponent<3>();
            angular1.zeroComponent<3>();

            if (MODE == 0)
            {
                hkMxSingle<MXLENGTH> lastAng0;
                lastAng0.setVector(motionA.m_previousStepAngularVelocity);
                hkMxSingle<MXLENGTH> lastAng1;
                lastAng1.setVector(motionB.m_previousStepAngularVelocity);
                hkMxVector<MXLENGTH> mulA;
                mulA.setMul(angular0, lastAng0);
                hkMxVector<MXLENGTH> mulB;
                mulB.setMul(angular1, lastAng1);
                mulA.add(mulB);
                hkVector4f drhs;
                mulA.horizontalAdd<3>(drhs);
                drhs.add(deltaRhsLinOnly);
                drhs.store<MXLENGTH>(reinterpret_cast<hkFloat32*>(&deltaRhs) + i);
            }

            mxJacobian->packManifoldAngular(0, i, angular0, angular1);
            hkMxHalf8<MXLENGTH>::reducePrecision(angular0);
            hkMxHalf8<MXLENGTH>::reducePrecision(angular1);

            angular0.mul(angular0);
            angular1.mul(angular1);
            hkMxSingle<MXLENGTH> iia; iia.setVector(invInertiaA);
            hkMxSingle<MXLENGTH> iib; iib.setVector(invInertiaB);
            angular0.mul(iia);
            angular1.mul(iib);
            angular0.add(angular1);
            hkVector4f sumInvInertia;
            hkMxSingle<MXLENGTH> sumi;
            sumInvInertia.setAdd(invInertiaA, invInertiaB);
            sumi.setVector(sumInvInertia);
            angular0.setW(sumi);

            {
                hkVector4f vInvMass;
                angular0.horizontalAdd<4>(vInvMass);
                vInvMass.store<MXLENGTH>(reinterpret_cast<hkFloat32*>(&jacInvMass) + i);
            }
        }
    }

    {
        hkVector4f effMass;
        {
            hkVector4fComparison numPointsFilter;
            numPointsFilter.set(static_cast<hkVector4ComparisonMask::Mask>(0xf >> (4 - numPoints)));
            hkVector4fComparison ignorePoint;
            ignorePoint.setNot(numPointsFilter);
            ignorePoint.setOr(ignorePoint, jacInvMass.equalZero());
            effMass.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(reinterpret_cast<const hkVector4f&>(solverInfo.m_damping), jacInvMass);
            effMass.zeroIfTrue(ignorePoint);
        }
        effMass.getComponent<0>().store<1>(&mxJacobian->m_contactPointData[0].m_effectiveMass[0]);
        effMass.getComponent<1>().store<1>(&mxJacobian->m_contactPointData[1].m_effectiveMass[0]);
        effMass.getComponent<2>().store<1>(&mxJacobian->m_contactPointData[2].m_effectiveMass[0]);
        effMass.getComponent<3>().store<1>(&mxJacobian->m_contactPointData[3].m_effectiveMass[0]);

        hkVector4f distances;
        distances.load<4>(manifold->m_distances);
        float* distanceOffsets = manifoldCache->getDistanceOffsets();
        if (MODE == 2 || MODE == 3)
        {
            hkVector4f distanceOffset;
            distanceOffset.load<4>(distanceOffsets);
            distances.sub(distanceOffset);
        }
        else if (MODE == 0)
        {
            float* __restrict prevFrameRhss = manifoldCache->getPreviousFrameRhs();
            hkVector4f distanceOffset;
            distanceOffset.load<4>(distanceOffsets);
            hkVector4f prevFrameRhs;
            prevFrameRhs.load<4>(prevFrameRhss);
            hknpCalculateCorrectedDistances(deltaRhs, distances, distanceOffset, prevFrameRhs, &solverInfo, 1 - manifold->m_isNewSurface);
            distanceOffset.store<4>(distanceOffsets);
            prevFrameRhs.store<4>(prevFrameRhss);
            distances = prevFrameRhs;
        }

        hkVector4f rhs;
        const hkSimdFloat32 rhsFactor = -solverInfo.m_rhsFactor;
        rhs.setMul(rhsFactor, distances);

        if (MODE == 2 || MODE == 3)
        {
            const hknpSolverSumVelocity* solverSumVelA;
            const hknpSolverSumVelocity* solverSumVelB;
            if (!header->m_isLinkFlipped)
            {
                solverSumVelA = &solverSumVelAStream[motionA.m_solverId.value()];
                solverSumVelB = &solverSumVelBStream[motionB.m_solverId.value()];
            }
            else
            {
                solverSumVelA = &solverSumVelBStream[motionA.m_solverId.value()];
                solverSumVelB = &solverSumVelAStream[motionB.m_solverId.value()];
            }

            hkVector4f solverSumVelALin;
            solverSumVelA->getLinearVelocity(solverSumVelALin);
            hkVector4f solverSumVelBLin;
            solverSumVelB->getLinearVelocity(solverSumVelBLin);
            hkVector4f solverSumVelAAng;
            solverSumVelA->getAngularVelocity(solverSumVelAAng);
            hkVector4f solverSumVelBAng;
            solverSumVelB->getAngularVelocity(solverSumVelBAng);

            hkVector4f updatedRhs;
            hkMxVector<4> angular0Mx;
            hkMxVector<4> angular1Mx;
            mxJacobian->unpackManifoldAngular(0, &angular0Mx, &angular1Mx);

            hknpContactSolverSetup_setRhsSubLastVelocity<4, 1>(
                normalInWorld, angular0Mx, angular1Mx,
                solverSumVelALin, solverSumVelBLin,
                solverSumVelAAng, solverSumVelBAng,
                rhs, updatedRhs);
            rhs = updatedRhs;
        }

        rhs.getComponent<0>().store<1>(&mxJacobian->m_contactPointData[0].m_rhs[0]);
        rhs.getComponent<1>().store<1>(&mxJacobian->m_contactPointData[1].m_rhs[0]);
        rhs.getComponent<2>().store<1>(&mxJacobian->m_contactPointData[2].m_rhs[0]);
        rhs.getComponent<3>().store<1>(&mxJacobian->m_contactPointData[3].m_rhs[0]);
    }

    if (MODE != 3)
    {
        // 0 is hknpManifoldBase::TYPE_NORMAL
        if (manifold->m_manifoldType == 0)
        {
            if (!delayFriction)
            {
                hkVector4f contactAvgPosition = buildConfig->m_contactAvgPosition;
                hkSimdFloat32 previousImpulses;
                if (MODE == 0)
                {
                    previousImpulses.load<1>(&buildConfig->m_previousImpulses);
                }
                else
                {
                    previousImpulses.setZero();
                }
                hkVector4f contactAvgNormal = manifold->m_normal;
                {	// Q14: a block of its own; how the original groups these statements is not known
                    {
                        hkSimdFloat32 numPointsSr;
                        numPointsSr.setFromInt32(buildConfig->m_numPoints);
                        numPointsSr = numPointsSr - hkSimdFloat32::getConstant<HK_QUADREAL_1>();
                        hkSimdFloat32 invNum;
                        invNum.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(numPointsSr);
                        hkVector4f variance;
                        variance.setMul(buildConfig->m_M2, invNum);
                        hkSimdFloat32 contactRadiusSquared = variance.horizontalAdd<3>();
                        contactRadius = contactRadiusSquared.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
                    }
                    hkSimdFloat32 sqrLength = buildConfig->m_contactAvgNormal.lengthSquared<3>();
                    hkVector4fComparison isConflictingNormal = sqrLength.less(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
                    hkVector4f normal;
                    normal.setMul(buildConfig->m_contactAvgNormal, sqrLength.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>());
                    contactAvgNormal.setSelect(isConflictingNormal, contactAvgNormal, normal);
                }

                buildConfig->_resetAvgPoint();

                hknpContactSolverSetup_buildFrictionJacobian<MODE>(
                    solverInfo, cdCacheForFrictionAndRestitutionOnly, manifold, manifoldCacheBuffer,
                    *buildConfig, static_cast<hknpMxContactJacobian*>(mxJacobian), static_cast<hknpMxContactJacobian*>(mxJacobianOnPpu), 0,
                    motionA, motionB, contactAvgPosition, contactAvgNormal, contactRadius, previousImpulses);
            }
        }
        else
        {
            hknpContactJacobianTypes::HeaderData& manifoldData = mxJacobian->m_manifoldData[0];
            manifoldData.m_manifoldType = manifold->m_manifoldType;
            mxJacobian->m_maxImpulsePerStep[0] = 0.0f;
            manifoldData.m_fractionOfClippedImpulseToApply = 0xff;
            mxJacobian->m_executeLastIterationOnly |= 1;
        }
    }

    if (MODE == 0 || MODE == 1)
    {
        const hknpCollisionFlags combinedBodyFlags = tl->m_modifierManager->getCombinedBodyFlagsSafe(cdBodyA, cdBodyB);
        header->m_enabledModifiers = combinedBodyFlags;
        if (manifold->m_collisionCache && tl->m_modifierManager->isFunctionRegistered(hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP, combinedBodyFlags))
        {
            hkMonitorStream& mStream = hkMonitorStream::getInstance();
            if (mStream.memoryAvailable())
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
                h->m_commandAndMonitor = "StFirePostJacSetup";
                h->setTime();
                mStream.setEnd(reinterpret_cast<char*>(h + 1));
            }
            {
                const hknpModifierManager::ModifierEntries& modifiersPerFunction = tl->m_modifierManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
                int uniqueIterator = 0;
                do
                {
                    if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.get() & combinedBodyFlags.get())
                    {
                        hknpModifier* modifier = modifiersPerFunction.m_entries[uniqueIterator].m_modifier;
                        modifier->postContactJacobianSetup(*tl, solverInfo, cdBodyA, cdBodyB, manifoldCache, manifold, reinterpret_cast<hknpContactJacobian*>(mxJacobian), 0);
                    }
                } while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
            }
            if (mStream.memoryAvailable())
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
                h->m_commandAndMonitor = "StBuildJac";
                h->setTime();
                mStream.setEnd(reinterpret_cast<char*>(h + 1));
            }
        }
    }

    if (MODE == 0)
    {
        manifoldCache->m_manifoldSolverInfo.m_frictionRhsMultiplier.setOne();
    }
}

template void hknpMxContactSolverSetup::_buildContactJacobianForSingleManifold<1>(
    const hknpSimulationThreadContext*, const hknpSolverInfo&, const hknpManifoldCollisionCache*, const hknpManifold*,
    BuildConfig* __restrict, const hknpCdBodyBase&, const hknpSolverSumVelocity*, const hknpCdBodyBase&, const hknpSolverSumVelocity*,
    hknpMxContactJacobianBase<1>* __restrict, hknpMxContactJacobianBase<1>* __restrict, int);
}   // namespace ns_hknpMxContactSolverSetup_buildContactJacobianForSingleManifold_1_hknpCdBodyBase
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1419237b0  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolverSetup.inl:430
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpMxContactSolverSetup_buildContactJacobianForSingleManifold_3_hknpCdBodyBase {
// src: PC_PDB_2019 0x1419237b0 (hknpMxContactSolverSetup::_buildContactJacobianForSingleManifold<3>)
// src: based on the sibling 0x1419262a0 project checkpoint. The inner routine takes hknpCdBodyBase references.
// src: kit header hknpSolverInfo.h (includes hkPlanarPrelude.h); Havok 2014.1.0 SDK (hkMonitorStream.h, hkMonitorStream.inl)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_MASKTOCMP_F
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpMxContactSolverSetup
#endif

extern const hkFloat32 hknpMxContactJacobian_vectorMask[];

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK hkMonitorStream.h, hkMonitorStream.inl
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        __forceinline void setTime()
        {
            hkUint64 ticks = __rdtsc();
            m_time0 = static_cast<hkUint32>(ticks);
        }
    };

    __forceinline static hkMonitorStream& getInstance()
    {
        return *hkMonitorStream__m_instance.getData();
    }

    __forceinline hkBool memoryAvailable() const
    {
        return m_end.val() < m_capacityMinus16.val();
    }

    __forceinline char* getEnd() const { return m_end.val(); }
    __forceinline void setEnd(char* p) { m_end = p; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

namespace hkBlockStreamBase { struct Block; }
struct hknpMotionIdBaseDiscriminant {};
struct hknpMotionPropertiesIdBaseDiscriminant {};
struct hknpMaterialIdBaseDiscriminant {};
struct hknpSolverIdDiscriminant {};

class hknpShape;
class hknpModifierManager;


struct hknpMotionId : public hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>
{
    __forceinline hknpMotionId() {}
    explicit __forceinline hknpMotionId(int value) : hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>(value) {}
};

struct hknpMotionPropertiesId : public hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>
{
    __forceinline hknpMotionPropertiesId() {}
    explicit __forceinline hknpMotionPropertiesId(int value) : hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>(value) {}
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    __forceinline hknpMaterialId() {}
    explicit __forceinline hknpMaterialId(int value) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(value) {}
};


namespace hkcdGsk
{
    struct Cache
    {
        unsigned char m_vertexIds[4];
        unsigned char m_dimAb;
    };
}




struct hknpManifoldCollisionCache;

struct hknpGskCollisionCache : public hknpCollisionCache
{
    hkcdGsk::Cache m_gskCache;
    unsigned char m_propertyKeysUsed;
    hknpMaterialId m_shapeBmaterialId;
    unsigned int m_propertyOffsets;
    hkPackedUnitVector8 m_separatingNormal;

    __forceinline hknpManifoldCollisionCache* promoteTo(int maxNumPoints);
};

struct hknpManifoldSolverInfo
{
    enum FlagsEnum {};
    hkHalf m_frictionRhsMultiplier;
    unsigned char m_manifoldIndex;
    hkFlags<hknpManifoldSolverInfo::FlagsEnum, unsigned char> m_flags;
};

struct hknpContactPointSolverProperties
{
    float m_impulsesAppliedBuffer[4];
    float m_distanceOffset[4];
    float m_prevFrameRhs[4];

    static __forceinline int getSizeOfBuffer(int numPoints)
    {
        return ((numPoints + 3) & ~3) * static_cast<int>(sizeof(float));
    }

    __forceinline float* getImpulsesApplied()
    {
        return m_impulsesAppliedBuffer;
    }

    __forceinline float* getDistanceOffsets(int numPoints)
    {
        return hkAddByteOffset(m_impulsesAppliedBuffer, getSizeOfBuffer(numPoints));
    }

    __forceinline float* getPrevFrameRhss(int numPoints)
    {
        return hkAddByteOffset(m_impulsesAppliedBuffer, getSizeOfBuffer(numPoints) * 2);
    }
};

struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
    hknpManifoldSolverInfo m_manifoldSolverInfo;
    hknpCollisionFlags m_collisionFlags;
    hkBlockStreamBase::Block* m_contactJacobianBlock;
    unsigned short m_contactJacobianOffset;
    hkHalf m_friction;
    hkHalf m_staticFrictionExtra;
    hkHalf m_restitution;
    hkHalf m_maxImpulse;
    unsigned char m_fractionOfClippedImpulseToApply;
    unsigned char m_numContactPoints;
    __declspec(align(4)) unsigned char m_scratch2[4];
    hkVector4f m_integratedFrictionRhs;

    __forceinline int getPropertiesBufferOffset() const
    {
        return m_scratch[1] << 4;
    }

    __forceinline int getPropertyOffset(unsigned char key) const
    {
        int index = (m_propertyOffsets >> (key * 4)) & 0xf;
        return index * 4;
    }

    __forceinline int getModifierPropertiesSize() const
    {
        int isFull = m_propertyKeysUsed & 1;
        int sizeIfNotFull = (getPropertyOffset(0) + 15) & ~15;
        return isFull * 64 + (1 - isFull) * sizeIfNotFull;
    }

    __forceinline hknpContactPointSolverProperties* getSolverProperties() const
    {
        return hkAddByteOffset(
            reinterpret_cast<hknpContactPointSolverProperties*>(const_cast<hknpManifoldCollisionCache*>(this)),
            getPropertiesBufferOffset() + getModifierPropertiesSize());
    }

    __forceinline float* getImpulsesApplied() const
    {
        return getSolverProperties()->getImpulsesApplied();
    }

    __forceinline float* getDistanceOffsets() const
    {
        return getSolverProperties()->getDistanceOffsets(m_numContactPoints);
    }

    __forceinline float* getPrevFrameRhss() const
    {
        return getSolverProperties()->getPrevFrameRhss(m_numContactPoints);
    }
};

__forceinline hknpManifoldCollisionCache* hknpGskCollisionCache::promoteTo(int maxNumPoints)
{
    (void)maxNumPoints;
    hknpManifoldCollisionCache* cache = static_cast<hknpManifoldCollisionCache*>(this);
    m_sizeDiv16 = sizeof(hknpManifoldCollisionCache) / 16;
    hkString::memClear16(reinterpret_cast<char*>(this) + sizeof(hknpGskCollisionCache), 7);
    cache->m_fractionOfClippedImpulseToApply = 0xff;
    m_scratch[1] = sizeof(hknpManifoldCollisionCache) / 16;
    m_propertyOffsets = 0xaaa00;
    cache->m_maxImpulse.setMax();
    return cache;
}

class hknpMaterial
{
public:
    const char* m_name;
    unsigned int m_isExclusive;
    hknpCollisionFlags m_flags;
    unsigned char pad_0010[0x40];
};


struct hkcdManifold4
{
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];

    __forceinline hkSimdFloat32 getDistance(int i) const
    {
        hkSimdFloat32 r;
        r.load<1>(&m_distances[i]);
        return r;
    }

    __forceinline hkSimdFloat32 getMinimumDistance() const
    {
        return hkSimdFloat32::fromFloat(m_minimumDistance);
    }
};

struct hknpManifoldBase : public hkcdManifold4
{
    enum ManifoldType {};
};

template <int P>
struct hknpPaddedManifold : public hknpManifoldBase
{
    hkVector4f m_gskPosition;
    hkEnum<hknpManifoldBase::ManifoldType, unsigned char> m_manifoldType;
    unsigned char m_useIncreasedIterations;
    unsigned char m_isNewSurface;
    unsigned char m_isNewManifold;
    int m_numVerticesOfQuad;
    const hknpMaterial* m_materialB;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    hknpManifoldCollisionCache* m_collisionCache;
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset;
    hkVector4f m_comBOffset;
    hkVector4f m_invInertiaAndMassFactorA;
    hkVector4f m_invInertiaAndMassFactorB;
};

struct hknpManifold : public hknpPaddedManifold<0> {};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> m_solverId;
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

    __forceinline const hkVector4f& getCenterOfMassInWorld() const { return m_centerOfMassAndMassFactor; }
    __forceinline void getInverseInertiaLocal(hkVector4f& out) const
    {
        out.load<4>(m_inverseInertia);
    }
};

struct hknpCdBodyBase
{
    const hknpBody* m_body;
    const hknpBodyQuality* m_quality;
    const hknpMotion* m_motion;
    const hknpShape* m_rootShape;
    const hknpMaterial* m_material;
    unsigned int m_shapeKey;
};


class __declspec(align(16)) hknpSolverSumVelocity
{
public:
    float m_linearVelocity[3];
    float m_angularVelocity[3];
    hknpMotionId m_originalMotionId;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_angularSpeedLimit;

    __forceinline const hkVector4f* linearVelocity() const
    {
        return reinterpret_cast<const hkVector4f*>(m_linearVelocity);
    }
    __forceinline void getLinearVelocity(hkVector4f& out) const
    {
        out = *reinterpret_cast<const hkVector4f*>(m_linearVelocity);
    }
    __forceinline void getAngularVelocity(hkVector4f& out) const
    {
        out.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
        out.zeroComponent<3>();
    }
};

struct hknpContactFrictionJacobian
{
    float m_frictionEffMass[3];
    float m_frictionRadius[1];
    float m_frictionRhs[3];
    float m_maxFrictionImpulse[1];
    hkHalf m_deltaFictionRhs[3];
    hkHalf m_padding;
    unsigned char pad_0028[8];
    hkHalf m_friction01Lin0[8];
    hkHalf m_friction0Ang01[8];
    hkHalf m_friction1Ang01[8];
    hkHalf m_frictionAngularAng01[8];
};

struct hknpContactJacobianTypes
{
    struct HeaderData
    {
        unsigned int m_solverVelIdA;
        unsigned int m_solverVelIdB;
        hknpBodyId m_bodyIdA;
        hknpBodyId m_bodyIdB;
        unsigned int m_shapeKeyA;
        unsigned int m_shapeKeyB;
        unsigned char m_cellIndexA;
        unsigned char m_cellIndexB;
        unsigned char m_manifoldType;
        unsigned char m_isLinkFlipped;
        unsigned char m_numContactPoints;
        unsigned char m_frictionEnabled;
        unsigned char m_fractionOfClippedImpulseToApply;
        unsigned char m_padding[1];
        hknpCollisionFlags m_enabledModifiers;
        float m_contactPointMinusComA_DotNormal;
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
    };

    template <int N>
    struct ContactPointData
    {
        hkHalf m_angular[N][8];
        float m_effectiveMass[N];
        float m_rhs[N];
        unsigned char pad_0018[8];
    };
};

template <int N>
struct hknpMxContactJacobianBase
{
    hknpContactJacobianTypes::HeaderData m_manifoldData[N];
    unsigned char m_disableNegImpulseClip;
    unsigned char m_useIncreasedIterations;
    unsigned char m_maxNumContactPoints;
    unsigned char m_executeLastIterationOnly;
    float m_maxImpulsePerStep[N];
    unsigned char pad_0038[8];
    float m_massChangerData[N];
    hkVector4f m_linear0[N];
    hknpContactJacobianTypes::ContactPointData<N> m_contactPointData[4];
    hknpContactFrictionJacobian m_friction[N];

    template <int M>
    __forceinline void packManifoldAngular(int manifoldIdx, int contactIdx, const hkMxVector<M>& angular0, const hkMxVector<M>& angular1)
    {
        hkMxHalf8<M> packedAngularJac;
        packedAngularJac.pack(angular0, angular1);
        packedAngularJac.template scatter<sizeof(hknpContactJacobianTypes::ContactPointData<N>)>(m_contactPointData[contactIdx].m_angular[manifoldIdx]);
    }

    __forceinline void unpackManifoldAngular(int manifoldIdx, hkMxVector<4>* angular0, hkMxVector<4>* angular1) const
    {
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(m_contactPointData[0].m_angular[manifoldIdx], &angular0->m_vec.v[0], &angular1->m_vec.v[0]);
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(m_contactPointData[1].m_angular[manifoldIdx], &angular0->m_vec.v[1], &angular1->m_vec.v[1]);
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(m_contactPointData[2].m_angular[manifoldIdx], &angular0->m_vec.v[2], &angular1->m_vec.v[2]);
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(m_contactPointData[3].m_angular[manifoldIdx], &angular0->m_vec.v[3], &angular1->m_vec.v[3]);
    }
};

typedef hknpMxContactJacobianBase<1> hknpContactJacobian;

class hknpSimulationThreadContext
{
public:
    unsigned char pad_0000[0x30];
    hkPadSpu<hknpModifierManager*> m_modifierManager;
};

class hknpModifier
{
public:
    enum FunctionType
    {
        FUNCTION_MANIFOLD_CREATED_OR_DESTROYED = 0,
        FUNCTION_MANIFOLD_PROCESS = 1,
        FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 2,
        FUNCTION_MAX = 10
    };

    virtual ~hknpModifier();
    virtual void vfn_08();
    virtual void vfn_10();
    virtual void vfn_18();
    virtual void vfn_20();
    virtual void postContactJacobianSetup(
        const hknpSimulationThreadContext&,
        const hknpSolverInfo&,
        const hknpCdBodyBase&,
        const hknpCdBodyBase&,
        const hknpManifoldCollisionCache*,
        const hknpManifold*,
        hknpContactJacobian*,
        int);
};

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
        int m_allEnablingFlags;
        int m_numModifiers;
        ModifierEntry m_entries[8];
    };

    ModifierEntries m_modifiersPerFunction[10];
    unsigned char pad_0550[0xa0];
    hknpCollisionFlags m_globalBodyFlags;
    unsigned char m_globalBodyFlagCounts[32];

    __forceinline unsigned int isFunctionRegistered(hknpModifier::FunctionType fn, hknpCollisionFlags flags) const
    {
        return static_cast<unsigned int>(m_modifiersPerFunction[fn].m_allEnablingFlags & flags.get());
    }

    __forceinline hknpCollisionFlags getCombinedBodyFlagsSafe(const hknpCdBodyBase& a, const hknpCdBodyBase& b) const
    {
        const int fA = a.m_body ? a.m_body->m_flags.get() : 0;
        const int fB = b.m_body ? b.m_body->m_flags.get() : 0;
        const int mA = a.m_material ? a.m_material->m_flags.get() : 0;
        const int mB = b.m_material ? b.m_material->m_flags.get() : 0;
        hknpCollisionFlags out;
        out.setAll(m_globalBodyFlags.get() | fA | fB | mA | mB);
        return out;
    }
};

struct hknpSpaceSplitter
{
    static __forceinline unsigned char isLinkFlipped(unsigned char cellIndexA, unsigned char cellIndexB)
    {
        return static_cast<unsigned char>(static_cast<unsigned int>(static_cast<int>(cellIndexB) - static_cast<int>(cellIndexA)) >> 31);
    }
};

namespace
{
    struct AngFrictionTempStruct
    {
        hkVector4f m_friction0cross0;
        hkVector4f m_friction1cross0;
        hkVector4f m_normal0;
        hkVector4f m_friction0cross1;
        hkVector4f m_friction1cross1;
        hkVector4f m_normal1;
    };
}

class hknpMxContactSolverSetup
{
public:
    struct BuildConfig
    {
        hkRotationf m_wRmotionA;
        hkRotationf m_wRmotionB;
        unsigned int m_mergeFriction;
        int m_numPoints;
        float m_previousImpulses;
        hkVector4f m_contactAvgPosition;
        hkVector4f m_contactAvgNormal;
        hkVector4f m_M2;

        __forceinline void _resetAvgPoint()
        {
            m_numPoints = 1;
            m_previousImpulses = 0.0f;
            m_contactAvgPosition.setZero();
            m_M2.setZero();
            m_contactAvgNormal.setZero();
        }
    };

    template <int MODE>
    static void _buildContactJacobianForSingleManifold(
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

    template <int MODE>
    static void buildContactJacobianForSingleManifold(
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
};

// src: PC_PDB_2019 0x14191f7e0 (hknpMxContactSolverSetup.inl)
extern void hknpCalculateCorrectedDistances(
    const hkVector4f& velocities,
    const hkVector4f& distance,
    hkVector4f& distanceOffset,
    hkVector4f& prevFrameRhs,
    const hknpSolverInfo* solverInfo,
    int addToPrevFrameRhs);

// src: PC_PDB_2019 0x14191f8f0 (hknpMxContactSolverSetup.inl)
template <int NUM_POINTS, int MODE>
static __forceinline void hknpContactSolverSetup_setRhsSubLastVelocity(
    const hkVector4f& linear0,
    const hkMxVectorf<NUM_POINTS>& angular0,
    const hkMxVectorf<NUM_POINTS>& angular1,
    const hkVector4f& mALastLinearVelocity,
    const hkVector4f& mBLastLinearVelocity,
    const hkVector4f& mALastAngularVelocity,
    const hkVector4f& mBLastAngularVelocity,
    const hkVector4f& rhs,
    hkVector4f& updatedRhs)
{
    hkVector4f c;
    c.setSub(mALastLinearVelocity, mBLastLinearVelocity);
    hkMxSingle<NUM_POINTS> aLast; aLast.setVector(mALastAngularVelocity);
    hkMxSingle<NUM_POINTS> bLast; bLast.setVector(mBLastAngularVelocity);
    hkMxVector<NUM_POINTS> b;
    b.setMul(angular1, bLast);
    hkMxVector<NUM_POINTS> a;
    a.setAddMul(b, angular0, aLast);
    hkMxSingle<NUM_POINTS> sc; sc.setVector(c);
    hkMxSingle<NUM_POINTS> l0; l0.setVector(linear0);
    a.addMul(l0, sc);
    hkVector4f vel;
    a.template horizontalAdd<3>(vel);
    updatedRhs.setAdd(rhs, vel);
}

// src: PC_PDB_2019 0x14191f9e0, 0x141920040, 0x141920850, 0x141920eb0 (hknpMxContactSolverSetup.inl)
template <int MODE>
static __forceinline void hknpContactSolverSetup_buildFrictionJacobian(
    const hknpSolverInfo& solverInfo,
    const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly,
    const hknpManifold* manifold,
    char* manifoldCacheBuffer,
    const hknpMxContactSolverSetup::BuildConfig& buildConfig,
    hknpMxContactJacobianBase<1>* __restrict mxJacobian,
    hknpMxContactJacobianBase<1>* mxJacobianOnPpu,
    int indexOfManifoldInJacobian,
    const hknpMotion& motionA,
    const hknpMotion& motionB,
    const hkVector4f& avgPosition,
    const hkVector4f& avgNormalInWorld,
    const hkSimdFloat32& contactRadius,
    const hkSimdFloat32& previousNormalImpulse)
{
    (void)mxJacobianOnPpu;
    (void)indexOfManifoldInJacobian;
    (void)previousNormalImpulse;

    hkVector4f friction0Lin0;
    hkVector4f friction1Lin0;
    hkVector4UtilImpl<hkFloat32>::calculatePerpendicularNormalizedVectors<false>(avgNormalInWorld, friction0Lin0, friction1Lin0);

    hknpContactFrictionJacobian* fj = &mxJacobian->m_friction[0];
    hknpManifoldCollisionCache* manifoldCache = manifold->m_collisionCache;

    hkVector4f sumInvInertia;
    hkVector4f invInertiaB;
    motionA.getInverseInertiaLocal(sumInvInertia);
    motionB.getInverseInertiaLocal(invInertiaB);

    hkSimdFloat32 maxFrictionImpulse;
    if (manifoldCache)
    {
        if (MODE == 0)
        {
            hkSimdFloat32 frictionRhsMultiplier;
            frictionRhsMultiplier.setFromHalf(manifoldCache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
            hkSimdFloat32 friction;
            friction.load<1>(&manifoldCache->m_friction);
            hkSimdFloat32 extraStatic;
            extraStatic.load<1>(&manifoldCache->m_staticFrictionExtra);
            friction.addMul(extraStatic, frictionRhsMultiplier);
            hkSimdFloat32 prevImpulsePerStep = hkSimdFloat32::fromFloat(solverInfo.m_invNumSteps) * hkSimdFloat32::fromFloat(solverInfo.m_invNumMicroSteps) * previousNormalImpulse;
            friction.mul(prevImpulsePerStep);
            maxFrictionImpulse = friction;
        }
        else
        {
            maxFrictionImpulse.setZero();
        }
    }
    else
    {
        hkVector4f invInertia;
        invInertia.setAdd(sumInvInertia, invInertiaB);
        hkSimdFloat32 effMass;
        effMass.setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(invInertia.getW());
        hkSimdFloat32 accPerSubStep;
        accPerSubStep.load<1>(&solverInfo.m_nominalGravityLength);
        accPerSubStep = accPerSubStep * solverInfo.m_subStepDeltaTime;
        hkSimdFloat32 friction;
        if (cdCacheForFrictionAndRestitutionOnly)
        {
            friction.load<1>(&cdCacheForFrictionAndRestitutionOnly->m_friction);
        }
        else
        {
            friction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
        }
        maxFrictionImpulse = friction * (accPerSubStep * effMass);
        manifoldCache = reinterpret_cast<hknpManifoldCollisionCache*>(manifoldCacheBuffer);
    }

    maxFrictionImpulse.store<1>(&fj->m_maxFrictionImpulse[0]);

    const hkSimdFloat32 minDistance = manifold->getMinimumDistance();
    hkVector4f comA;
    hkVector4f comB;
    comA.setAdd(motionA.getCenterOfMassInWorld(), manifold->m_comAOffset);
    comB.setAdd(motionB.getCenterOfMassInWorld(), manifold->m_comBOffset);
    hkVector4f massCenterRelative0;
    massCenterRelative0.setSub(avgPosition, comA);
    massCenterRelative0.addMul(manifold->m_normal, minDistance);
    hkVector4f massCenterRelative1;
    massCenterRelative1.setSub(avgPosition, comB);

    contactRadius.store<1>(&fj->m_frictionRadius[0]);

    AngFrictionTempStruct frictionTorqueDirections;
    frictionTorqueDirections.m_friction0cross0.setCross(massCenterRelative0, friction0Lin0);
    frictionTorqueDirections.m_friction1cross0.setCross(massCenterRelative0, friction1Lin0);
    frictionTorqueDirections.m_normal0 = avgNormalInWorld;
    frictionTorqueDirections.m_friction0cross1.setCross(friction0Lin0, massCenterRelative1);
    frictionTorqueDirections.m_friction1cross1.setCross(friction1Lin0, massCenterRelative1);
    frictionTorqueDirections.m_normal1.setNeg<4>(avgNormalInWorld);

    hkMxVector<3> frictionTorqueDirsA;
    hkMxVector<3> frictionTorqueDirsB;
    frictionTorqueDirsA.moveLoad(&frictionTorqueDirections.m_friction0cross0);
    frictionTorqueDirsB.moveLoad(&frictionTorqueDirections.m_friction0cross1);
    hkMxVector<3> angA;
    hkMxVector<3> angB;
    hkMxVectorUtil::rotateInverseDirection(
        reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionA),
        frictionTorqueDirsA,
        angA);
    hkMxVectorUtil::rotateInverseDirection(
        reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionB),
        frictionTorqueDirsB,
        angB);

    angA.zeroComponent<3>();
    angB.zeroComponent<3>();

    hkMxHalf8<3> frictionAng;
    frictionAng.pack(angA, angB);
    frictionAng.scatter<16>(fj->m_friction0Ang01);

    mxJacobian->m_manifoldData[0].m_frictionEnabled = 1;
    hkHalf8Util::pack<HK_ROUND_TRUNCATE, HK_IO_SIMD_ALIGNED>(friction0Lin0, friction1Lin0, fj->m_friction01Lin0);

    hkMxVector<3> frictionAngA;
    hkMxVector<3> frictionAngB;
    frictionAngA.setMul(angA, angA);
    frictionAngB.setMul(angB, angB);
    hkMxSingle<3> iia; iia.setVector(sumInvInertia);
    hkMxSingle<3> iib; iib.setVector(invInertiaB);
    frictionAngA.mul(iia);
    frictionAngB.mul(iib);
    frictionAngA.add(frictionAngB);

    sumInvInertia.setAdd(sumInvInertia, invInertiaB);
    hkVector4f t;
    frictionAngA.getVector<0>(t); t.setW(sumInvInertia); frictionAngA.setVector<0>(t);
    frictionAngA.getVector<1>(t); t.setW(sumInvInertia); frictionAngA.setVector<1>(t);
    frictionAngA.getVector<2>(t); t.zeroComponent<3>(); t.mul(contactRadius); frictionAngA.setVector<2>(t);

    hkVector4f jacDiag;
    frictionAngA.horizontalAdd<4>(jacDiag);
    jacDiag.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());

    hkVector4f frictionEffMass;
    frictionEffMass.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(reinterpret_cast<const hkVector4f&>(solverInfo.m_damping), jacDiag);

    hkVector4f frictionRhs = manifoldCache->m_integratedFrictionRhs;
    hkSimdFloat32 frictionAngularRhs = frictionRhs.getComponent<3>();

    hkVector4f prevStepAngularVelocityInWorldA;
    hkVector4f prevStepAngularVelocityInWorldB;
    hkSimdFloat32 frictionRhsMultiplier;
    if (MODE == 0)
    {
        prevStepAngularVelocityInWorldA._setRotatedDir(buildConfig.m_wRmotionA, motionA.m_previousStepAngularVelocity);
        prevStepAngularVelocityInWorldB._setRotatedDir(buildConfig.m_wRmotionB, motionB.m_previousStepAngularVelocity);
        hkVector4f deltaRhs;
        deltaRhs.setSub(motionA.m_previousStepLinearVelocity, motionB.m_previousStepLinearVelocity);
        hkVector4f deltaRhsA;
        deltaRhsA.setCross(prevStepAngularVelocityInWorldA, massCenterRelative0);
        hkVector4f deltaRhsB;
        deltaRhsB.setCross(prevStepAngularVelocityInWorldB, massCenterRelative1);
        deltaRhs.add(deltaRhsA);
        deltaRhs.sub(deltaRhsB);
        frictionRhs.addMul(deltaRhs, solverInfo.m_deltaTime);
        frictionRhsMultiplier.setFromHalf(manifoldCache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
        frictionRhs.mul(frictionRhsMultiplier);
    }

    frictionRhs.subMul(avgNormalInWorld, frictionRhs.dot<3>(avgNormalInWorld));
    const hkSimdFloat32 frictionRhsForSolver0 = frictionRhs.dot<3>(friction0Lin0) * solverInfo.m_frictionRhsFactor;
    const hkSimdFloat32 frictionRhsForSolver1 = frictionRhs.dot<3>(friction1Lin0) * solverInfo.m_frictionRhsFactor;

    if (MODE == 0)
    {
        hkVector4f diffAngularVelocity;
        diffAngularVelocity.setSub(prevStepAngularVelocityInWorldA, prevStepAngularVelocityInWorldB);
        frictionAngularRhs = frictionAngularRhs + diffAngularVelocity.dot<3>(avgNormalInWorld) * solverInfo.m_deltaTime;
        frictionAngularRhs.mul(frictionRhsMultiplier);
        frictionRhs.setXYZ_W(frictionRhs, frictionAngularRhs);
    }
    const hkSimdFloat32 frictionRhsForSolver2 = frictionAngularRhs * solverInfo.m_frictionRhsFactor;

    frictionEffMass.store<3>(fj->m_frictionEffMass);
    frictionRhsForSolver0.store<1>(&fj->m_frictionRhs[0]);
    frictionRhsForSolver1.store<1>(&fj->m_frictionRhs[1]);
    frictionRhsForSolver2.store<1>(&fj->m_frictionRhs[2]);

    if (MODE == 0)
    {
        manifoldCache->m_integratedFrictionRhs = frictionRhs;
    }
}

template <int MODE>
void hknpMxContactSolverSetup::_buildContactJacobianForSingleManifold(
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
    (void)tl;
    (void)cdCacheForFrictionAndRestitutionOnly;
    (void)solverSumVelAStream;
    (void)solverSumVelBStream;
    (void)mxJacobianOnPpu;
    (void)indexOfManifoldInJacobian;

    const int numPoints = manifold->m_numPoints;
    if (numPoints == 0)
    {
        return;
    }

    hknpContactJacobianTypes::HeaderData* __restrict header = &mxJacobian->m_manifoldData[0];

    hknpManifoldCollisionCache* manifoldCache = manifold->m_collisionCache;
    __declspec(align(16)) char manifoldCacheBuffer[192];
    if (manifoldCache)
    {
        if (MODE == 0)
        {
            header->m_collisionCacheInMainMemory = manifold->m_collisionCacheInMainMemory;
            manifoldCache->m_manifoldSolverInfo.m_manifoldIndex = 0;
            hkVector4f averageFactor;
            averageFactor.setSub(manifold->m_invInertiaAndMassFactorA, manifold->m_invInertiaAndMassFactorB);
            hkSimdFloat32 massChangerData = averageFactor.getComponent<3>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            hkSimdFloat32 maxImpulse;
            maxImpulse.setFromHalf(manifoldCache->m_maxImpulse);
            massChangerData.store<1>(&mxJacobian->m_massChangerData[0]);
            maxImpulse.store<1>(&mxJacobian->m_maxImpulsePerStep[0]);
            header->m_fractionOfClippedImpulseToApply = manifoldCache->m_fractionOfClippedImpulseToApply;
        }
        else if (MODE == 1)
        {
            header->m_collisionCacheInMainMemory = 0;
        }
    }
    else
    {
        hkString::memSet16<192>(manifoldCacheBuffer, &hkVector4f::getZero());
        manifoldCache = reinterpret_cast<hknpGskCollisionCache*>(manifoldCacheBuffer)->promoteTo(4);
        if (MODE == 0 || MODE == 1)
        {
            hkSimdFloat32 maxImpulse;
            unsigned char fractionOfClippedImpulseToApply;
            if (cdCacheForFrictionAndRestitutionOnly)
            {
                maxImpulse.setFromHalf(cdCacheForFrictionAndRestitutionOnly->m_maxImpulse);
                fractionOfClippedImpulseToApply = cdCacheForFrictionAndRestitutionOnly->m_fractionOfClippedImpulseToApply;
            }
            else
            {
                maxImpulse = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
                fractionOfClippedImpulseToApply = 0xff;
            }
            hkVector4f averageFactor;
            averageFactor.setSub(manifold->m_invInertiaAndMassFactorA, manifold->m_invInertiaAndMassFactorB);
            hkSimdFloat32 massChangerData = averageFactor.getComponent<3>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            maxImpulse.store<1>(&mxJacobian->m_maxImpulsePerStep[0]);
            header->m_fractionOfClippedImpulseToApply = fractionOfClippedImpulseToApply;
            massChangerData.store<1>(&mxJacobian->m_massChangerData[0]);
            header->m_collisionCacheInMainMemory = 0;
        }
    }

    hkVector4f normalInWorld = manifold->m_normal;
    mxJacobian->m_useIncreasedIterations |= manifold->m_useIncreasedIterations;

    const hknpMotion& motionA = *cdBodyA.m_motion;
    const hknpMotion& motionB = *cdBodyB.m_motion;

    hkVector4f invInertiaA;
    hkVector4f invInertiaB;
    motionA.getInverseInertiaLocal(invInertiaA);
    motionB.getInverseInertiaLocal(invInertiaB);
    invInertiaA.mul(manifold->m_invInertiaAndMassFactorA);
    invInertiaB.mul(manifold->m_invInertiaAndMassFactorB);

    const hkUint8 maxNum = hkMath::max2(mxJacobian->m_maxNumContactPoints, static_cast<hkUint8>(numPoints));
    header->m_numContactPoints = static_cast<hkUint8>(numPoints);
    mxJacobian->m_maxNumContactPoints = maxNum;

    if (MODE == 0 || MODE == 1)
    {
        const hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> solverIdA = motionA.m_solverId;
        const hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> solverIdB = motionB.m_solverId;
        const hknpBodyId bodyIndexA = cdBodyA.m_body ? cdBodyA.m_body->m_id : hknpBodyId();
        const unsigned char cellIndexA = motionA.m_cellIndex;
        const unsigned char cellIndexB = motionB.m_cellIndex;
        header->m_solverVelIdA = solverIdA.value();
        header->m_solverVelIdB = solverIdB.value();
        header->m_bodyIdA = bodyIndexA;
        header->m_bodyIdB = cdBodyB.m_body ? cdBodyB.m_body->m_id : hknpBodyId();
        header->m_cellIndexA = cellIndexA;
        header->m_cellIndexB = cellIndexB;
        header->m_shapeKeyA = manifold->m_shapeKeyA;
        header->m_shapeKeyB = manifold->m_shapeKeyB;
        header->m_isLinkFlipped = hknpSpaceSplitter::isLinkFlipped(cellIndexA, cellIndexB);
    }

    {
        hkVector4f comA;
        comA.setAdd(motionA.getCenterOfMassInWorld(), manifold->m_comAOffset);
        hkVector4f pos0minusCom;
        pos0minusCom.setSub(manifold->m_positions[0], comA);
        pos0minusCom.dot<3>(manifold->m_normal).store<1>(&header->m_contactPointMinusComA_DotNormal);
        mxJacobian->m_linear0[0] = normalInWorld;
    }

    hkSimdFloat32 contactRadius;
    if (MODE != 3)
    {
        contactRadius.setZero();
    }

    hkVector4f deltaRhsLinOnly;
    if (MODE == 0)
    {
        hkVector4f deltaLin;
        deltaLin.setSub(motionA.m_previousStepLinearVelocity, motionB.m_previousStepLinearVelocity);
        deltaRhsLinOnly.setAll(deltaLin.dot<3>(normalInWorld));
    }

    unsigned int delayFriction = 0;
    if (MODE != 3)
    {
        delayFriction = buildConfig->m_mergeFriction;
    }

    hkVector4f jacInvMass;
    hkVector4f deltaRhs;
    {
        hkVector4f comA;
        hkVector4f comB;
        hkMxSingle<1> mxComA;
        hkMxSingle<1> mxComB;
        hkVector4f sumInvInertia;
        hkMxSingle<1> sumi;

        for (int i = 0; i < numPoints; ++i)
        {
            hkMxVector<1> tmpMul;
            tmpMul.moveLoad(&reinterpret_cast<const hkVector4f*>(hknpMxContactJacobian_vectorMask)[4 - numPoints + i]);
            hkMxSingle<1> nrm;
            nrm.setVector(normalInWorld);
            hkMxVector<1> normalInWorldMx;
            normalInWorldMx.setMul(tmpMul, nrm);

            hkMxVector<1> position;
            position.moveLoad(&manifold->m_positions[i]);

            if (MODE != 3)
            {
                delayFriction &= manifold->getDistance(i).isGreater(-hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
            }

            hkVector4f posVec;
            position.getVector<0>(posVec);
            hkVector4f normal;
            normalInWorldMx.getVector<0>(normal);

            int num = buildConfig->m_numPoints;
            if (num == 1)
            {
                hkSimdFloat32 prevImp;
                prevImp.load<1>(&manifoldCache->getImpulsesApplied()[i]);
                buildConfig->m_contactAvgPosition = posVec;
                buildConfig->m_numPoints = 2;
                prevImp.store<1>(&buildConfig->m_previousImpulses);
                buildConfig->m_contactAvgNormal = normal;
            }
            else
            {
                hkSimdFloat32 previousImpulses;
                previousImpulses.load<1>(&buildConfig->m_previousImpulses);
                hkSimdFloat32 previousImpulses2;
                previousImpulses2.load<1>(&manifoldCache->getImpulsesApplied()[i]);
                hkVector4f previousNormal = buildConfig->m_contactAvgNormal;
                const hkVector4f previousPos = buildConfig->m_contactAvgPosition;
                hkSimdFloat32 numPointsSr;
                numPointsSr.setFromInt32(num);
                hkSimdFloat32 invNum;
                invNum.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(numPointsSr);
                num++;
                hkVector4f delta_1;
                delta_1.setSub(posVec, previousPos);
                hkVector4f mu;
                mu.setAddMul(previousPos, delta_1, invNum);
                hkVector4f delta;
                delta.setSub(posVec, mu);
                hkVector4f m2;
                m2.setAddMul(buildConfig->m_M2, delta_1, delta);
                previousImpulses.add(previousImpulses2);
                previousNormal.add(normal);

                buildConfig->m_numPoints = num;
                buildConfig->m_contactAvgPosition = mu;
                buildConfig->m_M2 = m2;
                previousImpulses.store<1>(&buildConfig->m_previousImpulses);
                buildConfig->m_contactAvgNormal = previousNormal;
            }

            comA.setAdd(motionA.getCenterOfMassInWorld(), manifold->m_comAOffset);
            comB.setAdd(motionB.getCenterOfMassInWorld(), manifold->m_comBOffset);
            mxComA.setVector(comA);
            mxComB.setVector(comB);

            hkMxVector<1> massCenterRelative0;
            hkMxVector<1> massCenterRelative1;
            massCenterRelative0.setSub(position, mxComA);
            massCenterRelative1.setSub(position, mxComB);

            hkMxVector<1> cross0;
            hkMxVector<1> cross1;
            cross0.setCross(massCenterRelative0, normalInWorldMx);
            cross1.setCross(normalInWorldMx, massCenterRelative1);

            hkMxVector<1> angular0;
            hkMxVector<1> angular1;
            hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig->m_wRmotionA), cross0, angular0);
            hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig->m_wRmotionB), cross1, angular1);

            angular0.zeroComponent<3>();
            angular1.zeroComponent<3>();

            if (MODE == 0)
            {
                hkMxSingle<1> lastAng0;
                lastAng0.setVector(motionA.m_previousStepAngularVelocity);
                hkMxSingle<1> lastAng1;
                lastAng1.setVector(motionB.m_previousStepAngularVelocity);
                hkMxVector<1> mulA;
                mulA.setMul(angular0, lastAng0);
                hkMxVector<1> mulB;
                mulB.setMul(angular1, lastAng1);
                mulA.add(mulB);
                hkVector4f drhs;
                mulA.horizontalAdd<3>(drhs);
                drhs.add(deltaRhsLinOnly);
                drhs.store<1>(reinterpret_cast<hkFloat32*>(&deltaRhs) + i);
            }

            mxJacobian->packManifoldAngular(0, i, angular0, angular1);
            hkMxHalf8<1>::reducePrecision(angular0);
            hkMxHalf8<1>::reducePrecision(angular1);

            angular0.mul(angular0);
            angular1.mul(angular1);
            hkMxSingle<1> iia; iia.setVector(invInertiaA);
            hkMxSingle<1> iib; iib.setVector(invInertiaB);
            angular0.mul(iia);
            angular1.mul(iib);
            angular0.add(angular1);
            sumInvInertia.setAdd(invInertiaA, invInertiaB);
            sumi.setVector(sumInvInertia);
            angular0.setW(sumi);

            hkVector4f vInvMass;
            angular0.horizontalAdd<4>(vInvMass);
            vInvMass.store<1>(reinterpret_cast<hkFloat32*>(&jacInvMass) + i);
        }
    }

    hkVector4fComparison numPointsFilter;
    numPointsFilter.set(static_cast<hkVector4ComparisonMask::Mask>(0xf >> (4 - numPoints)));
    hkVector4fComparison ignorePoint;
    ignorePoint.setNot(numPointsFilter);
    ignorePoint.setOr(ignorePoint, jacInvMass.equalZero());

    hkVector4f effMass;
    effMass.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(reinterpret_cast<const hkVector4f&>(solverInfo.m_damping), jacInvMass);
    effMass.zeroIfTrue(ignorePoint);

    effMass.getComponent<0>().store<1>(&mxJacobian->m_contactPointData[0].m_effectiveMass[0]);
    effMass.getComponent<1>().store<1>(&mxJacobian->m_contactPointData[1].m_effectiveMass[0]);
    effMass.getComponent<2>().store<1>(&mxJacobian->m_contactPointData[2].m_effectiveMass[0]);
    effMass.getComponent<3>().store<1>(&mxJacobian->m_contactPointData[3].m_effectiveMass[0]);

    hkVector4f distances;
    distances.load<4>(manifold->m_distances);
    if (MODE == 2 || MODE == 3)
    {
        float* distanceOffsets = manifoldCache->getDistanceOffsets();
        hkVector4f distanceOffset;
        distanceOffset.load<4>(distanceOffsets);
        distances.sub(distanceOffset);
    }
    else if (MODE == 0)
    {
        float* distanceOffsets = manifoldCache->getDistanceOffsets();
        float* prevFrameRhss = manifoldCache->getPrevFrameRhss();
        hkVector4f distanceOffset;
        distanceOffset.load<4>(distanceOffsets);
        hkVector4f prevFrameRhs;
        prevFrameRhs.load<4>(prevFrameRhss);
        const hkVector4f distIn = distances;
        hknpCalculateCorrectedDistances(deltaRhs, distIn, distanceOffset, prevFrameRhs, &solverInfo, manifold->m_isNewSurface != 1);
        distanceOffset.store<4>(distanceOffsets);
        prevFrameRhs.store<4>(prevFrameRhss);
        distances = prevFrameRhs;
    }

    hkVector4f rhs;
    rhs.setMul(-solverInfo.m_rhsFactor, distances);

    if (MODE == 2 || MODE == 3)
    {
        const hknpSolverSumVelocity* solverSumVelA;
        const hknpSolverSumVelocity* solverSumVelB;
        if (!header->m_isLinkFlipped)
        {
            solverSumVelA = &solverSumVelAStream[motionA.m_solverId.value()];
            solverSumVelB = &solverSumVelBStream[motionB.m_solverId.value()];
        }
        else
        {
            solverSumVelA = &solverSumVelBStream[motionA.m_solverId.value()];
            solverSumVelB = &solverSumVelAStream[motionB.m_solverId.value()];
        }

        hkVector4f solverSumVelALin;
        solverSumVelA->getLinearVelocity(solverSumVelALin);
        hkVector4f solverSumVelAAng;
        solverSumVelA->getAngularVelocity(solverSumVelAAng);
        hkVector4f solverSumVelBAng;
        solverSumVelB->getAngularVelocity(solverSumVelBAng);

        hkMxVector<4> angular0Mx;
        hkMxVector<4> angular1Mx;
        mxJacobian->unpackManifoldAngular(0, &angular0Mx, &angular1Mx);

        hknpContactSolverSetup_setRhsSubLastVelocity<4, 1>(
            normalInWorld, angular0Mx, angular1Mx,
            solverSumVelALin, *solverSumVelB->linearVelocity(),
            solverSumVelAAng, solverSumVelBAng,
            rhs, rhs);
    }

    rhs.getComponent<0>().store<1>(&mxJacobian->m_contactPointData[0].m_rhs[0]);
    rhs.getComponent<1>().store<1>(&mxJacobian->m_contactPointData[1].m_rhs[0]);
    rhs.getComponent<2>().store<1>(&mxJacobian->m_contactPointData[2].m_rhs[0]);
    rhs.getComponent<3>().store<1>(&mxJacobian->m_contactPointData[3].m_rhs[0]);

    if (MODE != 3)
    {
        if (manifold->m_manifoldType == 0)
        {
            if (!delayFriction)
            {
                hkVector4f contactAvgPosition = buildConfig->m_contactAvgPosition;
                hkVector4f normal = manifold->m_normal;
                hkSimdFloat32 numPointsSr;
                numPointsSr.setFromInt32(buildConfig->m_numPoints);
                numPointsSr = numPointsSr - hkSimdFloat32::getConstant<HK_QUADREAL_1>();
                hkSimdFloat32 invNum;
                invNum.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(numPointsSr);
                hkVector4f variance;
                variance.setMul(buildConfig->m_M2, invNum);
                hkSimdFloat32 contactRadiusSquared = variance.horizontalAdd<3>();
                contactRadius = contactRadiusSquared.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

                hkSimdFloat32 previousNormalImpulse;
                if (MODE == 0)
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
                    solverInfo, cdCacheForFrictionAndRestitutionOnly, manifold, manifoldCacheBuffer,
                    *buildConfig, mxJacobian, mxJacobianOnPpu, 0,
                    motionA, motionB, contactAvgPosition, contactAvgNormal, contactRadius, previousNormalImpulse);
            }
        }
        else
        {
            header->m_manifoldType = manifold->m_manifoldType;
            mxJacobian->m_maxImpulsePerStep[0] = 0.0f;
            header->m_fractionOfClippedImpulseToApply = 0xff;
            mxJacobian->m_executeLastIterationOnly |= 1;
        }
    }

    if (MODE == 0 || MODE == 1)
    {
        const hknpCollisionFlags combinedBodyFlags = tl->m_modifierManager->getCombinedBodyFlagsSafe(cdBodyA, cdBodyB);
        header->m_enabledModifiers = combinedBodyFlags;
        if (manifold->m_collisionCache && tl->m_modifierManager->isFunctionRegistered(hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP, combinedBodyFlags))
        {
            hkMonitorStream& mStream = hkMonitorStream::getInstance();
            if (mStream.memoryAvailable())
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
                h->m_commandAndMonitor = "StFirePostJacSetup";
                h->setTime();
                mStream.setEnd(reinterpret_cast<char*>(h + 1));
            }
            const hknpModifierManager::ModifierEntries& modifiersPerFunction = tl->m_modifierManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
            for (int uniqueIterator = 0; uniqueIterator < modifiersPerFunction.m_numModifiers; ++uniqueIterator)
            {
                if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.get() & combinedBodyFlags.get())
                {
                    hknpModifier* modifier = modifiersPerFunction.m_entries[uniqueIterator].m_modifier;
                    modifier->postContactJacobianSetup(*tl, solverInfo, cdBodyA, cdBodyB, manifoldCache, manifold, mxJacobian, 0);
                }
            }
            if (mStream.memoryAvailable())
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
                h->m_commandAndMonitor = "StBuildJac";
                h->setTime();
                mStream.setEnd(reinterpret_cast<char*>(h + 1));
            }
        }
    }
}

template void hknpMxContactSolverSetup::_buildContactJacobianForSingleManifold<3>(const hknpSimulationThreadContext*, const hknpSolverInfo&, const hknpManifoldCollisionCache*, const hknpManifold*, BuildConfig* __restrict, const hknpCdBodyBase&, const hknpSolverSumVelocity*, const hknpCdBodyBase&, const hknpSolverSumVelocity*, hknpMxContactJacobianBase<1>* __restrict, hknpMxContactJacobianBase<1>* __restrict, int);
}   // namespace ns_hknpMxContactSolverSetup_buildContactJacobianForSingleManifold_3_hknpCdBodyBase
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1419262a0  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolverSetup.cpp:80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpMxContactSolverSetup_buildContactJacobianForSingleManifold_3_hknpCdBody {
// src: PC_PDB_2019 0x1419262a0 (hknpMxContactSolverSetup::buildContactJacobianForSingleManifold<3>)
// src: Adapted from the existing project checkpoint for this template specialization.
// src: kit header hknpSolverInfo.h (includes hkPlanarPrelude.h); Havok 2014.1.0 SDK (hkMonitorStream.h, hkMonitorStream.inl)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_MASKTOCMP_F
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpMxContactSolverSetup
#endif

extern const hkFloat32 hknpMxContactJacobian_vectorMask[];

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK hkMonitorStream.h, hkMonitorStream.inl
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        __forceinline void setTime()
        {
            hkUint64 ticks = __rdtsc();
            m_time0 = static_cast<hkUint32>(ticks);
        }
    };

    __forceinline static hkMonitorStream& getInstance()
    {
        return *hkMonitorStream__m_instance.getData();
    }

    __forceinline hkBool memoryAvailable() const
    {
        return m_end.val() < m_capacityMinus16.val();
    }

    __forceinline char* getEnd() const { return m_end.val(); }
    __forceinline void setEnd(char* p) { m_end = p; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

namespace hkBlockStreamBase { struct Block; }
struct hknpMotionIdBaseDiscriminant {};
struct hknpMotionPropertiesIdBaseDiscriminant {};
struct hknpMaterialIdBaseDiscriminant {};
struct hknpSolverIdDiscriminant {};

class hknpShape;
class hknpModifierManager;


struct hknpMotionId : public hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>
{
    __forceinline hknpMotionId() {}
    explicit __forceinline hknpMotionId(int value) : hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>(value) {}
};

struct hknpMotionPropertiesId : public hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>
{
    __forceinline hknpMotionPropertiesId() {}
    explicit __forceinline hknpMotionPropertiesId(int value) : hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>(value) {}
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    __forceinline hknpMaterialId() {}
    explicit __forceinline hknpMaterialId(int value) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(value) {}
};


namespace hkcdGsk
{
    struct Cache
    {
        unsigned char m_vertexIds[4];
        unsigned char m_dimAb;
    };
}




struct hknpManifoldCollisionCache;

struct hknpGskCollisionCache : public hknpCollisionCache
{
    hkcdGsk::Cache m_gskCache;
    unsigned char m_propertyKeysUsed;
    hknpMaterialId m_shapeBmaterialId;
    unsigned int m_propertyOffsets;
    hkPackedUnitVector8 m_separatingNormal;

    __forceinline hknpManifoldCollisionCache* promoteTo(int maxNumPoints);
};

struct hknpManifoldSolverInfo
{
    enum FlagsEnum {};
    hkHalf m_frictionRhsMultiplier;
    unsigned char m_manifoldIndex;
    hkFlags<hknpManifoldSolverInfo::FlagsEnum, unsigned char> m_flags;
};

struct hknpContactPointSolverProperties
{
    float m_impulsesAppliedBuffer[4];
    float m_distanceOffset[4];
    float m_prevFrameRhs[4];

    static __forceinline int getSizeOfBuffer(int numPoints)
    {
        return ((numPoints + 3) & ~3) * static_cast<int>(sizeof(float));
    }

    __forceinline float* getImpulsesApplied()
    {
        return m_impulsesAppliedBuffer;
    }

    __forceinline float* getDistanceOffsets(int numPoints)
    {
        return hkAddByteOffset(m_impulsesAppliedBuffer, getSizeOfBuffer(numPoints));
    }

    __forceinline float* getPrevFrameRhss(int numPoints)
    {
        return hkAddByteOffset(m_impulsesAppliedBuffer, getSizeOfBuffer(numPoints) * 2);
    }
};

struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
    hknpManifoldSolverInfo m_manifoldSolverInfo;
    hknpCollisionFlags m_collisionFlags;
    hkBlockStreamBase::Block* m_contactJacobianBlock;
    unsigned short m_contactJacobianOffset;
    hkHalf m_friction;
    hkHalf m_staticFrictionExtra;
    hkHalf m_restitution;
    hkHalf m_maxImpulse;
    unsigned char m_fractionOfClippedImpulseToApply;
    unsigned char m_numContactPoints;
    __declspec(align(4)) unsigned char m_scratch2[4];
    hkVector4f m_integratedFrictionRhs;

    __forceinline int getPropertiesBufferOffset() const
    {
        return m_scratch[1] << 4;
    }

    __forceinline int getPropertyOffset(unsigned char key) const
    {
        int index = (m_propertyOffsets >> (key * 4)) & 0xf;
        return index * 4;
    }

    __forceinline int getModifierPropertiesSize() const
    {
        int isFull = m_propertyKeysUsed & 1;
        int sizeIfNotFull = (getPropertyOffset(0) + 15) & ~15;
        return isFull * 64 + (1 - isFull) * sizeIfNotFull;
    }

    __forceinline hknpContactPointSolverProperties* getSolverProperties() const
    {
        return hkAddByteOffset(
            reinterpret_cast<hknpContactPointSolverProperties*>(const_cast<hknpManifoldCollisionCache*>(this)),
            getPropertiesBufferOffset() + getModifierPropertiesSize());
    }

    __forceinline float* getImpulsesApplied() const
    {
        return getSolverProperties()->getImpulsesApplied();
    }

    __forceinline float* getDistanceOffsets() const
    {
        return getSolverProperties()->getDistanceOffsets(m_numContactPoints);
    }

    __forceinline float* getPrevFrameRhss() const
    {
        return getSolverProperties()->getPrevFrameRhss(m_numContactPoints);
    }
};

__forceinline hknpManifoldCollisionCache* hknpGskCollisionCache::promoteTo(int maxNumPoints)
{
    (void)maxNumPoints;
    hknpManifoldCollisionCache* cache = static_cast<hknpManifoldCollisionCache*>(this);
    m_sizeDiv16 = sizeof(hknpManifoldCollisionCache) / 16;
    hkString::memClear16(reinterpret_cast<char*>(this) + sizeof(hknpGskCollisionCache), 7);
    cache->m_fractionOfClippedImpulseToApply = 0xff;
    m_scratch[1] = sizeof(hknpManifoldCollisionCache) / 16;
    m_propertyOffsets = 0xaaa00;
    cache->m_maxImpulse.setMax();
    return cache;
}

class hknpMaterial
{
public:
    const char* m_name;
    unsigned int m_isExclusive;
    hknpCollisionFlags m_flags;
    unsigned char pad_0010[0x40];
};


struct hkcdManifold4
{
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];

    __forceinline hkSimdFloat32 getDistance(int i) const
    {
        hkSimdFloat32 r;
        r.load<1>(&m_distances[i]);
        return r;
    }

    __forceinline hkSimdFloat32 getMinimumDistance() const
    {
        return hkSimdFloat32::fromFloat(m_minimumDistance);
    }
};

struct hknpManifoldBase : public hkcdManifold4
{
    enum ManifoldType {};
};

template <int P>
struct hknpPaddedManifold : public hknpManifoldBase
{
    hkVector4f m_gskPosition;
    hkEnum<hknpManifoldBase::ManifoldType, unsigned char> m_manifoldType;
    unsigned char m_useIncreasedIterations;
    unsigned char m_isNewSurface;
    unsigned char m_isNewManifold;
    int m_numVerticesOfQuad;
    const hknpMaterial* m_materialB;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    hknpManifoldCollisionCache* m_collisionCache;
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset;
    hkVector4f m_comBOffset;
    hkVector4f m_invInertiaAndMassFactorA;
    hkVector4f m_invInertiaAndMassFactorB;
};

struct hknpManifold : public hknpPaddedManifold<0> {};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> m_solverId;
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

    __forceinline const hkVector4f& getCenterOfMassInWorld() const { return m_centerOfMassAndMassFactor; }
    __forceinline void getInverseInertiaLocal(hkVector4f& out) const
    {
        out.load<4>(m_inverseInertia);
    }
};

struct hknpCdBodyBase
{
    const hknpBody* m_body;
    const hknpBodyQuality* m_quality;
    const hknpMotion* m_motion;
    const hknpShape* m_rootShape;
    const hknpMaterial* m_material;
    unsigned int m_shapeKey;
};

struct hknpCdBody : public hknpCdBodyBase
{
    const hknpShape* m_leafShape;
    const hkTransformf* m_transform;
};

class __declspec(align(16)) hknpSolverSumVelocity
{
public:
    float m_linearVelocity[3];
    float m_angularVelocity[3];
    hknpMotionId m_originalMotionId;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_angularSpeedLimit;

    __forceinline const hkVector4f* linearVelocity() const
    {
        return reinterpret_cast<const hkVector4f*>(m_linearVelocity);
    }
    __forceinline void getLinearVelocity(hkVector4f& out) const
    {
        out = *reinterpret_cast<const hkVector4f*>(m_linearVelocity);
    }
    __forceinline void getAngularVelocity(hkVector4f& out) const
    {
        out.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
        out.zeroComponent<3>();
    }
};

struct hknpContactFrictionJacobian
{
    float m_frictionEffMass[3];
    float m_frictionRadius[1];
    float m_frictionRhs[3];
    float m_maxFrictionImpulse[1];
    hkHalf m_deltaFictionRhs[3];
    hkHalf m_padding;
    unsigned char pad_0028[8];
    hkHalf m_friction01Lin0[8];
    hkHalf m_friction0Ang01[8];
    hkHalf m_friction1Ang01[8];
    hkHalf m_frictionAngularAng01[8];
};

struct hknpContactJacobianTypes
{
    struct HeaderData
    {
        unsigned int m_solverVelIdA;
        unsigned int m_solverVelIdB;
        hknpBodyId m_bodyIdA;
        hknpBodyId m_bodyIdB;
        unsigned int m_shapeKeyA;
        unsigned int m_shapeKeyB;
        unsigned char m_cellIndexA;
        unsigned char m_cellIndexB;
        unsigned char m_manifoldType;
        unsigned char m_isLinkFlipped;
        unsigned char m_numContactPoints;
        unsigned char m_frictionEnabled;
        unsigned char m_fractionOfClippedImpulseToApply;
        unsigned char m_padding[1];
        hknpCollisionFlags m_enabledModifiers;
        float m_contactPointMinusComA_DotNormal;
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
    };

    template <int N>
    struct ContactPointData
    {
        hkHalf m_angular[N][8];
        float m_effectiveMass[N];
        float m_rhs[N];
        unsigned char pad_0018[8];
    };
};

template <int N>
struct hknpMxContactJacobianBase
{
    hknpContactJacobianTypes::HeaderData m_manifoldData[N];
    unsigned char m_disableNegImpulseClip;
    unsigned char m_useIncreasedIterations;
    unsigned char m_maxNumContactPoints;
    unsigned char m_executeLastIterationOnly;
    float m_maxImpulsePerStep[N];
    unsigned char pad_0038[8];
    float m_massChangerData[N];
    hkVector4f m_linear0[N];
    hknpContactJacobianTypes::ContactPointData<N> m_contactPointData[4];
    hknpContactFrictionJacobian m_friction[N];

    template <int M>
    __forceinline void packManifoldAngular(int manifoldIdx, int contactIdx, const hkMxVector<M>& angular0, const hkMxVector<M>& angular1)
    {
        hkMxHalf8<M> packedAngularJac;
        packedAngularJac.pack(angular0, angular1);
        packedAngularJac.template scatter<sizeof(hknpContactJacobianTypes::ContactPointData<N>)>(m_contactPointData[contactIdx].m_angular[manifoldIdx]);
    }

    __forceinline void unpackManifoldAngular(int manifoldIdx, hkMxVector<4>* angular0, hkMxVector<4>* angular1) const
    {
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(m_contactPointData[0].m_angular[manifoldIdx], &angular0->m_vec.v[0], &angular1->m_vec.v[0]);
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(m_contactPointData[1].m_angular[manifoldIdx], &angular0->m_vec.v[1], &angular1->m_vec.v[1]);
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(m_contactPointData[2].m_angular[manifoldIdx], &angular0->m_vec.v[2], &angular1->m_vec.v[2]);
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(m_contactPointData[3].m_angular[manifoldIdx], &angular0->m_vec.v[3], &angular1->m_vec.v[3]);
    }
};

typedef hknpMxContactJacobianBase<1> hknpContactJacobian;

class hknpSimulationThreadContext
{
public:
    unsigned char pad_0000[0x30];
    hkPadSpu<hknpModifierManager*> m_modifierManager;
};

class hknpModifier
{
public:
    enum FunctionType
    {
        FUNCTION_MANIFOLD_CREATED_OR_DESTROYED = 0,
        FUNCTION_MANIFOLD_PROCESS = 1,
        FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 2,
        FUNCTION_MAX = 10
    };

    virtual ~hknpModifier();
    virtual void vfn_08();
    virtual void vfn_10();
    virtual void vfn_18();
    virtual void vfn_20();
    virtual void postContactJacobianSetup(
        const hknpSimulationThreadContext&,
        const hknpSolverInfo&,
        const hknpCdBodyBase&,
        const hknpCdBodyBase&,
        const hknpManifoldCollisionCache*,
        const hknpManifold*,
        hknpContactJacobian*,
        int);
};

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
        int m_allEnablingFlags;
        int m_numModifiers;
        ModifierEntry m_entries[8];
    };

    ModifierEntries m_modifiersPerFunction[10];
    unsigned char pad_0550[0xa0];
    hknpCollisionFlags m_globalBodyFlags;
    unsigned char m_globalBodyFlagCounts[32];

    __forceinline unsigned int isFunctionRegistered(hknpModifier::FunctionType fn, hknpCollisionFlags flags) const
    {
        return static_cast<unsigned int>(m_modifiersPerFunction[fn].m_allEnablingFlags & flags.get());
    }

    __forceinline hknpCollisionFlags getCombinedBodyFlagsSafe(const hknpCdBodyBase& a, const hknpCdBodyBase& b) const
    {
        const int fA = a.m_body ? a.m_body->m_flags.get() : 0;
        const int fB = b.m_body ? b.m_body->m_flags.get() : 0;
        const int mA = a.m_material ? a.m_material->m_flags.get() : 0;
        const int mB = b.m_material ? b.m_material->m_flags.get() : 0;
        hknpCollisionFlags out;
        out.setAll(m_globalBodyFlags.get() | fA | fB | mA | mB);
        return out;
    }
};

struct hknpSpaceSplitter
{
    static __forceinline unsigned char isLinkFlipped(unsigned char cellIndexA, unsigned char cellIndexB)
    {
        return static_cast<unsigned char>(static_cast<unsigned int>(static_cast<int>(cellIndexB) - static_cast<int>(cellIndexA)) >> 31);
    }
};

namespace
{
    struct AngFrictionTempStruct
    {
        hkVector4f m_friction0cross0;
        hkVector4f m_friction1cross0;
        hkVector4f m_normal0;
        hkVector4f m_friction0cross1;
        hkVector4f m_friction1cross1;
        hkVector4f m_normal1;
    };
}

class hknpMxContactSolverSetup
{
public:
    struct BuildConfig
    {
        hkRotationf m_wRmotionA;
        hkRotationf m_wRmotionB;
        unsigned int m_mergeFriction;
        int m_numPoints;
        float m_previousImpulses;
        hkVector4f m_contactAvgPosition;
        hkVector4f m_contactAvgNormal;
        hkVector4f m_M2;

        __forceinline void _resetAvgPoint()
        {
            m_numPoints = 1;
            m_previousImpulses = 0.0f;
            m_contactAvgPosition.setZero();
            m_M2.setZero();
            m_contactAvgNormal.setZero();
        }
    };

    template <int MODE>
    static __forceinline void _buildContactJacobianForSingleManifold(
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

    template <int MODE>
    static void buildContactJacobianForSingleManifold(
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
};

// src: PC_PDB_2019 0x14191f7e0 (hknpMxContactSolverSetup.inl)
extern void hknpCalculateCorrectedDistances(
    const hkVector4f& velocities,
    const hkVector4f& distance,
    hkVector4f& distanceOffset,
    hkVector4f& prevFrameRhs,
    const hknpSolverInfo* solverInfo,
    int addToPrevFrameRhs);

// src: PC_PDB_2019 0x14191f8f0 (hknpMxContactSolverSetup.inl)
template <int NUM_POINTS, int MODE>
static __forceinline void hknpContactSolverSetup_setRhsSubLastVelocity(
    const hkVector4f& linear0,
    const hkMxVectorf<NUM_POINTS>& angular0,
    const hkMxVectorf<NUM_POINTS>& angular1,
    const hkVector4f& mALastLinearVelocity,
    const hkVector4f& mBLastLinearVelocity,
    const hkVector4f& mALastAngularVelocity,
    const hkVector4f& mBLastAngularVelocity,
    const hkVector4f& rhs,
    hkVector4f& updatedRhs)
{
    hkVector4f c;
    c.setSub(mALastLinearVelocity, mBLastLinearVelocity);
    hkMxSingle<NUM_POINTS> aLast; aLast.setVector(mALastAngularVelocity);
    hkMxSingle<NUM_POINTS> bLast; bLast.setVector(mBLastAngularVelocity);
    hkMxVector<NUM_POINTS> b;
    b.setMul(angular1, bLast);
    hkMxVector<NUM_POINTS> a;
    a.setAddMul(b, angular0, aLast);
    hkMxSingle<NUM_POINTS> sc; sc.setVector(c);
    hkMxSingle<NUM_POINTS> l0; l0.setVector(linear0);
    a.addMul(l0, sc);
    hkVector4f vel;
    a.template horizontalAdd<3>(vel);
    updatedRhs.setAdd(rhs, vel);
}

// src: PC_PDB_2019 0x14191f9e0, 0x141920040, 0x141920850, 0x141920eb0 (hknpMxContactSolverSetup.inl)
template <int MODE>
static __forceinline void hknpContactSolverSetup_buildFrictionJacobian(
    const hknpSolverInfo& solverInfo,
    const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly,
    const hknpManifold* manifold,
    char* manifoldCacheBuffer,
    const hknpMxContactSolverSetup::BuildConfig& buildConfig,
    hknpMxContactJacobianBase<1>* __restrict mxJacobian,
    hknpMxContactJacobianBase<1>* mxJacobianOnPpu,
    int indexOfManifoldInJacobian,
    const hknpMotion& motionA,
    const hknpMotion& motionB,
    const hkVector4f& avgPosition,
    const hkVector4f& avgNormalInWorld,
    const hkSimdFloat32& contactRadius,
    const hkSimdFloat32& previousNormalImpulse)
{
    (void)mxJacobianOnPpu;
    (void)indexOfManifoldInJacobian;
    (void)previousNormalImpulse;

    hkVector4f friction0Lin0;
    hkVector4f friction1Lin0;
    hkVector4UtilImpl<hkFloat32>::calculatePerpendicularNormalizedVectors<false>(avgNormalInWorld, friction0Lin0, friction1Lin0);

    hknpContactFrictionJacobian* fj = &mxJacobian->m_friction[0];
    hknpManifoldCollisionCache* manifoldCache = manifold->m_collisionCache;

    hkVector4f sumInvInertia;
    hkVector4f invInertiaB;
    motionA.getInverseInertiaLocal(sumInvInertia);
    motionB.getInverseInertiaLocal(invInertiaB);

    hkSimdFloat32 maxFrictionImpulse;
    if (manifoldCache)
    {
        if (MODE == 0)
        {
            hkSimdFloat32 frictionRhsMultiplier;
            frictionRhsMultiplier.setFromHalf(manifoldCache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
            hkSimdFloat32 friction;
            friction.load<1>(&manifoldCache->m_friction);
            hkSimdFloat32 extraStatic;
            extraStatic.load<1>(&manifoldCache->m_staticFrictionExtra);
            friction.addMul(extraStatic, frictionRhsMultiplier);
            hkSimdFloat32 prevImpulsePerStep = hkSimdFloat32::fromFloat(solverInfo.m_invNumSteps) * hkSimdFloat32::fromFloat(solverInfo.m_invNumMicroSteps) * previousNormalImpulse;
            friction.mul(prevImpulsePerStep);
            maxFrictionImpulse = friction;
        }
        else
        {
            maxFrictionImpulse.setZero();
        }
    }
    else
    {
        hkVector4f invInertia;
        invInertia.setAdd(sumInvInertia, invInertiaB);
        hkSimdFloat32 effMass;
        effMass.setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(invInertia.getW());
        hkSimdFloat32 accPerSubStep;
        accPerSubStep.load<1>(&solverInfo.m_nominalGravityLength);
        accPerSubStep = accPerSubStep * solverInfo.m_subStepDeltaTime;
        hkSimdFloat32 friction;
        if (cdCacheForFrictionAndRestitutionOnly)
        {
            friction.load<1>(&cdCacheForFrictionAndRestitutionOnly->m_friction);
        }
        else
        {
            friction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
        }
        maxFrictionImpulse = friction * (accPerSubStep * effMass);
        manifoldCache = reinterpret_cast<hknpManifoldCollisionCache*>(manifoldCacheBuffer);
    }

    maxFrictionImpulse.store<1>(&fj->m_maxFrictionImpulse[0]);

    const hkSimdFloat32 minDistance = manifold->getMinimumDistance();
    hkVector4f comA;
    hkVector4f comB;
    comA.setAdd(motionA.getCenterOfMassInWorld(), manifold->m_comAOffset);
    comB.setAdd(motionB.getCenterOfMassInWorld(), manifold->m_comBOffset);
    hkVector4f massCenterRelative0;
    massCenterRelative0.setSub(avgPosition, comA);
    massCenterRelative0.addMul(manifold->m_normal, minDistance);
    hkVector4f massCenterRelative1;
    massCenterRelative1.setSub(avgPosition, comB);

    contactRadius.store<1>(&fj->m_frictionRadius[0]);

    AngFrictionTempStruct frictionTorqueDirections;
    frictionTorqueDirections.m_friction0cross0.setCross(massCenterRelative0, friction0Lin0);
    frictionTorqueDirections.m_friction1cross0.setCross(massCenterRelative0, friction1Lin0);
    frictionTorqueDirections.m_normal0 = avgNormalInWorld;
    frictionTorqueDirections.m_friction0cross1.setCross(friction0Lin0, massCenterRelative1);
    frictionTorqueDirections.m_friction1cross1.setCross(friction1Lin0, massCenterRelative1);
    frictionTorqueDirections.m_normal1.setNeg<4>(avgNormalInWorld);

    hkMxVector<3> frictionTorqueDirsA;
    hkMxVector<3> frictionTorqueDirsB;
    frictionTorqueDirsA.moveLoad(&frictionTorqueDirections.m_friction0cross0);
    frictionTorqueDirsB.moveLoad(&frictionTorqueDirections.m_friction0cross1);
    hkMxVector<3> angA;
    hkMxVector<3> angB;
    hkMxVectorUtil::rotateInverseDirection(
        reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionA),
        frictionTorqueDirsA,
        angA);
    hkMxVectorUtil::rotateInverseDirection(
        reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionB),
        frictionTorqueDirsB,
        angB);

    angA.zeroComponent<3>();
    angB.zeroComponent<3>();

    hkMxHalf8<3> frictionAng;
    frictionAng.pack(angA, angB);
    frictionAng.scatter<16>(fj->m_friction0Ang01);

    mxJacobian->m_manifoldData[0].m_frictionEnabled = 1;
    hkHalf8Util::pack<HK_ROUND_TRUNCATE, HK_IO_SIMD_ALIGNED>(friction0Lin0, friction1Lin0, fj->m_friction01Lin0);

    hkMxVector<3> frictionAngA;
    hkMxVector<3> frictionAngB;
    frictionAngA.setMul(angA, angA);
    frictionAngB.setMul(angB, angB);
    hkMxSingle<3> iia; iia.setVector(sumInvInertia);
    hkMxSingle<3> iib; iib.setVector(invInertiaB);
    frictionAngA.mul(iia);
    frictionAngB.mul(iib);
    frictionAngA.add(frictionAngB);

    sumInvInertia.setAdd(sumInvInertia, invInertiaB);
    hkVector4f t;
    frictionAngA.getVector<0>(t); t.setW(sumInvInertia); frictionAngA.setVector<0>(t);
    frictionAngA.getVector<1>(t); t.setW(sumInvInertia); frictionAngA.setVector<1>(t);
    frictionAngA.getVector<2>(t); t.zeroComponent<3>(); t.mul(contactRadius); frictionAngA.setVector<2>(t);

    hkVector4f jacDiag;
    frictionAngA.horizontalAdd<4>(jacDiag);
    jacDiag.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());

    hkVector4f frictionEffMass;
    frictionEffMass.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(reinterpret_cast<const hkVector4f&>(solverInfo.m_damping), jacDiag);

    hkVector4f frictionRhs = manifoldCache->m_integratedFrictionRhs;
    hkSimdFloat32 frictionAngularRhs = frictionRhs.getComponent<3>();

    hkVector4f prevStepAngularVelocityInWorldA;
    hkVector4f prevStepAngularVelocityInWorldB;
    hkSimdFloat32 frictionRhsMultiplier;
    if (MODE == 0)
    {
        prevStepAngularVelocityInWorldA._setRotatedDir(buildConfig.m_wRmotionA, motionA.m_previousStepAngularVelocity);
        prevStepAngularVelocityInWorldB._setRotatedDir(buildConfig.m_wRmotionB, motionB.m_previousStepAngularVelocity);
        hkVector4f deltaRhs;
        deltaRhs.setSub(motionA.m_previousStepLinearVelocity, motionB.m_previousStepLinearVelocity);
        hkVector4f deltaRhsA;
        deltaRhsA.setCross(prevStepAngularVelocityInWorldA, massCenterRelative0);
        hkVector4f deltaRhsB;
        deltaRhsB.setCross(prevStepAngularVelocityInWorldB, massCenterRelative1);
        deltaRhs.add(deltaRhsA);
        deltaRhs.sub(deltaRhsB);
        frictionRhs.addMul(deltaRhs, solverInfo.m_deltaTime);
        frictionRhsMultiplier.setFromHalf(manifoldCache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
        frictionRhs.mul(frictionRhsMultiplier);
    }

    frictionRhs.subMul(avgNormalInWorld, frictionRhs.dot<3>(avgNormalInWorld));
    const hkSimdFloat32 frictionRhsForSolver0 = frictionRhs.dot<3>(friction0Lin0) * solverInfo.m_frictionRhsFactor;
    const hkSimdFloat32 frictionRhsForSolver1 = frictionRhs.dot<3>(friction1Lin0) * solverInfo.m_frictionRhsFactor;

    if (MODE == 0)
    {
        hkVector4f diffAngularVelocity;
        diffAngularVelocity.setSub(prevStepAngularVelocityInWorldA, prevStepAngularVelocityInWorldB);
        frictionAngularRhs = frictionAngularRhs + diffAngularVelocity.dot<3>(avgNormalInWorld) * solverInfo.m_deltaTime;
        frictionAngularRhs.mul(frictionRhsMultiplier);
        frictionRhs.setXYZ_W(frictionRhs, frictionAngularRhs);
    }
    const hkSimdFloat32 frictionRhsForSolver2 = frictionAngularRhs * solverInfo.m_frictionRhsFactor;

    frictionEffMass.store<3>(fj->m_frictionEffMass);
    frictionRhsForSolver0.store<1>(&fj->m_frictionRhs[0]);
    frictionRhsForSolver1.store<1>(&fj->m_frictionRhs[1]);
    frictionRhsForSolver2.store<1>(&fj->m_frictionRhs[2]);

    if (MODE == 0)
    {
        manifoldCache->m_integratedFrictionRhs = frictionRhs;
    }
}

template <int MODE>
__forceinline void hknpMxContactSolverSetup::_buildContactJacobianForSingleManifold(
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
    (void)tl;
    (void)cdCacheForFrictionAndRestitutionOnly;
    (void)solverSumVelAStream;
    (void)solverSumVelBStream;
    (void)mxJacobianOnPpu;
    (void)indexOfManifoldInJacobian;

    const int numPoints = manifold->m_numPoints;
    if (numPoints == 0)
    {
        return;
    }

    hknpContactJacobianTypes::HeaderData* __restrict header = &mxJacobian->m_manifoldData[0];

    hknpManifoldCollisionCache* manifoldCache = manifold->m_collisionCache;
    __declspec(align(16)) char manifoldCacheBuffer[192];
    if (manifoldCache)
    {
        if (MODE == 0)
        {
            header->m_collisionCacheInMainMemory = manifold->m_collisionCacheInMainMemory;
            manifoldCache->m_manifoldSolverInfo.m_manifoldIndex = 0;
            hkVector4f averageFactor;
            averageFactor.setSub(manifold->m_invInertiaAndMassFactorA, manifold->m_invInertiaAndMassFactorB);
            hkSimdFloat32 massChangerData = averageFactor.getComponent<3>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            hkSimdFloat32 maxImpulse;
            maxImpulse.setFromHalf(manifoldCache->m_maxImpulse);
            massChangerData.store<1>(&mxJacobian->m_massChangerData[0]);
            maxImpulse.store<1>(&mxJacobian->m_maxImpulsePerStep[0]);
            header->m_fractionOfClippedImpulseToApply = manifoldCache->m_fractionOfClippedImpulseToApply;
        }
        else if (MODE == 1)
        {
            header->m_collisionCacheInMainMemory = 0;
        }
    }
    else
    {
        hkString::memSet16<192>(manifoldCacheBuffer, &hkVector4f::getZero());
        manifoldCache = reinterpret_cast<hknpGskCollisionCache*>(manifoldCacheBuffer)->promoteTo(4);
        if (MODE == 0 || MODE == 1)
        {
            hkSimdFloat32 maxImpulse;
            unsigned char fractionOfClippedImpulseToApply;
            if (cdCacheForFrictionAndRestitutionOnly)
            {
                maxImpulse.setFromHalf(cdCacheForFrictionAndRestitutionOnly->m_maxImpulse);
                fractionOfClippedImpulseToApply = cdCacheForFrictionAndRestitutionOnly->m_fractionOfClippedImpulseToApply;
            }
            else
            {
                maxImpulse = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
                fractionOfClippedImpulseToApply = 0xff;
            }
            hkVector4f averageFactor;
            averageFactor.setSub(manifold->m_invInertiaAndMassFactorA, manifold->m_invInertiaAndMassFactorB);
            hkSimdFloat32 massChangerData = averageFactor.getComponent<3>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            maxImpulse.store<1>(&mxJacobian->m_maxImpulsePerStep[0]);
            header->m_fractionOfClippedImpulseToApply = fractionOfClippedImpulseToApply;
            massChangerData.store<1>(&mxJacobian->m_massChangerData[0]);
            header->m_collisionCacheInMainMemory = 0;
        }
    }

    hkVector4f normalInWorld = manifold->m_normal;
    mxJacobian->m_useIncreasedIterations |= manifold->m_useIncreasedIterations;

    const hknpMotion& motionA = *cdBodyA.m_motion;
    const hknpMotion& motionB = *cdBodyB.m_motion;

    hkVector4f invInertiaA;
    hkVector4f invInertiaB;
    motionA.getInverseInertiaLocal(invInertiaA);
    motionB.getInverseInertiaLocal(invInertiaB);
    invInertiaA.mul(manifold->m_invInertiaAndMassFactorA);
    invInertiaB.mul(manifold->m_invInertiaAndMassFactorB);

    const hkUint8 maxNum = hkMath::max2(mxJacobian->m_maxNumContactPoints, static_cast<hkUint8>(numPoints));
    header->m_numContactPoints = static_cast<hkUint8>(numPoints);
    mxJacobian->m_maxNumContactPoints = maxNum;

    if (MODE == 0 || MODE == 1)
    {
        const hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> solverIdA = motionA.m_solverId;
        const hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> solverIdB = motionB.m_solverId;
        const hknpBodyId bodyIndexA = cdBodyA.m_body ? cdBodyA.m_body->m_id : hknpBodyId();
        const unsigned char cellIndexA = motionA.m_cellIndex;
        const unsigned char cellIndexB = motionB.m_cellIndex;
        header->m_solverVelIdA = solverIdA.value();
        header->m_solverVelIdB = solverIdB.value();
        header->m_bodyIdA = bodyIndexA;
        header->m_bodyIdB = cdBodyB.m_body ? cdBodyB.m_body->m_id : hknpBodyId();
        header->m_cellIndexA = cellIndexA;
        header->m_cellIndexB = cellIndexB;
        header->m_shapeKeyA = manifold->m_shapeKeyA;
        header->m_shapeKeyB = manifold->m_shapeKeyB;
        header->m_isLinkFlipped = hknpSpaceSplitter::isLinkFlipped(cellIndexA, cellIndexB);
    }

    {
        hkVector4f comA;
        comA.setAdd(motionA.getCenterOfMassInWorld(), manifold->m_comAOffset);
        hkVector4f pos0minusCom;
        pos0minusCom.setSub(manifold->m_positions[0], comA);
        pos0minusCom.dot<3>(manifold->m_normal).store<1>(&header->m_contactPointMinusComA_DotNormal);
        mxJacobian->m_linear0[0] = normalInWorld;
    }

    hkSimdFloat32 contactRadius;
    if (MODE != 3)
    {
        contactRadius.setZero();
    }

    hkVector4f deltaRhsLinOnly;
    if (MODE == 0)
    {
        hkVector4f deltaLin;
        deltaLin.setSub(motionA.m_previousStepLinearVelocity, motionB.m_previousStepLinearVelocity);
        deltaRhsLinOnly.setAll(deltaLin.dot<3>(normalInWorld));
    }

    unsigned int delayFriction = 0;
    if (MODE != 3)
    {
        delayFriction = buildConfig->m_mergeFriction;
    }

    hkVector4f jacInvMass;
    hkVector4f deltaRhs;
    {
        hkVector4f comA;
        hkVector4f comB;
        hkMxSingle<1> mxComA;
        hkMxSingle<1> mxComB;
        hkVector4f sumInvInertia;
        hkMxSingle<1> sumi;

        for (int i = 0; i < numPoints; ++i)
        {
            hkMxVector<1> tmpMul;
            tmpMul.moveLoad(&reinterpret_cast<const hkVector4f*>(hknpMxContactJacobian_vectorMask)[4 - numPoints + i]);
            hkMxSingle<1> nrm;
            nrm.setVector(normalInWorld);
            hkMxVector<1> normalInWorldMx;
            normalInWorldMx.setMul(tmpMul, nrm);

            hkMxVector<1> position;
            position.moveLoad(&manifold->m_positions[i]);

            if (MODE != 3)
            {
                delayFriction &= manifold->getDistance(i).isGreater(-hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
            }

            hkVector4f posVec;
            position.getVector<0>(posVec);
            hkVector4f normal;
            normalInWorldMx.getVector<0>(normal);

            int num = buildConfig->m_numPoints;
            if (num == 1)
            {
                hkSimdFloat32 prevImp;
                prevImp.load<1>(&manifoldCache->getImpulsesApplied()[i]);
                buildConfig->m_contactAvgPosition = posVec;
                buildConfig->m_numPoints = 2;
                prevImp.store<1>(&buildConfig->m_previousImpulses);
                buildConfig->m_contactAvgNormal = normal;
            }
            else
            {
                hkSimdFloat32 previousImpulses;
                previousImpulses.load<1>(&buildConfig->m_previousImpulses);
                hkSimdFloat32 previousImpulses2;
                previousImpulses2.load<1>(&manifoldCache->getImpulsesApplied()[i]);
                hkVector4f previousNormal = buildConfig->m_contactAvgNormal;
                const hkVector4f previousPos = buildConfig->m_contactAvgPosition;
                hkSimdFloat32 numPointsSr;
                numPointsSr.setFromInt32(num);
                hkSimdFloat32 invNum;
                invNum.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(numPointsSr);
                num++;
                hkVector4f delta_1;
                delta_1.setSub(posVec, previousPos);
                hkVector4f mu;
                mu.setAddMul(previousPos, delta_1, invNum);
                hkVector4f delta;
                delta.setSub(posVec, mu);
                hkVector4f m2;
                m2.setAddMul(buildConfig->m_M2, delta_1, delta);
                previousImpulses.add(previousImpulses2);
                previousNormal.add(normal);

                buildConfig->m_numPoints = num;
                buildConfig->m_contactAvgPosition = mu;
                buildConfig->m_M2 = m2;
                previousImpulses.store<1>(&buildConfig->m_previousImpulses);
                buildConfig->m_contactAvgNormal = previousNormal;
            }

            hkMxVector<1> massCenterRelative0;
            hkMxVector<1> massCenterRelative1;
            hkMxVector<1> cross0;
            hkMxVector<1> cross1;
            hkMxVector<1> angular0;
            hkMxVector<1> angular1;
            comA.setAdd(motionA.getCenterOfMassInWorld(), manifold->m_comAOffset);
            comB.setAdd(motionB.getCenterOfMassInWorld(), manifold->m_comBOffset);
            mxComA.setVector(comA);
            mxComB.setVector(comB);
            massCenterRelative0.setSub(position, mxComA);
            massCenterRelative1.setSub(position, mxComB);
            cross0.setCross(massCenterRelative0, normalInWorldMx);
            cross1.setCross(normalInWorldMx, massCenterRelative1);

            // src: hkPlanarPrelude.h, hkVector4f::_setRotatedInverseDir.
            // Q14: Transpose the three rotation columns. Multiply X and Y before broadcasting Z.
            {
                hkVector4f c0 = buildConfig->m_wRmotionA.getColumn<0>();
                hkVector4f c1 = buildConfig->m_wRmotionA.getColumn<1>();
                hkVector4f c2 = buildConfig->m_wRmotionA.getColumn<2>();
                const hkQuadFloat32 xyLow = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
                const hkQuadFloat32 xyHigh = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
                const hkQuadFloat32 rowZ = _mm_shuffle_ps(xyHigh, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
                c0.m_quad = _mm_movelh_ps(xyLow, c2.m_quad);
                c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, xyLow), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
                const hkQuadFloat32 direction = cross0.m_vec.v[0].m_quad;

                const hkQuadFloat32 crossX = _mm_shuffle_ps(direction, direction, _MM_SHUFFLE(0, 0, 0, 0));
                const hkQuadFloat32 crossY = _mm_shuffle_ps(direction, direction, _MM_SHUFFLE(1, 1, 1, 1));
                const hkQuadFloat32 termX = _mm_mul_ps(c0.m_quad, crossX);
                const hkQuadFloat32 termY = _mm_mul_ps(c1.m_quad, crossY);

                const hkQuadFloat32 crossZ = _mm_shuffle_ps(direction, direction, _MM_SHUFFLE(2, 2, 2, 2));
                const hkQuadFloat32 termZ = _mm_mul_ps(rowZ, crossZ);
                angular0.m_vec.v[0].m_quad = _mm_add_ps(_mm_add_ps(termX, termY), termZ);
            }

            hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig->m_wRmotionB), cross1, angular1);
            angular0.zeroComponent<3>();
            angular1.zeroComponent<3>();

            if (MODE == 0)
            {
                hkMxSingle<1> lastAng0;
                lastAng0.setVector(motionA.m_previousStepAngularVelocity);
                hkMxSingle<1> lastAng1;
                lastAng1.setVector(motionB.m_previousStepAngularVelocity);
                hkMxVector<1> mulA;
                mulA.setMul(angular0, lastAng0);
                hkMxVector<1> mulB;
                mulB.setMul(angular1, lastAng1);
                mulA.add(mulB);
                hkVector4f drhs;
                mulA.horizontalAdd<3>(drhs);
                drhs.add(deltaRhsLinOnly);
                drhs.store<1>(reinterpret_cast<hkFloat32*>(&deltaRhs) + i);
            }

            mxJacobian->packManifoldAngular(0, i, angular0, angular1);
            hkMxHalf8<1>::reducePrecision(angular0);
            hkMxHalf8<1>::reducePrecision(angular1);

            angular0.mul(angular0);
            angular1.mul(angular1);
            hkMxSingle<1> iia; iia.setVector(invInertiaA);
            hkMxSingle<1> iib; iib.setVector(invInertiaB);
            angular0.mul(iia);
            angular1.mul(iib);
            angular0.add(angular1);
            sumInvInertia.setAdd(invInertiaA, invInertiaB);
            sumi.setVector(sumInvInertia);
            angular0.setW(sumi);

            hkVector4f vInvMass;
            angular0.horizontalAdd<4>(vInvMass);
            vInvMass.store<1>(reinterpret_cast<hkFloat32*>(&jacInvMass) + i);
        }
    }

    hkVector4fComparison numPointsFilter;
    numPointsFilter.set(static_cast<hkVector4ComparisonMask::Mask>(0xf >> (4 - numPoints)));
    hkVector4fComparison ignorePoint;
    ignorePoint.setNot(numPointsFilter);
    ignorePoint.setOr(ignorePoint, jacInvMass.equalZero());

    hkVector4f effMass;
    effMass.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(reinterpret_cast<const hkVector4f&>(solverInfo.m_damping), jacInvMass);
    effMass.zeroIfTrue(ignorePoint);

    effMass.getComponent<0>().store<1>(&mxJacobian->m_contactPointData[0].m_effectiveMass[0]);
    effMass.getComponent<1>().store<1>(&mxJacobian->m_contactPointData[1].m_effectiveMass[0]);
    effMass.getComponent<2>().store<1>(&mxJacobian->m_contactPointData[2].m_effectiveMass[0]);
    effMass.getComponent<3>().store<1>(&mxJacobian->m_contactPointData[3].m_effectiveMass[0]);

    hkVector4f distances;
    distances.load<4>(manifold->m_distances);
    if (MODE == 2 || MODE == 3)
    {
        float* distanceOffsets = manifoldCache->getDistanceOffsets();
        hkVector4f distanceOffset;
        distanceOffset.load<4>(distanceOffsets);
        distances.sub(distanceOffset);
    }
    else if (MODE == 0)
    {
        float* distanceOffsets = manifoldCache->getDistanceOffsets();
        float* prevFrameRhss = manifoldCache->getPrevFrameRhss();
        hkVector4f distanceOffset;
        distanceOffset.load<4>(distanceOffsets);
        hkVector4f prevFrameRhs;
        prevFrameRhs.load<4>(prevFrameRhss);
        const hkVector4f distIn = distances;
        hknpCalculateCorrectedDistances(deltaRhs, distIn, distanceOffset, prevFrameRhs, &solverInfo, manifold->m_isNewSurface != 1);
        distanceOffset.store<4>(distanceOffsets);
        prevFrameRhs.store<4>(prevFrameRhss);
        distances = prevFrameRhs;
    }

    hkVector4f rhs;
    rhs.setMul(-solverInfo.m_rhsFactor, distances);

    if (MODE == 2 || MODE == 3)
    {
        const hknpSolverSumVelocity* solverSumVelA;
        const hknpSolverSumVelocity* solverSumVelB;
        if (!header->m_isLinkFlipped)
        {
            solverSumVelA = &solverSumVelAStream[motionA.m_solverId.value()];
            solverSumVelB = &solverSumVelBStream[motionB.m_solverId.value()];
        }
        else
        {
            solverSumVelA = &solverSumVelBStream[motionA.m_solverId.value()];
            solverSumVelB = &solverSumVelAStream[motionB.m_solverId.value()];
        }

        hkVector4f solverSumVelALin;
        solverSumVelA->getLinearVelocity(solverSumVelALin);
        hkVector4f solverSumVelAAng;
        solverSumVelA->getAngularVelocity(solverSumVelAAng);
        hkVector4f solverSumVelBAng;
        solverSumVelB->getAngularVelocity(solverSumVelBAng);

        hkMxVector<4> angular0Mx;
        hkMxVector<4> angular1Mx;
        mxJacobian->unpackManifoldAngular(0, &angular0Mx, &angular1Mx);

        hknpContactSolverSetup_setRhsSubLastVelocity<4, 1>(
            normalInWorld, angular0Mx, angular1Mx,
            solverSumVelALin, *solverSumVelB->linearVelocity(),
            solverSumVelAAng, solverSumVelBAng,
            rhs, rhs);
    }

    rhs.getComponent<0>().store<1>(&mxJacobian->m_contactPointData[0].m_rhs[0]);
    rhs.getComponent<1>().store<1>(&mxJacobian->m_contactPointData[1].m_rhs[0]);
    rhs.getComponent<2>().store<1>(&mxJacobian->m_contactPointData[2].m_rhs[0]);
    rhs.getComponent<3>().store<1>(&mxJacobian->m_contactPointData[3].m_rhs[0]);

    if (MODE != 3)
    {
        if (manifold->m_manifoldType == 0)
        {
            if (!delayFriction)
            {
                hkVector4f contactAvgPosition = buildConfig->m_contactAvgPosition;
                hkVector4f normal = manifold->m_normal;
                hkSimdFloat32 numPointsSr;
                numPointsSr.setFromInt32(buildConfig->m_numPoints);
                numPointsSr = numPointsSr - hkSimdFloat32::getConstant<HK_QUADREAL_1>();
                hkSimdFloat32 invNum;
                invNum.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(numPointsSr);
                hkVector4f variance;
                variance.setMul(buildConfig->m_M2, invNum);
                hkSimdFloat32 contactRadiusSquared = variance.horizontalAdd<3>();
                contactRadius = contactRadiusSquared.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

                hkSimdFloat32 previousNormalImpulse;
                if (MODE == 0)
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
                    solverInfo, cdCacheForFrictionAndRestitutionOnly, manifold, manifoldCacheBuffer,
                    *buildConfig, mxJacobian, mxJacobianOnPpu, 0,
                    motionA, motionB, contactAvgPosition, contactAvgNormal, contactRadius, previousNormalImpulse);
            }
        }
        else
        {
            header->m_manifoldType = manifold->m_manifoldType;
            mxJacobian->m_maxImpulsePerStep[0] = 0.0f;
            header->m_fractionOfClippedImpulseToApply = 0xff;
            mxJacobian->m_executeLastIterationOnly |= 1;
        }
    }

    if (MODE == 0 || MODE == 1)
    {
        const hknpCollisionFlags combinedBodyFlags = tl->m_modifierManager->getCombinedBodyFlagsSafe(cdBodyA, cdBodyB);
        header->m_enabledModifiers = combinedBodyFlags;
        if (manifold->m_collisionCache && tl->m_modifierManager->isFunctionRegistered(hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP, combinedBodyFlags))
        {
            hkMonitorStream& mStream = hkMonitorStream::getInstance();
            if (mStream.memoryAvailable())
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
                h->m_commandAndMonitor = "StFirePostJacSetup";
                h->setTime();
                mStream.setEnd(reinterpret_cast<char*>(h + 1));
            }
            const hknpModifierManager::ModifierEntries& modifiersPerFunction = tl->m_modifierManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
            for (int uniqueIterator = 0; uniqueIterator < modifiersPerFunction.m_numModifiers; ++uniqueIterator)
            {
                if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.get() & combinedBodyFlags.get())
                {
                    hknpModifier* modifier = modifiersPerFunction.m_entries[uniqueIterator].m_modifier;
                    modifier->postContactJacobianSetup(*tl, solverInfo, cdBodyA, cdBodyB, manifoldCache, manifold, mxJacobian, 0);
                }
            }
            if (mStream.memoryAvailable())
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
                h->m_commandAndMonitor = "StBuildJac";
                h->setTime();
                mStream.setEnd(reinterpret_cast<char*>(h + 1));
            }
        }
    }
}

template <int MODE>
void hknpMxContactSolverSetup::buildContactJacobianForSingleManifold(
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

template void hknpMxContactSolverSetup::buildContactJacobianForSingleManifold<3>(const hknpSimulationThreadContext*, const hknpSolverInfo&, const hknpManifoldCollisionCache*, const hknpManifold*, BuildConfig* __restrict, const hknpCdBody&, const hknpSolverSumVelocity*, const hknpCdBody&, const hknpSolverSumVelocity*, hknpMxContactJacobianBase<1>* __restrict, hknpMxContactJacobianBase<1>* __restrict, int);
}   // namespace ns_hknpMxContactSolverSetup_buildContactJacobianForSingleManifold_3_hknpCdBody
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
