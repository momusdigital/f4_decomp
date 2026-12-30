// src: PC_PDB_2019 0x1417b1240 (hknpMxContactSolverSetup::_buildContactJacobianForSingleManifold<0>)
// Sets up the contact Jacobian of one contact manifold: masses, right hand sides and angular parts of its points, then its friction part.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_MASKTOCMP_F
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpMxContactSolver
#endif
#include "hknpSolverInfo.h"
#include "shared/hkBlockStreamBase.h"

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


struct hknpBodyIdBaseDiscriminant {};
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

// src: PC_PDB_2019
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    __forceinline hknpBodyId() : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(InvalidValue) {}
    explicit __forceinline hknpBodyId(int value) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(value) {}
};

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
struct hkPackedUnitVector8 { unsigned int m_packed; };

namespace hkcdGsk
{
    struct Cache
    {
        unsigned char m_vertexIds[4];
        unsigned char m_dimAb;
    };
}

class hknpBodyQuality
{
public:
    enum FlagsEnum {};
    int m_priority;
    hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> m_supportedFlags;
    hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> m_requestedFlags;
    float m_contactCachingRelativeMovementThreshold;
};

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

class hknpBody
{
public:
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    unsigned char m_aabb[0x10];
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    unsigned char m_qualityId;
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    unsigned short m_motionToBodyRotation[4];
    hkUint64 m_userData;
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

    // Q14: a second way to read the linear velocity, in place; getLinearVelocity copies the same vector.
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
        const hkSimdFloat32 y = packed.getComponent<1>();
        const hkSimdFloat32 z = packed.getComponent<2>();
        packed.store<1>(&rows[0](column));
        y.store<1>(&rows[1](column));
        z.store<1>(&rows[2](column));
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
                hknpMxContactJacobianPacking::pack<HK_ROUND_TRUNCATE>(angular0.m_vec.v[i], angular1.m_vec.v[i], reinterpret_cast<hkVector4f*>(m_contactPointData[contactIdx + i].m_angular), manifoldIdx);
            }
        }
    }

    __forceinline void unpackManifoldAngular(int manifoldIdx, hkMxVector<4>* angular0, hkMxVector<4>* angular1) const
    {
        if (N == 1)
        {
            // Q14: each call has local names for its three arguments; passing them directly would say the same.
            { const hkHalf* __restrict packed = m_contactPointData[0].m_angular[manifoldIdx]; hkVector4f* __restrict v0 = &angular0->m_vec.v[0]; hkVector4f* __restrict v1 = &angular1->m_vec.v[0]; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(packed, v0, v1); }
            { const hkHalf* __restrict packed = m_contactPointData[1].m_angular[manifoldIdx]; hkVector4f* __restrict v0 = &angular0->m_vec.v[1]; hkVector4f* __restrict v1 = &angular1->m_vec.v[1]; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(packed, v0, v1); }
            { const hkHalf* __restrict packed = m_contactPointData[2].m_angular[manifoldIdx]; hkVector4f* __restrict v0 = &angular0->m_vec.v[2]; hkVector4f* __restrict v1 = &angular1->m_vec.v[2]; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(packed, v0, v1); }
            { const hkHalf* __restrict packed = m_contactPointData[3].m_angular[manifoldIdx]; hkVector4f* __restrict v0 = &angular0->m_vec.v[3]; hkVector4f* __restrict v1 = &angular1->m_vec.v[3]; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(packed, v0, v1); }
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
extern const hkVector4f hknpMxContactJacobian_filterVirtMassMask[8];
extern const hkVector4f hknpContactJacobianSetupLinearErrorRecoveryVelocity;
extern const hkVector4f hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg;

// src: PC_PDB_2019 0x14191f7e0 (hknpMxContactSolverSetup.inl)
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
    // Q14: a copy of the offset; using distanceOffset directly would say the same.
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
// Builds the friction part of the Jacobian at the average contact point. mxJacobianOnPpu and indexOfManifoldInJacobian are parameters of the original function; it does not use them.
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

    hkVector4f frictionRhs = manifoldCache->m_integratedFrictionRhs;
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
    hkVector4f t;
    t.setMul(frictionRhs.dot<3>(avgNormalInWorld), avgNormalInWorld);
    frictionRhs.sub(t);
    const hkSimdFloat32 frictionRhsForSolver0 = frictionRhs.dot<3>(friction0Lin0) * solverInfo.m_frictionRhsFactor;
    const hkSimdFloat32 frictionRhsForSolver1 = frictionRhs.dot<3>(friction1Lin0) * solverInfo.m_frictionRhsFactor;
    if (MODE == 0)
    {
        frictionAngularRhs.addMul(diffAngularVelocity.dot<3>(avgNormalInWorld), solverInfo.m_deltaTime);
        frictionAngularRhs.mul(frictionRhsMultiplier);
        frictionRhs.setXYZ_W(frictionRhs, frictionAngularRhs);
    }
    const hkSimdFloat32 frictionRhsForSolver2 = frictionAngularRhs * solverInfo.m_frictionRhsFactor;
    frictionEffMass.store<3>(frictionJac->m_frictionEffMass);
    frictionRhsForSolver0.store<1>(&frictionJac->m_frictionRhs[0]);
    frictionRhsForSolver1.store<1>(&frictionJac->m_frictionRhs[1]);
    frictionRhsForSolver2.store<1>(&frictionJac->m_frictionRhs[2]);
    if (MODE == 0)
    {
        manifoldCache->m_integratedFrictionRhs = frictionRhs;
    }
}

// src: PC_PDB_2019 0x1417b1240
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
    if (MODE != 3)
    {
        contactRadius.setZero();
    }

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
        const hknpBodyId bodyIndexB = cdBodyB.m_body ? cdBodyB.m_body->m_id : hknpBodyId();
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
                const hkVector4f& point0 = manifold->m_positions[0];
                const hkVector4f& point1 = manifold->m_positions[1];
                const hkVector4f& point2 = manifold->m_positions[2];
                const hkVector4f& point3 = manifold->m_positions[3];

                if (MODE != 3)
                {
                    hkSimdFloat32 minDistance = weight0 * manifold->getDistance(0);
                    minDistance.setMin(minDistance, weight1 * manifold->getDistance(1));
                    minDistance.setMin(minDistance, weight2 * manifold->getDistance(2));
                    minDistance.setMin(minDistance, weight3 * manifold->getDistance(3));
                    delayFriction &= minDistance.isGreater(-hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
                }

                hkVector4f center;
                center.setMul(weight0, point0);
                center.addMul(weight1, point1);
                center.addMul(weight2, point2);
                center.addMul(weight3, point3);
                const hkSimdFloat32 numAdded = hkSimdFloat32::fromInt32(numPoints);
                hkSimdFloat32 invNumAdded;
                invNumAdded.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(numAdded);
                center.mul(invNumAdded);

                hkVector4f offset0;
                offset0.setSub(point0, center);
                hkVector4f offset1;
                offset1.setSub(point1, center);
                hkVector4f offset2;
                offset2.setSub(point2, center);
                hkVector4f offset3;
                offset3.setSub(point3, center);
                const hkSimdFloat32 distanceSqr0 = weight0 * offset0.lengthSquared<3>();
                const hkSimdFloat32 distanceSqr1 = weight1 * offset1.lengthSquared<3>();
                const hkSimdFloat32 distanceSqr2 = weight2 * offset2.lengthSquared<3>();
                const hkSimdFloat32 distanceSqr3 = weight3 * offset3.lengthSquared<3>();
                const hkSimdFloat32 sumSqr = distanceSqr0 + distanceSqr1 + distanceSqr2 + distanceSqr3;

                // merge with the points that are averaged already
                const hkSimdFloat32 numPrevious = hkSimdFloat32::fromInt32(buildConfig->m_numPoints - 1);
                const hkSimdFloat32 numPointsSr = numPrevious + numAdded;
                hkSimdFloat32 invNum;
                invNum.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(numPointsSr);
                hkVector4f delta;
                delta.setSub(center, buildConfig->m_contactAvgPosition);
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
                previousNormal.addMul(numAdded, normalInWorld);

                buildConfig->m_numPoints += numPoints;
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
            // Q14: a copy of the distances; passing them directly would say the same.
            const hkVector4f distIn = distances;
            hknpCalculateCorrectedDistances(deltaRhs, distIn, distanceOffset, prevFrameRhs, &solverInfo, 1 - manifold->m_isNewSurface);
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
                solverSumVelALin, *solverSumVelB->linearVelocity(),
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
                hkVector4f contactAvgNormal = buildConfig->m_contactAvgNormal;	// Q14: this first value is not used; it is computed below.
                {	// Q14: a block of its own; how the original groups these statements is not known
                    hkVector4f normal = manifold->m_normal;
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
                    contactAvgNormal.setMul(buildConfig->m_contactAvgNormal, sqrLength.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>());
                    contactAvgNormal.setSelect(isConflictingNormal, normal, contactAvgNormal);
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

template void hknpMxContactSolverSetup::_buildContactJacobianForSingleManifold<0>(
    const hknpSimulationThreadContext*, const hknpSolverInfo&, const hknpManifoldCollisionCache*, const hknpManifold*,
    BuildConfig* __restrict, const hknpCdBodyBase&, const hknpSolverSumVelocity*, const hknpCdBodyBase&, const hknpSolverSumVelocity*,
    hknpMxContactJacobianBase<1>* __restrict, hknpMxContactJacobianBase<1>* __restrict, int);
