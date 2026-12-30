// Functions of Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpMxContactSolver
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "havok_base.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "hknpCollisionTypes.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hknpContactSolverTemp.h"
#include "types/hknpBodyIdBaseDiscriminant.h"

// @f4 0x1417ab040  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver.cpp:196
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
namespace ns_hknpMxContactSolver_injectJacobian {
#define HKMASKALIGN_SPECIAL_MEMBERS 1
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS 1
#define HK_DISABLE_MATH_CONSTRUCTORS 1
#define HK_DISABLE_OLD_VECTOR4_INTERFACE 1
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION 1
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpMxContactSolver

// Q5: local views of the collision types include the modifier callback and monitor accessors.
struct hknpCollisionFlags : public hkFlags<void, int>
{
    inline hknpCollisionFlags() {}
    inline explicit hknpCollisionFlags(int v) : hkFlags<void, int>(v) {}
};
struct hknpMotionIdBaseDiscriminant {};
struct hknpMotionPropertiesIdDiscriminant {};
struct hknpSolverIdDiscriminant {};

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    inline hknpBodyId() { m_value = InvalidValue; }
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

struct hknpShape;
struct hknpMotionProperties;
struct hknpContactJacobian;
struct hknpManifold;
struct hknpManifoldCollisionCache;
class hknpSimulationThreadContext;
struct hknpCdBodyBase;

// The short body and motion accessors are ours, as are previousPosition, header, oldMax,
// weightedNormal, pointDistance, loadDistance, projection, materialFlags, comAInLoop and the shape key locals.
// We chose the local names inside the inlined helpers unless the PDB identifies them.
// These include linearRecoveryVelocity, normalYzx, n, a, b, momentA, momentB and partial.
// We also chose info, maxPoints, contact, factors, rotationA, rotationB, packed, mass1 and mass2.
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

    inline hknpBodyId getId() const { return m_id; }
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

    inline const hkVector4f& getPreviousStepLinearVelocity() const { return m_previousStepLinearVelocity; }
    inline const hkVector4f& getPreviousStepAngularVelocity() const { return m_previousStepAngularVelocity; }

    inline hknpSolverId getSolverId() const { return m_solverId; }
    inline hkUint8 getCellIndex() const { return m_cellIndex; }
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
    inline hknpBodyId getBodyId() const { return m_body ? m_body->getId() : hknpBodyId(); }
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

    inline float* getImpulsesApplied() { return reinterpret_cast<float*>(this); }

    // Q14: compute the rounded byte strides here for one and two float buffers.
    inline float* getDistanceOffsets(int numContactPoints)
    {
        return hkAddByteOffset(reinterpret_cast<float*>(this), HK_NEXT_MULTIPLE_OF(4, numContactPoints) * 4);
    }

    inline float* getPrevFrameRhs(int numContactPoints)
    {
        return hkAddByteOffset(reinterpret_cast<float*>(this), HK_NEXT_MULTIPLE_OF(4, numContactPoints) * 8);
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
        struct { unsigned char m_edgeWeldingInfo; unsigned char m_propertiesStartOffset; } m_gsk;
        struct { unsigned char m_state; } m_trigger;
        unsigned short m_data16;
    } m_scratch;  // 0x0a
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

    template <typename T>
    __forceinline T* promoteTo(int sizeOfT)
    {
        T* mc = static_cast<T*>(this);
        hkString::memClear16(&mc->m_manifoldSolverInfo, (sizeOfT + 64 - sizeof(hknpGskCollisionCache)) >> 4);
        mc->m_maxImpulse.setMax();
        mc->m_fractionOfClippedImpulseToApply = 0xff;
        mc->m_sizeDiv16 = hkUint8(sizeOfT >> 4);
        mc->m_scratch.m_gsk.m_propertiesStartOffset = hkUint8(sizeOfT >> 4);
        mc->m_propertyOffsets = 0xaaa00;
        return mc;
    }
};

struct hknpManifoldSolverInfo
{
    hkHalf m_frictionRhsMultiplier;
    unsigned char m_manifoldIndex;
    unsigned char m_flags;
};

struct hkBlockStreamBase
{
    struct Stream;
    // Q5: stand-in for the block stream block (32-byte header, then the data area)
    struct Block
    {
        enum
        {
            BLOCK_HEADER_SIZE = 32,
            BLOCK_DATA_SIZE = 4096 - BLOCK_HEADER_SIZE
        };

        unsigned int m_numElementsAndBytesUsed;
        int m_blockIndexInStream;
        Block* m_next;
        hkBlockStreamAllocator* m_allocator;
        Stream* m_blockStream;
        unsigned char m_data[BLOCK_DATA_SIZE];                     // 0x20

        inline void* begin() { return m_data; }
    };

    // Q5: stand-in for the block stream writer (the members this unit touches)
    class Writer
    {
    public:
        inline void* reserve(int numBytes)
        {
            // Q14: return the current slot first when the block has room.
            if (m_currentByteLocation + numBytes <= Block::BLOCK_DATA_SIZE)
            {
                return hkAddByteOffset(m_currentBlock->begin(), m_currentByteLocation);
            }
            return allocateAndAccessNewBlock();
        }

        inline void advance(int numBytes)
        {
            m_currentByteLocation += numBytes;
            m_currentBlockNumElems += 1;
        }

        Stream* m_blockStream;                                       // 0x00
        Block* m_currentBlock;                                     // 0x08
        int m_currentByteLocation;                                 // 0x10
        int m_currentBlockNumElems;                                // 0x14

        hkThreadLocalBlockStreamAllocator* m_tlAllocator;
        hkBool m_finalized;
        int m_accessSize;

    protected:
        void* allocateAndAccessNewBlock();
    };
};

template <int M> struct hknpMxContactJacobianBase;
struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
    hknpManifoldSolverInfo m_manifoldSolverInfo;  // 0x20
    hknpCollisionFlags m_collisionFlags;  // 0x24
    hkBlockStreamBase::Block* m_contactJacobianBlock;  // 0x28
    unsigned short m_contactJacobianOffset;  // 0x30
    hkHalf m_friction;  // 0x32
    hkHalf m_staticFrictionExtra;  // 0x34
    hkHalf m_restitution;  // 0x36
    hkHalf m_maxImpulse;  // 0x38
    unsigned char m_fractionOfClippedImpulseToApply;  // 0x3a
    unsigned char m_numContactPoints;  // 0x3b
    unsigned int m_scratch2;  // 0x3c
    hkVector4f m_integratedFrictionRhs;  // 0x40

    // Q14: take the slot by reference and form the 16-bit offset before publishing the block.
    inline void setContactJacobian(hkBlockStreamBase::Block* block, hknpMxContactJacobianBase<1>* const& jacobian)
    {
        const hkUint16 offset = (hkUint16)((hkUlong)jacobian - (hkUlong)block);
        m_contactJacobianBlock = block;
        m_contactJacobianOffset = offset;
    }

    inline int getPropertiesBufferOffset() const
    {
        return int(m_scratch.m_gsk.m_propertiesStartOffset) << 4;
    }

    // Q14: extract and scale the property nibble together, then round the size separately.
    inline int getPropertyOffset(unsigned char key) const
    {
        return ((m_propertyOffsets >> (key * 4)) & 0xf) * 4;
    }

    inline int getModifierPropertiesSize() const
    {
        int key0Used = m_propertyKeysUsed & 1;
        int sizeIfNotFull = HK_NEXT_MULTIPLE_OF(16, getPropertyOffset(0));
        return sizeIfNotFull * (1 - key0Used) + (key0Used << 6);
    }

    __forceinline int getSolverPropertiesBufferOffset() const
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

    inline int getNumContactPoints() const { return m_numContactPoints; }

    inline float* getDistanceOffsets() const
    {
        return getSolverProperties()->getDistanceOffsets(getNumContactPoints());
    }
};

struct hkcdManifold4
{
    int m_numPoints;  // 0x00
    float m_minimumDistance;  // 0x04
    hkVector4f m_normal;  // 0x10
    hkVector4f m_weldNormal;  // 0x20
    float m_distances[4];  // 0x30
    hkVector4f m_positions[4];  // 0x40

    // Q14: Load one scalar through a reference in the distance helper.
    static inline hkSimdFloat32 loadDistance(const float& d)
    {
        hkSimdFloat32 distance;
        distance.load<1>(&d);
        return distance;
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

namespace
{
// Q14: inline both the null checks and the combination with the global flags.
static __forceinline int _getCombinedBodyFlags(const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB)
{
    // Q14: Combine the body flags and material flags separately. Merge the bodies into the material pair.
    int flags = (bodyA.m_body ? bodyA.m_body->m_flags.get() : 0)
              | (bodyB.m_body ? bodyB.m_body->m_flags.get() : 0);
    int materialFlags = (bodyA.m_material ? bodyA.m_material->m_flags.get() : 0)
                      | (bodyB.m_material ? bodyB.m_material->m_flags.get() : 0);
    materialFlags |= flags;
    return materialFlags;
}
}

class hknpWeldingModifier;
class hknpConstraintSolver;
class hknpCollisionDetector;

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

    ModifierEntries m_modifiersPerFunction[10];                    // 0x000
    hknpWeldingModifier* m_neighborWeldingModifier;                 // 0x550
    hknpWeldingModifier* m_motionWeldingModifier;                   // 0x558
    hknpWeldingModifier* m_triangleWeldingModifier;                 // 0x560
    hknpConstraintSolver* m_constraintSolvers[8];                  // 0x568
    hknpCollisionDetector* m_collisionDetectors[8];                // 0x5a8
    hknpCollisionFilter* m_collisionFilter;                                       // 0x5e8
    hknpCollisionFlags m_globalBodyFlags;                          // 0x5f0

    inline unsigned int isFunctionRegistered(hknpModifier::FunctionType fn, hknpCollisionFlags bodyFlags) const
    {
        return m_modifiersPerFunction[fn].m_allEnablingFlags.get() & bodyFlags.get();
    }

    __forceinline hknpCollisionFlags getCombinedBodyFlagsSafe(const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB) const
    {
        return hknpCollisionFlags(_getCombinedBodyFlags(bodyA, bodyB) | m_globalBodyFlags.get());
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
struct ContactPointData
{
    __declspec(align(16)) hkHalf m_angular[8 * M];  // 0x00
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
    __declspec(align(16)) float m_massChangerData[M];
    hkVector4f m_linear0[M];  // 0x50
    hknpContactJacobianTypes::ContactPointData<M> m_contactPointData[4]; // 0x60
    hknpContactFrictionJacobian m_friction[M];  // 0xe0

    inline void unpackManifoldAngular(int idx, hkMxVectorf<4>* ang0, hkMxVectorf<4>* ang1) const
    {
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(&m_contactPointData[0].m_angular[idx * 8], &ang0->m_vec.v[0], &ang1->m_vec.v[0]);
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(&m_contactPointData[1].m_angular[idx * 8], &ang0->m_vec.v[1], &ang1->m_vec.v[1]);
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(&m_contactPointData[2].m_angular[idx * 8], &ang0->m_vec.v[2], &ang1->m_vec.v[2]);
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(&m_contactPointData[3].m_angular[idx * 8], &ang0->m_vec.v[3], &ang1->m_vec.v[3]);
    }
};

struct hknpMxContactJacobian : public hknpMxContactJacobianBase<1>
{
};

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
extern const hkVector4f hknpContactJacobianSetupLinearErrorRecoveryVelocity;
extern const hkVector4f hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg;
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
            m_time0 = static_cast<unsigned int>(__rdtsc());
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

    inline char* getEnd() const { return m_end.val(); }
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

    // Q14: Inline the four-mode builder and its friction helper. Only the cached build runs here.
    // Q14: Keep the separate restricted builder outputs and build configuration used in the sibling templates.
    template <int MODE>
    static __forceinline void __cdecl _buildContactJacobianForSingleManifold(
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
        int indexOfManifoldInJacobian,
        hknpManifoldCollisionCache* manifoldCache);

};

// The distance helper and its internal names are descriptive.
static inline void __cdecl hknpCalculateCorrectedDistances(
    hkVector4fParameter velocities,
    hkVector4fParameter distance,
    hkVector4f& distanceOffset,
    hkVector4f& prevFrameRhs,
    hkVector4fParameter linearRecoveryVelocity,
    hkSimdFloat32 deltaTime,
    int addToPrevFrameRhs)
{
    // Q14: Pass the scaled recovery velocity by reference. Share one time step by value across both updates.
    hkVector4f maxPen;
    maxPen.setMul(deltaTime, linearRecoveryVelocity);

    const hkVector4f zero = hkVector4f::getConstant<HK_QUADREAL_0>();
    // Q14: Read the recovery factor directly in each branch.

    hkVector4f clampedOffset;
    hkVector4f newPrevRhs;
    if (addToPrevFrameRhs)
    {
        newPrevRhs.setAddMul(prevFrameRhs, velocities, deltaTime);
        clampedOffset.setMul(distanceOffset, hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg);
        clampedOffset.setMin(clampedOffset, maxPen);
    }
    else
    {
        clampedOffset.setMul(distance, hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg);
        clampedOffset.setMin(clampedOffset, maxPen);
        clampedOffset.setMax(zero, clampedOffset);
        newPrevRhs.setZero();
    }

    hkVector4f minPrevRhs;
    minPrevRhs.setMin(newPrevRhs, zero);
    hkVector4f distMinusClamp;
    distMinusClamp.setSub(distance, clampedOffset);
    hkVector4f thresh;
    thresh.setMul(clampedOffset, hkVector4f::getConstant<HK_QUADREAL_2>());
    thresh.add(maxPen);

    hkVector4f distMinusOffset;
    distMinusOffset.setSub(distance, distanceOffset);
    hkVector4f newOff;
    newOff.setAdd(clampedOffset, distanceOffset);
    hkVector4f delta;
    delta.setSub(minPrevRhs, distMinusOffset);
    hkVector4f corr;
    corr.setSub(distMinusOffset, clampedOffset);

    hkVector4fComparison cmp = delta.greater(thresh);
    hkVector4f sel;
    sel.setSelect(cmp, delta, zero);

    hkVector4f negEps;
    negEps.setNeg<4>(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    newOff.sub(sel);
    corr.add(sel);
    newOff.setMax(newOff, distMinusClamp);
    newOff.setMin(newOff, negEps);

    distanceOffset = newOff;
    prevFrameRhs = corr;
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

// src: PC_PDB_2019 0x14191f9e0, 0x141920040, 0x141920850, 0x141920eb0
template <int MODE>
static __forceinline void __cdecl hknpContactSolverSetup_buildFrictionJacobian(
    const hknpSolverInfo& solverInfo,
    const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly,
    const hknpManifold* manifold,
    char* manifoldCacheBuffer,
    const hknpMxContactSolverSetup::BuildConfig& buildConfig,
    hknpMxContactJacobianBase<1>* mxJacobian,
    hknpMxContactJacobianBase<1>* mxJacobianOnPpu,
    int indexOfManifoldInJacobian,
    const hknpMotion& motionA,
    const hknpMotion& motionB,
    const hkVector4f& avgPosition,
    const hkVector4f& avgNormalInWorld,
    const hkSimdFloat32& contactRadius,
    const hkSimdFloat32& previousNormalImpulse)
{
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
                hkSimdFloat32 frictionRhsMultiplier;
                frictionRhsMultiplier.setFromHalf(manifoldCache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
                friction.load<1>(&manifoldCache->m_friction);
                hkSimdFloat32 extraStatic;
                extraStatic.load<1>(&manifoldCache->m_staticFrictionExtra);
                // Q14: combine the static term before scaling by the previous impulse in this branch.
                friction.addMul(extraStatic, frictionRhsMultiplier);
                const hkSimdFloat32 prevImpulsePerStep = hkSimdFloat32::fromFloat(solverInfo.m_invNumSteps) * hkSimdFloat32::fromFloat(solverInfo.m_invNumMicroSteps) * previousNormalImpulse;
                friction.mul(prevImpulsePerStep);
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
            // Q14: Assign gravity with fromFloat after declaring the scalar, then multiply by the substep in place.
            hkSimdFloat32 accPerSubStep;
            accPerSubStep = hkSimdFloat32::fromFloat(solverInfo.m_nominalGravityLength);
            accPerSubStep.mul(solverInfo.m_subStepDeltaTime);
            if (cdCacheForFrictionAndRestitutionOnly)
            {
                friction.load<1>(&cdCacheForFrictionAndRestitutionOnly->m_friction);
            }
            else
            {
                friction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
            }
            accPerSubStep.mul(effMass);
            friction.mul(accPerSubStep);
            manifoldCache = reinterpret_cast<hknpManifoldCollisionCache*>(manifoldCacheBuffer);
        }
        friction.store<1>(frictionJac->m_maxFrictionImpulse);
    }

    // Q14: Form B's center before A's, adding each offset to its world center.
    hkVector4f comB;
    comB.setAdd(manifold->m_comBOffset, motionB.getCenterOfMassInWorld());
    hkVector4f comA;
    comA.setAdd(manifold->m_comAOffset, motionA.getCenterOfMassInWorld());
    // Q14: Copy the normal and minimum distance between the center sums and the first subtraction.
    const hkVector4f normal = manifold->m_normal;
    const hkSimdFloat32 minDistance = manifold->getMinimumDistance();
    // Q14: Store the radius before computing either lever arm.
    contactRadius.store<1>(frictionJac->m_frictionRadius);
    // Q14: Reuse comA for the first difference. Finish A with setAddMul before subtracting B.
    comA.setSub(avgPosition, comA);
    hkVector4f massCenterRelative0;
    massCenterRelative0.setAddMul(comA, normal, minDistance);

    hkVector4f massCenterRelative1;
    massCenterRelative1.setSub(avgPosition, comB);

    // Q14: gather six torque directions and load two aligned triples with an explicit vector stride.
    hkVector4f frictionTorqueDirections[6];
    frictionTorqueDirections[0].setCross(massCenterRelative0, friction0Lin0);
    frictionTorqueDirections[1].setCross(massCenterRelative0, friction1Lin0);
    frictionTorqueDirections[2] = avgNormalInWorld;
    frictionTorqueDirections[3].setCross(friction0Lin0, massCenterRelative1);
    frictionTorqueDirections[4].setCross(friction1Lin0, massCenterRelative1);
    frictionTorqueDirections[5].setNeg<4>(avgNormalInWorld);
    hkMxVectorf<3> mxCrossA;
    hkMxVectorf<3> mxCrossB;
    mxCrossA.load<sizeof(hkVector4f), 4, HK_IO_SIMD_ALIGNED>(reinterpret_cast<const hkFloat32*>(frictionTorqueDirections));
    mxCrossB.load<sizeof(hkVector4f), 4, HK_IO_SIMD_ALIGNED>(reinterpret_cast<const hkFloat32*>(frictionTorqueDirections + 3));

    // Q14: keep separate blocks for the cached update and the other friction modes.
    // The second block belongs to the other modes and never runs here. Removing it breaks the match.
    if (MODE == hknpMxContactSolverSetup::BUILD_USING_CACHE)
    {
        hkMxVectorf<3> angA;
        hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionA), mxCrossA, angA);
        hkMxVectorf<3> angB;
        hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionB), mxCrossB, angB);
        angA.zeroComponent<3>();
        angB.zeroComponent<3>();

        {
            hkMxHalf8<3> frictionAng;
            frictionAng.pack(angA, angB);
            frictionAng.scatter<16>(frictionJac->m_friction0Ang01);
        }

        mxJacobian->m_manifoldData[0].m_frictionEnabled = 1;

        {
            // Q14: Pack the linear pair directly into the Jacobian's half storage.
            hkHalf8Util::pack<HK_ROUND_TRUNCATE, HK_IO_SIMD_ALIGNED>(friction0Lin0, friction1Lin0, frictionJac->m_friction01Lin0);
        }

        // Q14: square both torque vectors before scaling either. Accumulate the diagonal in tA.
        hkMxVectorf<3> tA;
        tA.setMul(angA, angA);
        hkMxVectorf<3> tB;
        tB.setMul(angB, angB);
        tA.mul(hkMxSinglef<3>(invInertia));
        hkVector4f sumInvInertia;
        sumInvInertia.setAdd(invInertia, invInertiaB);
        tB.mul(hkMxSinglef<3>(invInertiaB));
        tA.add(tB);
        tA.m_vec.v[0].setW(sumInvInertia);
        tA.m_vec.v[1].setW(sumInvInertia);
        tA.m_vec.v[2].zeroComponent<3>();
        tA.m_vec.v[2].mul(contactRadius);
        hkVector4f jacDiag;
        tA.horizontalAdd<4>(jacDiag);
        jacDiag.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        hkVector4f frictionEffMass;
        hkVector4f damping;
        damping.setAll(solverInfo.m_damping);
        frictionEffMass.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(damping, jacDiag);

        // Q14: Read the integrated RHS after dividing damping by the diagonal.
        hkVector4f frictionRhs = manifoldCache->m_integratedFrictionRhs;
        hkSimdFloat32 frictionAngularRhs = frictionRhs.getW();
        // Q14: Read both angular and linear velocities directly from the motions in this branch.
        hkVector4f angVelA;
        angVelA._setRotatedDir(buildConfig.m_wRmotionA, motionA.m_previousStepAngularVelocity);
        hkVector4f angVelB;
        angVelB._setRotatedDir(buildConfig.m_wRmotionB, motionB.m_previousStepAngularVelocity);
        // Q14: Reuse the damping vector for the change in velocity.
        damping.setSub(motionA.m_previousStepLinearVelocity, motionB.m_previousStepLinearVelocity);
        // Q14: Accumulate each torque term immediately.
        hkVector4f tmp0;
        tmp0.setCross(angVelA, massCenterRelative0);
        damping.add(tmp0);
        hkVector4f tmp1;
        tmp1.setCross(angVelB, massCenterRelative1);
        damping.sub(tmp1);
        // Q14: Scale the velocity change before reading the multiplier.
        damping.mul(solverInfo.m_deltaTime);
        hkSimdFloat32 frictionRhsMultiplier;
        frictionRhsMultiplier.setFromHalf(manifoldCache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
        frictionRhs.add(damping);
        frictionRhs.mul(frictionRhsMultiplier);
        frictionRhs.subMul(avgNormalInWorld, frictionRhs.dot<3>(avgNormalInWorld));
        const hkSimdFloat32 frictionRhsForSolver0 = frictionRhs.dot<3>(friction0Lin0) * solverInfo.m_frictionRhsFactor;
        const hkSimdFloat32 frictionRhsForSolver1 = frictionRhs.dot<3>(friction1Lin0) * solverInfo.m_frictionRhsFactor;
        // Q14: Subtract the angular velocities after projecting both linear components.
        hkVector4f diffAngularVelocity;
        diffAngularVelocity.setSub(angVelA, angVelB);
        frictionAngularRhs = (frictionAngularRhs + diffAngularVelocity.dot<3>(avgNormalInWorld) * solverInfo.m_deltaTime) * frictionRhsMultiplier;
        // Q14: Update the angular component before scaling its solver RHS.
        frictionRhs.setXYZ_W(frictionRhs, frictionAngularRhs);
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
        hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionA), mxCrossA, angA);
        hkMxVectorf<3> angB;
        hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionB), mxCrossB, angB);
        angA.zeroComponent<3>();
        angB.zeroComponent<3>();

        {
            hkMxHalf8<3> frictionAng;
            frictionAng.pack(angA, angB);
            frictionAng.scatter<16>(frictionJac->m_friction0Ang01);
        }

        mxJacobian->m_manifoldData[0].m_frictionEnabled = 1;

        // Q14: Pack the linear pair directly into the Jacobian's half storage.
        hkHalf8Util::pack<HK_ROUND_TRUNCATE, HK_IO_SIMD_ALIGNED>(friction0Lin0, friction1Lin0, frictionJac->m_friction01Lin0);

        // Q14: square both torque vectors before scaling either. Accumulate the diagonal in tA.
        hkMxVectorf<3> tA;
        tA.setMul(angA, angA);
        hkMxVectorf<3> tB;
        tB.setMul(angB, angB);
        tA.mul(hkMxSinglef<3>(invInertia));
        hkVector4f sumInvInertia;
        sumInvInertia.setAdd(invInertia, invInertiaB);
        tB.mul(hkMxSinglef<3>(invInertiaB));
        tA.add(tB);
        tA.m_vec.v[0].setW(sumInvInertia);
        tA.m_vec.v[1].setW(sumInvInertia);
        tA.m_vec.v[2].zeroComponent<3>();
        tA.m_vec.v[2].mul(contactRadius);
        hkVector4f jacDiag;
        tA.horizontalAdd<4>(jacDiag);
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

// Adapted from the builder at 0x1417b1240. The inline helper name is ours.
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
    int indexOfManifoldInJacobian,
    hknpManifoldCollisionCache* manifoldCache)
{
    if (manifold->m_numPoints == 0)
    {
        return;
    }

    // Q14: Bind the header by reference before using the cache.
    hknpContactJacobianTypes::HeaderData& header = mxJacobian->m_manifoldData[0];
    // Q14: Copy the main-memory cache pointer directly from the manifold, independently of the working cache.
    // Q14: Use the header reference only for the clipped fraction, point count and scalar projection.
    // Write the cache, solver and body IDs, cells, shape keys and link through the Jacobian.
    __declspec(align(16)) char manifoldCacheBuffer[sizeof(hknpManifoldCollisionCache) + 64 + sizeof(hknpContactPointSolverProperties)];
    if (manifoldCache)
    {
        if (MODE == BUILD_USING_CACHE)
        {
            mxJacobian->m_manifoldData[0].m_collisionCacheInMainMemory = manifold->m_collisionCacheInMainMemory;
            // Q14: Set the manifold index through a pointer to the cache solver info.
            hknpManifoldSolverInfo* info = &manifoldCache->m_manifoldSolverInfo;
            info->m_manifoldIndex = 0;
            // Q14: form the mass difference before loading the impulse limit and fraction.
            hkVector4f massDiff;
            massDiff.setSub(manifold->m_invInertiaAndMassFactorA, manifold->m_invInertiaAndMassFactorB);
            // Q14: Convert the cached half directly into the impulse limit.
            hkSimdFloat32 maxImpulse;
            maxImpulse.setFromHalf(manifoldCache->m_maxImpulse);
            // Q14: read the fraction before storing the scalar mass change.
            const hkUint8 fractionOfClippedImpulseToApply = manifoldCache->m_fractionOfClippedImpulseToApply;
            mxJacobian->m_massChangerData[0] = (massDiff.getComponent<3>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>()).getReal();
            maxImpulse.store<1>(&mxJacobian->m_maxImpulsePerStep[0]);
            header.m_fractionOfClippedImpulseToApply = fractionOfClippedImpulseToApply;
        }
    }
    else
    {
        // Q14: clear the aligned temporary cache with a repeated zero vector before promotion.
        hkString::memSet16<sizeof(manifoldCacheBuffer)>(manifoldCacheBuffer, &hkVector4f::getConstant<HK_QUADREAL_0>());
        // Q14: bind the working cache before promoting the temporary block.
        manifoldCache = reinterpret_cast<hknpManifoldCollisionCache*>(manifoldCacheBuffer);
        manifoldCache->promoteTo<hknpManifoldCollisionCache>(sizeof(hknpManifoldCollisionCache));

        if (MODE == BUILD_USING_CACHE || MODE == BUILD_NO_CACHE)
        {
            hkSimdFloat32 maxImpulse;
            hkUint8 fraction;
            if (cdCacheForFrictionAndRestitutionOnly)
            {
                maxImpulse.setFromHalf(cdCacheForFrictionAndRestitutionOnly->m_maxImpulse);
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

    // Q14: copy the normal, then load both inverse inertias before applying the factors.
    const hkVector4f normalInWorld = manifold->m_normal;
    mxJacobian->m_useIncreasedIterations |= manifold->m_useIncreasedIterations;

    // Q14: Bind the two motions together, B first, before reading the count.
    const hknpMotion* motionB = cdBodyB.m_motion;
    const hknpMotion* motionA = cdBodyA.m_motion;
    const int numPoints = manifold->m_numPoints;
    hkVector4f invInertiaA;
    motionA->getInverseInertiaLocal(invInertiaA);
    hkVector4f invInertiaB;
    motionB->getInverseInertiaLocal(invInertiaB);
    invInertiaA.mul(manifold->m_invInertiaAndMassFactorA);
    invInertiaB.mul(manifold->m_invInertiaAndMassFactorB);

    // Q14: Keep the old maximum across the count store and compare it with the stored byte.
    // Q14: Use one reference to read and update the maximum point count.
    hkUint8& maxPoints = mxJacobian->m_maxNumContactPoints;
    const hkUint8 oldMax = maxPoints;
    header.m_numContactPoints = (hkUint8)numPoints;
    maxPoints = hkMath::max2(oldMax, header.m_numContactPoints);

    if (MODE == BUILD_USING_CACHE || MODE == BUILD_NO_CACHE)
    {
        const hknpSolverId solverIdA = motionA->getSolverId();
        const hknpSolverId solverIdB = motionB->getSolverId();
        const hknpBodyId bodyIndexA = cdBodyA.getBodyId();
        const hknpBodyId bodyIndexB = cdBodyB.getBodyId();
        // Q14: Keep B's shape key across both cell loads, then publish B's fields together before A's.
        const hkUint32 shapeKeyB = manifold->m_shapeKeyB;
        const hkUint8 cellIndexA = motionA->getCellIndex();
        const hkUint8 cellIndexB = motionB->getCellIndex();
        const hkUint32 shapeKeyA = manifold->m_shapeKeyA;

        mxJacobian->m_manifoldData[0].m_solverVelIdA = solverIdA.value();
        mxJacobian->m_manifoldData[0].m_solverVelIdB = solverIdB.value();
        mxJacobian->m_manifoldData[0].m_bodyIdA = bodyIndexA;
        mxJacobian->m_manifoldData[0].m_bodyIdB = bodyIndexB;
        mxJacobian->m_manifoldData[0].m_cellIndexB = cellIndexB;
        mxJacobian->m_manifoldData[0].m_shapeKeyB = shapeKeyB;
        mxJacobian->m_manifoldData[0].m_cellIndexA = cellIndexA;
        mxJacobian->m_manifoldData[0].m_shapeKeyA = shapeKeyA;
        mxJacobian->m_manifoldData[0].m_isLinkFlipped = hknpSpaceSplitter::isLinkFlipped(cellIndexA, cellIndexB);
    }

    hkVector4f comA;
    comA.setAdd(motionA->getCenterOfMassInWorld(), manifold->m_comAOffset);
    hkVector4f pos0minusCom;
    pos0minusCom.setSub(manifold->m_positions[0], comA);
    // Q14: Compute the normal projection in a scalar with setDot.
    hkSimdFloat32 projection;
    projection.setDot<3>(pos0minusCom, manifold->m_normal);
    projection.store<1>(&header.m_contactPointMinusComA_DotNormal);

    mxJacobian->m_linear0[0] = normalInWorld;
    hkVector4f jacInvMass;
    hkVector4f deltaRhs;
    deltaRhs.setZero();
    hkVector4f deltaRhsLinOnly;
    if (MODE == BUILD_USING_CACHE)
    {
        hkVector4f deltaLin;
        deltaLin.setSub(motionA->getPreviousStepLinearVelocity(), motionB->getPreviousStepLinearVelocity());
        // Q14: Reuse the projection scalar for the linear velocity.
        projection.setDot<3>(deltaLin, normalInWorld);
        deltaRhsLinOnly.setAll(projection);
    }

    hkBool32 delayFriction = buildConfig->m_mergeFriction;
    for (int i = 0; i < numPoints; i++)
    {
        // Q14: Bind the indexed contact at loop entry, before loading the distance.
        hknpContactJacobianTypes::ContactPointData<1>& contact = mxJacobian->m_contactPointData[i];
        hkMxSinglef<1> nrm;
        // Q14: Bind the distance before broadcasting the normal. Expand it after loading the position.
        // Q14: Use the aligned four-lane load helper to read the weights into a quad before broadcasting the normal.
        const float& pointDistance = manifold->m_distances[i];
        hkQuadFloat32 factors;
        hkVector4_AdvancedInterface::unrollf_load<4, HK_IO_SIMD_ALIGNED>::apply(
            factors, (const hkFloat32*)(hknpMxContactJacobian_vectorMask + 4 - numPoints + i));
        nrm.setVector(normalInWorld);
        hkMxVectorf<1> tmpMul;
        // Q14: Fill the weight lane after the broadcast and multiply with setMul.
        tmpMul.m_vec.v[0].m_quad = factors;
        hkMxVectorf<1> normalInWorldMx;
        normalInWorldMx.setMul(tmpMul, nrm);
        hkMxVectorf<1> position;
        position.load<4>((const hkFloat32*)&manifold->m_positions[i]);
        delayFriction &= hkcdManifold4::loadDistance(pointDistance).isGreater(-hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

        // Q14: take the count before the first-point test and use fromFloat for the first impulse.
        // Q14: share a copy of the weighted normal between the two branches.
        const hkVector4f weightedNormal = normalInWorldMx.getVector<0>();
        const int num = buildConfig->m_numPoints;
        if (num == 1)
        {
            const hkSimdFloat32 previousImpulses = hkSimdFloat32::fromFloat(manifoldCache->getImpulsesApplied()[i]);
            buildConfig->m_contactAvgPosition = position.getVector<0>();
            buildConfig->m_numPoints = 2;
            previousImpulses.store<1>(&buildConfig->m_previousImpulses);
            buildConfig->m_contactAvgNormal = weightedNormal;
        }
        else
        {
            // Q14: load the old mean and second moment together. Use the old mean for the first delta and the update.
            const hkVector4f previousPosition = buildConfig->m_contactAvgPosition;
            hkVector4f m2 = buildConfig->m_M2;
            hkSimdFloat32 previousImpulses;
            previousImpulses.load<1>(&buildConfig->m_previousImpulses);
            // Q14: Load the running impulse total before looking up the cached point impulse.
            hkSimdFloat32 previousImpulses2;
            previousImpulses2.load<1>(&manifoldCache->getImpulsesApplied()[i]);
            // Q14: Copy the running normal and add the weighted normal in place before converting the count.
            hkVector4f previousNormal = buildConfig->m_contactAvgNormal;
            previousNormal.add(weightedNormal);
            hkSimdFloat32 numPointsSr;
            numPointsSr.setFromInt32(num);
            hkSimdFloat32 invNum;
            invNum.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(numPointsSr);

            hkVector4f delta;
            delta.setSub(position.getVector<0>(), previousPosition);
            // Q14: Use the saved count for the reciprocal. Add the impulses after the first position delta.
            previousImpulses.add(previousImpulses2);
            hkVector4f mu;
            mu.setAddMul(previousPosition, delta, invNum);
            hkVector4f delta_1;
            delta_1.setSub(position.getVector<0>(), mu);
            // Q14: Finish both position deltas before updating the count.
            buildConfig->m_numPoints = num + 1;
            buildConfig->m_contactAvgPosition = mu;
            m2.addMul(delta_1, delta);
            buildConfig->m_M2 = m2;
            // Q14: Store the updated normal last, after the second moment and impulse total.
            previousImpulses.store<1>(&buildConfig->m_previousImpulses);
            buildConfig->m_contactAvgNormal = previousNormal;
        }

        // Q14: Form B's center with its motion first and A's with its offset first. Broadcast A then B.
        hkVector4f comB;
        comB.setAdd(motionB->getCenterOfMassInWorld(), manifold->m_comBOffset);
        hkVector4f comAInLoop;
        comAInLoop.setAdd(manifold->m_comAOffset, motionA->getCenterOfMassInWorld());
        hkMxSinglef<1> mxComA, mxComB;
        mxComA.setVector(comAInLoop);
        mxComB.setVector(comB);

        // Q14: Subtract A first so the position survives until B.
        hkMxVectorf<1> massCenterRelative0;
        massCenterRelative0.setSub(position, mxComA);
        hkMxVectorf<1> massCenterRelative1;
        massCenterRelative1.setSub(position, mxComB);

        // Q14: Keep the cyclic permutation of the normal in one vector for both products.
        hkMxVectorf<1> cross0, cross1;
        hkVector4f normalYzx;
        normalYzx.setPermutation<hkVectorPermutation::YZXW>(normalInWorldMx.m_vec.v[0]);
        // Q14: Read the single lanes by reference and write each moment directly to its output lane.
        const hkVector4f& n = normalInWorldMx.getVector<0>();
        const hkVector4f& a = massCenterRelative0.getVector<0>();
        const hkVector4f& b = massCenterRelative1.getVector<0>();
        hkVector4f& momentA = cross0.m_vec.v[0];
        hkVector4f& momentB = cross1.m_vec.v[0];
        // Q14: Expand the two cross products with vector intrinsics. Finish a cross n before n cross b.
        momentA.m_quad = _mm_mul_ps(normalYzx.m_quad, a.m_quad);
        momentA.m_quad = _mm_sub_ps(momentA.m_quad,
            _mm_mul_ps(_mm_shuffle_ps(a.m_quad, a.m_quad, _MM_SHUFFLE(3, 0, 2, 1)), n.m_quad));
        momentA.setPermutation<hkVectorPermutation::YZXW>(momentA);
        momentB.m_quad = _mm_mul_ps(
            _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(3, 0, 2, 1)), n.m_quad);
        momentB.m_quad = _mm_sub_ps(momentB.m_quad, _mm_mul_ps(normalYzx.m_quad, b.m_quad));
        momentB.setPermutation<hkVectorPermutation::YZXW>(momentB);

        // Q14: Bind both rotation matrices by reference before rotating either single lane.
        const hkRotationf& rotationA = buildConfig->m_wRmotionA;
        const hkRotationf& rotationB = buildConfig->m_wRmotionB;
        hkMxVectorf<1> angular0;
        angular0.m_vec.v[0]._setRotatedInverseDir(rotationA, cross0.getVector<0>());
        hkMxVectorf<1> angular1;
        angular1.m_vec.v[0]._setRotatedInverseDir(rotationB, cross1.getVector<0>());
        angular0.zeroComponent<3>();
        angular1.zeroComponent<3>();

        if (MODE == BUILD_USING_CACHE)
        {
            hkMxSinglef<1> lastAng0;
            lastAng0.setVector(motionA->getPreviousStepAngularVelocity());
            hkMxSinglef<1> lastAng1;
            lastAng1.setVector(motionB->getPreviousStepAngularVelocity());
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
        // Q14: Pack both directions in the loop and scatter directly into the bound contact before reducing precision.
        hkMxHalf8<1> packed;
        packed.pack(angular0, angular1);
        packed.scatter<32>(contact.m_angular);

        hkMxHalf8<1>::reducePrecision(angular0);
        hkMxHalf8<1>::reducePrecision(angular1);

        angular0.mul(angular0);
        angular1.mul(angular1);
        hkMxSinglef<1> iia;
        iia.setVector(invInertiaA);
        hkMxSinglef<1> iib;
        iib.setVector(invInertiaB);
        // Q14: sum the inertias between the two angular products.
        angular0.mul(iia);
        hkVector4f sumInvInertia;
        sumInvInertia.setAdd(invInertiaA, invInertiaB);
        hkMxSinglef<1> sumi;
        sumi.setVector(sumInvInertia);
        angular1.mul(iib);
        angular0.add(angular1);

        angular0.setW(sumi);

        hkVector4f vInvMass;
        // Q14: Shuffle the diagonal into vInvMass, then add opposite lanes into a copy of the diagonal.
        vInvMass.setPermutation<hkVectorPermutation::ZWXY>(angular0.m_vec.v[0]);
        hkVector4f partial = angular0.m_vec.v[0];
        partial.add(vInvMass);
        // Q14: Reuse vInvMass for the adjacent swap and add the partial sums to it.
        vInvMass.setPermutation<hkVectorPermutation::YXWZ>(partial);
        vInvMass.add(partial);
        vInvMass.store<1>(&jacInvMass(i));
    }

    hkVector4fComparison numPointsFilter;
    numPointsFilter.set((hkVector4ComparisonMask::Mask)(0xf >> (4 - numPoints)));
    numPointsFilter.setNot(numPointsFilter);
    hkVector4fComparison ignorePoint = jacInvMass.equalZero();
    ignorePoint.setOr(numPointsFilter, ignorePoint);

    hkVector4f effMass;
    hkVector4f damp;
    // Q14: Divide the damping vector by the inverse mass.
    damp.setAll(solverInfo.m_damping);
    effMass.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(damp, jacInvMass);
    effMass.zeroIfTrue(ignorePoint);

    // Q14: store the low lane directly before extracting the other three.
    effMass.store<1>(&mxJacobian->m_contactPointData[0].m_effectiveMass[0]);
    // Q14: Bind the two middle mass outputs by reference and write the outer lanes directly.
    hkFloat32& mass1 = mxJacobian->m_contactPointData[1].m_effectiveMass[0];
    effMass.getComponent<1>().store<1>(&mass1);
    hkFloat32& mass2 = mxJacobian->m_contactPointData[2].m_effectiveMass[0];
    effMass.getComponent<2>().store<1>(&mass2);
    effMass.getComponent<3>().store<1>(&mxJacobian->m_contactPointData[3].m_effectiveMass[0]);

    hkVector4f distances;
    distances.load<4>(manifold->m_distances);
    hkVector4f rhs;
    if (MODE == BUILD_USING_CACHE)
    {
        // Q14: take the two pointers around the surface test and store offsets before the previous RHS.
        float* distanceOffsets = manifoldCache->getDistanceOffsets();
        const int addToPrevFrameRhs = 1 - manifold->m_isNewSurface;
        // Q14: Derive the second buffer directly from this cache after the surface test.
        float* prevFrameRhss = manifoldCache->getSolverProperties()->getPrevFrameRhs(manifoldCache->getNumContactPoints());
        hkVector4f distanceOffset;
        distanceOffset.load<4>(distanceOffsets);
        hkVector4f prevFrameRhs;
        prevFrameRhs.load<4>(prevFrameRhss);
        // Q14: Use the RHS vector for the linear recovery velocity before calculating the corrected RHS.
        rhs.setMul(solverInfo.m_unitScale, hknpContactJacobianSetupLinearErrorRecoveryVelocity);
        hknpCalculateCorrectedDistances(deltaRhs, distances, distanceOffset, prevFrameRhs, rhs, solverInfo.m_deltaTime, addToPrevFrameRhs);
        distanceOffset.store<4>(distanceOffsets);
        prevFrameRhs.store<4>(prevFrameRhss);
        distances = prevFrameRhs;
        rhs.setMul(-solverInfo.m_rhsFactor, distances);
    }
    // Q14: this arm belongs to the other modes of the shared template and never runs here. Removing it breaks the match.
    else if (MODE == REBUILD_WITH_CACHE || MODE == REBUILD_LINEAR_ONLY_WITH_CACHE)
    {
        hkVector4f distanceOffset;
        distanceOffset.load<4>(manifoldCache->getDistanceOffsets());
        hkVector4f updatedRhs;
        updatedRhs.setSub(distances, distanceOffset);
        updatedRhs.mul(-solverInfo.m_rhsFactor);
        const hknpSolverSumVelocity* solverSumVelA = mxJacobian->m_manifoldData[0].m_isLinkFlipped
            ? &solverSumVelBStream[motionA->getSolverId().value()]
            : &solverSumVelAStream[motionA->getSolverId().value()];
        const hknpSolverSumVelocity* solverSumVelB = mxJacobian->m_manifoldData[0].m_isLinkFlipped
            ? &solverSumVelAStream[motionB->getSolverId().value()]
            : &solverSumVelBStream[motionB->getSolverId().value()];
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
                const hkVector4f avgPosition = buildConfig->m_contactAvgPosition;
                const hkVector4f normal = manifold->m_normal;

                hkSimdFloat32 numPointsSr;
                numPointsSr.setFromInt32(buildConfig->m_numPoints);
                numPointsSr = numPointsSr - hkSimdFloat32::getConstant<HK_QUADREAL_1>();
                hkSimdFloat32 invNum;
                invNum.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(numPointsSr);

                // Q14: copy the second moment and scale it in place.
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
        const hknpCollisionFlags combinedBodyFlags = tl->m_modifierManager->getCombinedBodyFlagsSafe(cdBodyA, cdBodyB);
        mxJacobian->m_manifoldData[0].m_enabledModifiers = combinedBodyFlags;

        if (manifold->m_collisionCache &&
            tl->m_modifierManager->isFunctionRegistered(hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP, combinedBodyFlags))
        {
            hkMonitorStream& mStream = hkMonitorStream::getInstance();
            if (mStream.memoryAvailable())
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
                h->m_commandAndMonitor = "StFirePostJacSetup";
                h->setTime();
                mStream.setEnd(reinterpret_cast<char*>(h + 1));
            }
            const hknpModifierManager::ModifierEntries& modifiersPerFunction =
                tl->m_modifierManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
            int uniqueIterator = 0;
            do
            {
                if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.get() & combinedBodyFlags.get())
                {
                    modifiersPerFunction.m_entries[uniqueIterator].m_modifier->postContactJacobianSetup(
                        *tl, solverInfo, cdBodyA, cdBodyB, manifoldCache,
                        manifold, (hknpContactJacobian*)mxJacobian, 0);
                }
            } while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
            if (mStream.memoryAvailable())
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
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

struct hknpCsContactJacWriter : public hkBlockStreamBase::Writer
{
    struct SolveStateInfo
    {
        int totalBytes;
        int maxNumPoints;
    };
    SolveStateInfo m_solveStateInfo;
};

struct __declspec(align(16)) hknpMxJacobianSorter
{
    struct MxJacobianElement
    {
        int m_numJacUsed;
        unsigned int m_usedBodiesHashCode;
        hknpMxContactJacobianBase<1>* m_jacs;
    };

    MxJacobianElement m_mxJacElement[128];
    int m_searchOffset;
    int m_numOpenElements;
    int m_lastSearchHit;
    hknpCsContactJacWriter* m_jacWriter;

    // Each manifold gets a fresh slot and uses index zero.
    // Q14: Pass zero for the unused body hash, as the sorter at 0x1417b7790 ignores it.
    inline int _getJacobianLocation(unsigned int bodyIdsHashCode,
        hknpMxContactJacobianBase<1>** jacOut, hknpMxContactJacobianBase<1>** jacOnPpuOut)
    {
        (void)bodyIdsHashCode;
        hknpMxContactJacobianBase<1>* jacobians = static_cast<hknpMxContactJacobianBase<1>*>(
            m_jacWriter->reserve(sizeof(hknpMxContactJacobian)));
        *jacOut = jacobians;
        *jacOnPpuOut = jacobians;
        m_jacWriter->advance(sizeof(hknpMxContactJacobian));
        return 0;
    }

    inline void hintUsingSameBodies()
    {
        m_searchOffset = m_lastSearchHit + 1;
    }
};

// Q5: the injector layout and member names are inferred from the Mx solver. Its allocation is 0x8e0 bytes.
struct hknpCsContactJacInjector
{
    hknpMxJacobianSorter m_sorter;                                 // 0x000
    hknpMxContactJacobianBase<1>* unk820;                          // 0x820
    hknpMxContactJacobianBase<1>* m_mxJacobian;                    // 0x828
    hknpMxContactJacobianBase<1>* m_mxJacobianOnPpu;               // 0x830
    int m_indexOfManifoldInJacobian;                               // 0x838
    hknpMxContactSolverSetup::BuildConfig m_buildConfig;           // 0x840
};

class hknpContactConstraintSolver
{
public:
    virtual ~hknpContactConstraintSolver();
    unsigned short m_memSizeAndFlags;                              // 0x08
    short m_referenceCount;                                        // 0x0a
};

class hknpMxContactSolver : public hknpContactConstraintSolver
{
public:
    virtual void injectJacobian(hknpCsContactJacInjector* injector, unsigned int hintUsingSameBodiesFlag,
        const hknpSimulationThreadContext* tl, const hknpSolverInfo& solverInfo,
        const hknpManifoldCollisionCache* manifoldCache, const hknpManifold* manifold,
        const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB);
};

// src: PC_PDB_2019 0x1417ab040
void hknpMxContactSolver::injectJacobian(hknpCsContactJacInjector* injector, unsigned int hintUsingSameBodiesFlag,
    const hknpSimulationThreadContext* tl, const hknpSolverInfo& solverInfo,
    const hknpManifoldCollisionCache* manifoldCache, const hknpManifold* manifold,
    const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB)
{
    injector->m_indexOfManifoldInJacobian = injector->m_sorter._getJacobianLocation(
        0, &injector->m_mxJacobian, &injector->m_mxJacobianOnPpu);

    // Q14: Read the Jacobian directly from the injector for both the block link and the builder.
    // Q14: Pass the cache used to link the block straight to the inlined builder.
    hknpManifoldCollisionCache* cache = manifold->m_collisionCache;
    if (cache)
    {
        cache->setContactJacobian(injector->m_sorter.m_jacWriter->m_currentBlock, injector->m_mxJacobian);
    }

    hknpMxContactSolverSetup::_buildContactJacobianForSingleManifold<hknpMxContactSolverSetup::BUILD_USING_CACHE>(
        tl, solverInfo, manifoldCache, manifold, &injector->m_buildConfig,
        cdBodyA, 0, cdBodyB, 0, injector->m_mxJacobian, injector->m_mxJacobianOnPpu,
        injector->m_indexOfManifoldInJacobian, cache);

    if (hintUsingSameBodiesFlag)
    {
        injector->m_sorter.hintUsingSameBodies();
    }
}
}   // namespace ns_hknpMxContactSolver_injectJacobian
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")

// @f4 0x1417b4ac0  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver.inl:779
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace ns_VelocitiesForContactPoints_1_1_calculateAndApplyNormalForces_1_1 {
#define g_vectorfConstants g_vectorfConstants_2
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpMxContactSolver
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

struct hknpContactJacobianTypes {
    struct HeaderData {
        hkUint32 m_solverVelIdA, m_solverVelIdB, m_bodyIdA, m_bodyIdB;
        hkUint32 m_shapeKeyA, m_shapeKeyB;
        hkUint8 m_cellIndexA, m_cellIndexB, m_manifoldType, m_isLinkFlipped;
        hkUint8 m_numContactPoints, m_frictionEnabled, m_fractionOfClippedImpulseToApply, m_padding;
        hkUint32 m_enabledModifiers;
        float m_contactPointMinusComA_DotNormal;
        hknpManifoldCollisionCache *m_collisionCacheInMainMemory;
    };
    template <int N>
    struct __declspec(align(16)) ContactPointData {
        hkHalf m_angular[N][8];
        float m_effectiveMass[N], m_rhs[N];
    };
};
template <int N>
struct hknpMxContactJacobianBase {
    hknpContactJacobianTypes::HeaderData m_manifoldData[N];
    hkUint8 m_disableNegImpulseClip, m_useIncreasedIterations, m_maxNumContactPoints,
        m_executeLastIterationOnly;
    float m_maxImpulsePerStep[N];
    __declspec(align(16)) float m_massChangerData[N];
    hkVector4f m_linear0[N];
    hknpContactJacobianTypes::ContactPointData<N> m_contactPointData[4];

    void unpackContactPointAngular(int contactPointIdx, hkVector4f &angularA, hkVector4f &angularB) const {
        const hkHalf *packed = m_contactPointData[contactPointIdx].m_angular[0];
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(packed, &angularA, &angularB);
    }
};
template <int N, int DynamicB>
struct VelocitiesForContactPoints {
    const hknpMxContactJacobianBase<N> *m_jac;
    int m_jacobianId;
    hknpContactSolverTemp *m_temps;
    hkMxVector<N> m_linear0, m_linearVelocityA, m_angularVelocityA, m_invInertiaA;
    hkMxVector<N> m_linearVelocityB, m_angularVelocityB, m_invInertiaB;
    hkSimdFloat32 m_sumImpulses, m_sumImpulsesUnclipped;

    __forceinline hkSimdFloat32 getLinearDv0ForBatch(int contactPointIdx, hkVector4f &angularA, hkVector4f &angularB) const {
        hkMxVector<N> angularJacA, angularJacB, relativeLinear, spinA, spinB, linear;
        m_jac->unpackContactPointAngular(contactPointIdx, angularA, angularB);
        angularJacA.setVector<0>(angularA);
        angularJacB.setVector<0>(angularB);
        relativeLinear.setSub(m_linearVelocityA, m_linearVelocityB);
        spinB.setMul(angularJacB, m_angularVelocityB);
        spinA.setMul(angularJacA, m_angularVelocityA);
        spinA.add(spinB);
        linear = m_linear0;
        linear.mul(relativeLinear);
        spinA.add(linear);
        hkVector4f relative = spinA.getVector<0>();
        return relative.horizontalAdd<3>();
    }
    __forceinline void clipImpulse(hkSimdFloat32 &impulse) {
        const hknpMxContactJacobianBase<N> *jac = m_jac;
        hkSimdFloat32 sum = m_sumImpulsesUnclipped;
        sum.add(impulse);
        m_sumImpulsesUnclipped = sum;
        hkSimdFloat32 threshold;
        threshold.load<1>(jac->m_maxImpulsePerStep);
        hkVector4fComparison clipped = impulse.greater(threshold);
        if (clipped.anyIsSet()) {
            hkSimdFloat32 fraction =
                hkSimdFloat32::fromInt32(jac->m_manifoldData[0].m_fractionOfClippedImpulseToApply) *
                hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>();
            impulse.setSelect(clipped, fraction * threshold, impulse);
        }
        m_sumImpulses.add(impulse);
    }
    __forceinline void applyImpulseBatch(const hkVector4f &angularA, const hkVector4f &angularB, hkSimdFloat32 impulse) {
        hkMxRealf<N> applied;
        applied.setBroadcast(impulse);
        hkMxVector<N> a, b, massA, massB, jacA, jacB, linearA, linearB, spinA, spinB;
        jacA.setVector<0>(angularA);
        jacB.setVector<0>(angularB);
        a.setMul(applied, m_invInertiaA);
        b.setMul(applied, m_invInertiaB);
        massA.setScalarBroadcast<3>(a);
        massB.setScalarBroadcast<3>(b);
        linearA.setMul(massA, m_linear0);
        linearB.setMul(massB, m_linear0);
        spinA.setMul(a, jacA);
        spinB.setMul(b, jacB);
        m_linearVelocityA.add(linearA);
        m_linearVelocityB.sub(linearB);
        m_angularVelocityA.add(spinA);
        m_angularVelocityB.add(spinB);
    }
    template <int Filter, int Track>
    void calculateAndApplyNormalForces(int contactPointIdx, const hkVector4fComparison *__restrict filter,
                                       hkVector4f *__restrict maxDv);
};

// src: PC_PDB_2019 0x1417b4ac0
template <>
template <>
void VelocitiesForContactPoints<1, 1>::calculateAndApplyNormalForces<1, 1>(
    int contactPointIdx, const hkVector4fComparison *__restrict filter, hkVector4f *__restrict maxDv) {
    hkVector4f angularA, angularB;
    hkSimdFloat32 rhs, impulseApplied, maxcheck;
    hkSimdFloat32 dv = getLinearDv0ForBatch(contactPointIdx, angularA, angularB);
    rhs.load<1>(m_jac->m_contactPointData[contactPointIdx].m_rhs);
    rhs.sub(dv);
    impulseApplied.load<1>(m_temps->m_impulseApplied[contactPointIdx]);
    maxcheck.setMax(rhs, impulseApplied);
    if (maxcheck.isGreaterZero()) {
        hkVector4f dv;
        dv.setAll(rhs);
        maxDv->setMax(*maxDv, dv);
        hkVector4fComparison disableClip;
        disableClip.set(static_cast<hkVector4ComparisonMask::Mask>(-m_jac->m_disableNegImpulseClip & 15));
        hkSimdFloat32 lower, effMass, impulse;
        lower.setSelect(disableClip, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), -impulseApplied);
        effMass.load<1>(m_jac->m_contactPointData[contactPointIdx].m_effectiveMass);
        impulse.setMax(lower, effMass * rhs);
        clipImpulse(impulse);
        applyImpulseBatch(angularA, angularB, impulse);
        (impulseApplied + impulse).store<1>(m_temps->m_impulseApplied[contactPointIdx]);
    }
}
}   // namespace ns_VelocitiesForContactPoints_1_1_calculateAndApplyNormalForces_1_1
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
