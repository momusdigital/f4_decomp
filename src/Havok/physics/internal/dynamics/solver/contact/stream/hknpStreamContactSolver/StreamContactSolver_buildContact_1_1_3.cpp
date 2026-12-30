// Q14: Body B is static in this instance (second template argument 1), so the STATIC_B == 0 arms in the shared helpers
// never run here and the compiler removes them. Dropping any one of them breaks the match, so they stay. The PDB lists
// <0> instances of most of these helpers. The arms' contents come from the matched sibling 0x1416c1930, where they run.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"

extern const float real_5f7ffff0;

// Q14: Local type declarations cover the fields used here. Keep the scalar solver ID and body flags.
// Our helper names are calcLinEffMass and calcAngEffMass (the PDB has calcEffMass for both) and the el0 to el3 bodies.
// Our local names are dynamicStatic, pure, ja1, centerA, centerB, multiplier, impulsePerStep, tan0, tan1, twist,
// squared, invN, numPoints, linear0, linear1, angularA0, angularA1, lin, linA, angA and angB.

struct hknpBodyIdBaseDiscriminant
{
};

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

// src: PC_PDB_2019 (hknpcollisionflags.h)
struct hknpCollisionFlags : public hkFlags<void, int>
{
    __forceinline hknpCollisionFlags() {}

    __forceinline explicit hknpCollisionFlags(const int& f) : hkFlags<void, int>(f) {}
};

// src: PC_PDB_2019 hknpBody (members up to the id)
struct hknpShape;

struct hknpBody
{
    hkTransformf m_transform;           // 0x00
    hknpCollisionFlags m_flags;         // 0x40
    unsigned int m_collisionFilterInfo; // 0x44
    const hknpShape* m_shape;           // 0x48
    hkAabb16 m_aabb;                    // 0x50
    hknpBodyId m_id;                    // 0x60
};

// src: PC_PDB_2019 hknpMotion
struct hknpMotion
{
    hkVector4f m_centerOfMassAndMassFactor;        // 0x00
    hkQuaternionf m_orientation;                   // 0x10
    hkHalf m_inverseInertia[4];                    // 0x20
    hknpBodyId m_firstAttachedBodyId;              // 0x28
    unsigned int m_solverId;                       // 0x2c
    hkHalf m_linearVelocityCage[3];                // 0x30
    hkHalf m_integrationFactor;                    // 0x36
    unsigned short m_motionPropertiesId;           // 0x38
    hkHalf m_maxLinearAccelerationDistancePerStep; // 0x3a
    hkHalf m_maxRotationToPreventTunneling;        // 0x3c
    unsigned char m_cellIndex;                     // 0x3e
    unsigned char m_spaceSplitterWeight;           // 0x3f
    hkVector4f m_linearVelocity;                   // 0x40
    hkVector4f m_angularVelocity;                  // 0x50
    hkVector4f m_previousStepLinearVelocity;       // 0x60
    hkVector4f m_previousStepAngularVelocity;      // 0x70
};

struct hknpBodyQuality;
struct hknpMaterial;
struct hknpManifoldCollisionCache;

struct hknpCdBodyBase
{
    const hknpBody* m_body;           // 0x00
    const hknpBodyQuality* m_quality; // 0x08
    const hknpMotion* m_motion;       // 0x10
    const hknpShape* m_rootShape;     // 0x18
    const hknpMaterial* m_material;   // 0x20
    unsigned int m_shapeKey;          // 0x28
};

// src: PC_PDB_2019 hknpManifold
// Q14: Flatten hkcdManifold4 and hknpPaddedManifold<0> so the solver reads their fields directly.
struct hknpManifold
{
    int m_numPoints;           // 0x00
    float m_minimumDistance;   // 0x04
    hkVector4f m_normal;       // 0x10
    hkVector4f m_weldNormal;   // 0x20
    float m_distances[4];      // 0x30
    hkVector4f m_positions[4]; // 0x40
    hkVector4f m_gskPosition;  // 0x80
    // Q14: Read the byte storage of the manifold type.
    unsigned char m_manifoldType;                             // 0x90
    unsigned char m_useIncreasedIterations;                   // 0x91
    unsigned char m_isNewSurface;                             // 0x92
    unsigned char m_isNewManifold;                            // 0x93
    int m_numVerticesOfQuad;                                  // 0x94
    const hknpMaterial* m_materialB;                          // 0x98
    unsigned int m_shapeKeyA;                                 // 0xa0
    unsigned int m_shapeKeyB;                                 // 0xa4
    hknpManifoldCollisionCache* m_collisionCache;             // 0xa8
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory; // 0xb0
    hkVector4f m_comAOffset;                                  // 0xc0
    hkVector4f m_comBOffset;                                  // 0xd0
    hkVector4f m_invInertiaAndMassFactorA;                    // 0xe0
    hkVector4f m_invInertiaAndMassFactorB;                    // 0xf0

    __forceinline const hkSimdFloat32 getDistance(int i) const
    {
        hkSimdFloat32 d;
        d.load<1>(&m_distances[i]);
        return d;
    }
};

class hknpSimulationThreadContext;

struct hknpContactJacobian;
struct hknpCdBody;
class hknpModifierSharedData;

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

// src: PC_PDB_2019 0x140635b40
class hknpModifier
{
  public:
    enum FunctionType
    {
        FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 2
    };

    struct ManifoldCreatedCallbackInput
    {
        hknpManifoldCollisionCache* m_collisionCache;             // 0x0
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory; // 0x8
        hknpManifold* m_manifold;                                 // 0x10
    };

    virtual ~hknpModifier();
    virtual int getEnabledFunctions() = 0;
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext& tl,
                                         const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA,
                                         const hknpCdBody& cdBodyB, ManifoldCreatedCallbackInput* info);
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext& tl,
                                         const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA,
                                         const hknpCdBody& cdBodyB, hknpManifold* manifold);
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext& tl,
                                           const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA,
                                           const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* cache,
                                           hknpCollisionCacheDestructReason::Enum reason);
    // src: PC_PDB_2019 0x140635b40
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext& tl, const hknpSolverInfo& si,
                                          const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
                                          const hknpManifoldCollisionCache* cache, const hknpManifold* manifold,
                                          hknpContactJacobian* jacobian, int mxJacIdx);
};

// src: PC_PDB_2019 (hknpmodifiermanager.h)
class hknpModifierManager
{
  public:
    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags; // 0x00
        hknpModifier* m_modifier;           // 0x08
    };

    struct ModifierEntries
    {
        int m_allEnablingFlags;     // 0x00
        int m_numModifiers;         // 0x04
        ModifierEntry m_entries[8]; // 0x08
    };

    // src: PC_PDB_2019 0x1416d5d80
    __forceinline hkUint32 isFunctionRegistered(hknpModifier::FunctionType functionType,
                                                hknpCollisionFlags filter) const
    {
        return m_modifiersPerFunction[functionType].m_allEnablingFlags & filter.get();
    }

    ModifierEntries m_modifiersPerFunction[10]; // 0x00
};

class hknpWorld;
class hknpMotionProperties;

// src: PC_PDB_2019 hknpSimulationThreadContext (first members)
class hknpSimulationThreadContext
{
  public:
    hkPadSpu<hknpWorld*> m_world;                             // 0x00
    hkPadSpu<const hknpBodyQuality*> m_qualities;             // 0x08
    hkPadSpu<unsigned int> m_numQualities;                    // 0x10
    hkPadSpu<const hknpMaterial*> m_materials;                // 0x18
    hkPadSpu<unsigned int> m_numMaterials;                    // 0x20
    hkPadSpu<const hknpMotionProperties*> m_motionProperties; // 0x28
    hkPadSpu<hknpModifierManager*> m_modifierManager;         // 0x30
};

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace hknpStreamContactSolverTypes
{
    struct BuildConfig
    {
        hkVector4f m_comA;                       // 0x00
        hkVector4f m_comB;                       // 0x10
        hkRotationf m_orientA;                   // 0x20
        hkRotationf m_orientB;                   // 0x50
        hkSimdFloat32 m_linearRecoveryVel;       // 0x80
        hkSimdFloat32 m_exponentialRecoveryVel;  // 0x90
        hkHalf m_maxImpulse;                     // 0xa0
        hkUint8 m_clipImpulseFraction;           // 0xa2
        hkHalf m_friction;                       // 0xa4
        hkHalf m_staticFrictionExtra;            // 0xa6
        hkHalf m_frictionRhsMultiplier;          // 0xa8
        hknpCollisionFlags m_bodyFlags;          // 0xac
        hkUint16 m_qualityFlags;                 // 0xb0
        const hknpModifierManager* m_modManager; // 0xb8
        const hknpSimulationThreadContext* m_tc; // 0xc0
    };

    struct BuildState
    {
        bool m_enable;           // 0x00
        int m_numSamples;        // 0x04
        float m_sumImpulses;     // 0x08
        hkVector4f m_applNormal; // 0x10
        hkVector4f m_applPoint;  // 0x20
        hkVector4f m_M2;         // 0x30
    };

    struct ConstraintState
    {
        hkVector4f m_invInertiaA;            // 0x00
        hkVector4f m_invInertiaB;            // 0x10
        hkVector4f* m_integratedFrictionRhs; // 0x20
        float* m_distanceOffsets;            // 0x28
        float* m_prevFrameRhss;              // 0x30
        float* m_appliedImpulses;            // 0x38
    };

    struct JacModHdr
    {
        unsigned int m_bodyFlags;
        unsigned char m_modTypes;
        unsigned char m_pad1[11];
    };

    struct JacModSurfaceVel
    {
        hkVector4f m_deltaRhs;
    };

    struct JacModInertiaFactor
    {
        hkHalf m_inertiaFactorA[4];
        hkHalf m_inertiaFactorB[4];
    };

    struct JacModMfoldData
    {
        unsigned int m_shapeKeyA;
        unsigned int m_shapeKeyB;
        unsigned int m_pad[2];
    };
} // namespace hknpStreamContactSolverTypes

class hkp1Lin2AngJacobian
{
  public:
    // Q14: stand-in bodies for the Havok jacobian accessors (w components carry the solver scalars)
    __forceinline void setRHS(hkSimdFloat32Parameter rhs) { m_linear0.setW(rhs); }

    __forceinline void setEffMass(hkSimdFloat32Parameter effMass) { m_angular[0].setW(effMass); }

    __forceinline const hkSimdFloat32 getEffMassSr() const { return m_angular[0].getW(); }

    __forceinline void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setW(v); }

    hkVector4f m_linear0;    // 0x00
    hkVector4f m_angular[2]; // 0x10
};

class hkp2AngJacobian
{
  public:
    // Q14: stand-in bodies for the Havok jacobian accessors
    __forceinline void setEffMass(hkSimdFloat32Parameter effMass) { m_angular[0].setW(effMass); }

    __forceinline void setAngularRhs(hkSimdFloat32Parameter rhs) { m_angular[1].setXYZ_W(m_angular[1], rhs); }

    hkVector4f m_angular[2]; // 0x00
};

struct hknpStreamContactJacobianUtil
{
    static __forceinline int getJacModSize(unsigned char t)
    {
        return sizeof(hknpStreamContactSolverTypes::JacModHdr) +
               ((t & 1) ? sizeof(hknpStreamContactSolverTypes::JacModInertiaFactor) : 0) +
               ((t & 2) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0) +
               ((t & 0x1c) ? sizeof(hknpStreamContactSolverTypes::JacModMfoldData) : 0);
    }

    // src: PC_PDB_2019 0x1416b2a50
    static __forceinline hknpStreamContactSolverTypes::JacModSurfaceVel* getJacModSurfaceVel(
        const hknpStreamContactSolverTypes::JacModHdr* hdr)
    {
        const unsigned char t = hdr->m_modTypes;
        const int offset = (t ? sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0);
        return (hknpStreamContactSolverTypes::JacModSurfaceVel*)((char*)hdr + offset);
    }

    static __forceinline hknpStreamContactSolverTypes::JacModInertiaFactor* getJacModInertiaFactor(
        const hknpStreamContactSolverTypes::JacModHdr* hdr)
    {
        const unsigned char t = hdr->m_modTypes;
        const int offset = (t ? sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0) +
                           ((t & 2) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0);
        return (hknpStreamContactSolverTypes::JacModInertiaFactor*)((char*)hdr + offset);
    }

    // src: PC_PDB_2019 0x1416b2aa0
    static __forceinline hknpStreamContactSolverTypes::JacModMfoldData* getJacModMfoldData(
        const hknpStreamContactSolverTypes::JacModHdr* hdr)
    {
        const unsigned char t = hdr->m_modTypes;
        const int offset = (t ? sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0) +
                           ((t & 2) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0) +
                           ((t & 1) ? sizeof(hknpStreamContactSolverTypes::JacModInertiaFactor) : 0);
        return (hknpStreamContactSolverTypes::JacModMfoldData*)((char*)hdr + offset);
    }
};

class hknpCsContactJacWriter;

namespace StreamContactSolver
{
    // Header flags follow the sibling writer specialization. MODIFIER_FUNC_MASK is our combined mask.
    enum JacHeaderType
    {
        JH_DYNAMIC_STATIC = 1,
        JH_PURE = 8
    };

    enum JacHeaderFlags
    {
        JH_IS_LINK_FLIPPED = 1,
        JH_CONVERGE = 2,
        JH_ENABLE_STICKY = 4
    };

    enum ModifierType
    {
        MODIFIER_MASSCHANGER = 1,
        MODIFIER_SURFACEVEL = 2,
        MODIFIER_FUNC_MASK = 0x1c
    };

    struct JacAngular
    {
        // Q14: stand-in bodies for the jacobian accessors
        __forceinline void setEffMass(hkSimdFloat32Parameter effMass) { m_angular[0].setXYZ_W(m_angular[0], effMass); }

        __forceinline void setRhs(hkSimdFloat32Parameter rhs) { m_angular[1].setXYZ_W(m_angular[1], rhs); }

        hkVector4f m_angular[2];
    };

    struct Jac3dFriction
    {
        hkp1Lin2AngJacobian m_jacDir0; // 0x00
        hkp1Lin2AngJacobian m_jacDir1; // 0x30
        hkp2AngJacobian m_jacAng;      // 0x60
        float m_invJac01;              // 0x80
        float m_maxImpulse;            // 0x84
        float m_contactRadius;         // 0x88
        float m_iterativeFriction;     // 0x8c
    };

    // src: PC_PDB_2019 StreamContactSolver::WriterHelper<3>
    template <int N> struct WriterHelper;
    template <> struct WriterHelper<3>
    {
        // Q14: Reserve bytes on one cursor and advance the other by whole records.
        template <typename T> __forceinline T* reserve(int bytes = sizeof(T))
        {
            m_reserved += bytes;
            return reinterpret_cast<T*>(m_current);
        }

        template <typename T> __forceinline void advance() { m_current += sizeof(T); }

        // Q14: Update the reservation cursor directly for a batch.
        template <typename T> __forceinline T* reserveBatch(int count)
        {
            m_reserved += count * sizeof(T);
            return reinterpret_cast<T*>(m_current);
        }

        template <typename T> __forceinline void advanceBatch(int count)
        {
            m_current += count * sizeof(T);
        }

        char* m_buffer;
        char* m_current;
        char* m_reserved;
        int m_fullSize;
        hknpCsContactJacWriter* m_writer;
    };

    // Q14: stand-in bodies for the solver's inline helpers, written from the instruction sequence
    __forceinline const hkSimdFloat32 el0(hkVector4fParameter v)
    {
        return v.getComponent<0>();
    }

    __forceinline const hkSimdFloat32 el1(hkVector4fParameter v)
    {
        return v.getComponent<1>();
    }

    __forceinline const hkSimdFloat32 el2(hkVector4fParameter v)
    {
        return v.getComponent<2>();
    }

    __forceinline const hkSimdFloat32 el3(hkVector4fParameter v)
    {
        return v.getComponent<3>();
    }

    template <int STATIC_B>
    __forceinline void calcLinEffMass(const hkVector4f& jacA, const hkVector4f& invInertiaA, const hkVector4f& jacB,
                                      const hkVector4f& invInertiaB, const hkSimdFloat32& effMassFactor,
                                      hkSimdFloat32& jacEffm)
    {
        hkVector4f effm, invMass;
        hkVector4f a;
        a.setMul(jacA, jacA);
        a.zeroComponent<3>();
        if (STATIC_B == 0)
        {
            hkVector4f b;
            b.setMul(jacB, jacB);
            b.zeroComponent<3>();
            b.mul(invInertiaB);
            effm.setMul(a, invInertiaA);
            effm.add(b);
            invMass.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm.setMul(a, invInertiaA);
            invMass = invInertiaA;
        }
        effm.setW(invMass);
        jacEffm.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effMassFactor, effm.horizontalAdd<4>());
    }

    template <int STATIC_B>
    __forceinline void calcLinearJac(const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
                                     const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
                                     const hkVector4f& position, const hkVector4f& direction,
                                     const hkSimdFloat32& effmFactor, hkVector4f* __restrict jacAngA,
                                     hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
    {
        hkVector4f angAxisAL, angAxisBL;
        hkVector4f armA;
        armA.setSub(position, comA);
        hkVector4f armB;
        armB.setSub(position, comB);
        hkVector4f angAxisA;
        angAxisA.setCross(armA, direction);
        hkVector4f angAxisB;
        angAxisB.setCross(direction, armB);
        angAxisAL._setRotatedInverseDir(orientA, angAxisA);
        if (STATIC_B == 0)
        {
            angAxisBL._setRotatedInverseDir(orientB, angAxisB);
        }
        else
        {
            angAxisBL.setZero();
        }
        // Q14: Store each full axis before computing its effective mass.
        angAxisAL.store<4>(reinterpret_cast<hkReal*>(jacAngA));
        angAxisBL.store<4>(reinterpret_cast<hkReal*>(jacAngB));
        calcLinEffMass<STATIC_B>(angAxisAL, invInertiaA, angAxisBL, invInertiaB, effmFactor, jacEffm);
    }

    template <int STATIC_B, typename JAC>
    __forceinline void buildPairEffMass(const hkVector4f& invInertiaA, const hkVector4f& invInertiaB,
                                        const hkSimdFloat32& effMassFactor, JAC* __restrict jac0, JAC* __restrict jac1)
    {
        hkVector4f angA0;
        angA0.setMul(jac0->m_angular[0], jac0->m_angular[0]);
        angA0.zeroComponent<3>();
        angA0.mul(invInertiaA);
        hkVector4f angA1;
        angA1.setMul(jac1->m_angular[0], jac1->m_angular[0]);
        angA1.zeroComponent<3>();
        angA1.mul(invInertiaA);
        hkVector4f sm;
        if (STATIC_B == 0)
        {
            hkVector4f angB0;
            angB0.setMul(jac0->m_angular[1], jac0->m_angular[1]);
            angB0.zeroComponent<3>();
            angB0.mul(invInertiaB);
            hkVector4f angB1;
            angB1.setMul(jac1->m_angular[1], jac1->m_angular[1]);
            angB1.zeroComponent<3>();
            angB1.mul(invInertiaB);
            angA0.add(angB0);
            angA1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            sm = invInertiaA;
        }
        angA0.setW(sm);
        angA1.setW(sm);
        hkSimdFloat32 effm0;
        effm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effMassFactor, angA0.horizontalAdd<4>());
        hkSimdFloat32 effm1;
        effm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effMassFactor, angA1.horizontalAdd<4>());
        jac0->setEffMass(effm0);
        jac1->setEffMass(effm1);
    }

    template <int STATIC_B, typename JAC>
    __forceinline void buildPairLinearJac_fromAxes(const hkRotationf& orientA, const hkVector4f& invInertiaA,
                                                   const hkRotationf& orientB, const hkVector4f& invInertiaB,
                                                   const hkSimdFloat32& effMassFactor, const hkVector4f& angA0,
                                                   const hkVector4f& angB0, const hkVector4f& angA1,
                                                   const hkVector4f& angB1, JAC* __restrict jac0, JAC* __restrict jac1)
    {
        jac0->m_angular[0]._setRotatedInverseDir(orientA, angA0);
        jac1->m_angular[0]._setRotatedInverseDir(orientA, angA1);
        if (STATIC_B == 0)
        {
            jac0->m_angular[1]._setRotatedInverseDir(orientB, angB0);
            jac1->m_angular[1]._setRotatedInverseDir(orientB, angB1);
        }
        else
        {
            jac0->m_angular[1].setZero();
            jac1->m_angular[1].setZero();
        }
        buildPairEffMass<STATIC_B, JAC>(invInertiaA, invInertiaB, effMassFactor, jac0, jac1);
    }

    template <int STATIC_B, typename JAC>
    __forceinline void buildPairLinearJac_sameDir(const hkVector4f& comA, const hkRotationf& orientA,
                                                  const hkVector4f& invInertiaA, const hkVector4f& comB,
                                                  const hkRotationf& orientB, const hkVector4f& invInertiaB,
                                                  const hkVector4f& pos0, const hkVector4f& pos1,
                                                  const hkVector4f& direction, const hkSimdFloat32& effMassFactor,
                                                  JAC* __restrict jac0, JAC* __restrict jac1)
    {
        hkVector4f armA0;
        armA0.setSub(pos0, comA);
        hkVector4f armA1;
        armA1.setSub(pos1, comA);
        hkVector4f armB0;
        armB0.setSub(pos0, comB);
        hkVector4f armB1;
        armB1.setSub(pos1, comB);
        hkVector4f angA0;
        angA0.setCross(armA0, direction);
        hkVector4f angA1;
        angA1.setCross(armA1, direction);
        hkVector4f angB0, angB1;
        if (STATIC_B == 0)
        {
            angB0.setCross(direction, armB0);
            angB1.setCross(direction, armB1);
        }
        buildPairLinearJac_fromAxes<STATIC_B, JAC>(orientA, invInertiaA, orientB, invInertiaB, effMassFactor, angA0,
                                                  angB0, angA1, angB1, jac0, jac1);
    }

    template <int STATIC_B, int NUM_JAC, typename JAC>
    __forceinline void buildPairLinearJac_samePos(const hkVector4f& comA, const hkRotationf& orientA,
                                                  const hkVector4f& invInertiaA, const hkVector4f& comB,
                                                  const hkRotationf& orientB, const hkVector4f& invInertiaB,
                                                  const hkVector4f& normal, const hkSimdFloat32& minDist,
                                                  const hkVector4f& pos, const hkVector4f& dir0, const hkVector4f& dir1,
                                                  const hkSimdFloat32& effMassFactor, JAC* __restrict jac0,
                                                  JAC* __restrict jac1)
    {
        hkVector4f armA;
        armA.setSub(pos, comA);
        armA.addMul(normal, minDist);
        hkVector4f armB;
        if (STATIC_B == 0)
        {
            armB.setSub(pos, comB);
        }
        hkVector4f angA0;
        angA0.setCross(armA, dir0);
        hkVector4f angA1;
        angA1.setCross(armA, dir1);
        hkVector4f angB0;
        hkVector4f angB1;
        if (STATIC_B == 0)
        {
            angB0.setCross(dir0, armB);
            angB1.setCross(dir1, armB);
        }
        buildPairLinearJac_fromAxes<STATIC_B, JAC>(orientA, invInertiaA, orientB, invInertiaB, effMassFactor, angA0,
                                                  angB0, angA1, angB1, jac0, jac1);
    }

    template <typename JAC>
    __forceinline void calcLinearRhs(const hknpSolverInfo& si, unsigned char reset, const hkSimdFloat32& linRecovVel,
                                     const hkSimdFloat32& expRecovVel, const hkSimdFloat32& dist,
                                     const hkSimdFloat32& prevVel, const hkSimdFloat32& prevRhs, const JAC* ja,
                                     hkSimdFloat32* __restrict distOffsetInOut, hkSimdFloat32* __restrict rhsOut)
    {
        const hkSimdFloat32 linRecoveryDist = si.m_deltaTime * si.m_unitScale * linRecovVel;
        hkSimdFloat32 distOffset = *distOffsetInOut;
        hkSimdFloat32 rhs;
        if (!reset)
            rhs = prevVel * si.m_deltaTime + prevRhs;
        else
            rhs = prevRhs;
        if (distOffset >= -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() && dist > rhs - linRecoveryDist)
        {
            *rhsOut = dist;
            return;
        }
        hkSimdFloat32 recoveryDist;
        if (!reset)
        {
            recoveryDist.setMin(expRecovVel * distOffset, linRecoveryDist);
        }
        else
        {
            recoveryDist.setMin(expRecovVel * dist, linRecoveryDist);
            recoveryDist.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), recoveryDist);
        }
        hkSimdFloat32 estimRhs = dist - distOffset;
        hkSimdFloat32 negEstimRhs;
        negEstimRhs.setMin(rhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        // Q14: Use setSub for the error and scalar operators for the threshold. Update distOffset and estimRhs in place
        // with add and sub, which the PDB lists as inlined here.
        hkSimdFloat32 secondOrderError;
        secondOrderError.setSub(negEstimRhs, estimRhs);
        const hkSimdFloat32 secondOrderThreshold =
            linRecoveryDist + recoveryDist * hkSimdFloat32::getConstant<HK_QUADREAL_2>();
        secondOrderError.setSelect(secondOrderError.greater(secondOrderThreshold), secondOrderError,
                                   hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        distOffset.add(recoveryDist);
        distOffset.sub(secondOrderError);
        distOffset.setMax(distOffset, dist - recoveryDist);
        distOffset.setMin(distOffset, -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
        *distOffsetInOut = distOffset;
        estimRhs.sub(recoveryDist);
        *rhsOut = estimRhs + secondOrderError;
    }

    template <int STATIC_B, typename JAC>
    __forceinline const hkSimdFloat32 diffPointVelsForJac(const JAC* jac, const hkVector4f& direction,
                                                          const hkVector4f& linVelA, const hkVector4f& angVelA,
                                                          const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkSimdFloat32 vel;
        if (STATIC_B == 0)
        {
            // Q14: Accumulate B before A and put the angular projection before the linear one.
            hkVector4f linVel;
            linVel.setSub(linVelA, linVelB);
            hkVector4f angVel;
            angVel.setMul(jac->m_angular[1], angVelB);
            angVel.addMul(jac->m_angular[0], angVelA);
            vel = angVel.horizontalAdd<3>() + linVel.dot<3>(direction);
        }
        else
        {
            hkVector4f angVel;
            angVel.setMul(jac->m_angular[0], angVelA);
            return angVel.horizontalAdd<3>() + linVelA.dot<3>(direction);
        }
        return vel;
    }

    template <int STATIC_B, typename JAC>
    __forceinline void buildLinearRhs(const hknpSolverInfo& si, const hkVector4f& prevLinVelA,
                                      const hkVector4f& prevAngVelA, const hkVector4f& prevLinVelB,
                                      const hkVector4f& prevAngVelB, const hknpManifold& manifold, unsigned char reset,
                                      const hkSimdFloat32& linRecovVel, const hkSimdFloat32& expRecovVel, int pi,
                                      JAC* ja, float* __restrict distanceOffsets, float* __restrict prevFrameRhss)
    {
        hkSimdFloat32 distOffset;
        distOffset.load<1>(&distanceOffsets[pi]);
        hkSimdFloat32 prevRhs;
        prevRhs.load<1>(&prevFrameRhss[pi]);
        const hkSimdFloat32 dpv0 = diffPointVelsForJac<STATIC_B, JAC>(ja, manifold.m_normal, prevLinVelA, prevAngVelA,
                                                                     prevLinVelB, prevAngVelB);
        hkSimdFloat32 rhs;
        calcLinearRhs<JAC>(si, reset, linRecovVel, expRecovVel, manifold.getDistance(pi), dpv0, prevRhs, ja,
                           &distOffset, &rhs);
        distOffset.store<1>(&distanceOffsets[pi]);
        rhs.store<1>(&prevFrameRhss[pi]);
        const hkSimdFloat32 factor = -si.m_rhsFactor;
        ja->setRhs(factor * rhs);
    }

    template <int STATIC_B>
    __forceinline const hkSimdFloat32 calcNonDiag(const hkVector4f& invInertiaA, const hkp1Lin2AngJacobian& jacA,
                                                  const hkVector4f& invInertiaB, const hkp1Lin2AngJacobian& jacB)
    {
        // Q14: Bind the linear and A axes by reference. Read the two B axes from the Jacobians.
        const hkVector4f& linear0 = jacA.m_linear0;
        const hkVector4f& linear1 = jacB.m_linear0;
        const hkVector4f& angularA0 = jacA.m_angular[0];
        const hkVector4f& angularA1 = jacB.m_angular[0];
        // Q14: Multiply the linear terms in place from linear0. The static arm uses setMul for the angular terms.
        hkVector4f lin = linear0;
        lin.mul(linear1);
        hkVector4f linA;
        linA.setMul(lin, invInertiaA.getW());
        if (STATIC_B == 0)
        {
            linA.addMul(lin, invInertiaB.getW());
            hkVector4f angB;
            angB.setMul(jacA.m_angular[1], jacB.m_angular[1]);
            angB.mul(invInertiaB);
            hkVector4f angA = angularA1;
            angA.mul(angularA0);
            angA.mul(invInertiaA);
            angB.add(angA);
            linA.add(angB);
        }
        else
        {
            hkVector4f angA;
            angA.setMul(angularA0, angularA1);
            angA.mul(invInertiaA);
            linA.add(angA);
        }
        return linA.horizontalAdd<3>();
    }

    template <int STATIC_B>
    __forceinline void calcEffMassBlock2D(const hkVector4f& invInertiaA, const hkp1Lin2AngJacobian& jacA,
                                          const hkVector4f& invInertiaB, const hkp1Lin2AngJacobian& jacB,
                                          const hkSimdFloat32& effmFactor, hkSimdFloat32& invA, hkSimdFloat32& invC,
                                          hkSimdFloat32& invD)
    {
        const hkSimdFloat32 nonDiag = calcNonDiag<STATIC_B>(invInertiaA, jacA, invInertiaB, jacB);
        const hkSimdFloat32 a = effmFactor * jacA.getEffMassSr().reciprocal();
        const hkSimdFloat32 b = effmFactor * jacB.getEffMassSr().reciprocal();
        const hkSimdFloat32 det = b * a - nonDiag * nonDiag;
        hkSimdFloat32 idet;
        idet.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(effmFactor, det);
        invA = idet * b;
        invC = idet * a;
        invD = -nonDiag * idet;
    }

    template <int STATIC_B>
    __forceinline void calcFrictionRhs(const hknpSolverInfo& si, const hkVector4f& comA, const hkRotationf& orientA,
                                       const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
                                       const hkVector4f& comB, const hkRotationf& orientB,
                                       const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
                                       const hkVector4f& frictPoint, const hkVector4f& frictNormal,
                                       const hkVector4f& tan0, const hkVector4f& tan1, const hkSimdFloat32& frictRhsMul,
                                       hkVector4f& ioRhs, hkVector4f& rhsOut)
    {
        hkVector4f diffVel, diffAngVel;
        if (STATIC_B == 0)
        {
            hkVector4f armA;
            armA.setSub(frictPoint, comA);
            hkVector4f armB;
            armB.setSub(frictPoint, comB);
            hkVector4f angVelA;
            angVelA._setRotatedDir(orientA, prevAngVelA);
            hkVector4f angVelB;
            angVelB._setRotatedDir(orientB, prevAngVelB);
            hkVector4f va;
            va.setCross(angVelA, armA);
            hkVector4f vb;
            vb.setCross(angVelB, armB);
            diffVel.setSub(prevLinVelA, prevLinVelB);
            diffVel.add(va);
            diffVel.sub(vb);
            diffAngVel.setSub(angVelA, angVelB);
        }
        else
        {
            hkVector4f armA;
            armA.setSub(frictPoint, comA);
            hkVector4f angVelA;
            angVelA._setRotatedDir(orientA, prevAngVelA);
            hkVector4f va;
            va.setCross(angVelA, armA);
            diffVel.setAdd(prevLinVelA, va);
            diffAngVel = angVelA;
        }
        hkSimdFloat32 angRhs = el3(ioRhs);
        ioRhs.addMul(diffVel, si.m_deltaTime);
        ioRhs.mul(frictRhsMul);
        hkVector4f planeRhsVec;
        planeRhsVec.setSubMul(ioRhs, frictNormal, ioRhs.dot<3>(frictNormal));
        angRhs.addMul(diffAngVel.dot<3>(frictNormal), si.m_deltaTime);
        angRhs.mul(frictRhsMul);
        rhsOut.set(planeRhsVec.dot<3>(tan0), planeRhsVec.dot<3>(tan1), angRhs,
                   hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        rhsOut.mul(si.m_frictionRhsFactor);
        ioRhs.setXYZ_W(planeRhsVec, angRhs);
    }

    template <int STATIC_B>
    __forceinline void calcAngEffMass(const hkVector4f& jacA, const hkVector4f& invInertiaA, const hkVector4f& jacB,
                                      const hkVector4f& invInertiaB, const hkSimdFloat32& effMassFactor,
                                      hkSimdFloat32& jacEffm)
    {
        // Q14: Group the squared twist axes in an array and pass the sum through jacEffm.
        hkVector4f squared[2];
        squared[0].setMul(jacA, jacA);
        squared[0].zeroComponent<3>();
        squared[0].mul(invInertiaA);
        if (STATIC_B == 0)
        {
            squared[1].setMul(jacB, jacB);
            squared[1].zeroComponent<3>();
            squared[1].mul(invInertiaB);
            squared[0].add(squared[1]);
        }

        jacEffm = squared[0].horizontalAdd<3>();
        jacEffm.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effMassFactor, jacEffm);
    }

    template <int STATIC_B>
    __forceinline void calcAngularJac(const hkRotationf& orientA, const hkVector4f& invInertiaA,
                                      const hkRotationf& orientB, const hkVector4f& invInertiaB,
                                      const hkVector4f& direction, const hkSimdFloat32& effmFactor,
                                      hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB,
                                      hkSimdFloat32& jacEffm)
    {
        hkVector4f angAxisAL, angAxisBL;
        hkVector4f negDir;
        negDir.setNeg<4>(direction);
        angAxisAL._setRotatedInverseDir(orientA, direction);
        if (STATIC_B == 0)
        {
            angAxisBL._setRotatedInverseDir(orientB, negDir);
        }
        else
        {
            angAxisBL.setZero();
        }
        // Q14: Write both twist axes before computing mass. Assign A through m_quad and use store<4> for B.
        jacAngA->m_quad = angAxisAL.m_quad;
        angAxisBL.store<4>(reinterpret_cast<hkReal*>(jacAngB));
        calcAngEffMass<STATIC_B>(angAxisAL, invInertiaA, angAxisBL, invInertiaB, effmFactor, jacEffm);
    }

    __forceinline const hkVector4f calcFrictCenter(const hknpManifold* manifold)
    {
        hkVector4f center;
        center.setZero();
        const int numPoints = manifold->m_numPoints;
        for (int i = 0; i < numPoints; i++)
        {
            center.add(manifold->m_positions[i]);
        }
        // Q14: Convert the point count directly in the reciprocal calculation.
        hkSimdFloat32 invN;
        invN.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(hkSimdFloat32::fromInt32(numPoints));
        center.mul(invN);
        return center;
    }

    __forceinline void calcFrictContactRad(const hknpManifold* manifold, const hkVector4f& center,
                                           hkSimdFloat32& radius)
    {
        hkVector4f d;
        d.setSub(center, manifold->m_positions[0]);
        const hkSimdFloat32 r2 = d.lengthSquared<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();
        radius = r2.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    }

    template <int STATIC_B>
    __forceinline void buildJac3dFriction(const hknpSolverInfo& si, const hknpManifold* manifold,
                                          const hknpStreamContactSolverTypes::BuildConfig& bcfg,
                                          const hkVector4f& invInertiaA, const hkVector4f& prevLinVelA,
                                          const hkVector4f& prevAngVelA, const hkVector4f& invInertiaB,
                                          const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
                                          float sumImpulses, hkVector4f* integratedFrictionRhs, Jac3dFriction* jfOut)
    {
        // Q14: Copy the normal on declaration, return the center by value and write the radius by reference.
        const hkVector4f frictApplyNormal = manifold->m_normal;
        const hkVector4f frictApplyPoint = calcFrictCenter(manifold);
        hkSimdFloat32 frictContactRadius;
        calcFrictContactRad(manifold, frictApplyPoint, frictContactRadius);
        // Q14: Convert the half separately for scalar and SIMD use. Compute the impulse per step as a float.
        const float frictRhsMul = bcfg.m_frictionRhsMultiplier.getReal();
        float friction;
        bcfg.m_friction.store(&friction);
        friction += bcfg.m_staticFrictionExtra.getReal() * frictRhsMul;
        const float impulsePerStep = sumImpulses * si.m_invNumSteps * si.m_invNumMicroSteps;
        jfOut->m_iterativeFriction = friction;
        jfOut->m_maxImpulse = impulsePerStep * jfOut->m_iterativeFriction;
        frictContactRadius.store<1>(&jfOut->m_contactRadius);
        hkVector4f& tan0 = jfOut->m_jacDir0.m_linear0;
        hkVector4f& tan1 = jfOut->m_jacDir1.m_linear0;
        hkVector4UtilImpl<hkFloat32>::calculatePerpendicularNormalizedVectors<false>(frictApplyNormal, tan0, tan1);
        hkVector4f frictRhs;
        {
            hkSimdFloat32 multiplier;
            multiplier.setFromHalf(bcfg.m_frictionRhsMultiplier);
            calcFrictionRhs<STATIC_B>(si, bcfg.m_comA, bcfg.m_orientA, prevLinVelA, prevAngVelA, bcfg.m_comB,
                                     bcfg.m_orientB, prevLinVelB, prevAngVelB, frictApplyPoint, frictApplyNormal, tan0,
                                     tan1, multiplier, *integratedFrictionRhs, frictRhs);
        }
        {
            hkSimdFloat32 minDist;
            minDist.load<1>(&manifold->m_minimumDistance);
            buildPairLinearJac_samePos<STATIC_B, 1, hkp1Lin2AngJacobian>(
                bcfg.m_comA, bcfg.m_orientA, invInertiaA, bcfg.m_comB, bcfg.m_orientB, invInertiaB, frictApplyNormal,
                minDist, frictApplyPoint, tan0, tan1, si.m_damping, &jfOut->m_jacDir0, &jfOut->m_jacDir1);
        }
        jfOut->m_jacDir0.setRHS(el0(frictRhs));
        jfOut->m_jacDir1.setRHS(el1(frictRhs));
        {
            hkSimdFloat32 invA, invC, invD;
            calcEffMassBlock2D<STATIC_B>(invInertiaA, jfOut->m_jacDir0, invInertiaB, jfOut->m_jacDir1, si.m_damping,
                                        invA, invC, invD);
            jfOut->m_jacDir0.setUserValue(invA);
            jfOut->m_jacDir1.setUserValue(invC);
            invD.store<1>(&jfOut->m_invJac01);
        }
        // Q14: Bind the twist Jacobian by reference. Scale the inverse radius in the call.
        {
            hkSimdFloat32 effMassFactor;
            hkp2AngJacobian& twist = jfOut->m_jacAng;
            effMassFactor.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(frictContactRadius);
            hkSimdFloat32 jacEffm;
            calcAngularJac<STATIC_B>(bcfg.m_orientA, invInertiaA, bcfg.m_orientB, invInertiaB, frictApplyNormal,
                                    effMassFactor * si.m_damping, &twist.m_angular[0], &twist.m_angular[1], jacEffm);
            twist.setEffMass(jacEffm);
            twist.setAngularRhs(el2(frictRhs));
        }
    }

    inline int decidePathPure(const hkHalf& clipImpulseMax, const hknpManifoldCollisionCache* cache)
    {
        return cache && clipImpulseMax.isMax() ? 1 : 0;
    }

    // src: PC_PDB_2019 0x1416d4980
    __forceinline void firePostBuildModifiers(const hknpSimulationThreadContext* tl,
                                              const hknpModifierManager* modifierManager, const hknpSolverInfo& si,
                                              const hknpManifold* manifold, const hknpCdBodyBase& cdBodyA,
                                              const hknpCdBodyBase& cdBodyB, hknpStreamContactJacobian* jac,
                                              hknpManifoldCollisionCache* cache, hkUint32 bodyFlags)
    {
        if (modifierManager->isFunctionRegistered(hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP,
                                                  hknpCollisionFlags(bodyFlags)))
        {
            const hknpModifierManager::ModifierEntries& entries =
                tl->m_modifierManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
            int i = 0;
            do
            {
                if (entries.m_entries[i].m_enablingFlags.get() & bodyFlags)
                    entries.m_entries[i].m_modifier->postContactJacobianSetup(
                        *tl, si, cdBodyA, cdBodyB, cache, manifold, reinterpret_cast<hknpContactJacobian*>(jac), 0);
            } while (++i < entries.m_numModifiers);
            if (jac->m_clipMaxImpulse <= real_5f7ffff0)
                jac->m_type &= ~JH_PURE;
        }
    }

    template <int WITH_FRICTION, int STATIC_B, int STREAM>
    hknpStreamContactJacobian* buildContact(bool runtimePathStaticB, const hknpSolverInfo& si,
                                            const hknpManifold* manifold,
                                            const hknpStreamContactSolverTypes::BuildConfig& bcfg,
                                            hknpStreamContactSolverTypes::BuildState& bs,
                                            hknpStreamContactSolverTypes::ConstraintState& cs,
                                            const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB,
                                            unsigned char isLinkFlipped, unsigned char modTypes,
                                            unsigned char frictionType, float sumImpulses, WriterHelper<STREAM>& writer)
    {
        const unsigned char treatAsNew = manifold->m_isNewSurface;
        // Q14: Use restricted pointers for disjoint stream records and output rows.
        hknpStreamContactJacobian* __restrict jh = writer.template reserve<hknpStreamContactJacobian>();
        {
            // Q14: Use hkLong for both branches of the body mask and narrow it for the union.
            // Q14: Test the low byte of the pure predicate. Bind pure and type by reference.
            const hkLong dynamicStatic = runtimePathStaticB ? hkLong(JH_DYNAMIC_STATIC) : hkLong(0);
            const int& pure = hkUint8(decidePathPure(bcfg.m_maxImpulse, manifold->m_collisionCache)) ? JH_PURE : 0;
            const int& type = int(dynamicStatic) | pure;
            jh->m_type = (unsigned char)type;
            jh->m_flags = (unsigned char)((manifold->m_useIncreasedIterations ? JH_CONVERGE : 0) |
                                          (isLinkFlipped ? JH_IS_LINK_FLIPPED : 0) | JH_ENABLE_STICKY);
            jh->m_numPoints = (unsigned char)manifold->m_numPoints;
            jh->m_frictionType = frictionType;
            jh->m_manifoldCache = manifold->m_collisionCacheInMainMemory;
            jh->m_solverVelIdA = bodyA.m_motion->m_solverId;
            jh->m_solverVelIdB = bodyB.m_motion->m_solverId;
            jh->m_bodyA = bodyA.m_body->m_id;
            jh->m_bodyB = bodyB.m_body->m_id;
            // Q14: Declare planeNormal before assigning it.
            hkVector4f planeNormal;
            planeNormal = manifold->m_normal;
            const hknpMotion* motion = bodyB.m_motion->m_solverId == 0 ? bodyA.m_motion : bodyB.m_motion;
            hkVector4f arm;
            arm.setSub(manifold->m_positions[0], motion->m_centerOfMassAndMassFactor);
            jh->m_normal.setXYZ_W(planeNormal, arm.dot<3>(planeNormal));
            if (manifold->m_numPoints >= 3)
            {
                hkVector4f v0;
                v0.setSub(manifold->m_positions[1], manifold->m_positions[0]);
                hkVector4f v1;
                v1.setSub(manifold->m_positions[2], manifold->m_positions[0]);
                planeNormal.setCross(v0, v1);
                planeNormal.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
            }
            jh->m_contactPlaneNormal.pack(planeNormal);
            jh->m_clipImpulseFraction = bcfg.m_clipImpulseFraction;
            jh->m_clipMaxImpulse = bcfg.m_maxImpulse;
            jh->m_modTypes = modTypes;
            jh->m_manifoldType = manifold->m_manifoldType;
        }
        // Q14: Advance past the header with the typed writer method.
        writer.template advance<hknpStreamContactJacobian>();

        {
            int bi = 0;
            int numPoints = manifold->m_numPoints;
            do
            {
                // Q14: Share ja0 across the paths. Put case 1 before the pair, which is the default case.
                // Q14: Share the B center across both paths and bind the A center only for pairs.
                const hkVector4f& centerB = bcfg.m_comB;
                JacAngular* __restrict ja0;
                switch (numPoints)
                {
                    case 0:
                        break;
                    case 1:
                    {
                        ja0 = writer.template reserve<JacAngular>();
                        hkSimdFloat32 jacEffm;
                        calcLinearJac<STATIC_B>(bcfg.m_comA, bcfg.m_orientA, cs.m_invInertiaA, centerB,
                                               bcfg.m_orientB, cs.m_invInertiaB, manifold->m_positions[bi],
                                               manifold->m_normal, si.m_damping, &ja0->m_angular[0], &ja0->m_angular[1],
                                               jacEffm);
                        ja0->setEffMass(jacEffm);
                        buildLinearRhs<STATIC_B, JacAngular>(
                            si, bodyA.m_motion->m_previousStepLinearVelocity,
                            bodyA.m_motion->m_previousStepAngularVelocity, bodyB.m_motion->m_previousStepLinearVelocity,
                            bodyB.m_motion->m_previousStepAngularVelocity, *manifold, treatAsNew,
                            bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi, ja0, cs.m_distanceOffsets,
                            cs.m_prevFrameRhss);
                        writer.template advance<JacAngular>();
                    }
                    break;
                    default:
                    {
                        const hkVector4f& centerA = bcfg.m_comA;
                        ja0 = writer.template reserveBatch<JacAngular>(2);
                        JacAngular* __restrict ja1 = ja0 + 1;
                        buildPairLinearJac_sameDir<STATIC_B, JacAngular>(
                            centerA, bcfg.m_orientA, cs.m_invInertiaA, centerB, bcfg.m_orientB,
                            cs.m_invInertiaB, manifold->m_positions[bi], manifold->m_positions[bi + 1],
                            manifold->m_normal, si.m_damping, ja0, ja1);
                        buildLinearRhs<STATIC_B, JacAngular>(
                            si, bodyA.m_motion->m_previousStepLinearVelocity,
                            bodyA.m_motion->m_previousStepAngularVelocity, bodyB.m_motion->m_previousStepLinearVelocity,
                            bodyB.m_motion->m_previousStepAngularVelocity, *manifold, treatAsNew,
                            bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi, ja0, cs.m_distanceOffsets,
                            cs.m_prevFrameRhss);
                        buildLinearRhs<STATIC_B, JacAngular>(
                            si, bodyA.m_motion->m_previousStepLinearVelocity,
                            bodyA.m_motion->m_previousStepAngularVelocity, bodyB.m_motion->m_previousStepLinearVelocity,
                            bodyB.m_motion->m_previousStepAngularVelocity, *manifold, treatAsNew,
                            bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi + 1, ja1, cs.m_distanceOffsets,
                            cs.m_prevFrameRhss);
                        writer.template advanceBatch<JacAngular>(2);
                    }
                    break;
                }
                bi += 2;
                numPoints -= 2;
            } while (numPoints > 0);
        }

        if (frictionType)
        {
            Jac3dFriction* __restrict jf = writer.template reserve<Jac3dFriction>();

            buildJac3dFriction<STATIC_B>(
                si, manifold, bcfg, cs.m_invInertiaA, bodyA.m_motion->m_previousStepLinearVelocity,
                bodyA.m_motion->m_previousStepAngularVelocity, cs.m_invInertiaB,
                bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                sumImpulses, cs.m_integratedFrictionRhs, jf);
            writer.template advance<Jac3dFriction>();
        }

        // Q14: Write the optional modifier records here and keep the entry list in the callback helper.
        if (modTypes)
        {
            hknpStreamContactSolverTypes::JacModHdr* __restrict jm =
                writer.template reserve<hknpStreamContactSolverTypes::JacModHdr>(
                    hknpStreamContactJacobianUtil::getJacModSize(modTypes));
            jm->m_bodyFlags = bcfg.m_bodyFlags.get();
            jm->m_modTypes = modTypes;
            if (modTypes & MODIFIER_SURFACEVEL)
                hknpStreamContactJacobianUtil::getJacModSurfaceVel(jm)->m_deltaRhs.setZero();
            if (modTypes & MODIFIER_MASSCHANGER)
            {
                hknpStreamContactSolverTypes::JacModInertiaFactor* __restrict inertia =
                    hknpStreamContactJacobianUtil::getJacModInertiaFactor(jm);
                manifold->m_invInertiaAndMassFactorA.store<4, HK_IO_NATIVE_ALIGNED, HK_ROUND_TRUNCATE>(
                    inertia->m_inertiaFactorA);
                manifold->m_invInertiaAndMassFactorB.store<4, HK_IO_NATIVE_ALIGNED, HK_ROUND_TRUNCATE>(
                    inertia->m_inertiaFactorB);
            }
            if (modTypes & MODIFIER_FUNC_MASK)
            {
                hknpStreamContactSolverTypes::JacModMfoldData* __restrict mfoldData =
                    hknpStreamContactJacobianUtil::getJacModMfoldData(jm);
                mfoldData->m_shapeKeyA = manifold->m_shapeKeyA;
                mfoldData->m_shapeKeyB = manifold->m_shapeKeyB;
            }
        }

        firePostBuildModifiers(bcfg.m_tc, bcfg.m_modManager, si, manifold, bodyA, bodyB, jh, manifold->m_collisionCache,
                               bcfg.m_bodyFlags.get());

        return jh;
    }

    // src: PC_PDB_2019 0x1416c0650
    template hknpStreamContactJacobian* buildContact<1, 1, 3>(
        bool runtimePathStaticB, const hknpSolverInfo& si, const hknpManifold* manifold,
        const hknpStreamContactSolverTypes::BuildConfig& bcfg, hknpStreamContactSolverTypes::BuildState& bs,
        hknpStreamContactSolverTypes::ConstraintState& cs, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB,
        unsigned char isLinkFlipped, unsigned char modTypes, unsigned char frictionType, float sumImpulses,
        WriterHelper<3>& writer);
} // namespace StreamContactSolver
