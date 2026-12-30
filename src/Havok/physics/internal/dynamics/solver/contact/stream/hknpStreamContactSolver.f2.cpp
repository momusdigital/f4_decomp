// Functions of Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hknpCollisionTypes.h"
#include "types/hknpBodyIdBaseDiscriminant.h"

// @f4 0x1416b3aa0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2754
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma push_macro("hkPackedUnitVector_m_offset")
namespace ns_hknpStreamContactSolver_buildJacobianInplace {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define hkPackedUnitVector_m_offset hkPackedUnitVector_m_offset_2

struct hknpSolverIdDiscriminant;
typedef hkHandle<hkUint32, 2147483647, hknpSolverIdDiscriminant> hknpSolverId;


// src: PC_PDB_2019 motion state
class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hknpSolverId m_solverId;
    hkUint8 properties[0xe];
    hkUint8 m_cellIndex;
    hkUint8 properties1;
    hkVector4f m_linearVelocity, m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity, m_previousStepAngularVelocity;

    __forceinline bool isStatic() const { return m_solverId == hknpSolverId(0); }
};

struct hknpShape;
// src: PC_PDB_2019 collision body
struct hknpCdBodyBase
{
    const hknpBody* m_body;
    const hknpBodyQuality* m_quality;
    const hknpMotion* m_motion;
    const hknpShape* m_rootShape;
    const hknpMaterial* m_material;
    unsigned m_shapeKey;
};

// src: PC_PDB_2019 contact manifold
struct hkcdManifold4
{
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal, m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];

    __forceinline hkSimdFloat32 getDistance(int i) const { hkSimdFloat32 d; d.load<1>(&m_distances[i]); return d; }
};
// src: PC_PDB_2019 manifold base
struct hknpManifoldBase : hkcdManifold4 {};
template<int PaddingAmount>
// src: PC_PDB_2019 manifold template
struct hknpPaddedManifold : hknpManifoldBase
{
    hkVector4f m_gskPosition;
    hkUint8 m_manifoldType, m_useIncreasedIterations, m_isNewSurface, m_isNewManifold;
    int m_numVerticesOfQuad;
    const hknpMaterial* m_materialB;
    unsigned m_shapeKeyA, m_shapeKeyB;
    hknpManifoldCollisionCache* m_collisionCache;
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset, m_comBOffset;
    hkVector4f m_invInertiaAndMassFactorA, m_invInertiaAndMassFactorB;
};
// src: PC_PDB_2019 manifold
struct hknpManifold : hknpPaddedManifold<0> {};

// src: PC_PDB_2019 stream contact header
struct hknpStreamContactJacobian
{
    hkUint8 m_type, m_flags, m_numPoints, m_frictionType;
    hkUint8 m_modTypes, m_manifoldType, m_clipImpulseFraction, m_padding0;
    hknpBodyId m_bodyA, m_bodyB;
    hknpSolverId m_solverVelIdA, m_solverVelIdB;
    float m_clipMaxImpulse;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    hknpManifoldCollisionCache* m_manifoldCache;
};

class hknpSimulationThreadContext;
struct hknpModifierSharedData;
// src: PC_PDB_2019 collision flags
struct hknpCollisionFlags : hkFlags<void, int>
{
    __forceinline hknpCollisionFlags() {}
    __forceinline hknpCollisionFlags(const int& flags) : hkFlags<void, int>(flags) {}
    __forceinline operator int() const { return get(); }
};
// src: PC_PDB_2019 contact modifier interface
class hknpModifier
{
public:
    // src: PC_PDB_2019 modifier callback index
    enum FunctionType { FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 2 };
    struct ManifoldCreatedCallbackInput;
    virtual ~hknpModifier();
    virtual int getEnabledFunctions() = 0;
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext&, const hknpModifierSharedData&, const hknpCdBody&, const hknpCdBody&, ManifoldCreatedCallbackInput*);
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext&, const hknpModifierSharedData&, const hknpCdBody&, const hknpCdBody&, hknpManifold*);
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext&, const hknpModifierSharedData&, const hknpCdBodyBase&, const hknpCdBodyBase&, hknpManifoldCollisionCache*, hknpCollisionCacheDestructReason::Enum);
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext*, const hknpSolverInfo&, const hknpCdBodyBase&, const hknpCdBodyBase&, const hknpManifoldCollisionCache*, const hknpManifold*, hknpStreamContactJacobian*, int);
};
// src: PC_PDB_2019 modifier manager
class hknpModifierManager
{
public:
    // src: PC_PDB_2019 registered modifier
    struct ModifierEntry { hknpCollisionFlags m_enablingFlags; hknpModifier* m_modifier; };
    // src: PC_PDB_2019 per-function modifier list
    struct ModifierEntries { int m_allEnablingFlags, m_numModifiers; ModifierEntry m_entries[8]; };
    ModifierEntries m_modifiersPerFunction[10];

    __forceinline unsigned int isFunctionRegistered(hknpModifier::FunctionType function, hknpCollisionFlags flags) const
    {
        return m_modifiersPerFunction[function].m_allEnablingFlags & flags.get();
    }
};
// src: PC_PDB_2019 simulation thread context
class hknpSimulationThreadContext
{
public:
    hkUint8 prefix[0x30];
    hkPadSpu<hknpModifierManager*> m_modifierManager;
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

namespace hknpStreamContactSolverTypes
{
    // src: PC_PDB_2019 solver build configuration
    struct BuildConfig
    {
        hkVector4f m_comA, m_comB;
        hkRotationf m_orientA, m_orientB;
        hkSimdFloat32 m_linearRecoveryVel, m_exponentialRecoveryVel;
        hkHalf m_maxImpulse;
        unsigned char m_clipImpulseFraction;
        hkHalf m_friction, m_staticFrictionExtra, m_frictionRhsMultiplier;
        hknpCollisionFlags m_bodyFlags;
        unsigned short m_qualityFlags;
        const hknpModifierManager* m_modManager;
        const hknpSimulationThreadContext* m_tc;

        // src: PC_PDB_2019 0x1416d5af0
        __forceinline void initMotion(const hknpMotion* motionA, const hknpMotion* motionB)
        {
            m_comA = motionA->m_centerOfMassAndMassFactor;
            m_comB = motionB->m_centerOfMassAndMassFactor;
            hkVector4UtilImpl<float>::convertQuaternionToRotation(motionA->m_orientation, m_orientA);
            hkVector4UtilImpl<float>::convertQuaternionToRotation(motionB->m_orientation, m_orientB);
        }

        // src: PC_PDB_2019 0x1416d54a0
        __forceinline void initConfig(const hknpManifold& manifold, float linearRecoveryVel, float exponentialRecoveryVel, const hkHalf& maxImpulse,
            const unsigned char& clipImpulseFraction, const hkHalf& friction, const hkHalf& staticFrictionExtra, const hkHalf& frictionRhsMultiplier,
            hknpCollisionFlags bodyFlags, unsigned short qualityFlags, const hknpModifierManager* modManager)
        {
            switch (manifold.m_manifoldType)
            {
            case 0:
                m_maxImpulse = maxImpulse;
                m_clipImpulseFraction = clipImpulseFraction;
                m_friction = friction;
                m_staticFrictionExtra = staticFrictionExtra;
                m_frictionRhsMultiplier = frictionRhsMultiplier;
                // Q14: copied through setAll instead of assigned; chosen by the code it gives
                m_bodyFlags.setAll(bodyFlags.get());
                m_qualityFlags = qualityFlags;
                break;
            case 1:
                m_maxImpulse.setZero();
                m_clipImpulseFraction = 0xff;
                m_friction.setZero();
                m_staticFrictionExtra.setZero();
                m_frictionRhsMultiplier.setZero();
                // Q14: copied through setAll instead of assigned; chosen by the code it gives
                m_bodyFlags.setAll(bodyFlags.get());
                m_qualityFlags = qualityFlags;
                break;
            case 2:
                m_maxImpulse.setZero();
                m_clipImpulseFraction = 0xff;
                m_friction = friction;
                m_staticFrictionExtra = staticFrictionExtra;
                m_frictionRhsMultiplier = frictionRhsMultiplier;
                // Q14: copied through setAll instead of assigned; chosen by the code it gives
                m_bodyFlags.setAll(bodyFlags.get());
                m_qualityFlags = qualityFlags;
                break;
            case 3:
                m_maxImpulse.setZero();
                m_clipImpulseFraction = 0xff;
                m_friction.setZero();
                m_staticFrictionExtra.setZero();
                m_frictionRhsMultiplier.setZero();
                m_bodyFlags.setAll(0);
                m_qualityFlags = 0;
                break;
            }

            m_comA.add(manifold.m_comAOffset);
            m_comB.add(manifold.m_comBOffset);
            m_linearRecoveryVel.load<1>(&linearRecoveryVel);
            m_exponentialRecoveryVel.load<1>(&exponentialRecoveryVel);
            m_modManager = modManager;
            m_tc = 0;
        }
    };
    // src: PC_PDB_2019 state of the friction merging
    struct BuildState { hkVector4f m_mergeFrict[4]; };
    // src: PC_PDB_2019 constraint state
    struct ConstraintState
    {
        hkVector4f m_invInertiaA, m_invInertiaB;
        hkVector4f* m_integratedFrictionRhs;
        float *m_distanceOffsets, *m_prevFrameRhss, *m_appliedImpulses;

        // src: PC_PDB_2019 0x1416d5ac0
        __forceinline void initMass(const hknpMotion* motionA, const hknpMotion* motionB)
        {
            m_invInertiaA.load<4>(motionA->m_inverseInertia);
            m_invInertiaB.load<4>(motionB->m_inverseInertia);
        }

        // src: PC_PDB_2019 0x1416d5d20
        __forceinline void initState(hkVector4f* integratedFrictionRhs, float* distanceOffsets, float* prevFrameRhss, float* appliedImpulses)
        {
            m_integratedFrictionRhs = integratedFrictionRhs;
            m_distanceOffsets = distanceOffsets;
            m_prevFrameRhss = prevFrameRhss;
            m_appliedImpulses = appliedImpulses;
        }
    };
    // src: PC_PDB_2019 modifier data header
    struct JacModHdr { unsigned m_bodyFlags; hkUint8 m_modTypes, m_padding[11]; };
    // src: PC_PDB_2019 surface velocity data
    struct JacModSurfaceVel { hkVector4f m_deltaRhs; };
    // src: PC_PDB_2019 inertia factors
    struct JacModInertiaFactor { hkHalf m_inertiaFactorA[4], m_inertiaFactorB[4]; };
    // src: PC_PDB_2019 manifold modifier data
    struct JacModMfoldData { unsigned m_shapeKeyA, m_shapeKeyB; hkUint8 m_padding[8]; };
}

// src: PC_PDB_2019 angular Jacobian
class hkp2AngJacobian
{
public:
    hkVector4f m_angular[2];
    __forceinline void setEffMass(const hkSimdFloat32& mass) { m_angular[0].setComponent<3>(mass); }
    __forceinline void setAngularRhs(const hkSimdFloat32& rhs) { m_angular[1].setComponent<3>(rhs); }
};
// src: PC_PDB_2019 linear and angular Jacobian
class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0, m_angular[2];
    __forceinline void setEffMass(const hkSimdFloat32& mass) { m_angular[0].setComponent<3>(mass); }
    __forceinline void setRHS(const hkSimdFloat32& rhs) { m_linear0.setComponent<3>(rhs); }
    __forceinline void setUserValue(const hkSimdFloat32& x) { m_angular[1].setComponent<3>(x); }
    __forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
};
// src: PC_PDB_2019 contact Jacobian stream writer
class hknpCsContactJacWriter
{
public:
    // src: PC_PDB_2019 sizes the solve state stream needs
    struct SolveStateInfo
    {
        int totalBytes, maxNumPoints;
        __forceinline void add(int numBytes, int numPoints)
        {
            totalBytes += numBytes;
            maxNumPoints = hkMath::max2(maxNumPoints, numPoints);
        }
    };
    void* m_blockStreamWriter[5];
    SolveStateInfo m_solveStateInfo;
};

namespace StreamContactSolver
{
using namespace hknpStreamContactSolverTypes;

// src: PC_PDB_2019 angular contact Jacobian
struct JacAngular
{
    hkVector4f m_angular[2];
    __forceinline void setEffMass(const hkSimdFloat32& mass) { m_angular[0].setW(mass); }
    __forceinline void setRhs(const hkSimdFloat32& rhs) { m_angular[1].setW(rhs); }
};
// src: PC_PDB_2019 friction Jacobian
struct Jac3dFriction
{
    hkp1Lin2AngJacobian m_jacDir0, m_jacDir1;
    hkp2AngJacobian m_jacAng;
    float m_invJac01, m_maxImpulse, m_contactRadius, m_iterativeFriction;
};
// src: PC_PDB_2019 solve state of one manifold: header, then one impulse per contact point
struct SolveStateHdr { float frictionFraction, firstNormalImpulse; };
__forceinline int sizeOfSolveState(int numPoints) { return sizeof(SolveStateHdr) + (numPoints - 1) * sizeof(float); }

// src: PC_PDB_2019 (StreamContactSolver::WriterHelperBasic): writing at a plain pointer
struct WriterHelperBasic
{
    template<class T> static __forceinline T* reserve(void* current, int size) { return current; }
    template<class T> static __forceinline T* reserveBatch(void* current, int n, T*) { return current; }
    template<class T> static __forceinline void advance(void*& current, int size) { current = hkAddByteOffset(current, size); }
    template<class T> static __forceinline void advanceBatch(void*& current, int n, T*) { current = hkAddByteOffset(current, n * sizeof(T)); }
};

template<int NumJacs>
// src: PC_PDB_2019 stream writer
struct WriterHelper
{
    void* const m_buffer;
    void *m_current, *m_reserved;
    int m_fullSize;
    hknpCsContactJacWriter* m_writer;

    __forceinline WriterHelper(void* buffer, int fullSize)
        : m_buffer(buffer), m_current(buffer), m_reserved(buffer), m_fullSize(fullSize), m_writer(0)
    {
    }

    template<class T> __forceinline T* reserve(int size)
    {
        m_reserved = hkAddByteOffset(m_reserved, size);
        return reinterpret_cast<T*>(m_current);
    }
    // Q14: the named steps are chosen by the code they give
    template<class T> __forceinline void advance(int size) { void* current = m_current; void* next = hkAddByteOffset(current, size); m_current = next; }
    template<class T> __forceinline T* reserveBatch(int n, T* t)
    {
        m_reserved = hkAddByteOffset(m_reserved, n * sizeof(T));
        return reinterpret_cast<T*>(m_current);
    }
    // Q14: the named step is chosen by the code it gives
    template<class T> __forceinline void advanceBatch(int n, T* t) { void* next = hkAddByteOffset(m_current, n * sizeof(T)); m_current = next; }
    template<class T> __forceinline T* reserve() { return reserve<T>(sizeof(T)); }
    template<class T> __forceinline void advance() { advance<T>(sizeof(T)); }
    __forceinline void end() {}
};

template <int I>
__forceinline hkSimdFloat32 el(const hkVector4f& v) { return v.getComponent<I>(); }
__forceinline hkSimdFloat32 el0(const hkVector4f& v) { return el<0>(v); }
__forceinline hkSimdFloat32 el1(const hkVector4f& v) { return el<1>(v); }
__forceinline hkSimdFloat32 el2(const hkVector4f& v) { return el<2>(v); }
__forceinline hkSimdFloat32 el3(const hkVector4f& v) { return el<3>(v); }

template <int StaticB, class Jac>
__forceinline void buildPairEffMass(const hkVector4f& invInertiaA, const hkVector4f& invInertiaB, const hkSimdFloat32& effmFactor,
    Jac* __restrict ja0, Jac* __restrict ja1)
{
    hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
    hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
    hkVector4f angB0; if (!StaticB) { angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>(); }
    hkVector4f angB1; if (!StaticB) { angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>(); }
    angA0.mul(invInertiaA);
    angA1.mul(invInertiaA);
    if (!StaticB) { angB0.mul(invInertiaB); angB1.mul(invInertiaB); }
    if (!StaticB) { angA0.add(angB0); angA1.add(angB1); }
    hkVector4f sm; if (!StaticB) sm.setAdd(invInertiaA, invInertiaB); else sm = invInertiaA;
    angA0.setW(sm);
    angA1.setW(sm);
    hkSimdFloat32 effm0, effm1;
    effm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, angA0.horizontalAdd<4>());
    effm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, angA1.horizontalAdd<4>());
    ja0->setEffMass(effm0);
    ja1->setEffMass(effm1);
}

template <int StaticB, class Jac>
__forceinline void buildPairLinearJac_fromAxes(const hkRotationf& orientA, const hkVector4f& invInertiaA, const hkRotationf& orientB, const hkVector4f& invInertiaB,
    const hkSimdFloat32& effmFactor, const hkVector4f& angAxisA0, const hkVector4f& angAxisB0, const hkVector4f& angAxisA1, const hkVector4f& angAxisB1,
    Jac* __restrict ja0, Jac* __restrict ja1)
{
    ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
    ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
    if (!StaticB) ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0); else ja0->m_angular[1].setZero();
    if (!StaticB) ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1); else ja1->m_angular[1].setZero();

    buildPairEffMass<StaticB>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
}

template <int StaticB, class Jac>
__forceinline void buildPairLinearJac_sameDir(const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
    const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
    const hkVector4f& position0, const hkVector4f& position1, const hkVector4f& direction, const hkSimdFloat32& effmFactor,
    Jac* __restrict ja0, Jac* __restrict ja1)
{
    hkVector4f armA0; armA0.setSub(position0, comA);
    hkVector4f armA1; armA1.setSub(position1, comA);
    hkVector4f armB0; if (!StaticB) armB0.setSub(position0, comB);
    hkVector4f armB1; if (!StaticB) armB1.setSub(position1, comB);

    hkVector4f angAxisA0; angAxisA0.setCross(armA0, direction);
    hkVector4f angAxisA1; angAxisA1.setCross(armA1, direction);
    hkVector4f angAxisB0; if (!StaticB) angAxisB0.setCross(direction, armB0);
    hkVector4f angAxisB1; if (!StaticB) angAxisB1.setCross(direction, armB1);

    buildPairLinearJac_fromAxes<StaticB>(orientA, invInertiaA, orientB, invInertiaB, effmFactor, angAxisA0, angAxisB0, angAxisA1, angAxisB1, ja0, ja1);
}

template <int StaticB, int Projected, class Jac>
__forceinline void buildPairLinearJac_samePos(const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
    const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
    const hkVector4f& projDirA, const hkSimdFloat32& projDistA, const hkVector4f& position, const hkVector4f& direction0, const hkVector4f& direction1,
    const hkSimdFloat32& effmFactor, Jac* __restrict ja0, Jac* __restrict ja1)
{
    hkVector4f armA; armA.setSub(position, comA);
    if (Projected) armA.addMul(projDirA, projDistA);
    hkVector4f armB; if (!StaticB) armB.setSub(position, comB);

    hkVector4f angAxisA0; angAxisA0.setCross(armA, direction0);
    hkVector4f angAxisA1; angAxisA1.setCross(armA, direction1);
    hkVector4f angAxisB0; if (!StaticB) angAxisB0.setCross(direction0, armB);
    hkVector4f angAxisB1; if (!StaticB) angAxisB1.setCross(direction1, armB);

    buildPairLinearJac_fromAxes<StaticB>(orientA, invInertiaA, orientB, invInertiaB, effmFactor, angAxisA0, angAxisB0, angAxisA1, angAxisB1, ja0, ja1);
}

template <int StaticB, int AngularOnly>
__forceinline void calcEffMass(const hkVector4f& invInertiaA, const hkVector4f& axisAL, const hkVector4f& invInertiaB, const hkVector4f& axisBL,
    const hkSimdFloat32& effmFactor, hkSimdFloat32* effm)
{
    hkVector4f angA; angA.setMul(axisAL, axisAL); angA.zeroComponent<3>();
    hkVector4f angB; if (!StaticB) { angB.setMul(axisBL, axisBL); angB.zeroComponent<3>(); }

    angA.mul(invInertiaA);
    if (!StaticB) angB.mul(invInertiaB);
    if (!StaticB) angA.add(angB);

    if (AngularOnly)
    {
        effm->setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, angA.horizontalAdd<3>());
    }
    else
    {
        hkVector4f sm; if (!StaticB) sm.setAdd(invInertiaA, invInertiaB); else sm = invInertiaA;
        angA.setW(sm);
        effm->setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, angA.horizontalAdd<4>());
    }
}

template <int StaticB>
__forceinline void calcLinearJac(const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
    const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
    const hkVector4f& position, const hkVector4f& direction, const hkSimdFloat32& effmFactor,
    hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
{
    hkVector4f armA; armA.setSub(position, comA);
    hkVector4f armB; if (!StaticB) armB.setSub(position, comB);

    hkVector4f angAxisA; angAxisA.setCross(armA, direction);
    hkVector4f angAxisB; if (!StaticB) angAxisB.setCross(direction, armB);

    hkVector4f angAxisAL; angAxisAL._setRotatedInverseDir(orientA, angAxisA);
    hkVector4f angAxisBL; if (!StaticB) angAxisBL._setRotatedInverseDir(orientB, angAxisB);

    *jacAngA = angAxisAL;
    if (!StaticB) *jacAngB = angAxisBL; else jacAngB->setZero();

    calcEffMass<StaticB, 0>(invInertiaA, angAxisAL, invInertiaB, angAxisBL, effmFactor, &jacEffm);
}

template <int StaticB>
__forceinline void calcAngularJac(const hkRotationf& orientA, const hkVector4f& invInertiaA, const hkRotationf& orientB, const hkVector4f& invInertiaB,
    const hkVector4f& direction, const hkSimdFloat32& effmFactor,
    hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
{
    hkVector4f negDir; if (!StaticB) negDir.setNeg<4>(direction);

    hkVector4f angAxisAL; angAxisAL._setRotatedInverseDir(orientA, direction);
    hkVector4f angAxisBL; if (!StaticB) angAxisBL._setRotatedInverseDir(orientB, negDir);

    *jacAngA = angAxisAL;
    if (!StaticB) *jacAngB = angAxisBL; else jacAngB->setZero();

    calcEffMass<StaticB, 1>(invInertiaA, angAxisAL, invInertiaB, angAxisBL, effmFactor, &jacEffm);
}

template <int StaticB>
__forceinline hkSimdFloat32 diffPointVelsForJac(const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB,
    const hkVector4f& jacLinA, const hkVector4f& jacAngA, const hkVector4f& jacAngB)
{
    hkVector4f mulA; mulA.setMul(jacAngA, angVelA);
    hkVector4f mulB; if (!StaticB) mulB.setMul(jacAngB, angVelB);
    if (!StaticB) mulA.add(mulB);
    hkSimdFloat32 dv = mulA.horizontalAdd<3>();
    hkVector4f linDiff; if (!StaticB) linDiff.setSub(linVelA, linVelB); else linDiff = linVelA;
    // Q14: the named result is chosen by the code it gives
    const hkSimdFloat32 result = dv + linDiff.dot<3>(jacLinA);
    return result;
}

template <class Jac>
__forceinline void calcLinearRhs(const hknpSolverInfo& si, hkUint8 reset, const hkSimdFloat32& linRecovVel, const hkSimdFloat32& expRecovVel,
    const hkSimdFloat32& dist, const hkSimdFloat32& prevVel, const hkSimdFloat32& prevRhs, const Jac* ja,
    hkSimdFloat32* __restrict distOffsetInOut, hkSimdFloat32* __restrict rhsOut)
{
    const hkSimdFloat32 linRecoveryDist = si.m_deltaTime * si.m_unitScale * linRecovVel;
    hkSimdFloat32 distOffset = *distOffsetInOut;
    hkSimdFloat32 estimRhs;
    if (!reset)
    {
        estimRhs = prevVel * si.m_deltaTime + prevRhs;
    }
    else
    {
        estimRhs = prevRhs;
    }

    if (distOffset >= -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() && dist > estimRhs - linRecoveryDist)
    {
        *rhsOut = dist;
        return;
    }
    {
        hkSimdFloat32 recoveryDist;
        if (!reset)
        {
            recoveryDist.setMin(distOffset * expRecovVel, linRecoveryDist);
        }
        else
        {
            recoveryDist.setMin(dist * expRecovVel, linRecoveryDist);
            recoveryDist.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), recoveryDist);
        }

        hkSimdFloat32 rhs = dist - distOffset;

        hkSimdFloat32 negEstimRhs; negEstimRhs.setMin(estimRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        hkSimdFloat32 secondOrderError; secondOrderError.setSub(negEstimRhs, rhs);

        distOffset = distOffset + recoveryDist;
        rhs.sub(recoveryDist);

        const hkSimdFloat32 secondOrderThreshold = linRecoveryDist + recoveryDist * hkSimdFloat32::getConstant<HK_QUADREAL_2>();
        secondOrderError.setSelect(secondOrderError.greater(secondOrderThreshold), secondOrderError, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

        distOffset.sub(secondOrderError);
        rhs.add(secondOrderError);

        distOffset.setMax(distOffset, dist - recoveryDist);
        distOffset.setMin(distOffset, -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());

        *distOffsetInOut = distOffset;
        *rhsOut = rhs;
    }
}

template <int StaticB, class Jac>
__forceinline void buildLinearRhs(const hknpSolverInfo& si, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
    const hknpManifold& manifold, hkUint8 reset, const hkSimdFloat32& linRecovVel, const hkSimdFloat32& expRecovVel, int pi,
    Jac* ja, float* __restrict distanceOffsets, float* __restrict prevFrameRhss)
{
    hkSimdFloat32 distOffset; distOffset.load<1>(&distanceOffsets[pi]);
    hkSimdFloat32 prevRhs; prevRhs.load<1>(&prevFrameRhss[pi]);

    const hkSimdFloat32 dpv0 = diffPointVelsForJac<StaticB>(prevLinVelA, prevAngVelA, prevLinVelB, prevAngVelB, manifold.m_normal, ja->m_angular[0], ja->m_angular[1]);
    hkSimdFloat32 rhs;
    calcLinearRhs(si, reset, linRecovVel, expRecovVel, manifold.getDistance(pi), dpv0, prevRhs, ja, &distOffset, &rhs);
    distOffset.store<1>(&distanceOffsets[pi]);
    rhs.store<1>(&prevFrameRhss[pi]);
    ja->setRhs(-si.m_rhsFactor * rhs);
}

    template<bool STATIC_B>
    __forceinline void calcFrictionRhs(const hknpSolverInfo& si, const hkVector4f& comA, const hkRotationf& orientA,
        const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& comB, const hkRotationf& orientB,
        const hkVector4f& linVelB, const hkVector4f& angVelB, const hkVector4f& point, const hkVector4f& normal,
        const hkVector4f& dir0, const hkVector4f& dir1, const hkSimdFloat32& rhsMul, hkVector4f& integratedRhs,
        hkVector4f& rhsOut)
    {
        hkVector4f armA;
        armA.setSub(point, comA);
        hkVector4f armB;
        if (!STATIC_B)
        {
            armB.setSub(point, comB);
        }
        hkVector4f angVelWsA;
        angVelWsA._setRotatedDir(orientA, angVelA);
        hkVector4f angVelWsB;
        if (!STATIC_B)
        {
            angVelWsB._setRotatedDir(orientB, angVelB);
        }
        hkVector4f velA;
        velA.setCross(angVelWsA, armA);
        hkVector4f vel;
        if (STATIC_B)
        {
            vel.setAdd(linVelA, velA);
        }
        else
        {
            hkVector4f velB;
            velB.setCross(angVelWsB, armB);
            hkVector4f linVel;
            linVel.setSub(linVelA, linVelB);
            vel.setAdd(linVel, velA);
            vel.sub(velB);
            angVelWsA.sub(angVelWsB);
        }

        hkSimdFloat32 angRhs = integratedRhs.getComponent<3>();
        integratedRhs.addMul(vel, si.m_deltaTime);
        integratedRhs.mul(rhsMul);

        hkVector4f linRhs;
        linRhs.setSubMul(integratedRhs, normal, normal.dot<3>(integratedRhs));
        const hkSimdFloat32 angVel = normal.dot<3>(angVelWsA);
        angRhs.addMul(angVel, si.m_deltaTime);
        angRhs.mul(rhsMul);

        rhsOut.set(linRhs.dot<3>(dir0), linRhs.dot<3>(dir1), angRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        rhsOut.mul(si.m_frictionRhsFactor);
        integratedRhs.setXYZ_W(linRhs, angRhs);
    }

template <int StaticB>
__forceinline void calcEffMassBlock2D(const hkVector4f& invInertiaA, const hkp1Lin2AngJacobian& jacA, const hkVector4f& invInertiaB, const hkp1Lin2AngJacobian& jacB,
    const hkSimdFloat32& effmFactor, hkSimdFloat32& invA, hkSimdFloat32& invC, hkSimdFloat32& invD)
{
    struct Internal
    {
        static __forceinline hkSimdFloat32 calcNonDiag(const hkVector4f& _invInertiaA, const hkVector4f& _invInertiaB, const hkp1Lin2AngJacobian& _jacA, const hkp1Lin2AngJacobian& _jacB)
        {
            // Q14: copied and then multiplied instead of setMul; chosen by the code it gives
            hkVector4f lin = _jacA.m_linear0; lin.mul(_jacB.m_linear0);

            hkVector4f ang0; ang0.setMul(_jacA.m_angular[0], _jacB.m_angular[0]);
            hkVector4f ang1; if (!StaticB) ang1.setMul(_jacA.m_angular[1], _jacB.m_angular[1]);

            hkVector4f lin0; lin0.setBroadcast<3>(_invInertiaA);
            hkVector4f lin1; if (!StaticB) lin1.setBroadcast<3>(_invInertiaB);
            lin0.setMul(lin0, lin);
            if (!StaticB) lin1.setMul(lin1, lin);

            ang0.mul(_invInertiaA);
            if (!StaticB) ang1.mul(_invInertiaB);

            if (!StaticB) lin0.add(lin1);
            if (!StaticB) ang0.add(ang1);

            lin0.add(ang0);

            // Q14: the named sum is chosen by the code it gives
            const hkSimdFloat32 sum = lin0.horizontalAdd<3>();
            return sum;
        }
    };

    const hkSimdFloat32 nonDiag = Internal::calcNonDiag(invInertiaA, invInertiaB, jacA, jacB);
    const hkSimdFloat32 a = effmFactor * jacA.getEffMassSr().reciprocal();
    const hkSimdFloat32 b = effmFactor * jacB.getEffMassSr().reciprocal();

    const hkSimdFloat32 det = a * b - nonDiag * nonDiag;
    hkSimdFloat32 idet; idet.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(effmFactor, det);

    invA = b * idet;
    invC = a * idet;
    invD = -nonDiag * idet;
}

template <class ManifoldT>
__forceinline bool calcFrictCenter(const ManifoldT* manifold, hkVector4f& normal, hkVector4f& center)
{
    normal = manifold->m_normal;
    center.setZero();
    for (int i = 0; i < manifold->m_numPoints; ++i)
    {
        // Q14: the point is copied by assignment; chosen by the code it gives
        hkVector4f pos; pos = manifold->m_positions[i];
        center.add(pos);
    }
    hkSimdFloat32 invCount;
    invCount.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(hkSimdFloat32::fromInt32(manifold->m_numPoints));
    center.mul(invCount);
    return true;
}

__forceinline hkSimdFloat32 calcFrictContactRad(const hknpManifold* manifold, const hkVector4f& applPoint)
{
    hkVector4f vec; vec.setSub(applPoint, manifold->m_positions[0]);
    const hkSimdFloat32 lengthSqrd = vec.lengthSquared<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();
    return lengthSqrd.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
}

template <int StaticB>
__forceinline void buildJac3dFriction(const hknpSolverInfo& si, const hknpManifold* manifold, const BuildConfig& bcfg,
    const hkVector4f& invInertiaA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
    const hkVector4f& invInertiaB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
    float sumImpulses, hkVector4f* integratedFrictionRhs, Jac3dFriction* jfOut)
{
    enum { Block2D = 1 };
    hkVector4f frictApplyNormal;
    hkVector4f frictApplyPoint;
    hkSimdFloat32 frictContactRadius;
    calcFrictCenter(manifold, frictApplyNormal, frictApplyPoint);
    frictContactRadius = calcFrictContactRad(manifold, frictApplyPoint);

    {
        const float frictRhsMul = bcfg.m_frictionRhsMultiplier.getReal();
        float friction = bcfg.m_friction.getReal();
        friction += bcfg.m_staticFrictionExtra.getReal() * frictRhsMul;
        jfOut->m_maxImpulse = sumImpulses * si.m_invNumSteps * si.m_invNumMicroSteps * friction;
        jfOut->m_iterativeFriction = friction;
    }
    frictContactRadius.store<1>(&jfOut->m_contactRadius);

    hkVector4f& frictTan1 = jfOut->m_jacDir0.m_linear0;
    hkVector4f& frictTan2 = jfOut->m_jacDir1.m_linear0;
    hkVector4UtilImpl<float>::calculatePerpendicularNormalizedVectors<false>(frictApplyNormal, frictTan1, frictTan2);
    // Q14: INFERRED: never runs in this build; what the original has here is not known
    if (!Block2D)
    {
        const hkSimdFloat32& zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
        jfOut->m_jacDir0.setUserValue(zero);
        jfOut->m_jacDir1.setUserValue(zero);
        jfOut->m_invJac01 = 0.0f;
    }

    hkVector4f frictRhs;
    {
        hkSimdFloat32 frictRhsMul; frictRhsMul.setFromHalf(bcfg.m_frictionRhsMultiplier);
        calcFrictionRhs<StaticB>(si, bcfg.m_comA, bcfg.m_orientA, prevLinVelA, prevAngVelA, bcfg.m_comB, bcfg.m_orientB, prevLinVelB, prevAngVelB,
            frictApplyPoint, frictApplyNormal, frictTan1, frictTan2, frictRhsMul, *integratedFrictionRhs, frictRhs);
    }

    hkSimdFloat32 minDist; minDist.load<1>(&manifold->m_minimumDistance);
    buildPairLinearJac_samePos<StaticB, 1>(bcfg.m_comA, bcfg.m_orientA, invInertiaA, bcfg.m_comB, bcfg.m_orientB, invInertiaB,
        frictApplyNormal, minDist, frictApplyPoint, frictTan1, frictTan2, si.m_damping, &jfOut->m_jacDir0, &jfOut->m_jacDir1);
    jfOut->m_jacDir0.setRHS(el0(frictRhs));
    jfOut->m_jacDir1.setRHS(el1(frictRhs));
    {
        hkSimdFloat32 invA, invC, invD;
        calcEffMassBlock2D<StaticB>(invInertiaA, jfOut->m_jacDir0, invInertiaB, jfOut->m_jacDir1, si.m_damping, invA, invC, invD);
        jfOut->m_jacDir0.setUserValue(invA);
        jfOut->m_jacDir1.setUserValue(invC);
        invD.store<1>(&jfOut->m_invJac01);
    }

    hkSimdFloat32 invRadius; invRadius.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(frictContactRadius);
    const hkSimdFloat32 effMassFactor = si.m_damping * invRadius;
    hkSimdFloat32 jacEffm;
    calcAngularJac<StaticB>(bcfg.m_orientA, invInertiaA, bcfg.m_orientB, invInertiaB, frictApplyNormal, effMassFactor, &jfOut->m_jacAng.m_angular[0], &jfOut->m_jacAng.m_angular[1], jacEffm);
    jfOut->m_jacAng.setEffMass(jacEffm);
    jfOut->m_jacAng.setAngularRhs(el2(frictRhs));
}

__forceinline int sizeoOfUpToSurfaceVel(const JacModHdr* jmh) { return jmh->m_modTypes ? sizeof(JacModHdr) : 0; }
__forceinline int sizeoOfUpToInertiaFactor(const JacModHdr* jmh) { return sizeoOfUpToSurfaceVel(jmh) + ((jmh->m_modTypes & 2) ? sizeof(JacModSurfaceVel) : 0); }
__forceinline int sizeoOfUpToMfoldData(const JacModHdr* jmh) { return sizeoOfUpToInertiaFactor(jmh) + ((jmh->m_modTypes & 1) ? sizeof(JacModInertiaFactor) : 0); }
__forceinline int sizeoOfJacModData(hkUint8 modTypes, int numPoints)
{
    if (modTypes)
    {
        return sizeof(JacModHdr) + ((modTypes & 2) ? sizeof(JacModSurfaceVel) : 0) + ((modTypes & 1) ? sizeof(JacModInertiaFactor) : 0)
            + ((modTypes & 0x1c) ? sizeof(JacModMfoldData) : 0);
    }
    return 0;
}

template <class To, class From>
__forceinline To* byteOffset(From* base, int offset) { return reinterpret_cast<To*>(hk_size_t(base) + offset); }
__forceinline JacModSurfaceVel* getJacModSurfaceVel(const JacModHdr* jmh) { return byteOffset<JacModSurfaceVel>(jmh, sizeoOfUpToSurfaceVel(jmh)); }
__forceinline JacModInertiaFactor* getJacModInertiaFactor(const JacModHdr* jmh) { return byteOffset<JacModInertiaFactor>(jmh, sizeoOfUpToInertiaFactor(jmh)); }
__forceinline JacModMfoldData* getJacModMfoldData(const JacModHdr* jmh) { return byteOffset<JacModMfoldData>(jmh, sizeoOfUpToMfoldData(jmh)); }

__forceinline void buildModifierData(const hknpManifold* mfold, hkUint8 modTypes, unsigned int bodyFlags, JacModHdr* __restrict jmh)
{
    jmh->m_bodyFlags = bodyFlags;
    jmh->m_modTypes = modTypes;

    if (modTypes & 2)
    {
        JacModSurfaceVel* __restrict surfaceVel = getJacModSurfaceVel(jmh);
        surfaceVel->m_deltaRhs.setZero();
    }
    if (modTypes & 1)
    {
        JacModInertiaFactor* __restrict inertiaFactor = getJacModInertiaFactor(jmh);
        mfold->m_invInertiaAndMassFactorA.store<4>(inertiaFactor->m_inertiaFactorA);
        mfold->m_invInertiaAndMassFactorB.store<4>(inertiaFactor->m_inertiaFactorB);
    }
    if (modTypes & 0x1c)
    {
        JacModMfoldData* __restrict mfoldData = getJacModMfoldData(jmh);
        mfoldData->m_shapeKeyA = mfold->m_shapeKeyA;
        mfoldData->m_shapeKeyB = mfold->m_shapeKeyB;
    }
}

__forceinline void firePostBuildModifiers(const hknpSimulationThreadContext* tc, const hknpModifierManager* modMan,
    const hknpSolverInfo& si, const hknpManifold* manifold, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB,
    hknpStreamContactJacobian* jh, hknpManifoldCollisionCache* cache, unsigned int bodyFlags)
{
    if (modMan->isFunctionRegistered(hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP, bodyFlags))
    {
        const hknpModifierManager::ModifierEntries& modifiersPerFunction = tc->m_modifierManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
        int uniqueIterator = 0;
        do {
            // Q14: the named entry is chosen by the code it gives
            const hknpModifierManager::ModifierEntry& entry = modifiersPerFunction.m_entries[uniqueIterator];
            if (entry.m_enablingFlags.get() & bodyFlags)
            {
                entry.m_modifier->postContactJacobianSetup(tc, si, bodyA, bodyB, cache, manifold, jh, 0);
            }
        } while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
        if (jh->m_clipMaxImpulse <= 1.8446726e+019f)
            jh->m_type &= ~8;
    }
}

// Q14: INFERRED: the next two paths are never taken in this build
__forceinline bool decidePathMulti() { return false; }
__forceinline bool decidePathNonContig() { return false; }
__forceinline bool decidePathPairs() { return true; }

__forceinline bool decidePathPure(const hkHalf& clipImpulseMax, const hknpManifoldCollisionCache* cache)
{
    return cache && clipImpulseMax.isMax();
}

namespace
{
__forceinline float getSumImpulses(const float* impulses, int numPoints)
{
    float sum = 0.0f;
    if ((numPoints & 3) == 0)
    {
        for (int i = 0; i < numPoints; i += 4)
        {
            hkVector4f group;
            group.load<4, HK_IO_NATIVE_ALIGNED>(impulses + i);
            sum += group.horizontalAdd<4>().getReal();
        }
        return sum;
    }
    for (int i = 0; i < numPoints; i++)
    {
        sum += impulses[i];
    }
    return sum;
}

// The friction block a contact needs: none, the full rows, or the rows that only a contact without impulse uses.
__forceinline hkUint8 getFrictionType(float friction, unsigned short qualityFlags, int numPoints, hkUint8 modTypes, float sumImpulses)
{
    const bool hasImpulse = (sumImpulses != 0.0f);
    hkUint8 frictionType = 0;
    if (friction != 0.0f)
    {
        if (hasImpulse)
        {
            frictionType = 3;
        }
        else
        {
            frictionType = static_cast<hkUint8>((qualityFlags >> 11) & 4);
        }
    }
    return frictionType;
}

__forceinline hkUint8 getModifierTypes(const BuildConfig& bcfg, const hknpManifold& manifold)
{
    hkUint8 modTypes = bcfg.m_modManager->isFunctionRegistered(static_cast<hknpModifier::FunctionType>(5), bcfg.m_bodyFlags) ? 8 : 0;
    modTypes |= bcfg.m_modManager->isFunctionRegistered(static_cast<hknpModifier::FunctionType>(4), bcfg.m_bodyFlags) ? 4 : 0;
    if (bcfg.m_bodyFlags.get() & (1 << 25))
    {
        modTypes |= 2;
    }
    // Q14: the constant is written twice; chosen by the code it gives
    if (manifold.m_invInertiaAndMassFactorA.notEqual(hkVector4f::getConstant<HK_QUADREAL_1>()).anyIsSet() || manifold.m_invInertiaAndMassFactorB.notEqual(hkVector4f::getConstant<HK_QUADREAL_1>()).anyIsSet())
    {
        modTypes |= 1;
    }
    if (manifold.m_manifoldType == 2)
    {
        modTypes |= 0x10;
    }
    return modTypes;
}
}

extern const int frictionDataSize[];
__forceinline int sizeoOfFriction(int frictionType) { return frictionDataSize[frictionType]; }
__forceinline int sizeoOfUpToFriction(int numPoints) { return sizeof(hknpStreamContactJacobian) + numPoints * sizeof(JacAngular); }
__forceinline int sizeoOfUpToModData(int numPoints, hkUint8 frictionType) { return sizeoOfUpToFriction(numPoints) + sizeoOfFriction(frictionType); }
__forceinline int sizeOfContact(int numPoints, hkUint8 frictionType, hkUint8 modTypes)
{
    return sizeoOfUpToModData(numPoints, frictionType) + sizeoOfJacModData(modTypes, numPoints);
}

__forceinline bool decidePathStaticB(const hknpCdBodyBase& cdBodyB)
{
    return cdBodyB.m_motion->m_solverId.value() == 0;
}

template <int UsePairs, int StaticB, int WriterNumJacs>
__forceinline hknpStreamContactJacobian* buildContact(bool runtimePathStaticB, const hknpSolverInfo& si, const hknpManifold* manifold,
    const BuildConfig& bcfg, BuildState& bs, ConstraintState& cs, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB,
    hkUint8 isLinkFlipped, hkUint8 modTypes, hkUint8 frictionType, float sumImpulses, WriterHelper<WriterNumJacs>& writer)
{
    const hkUint8 treatAsNew = manifold->m_isNewSurface;
    if (WriterNumJacs == 1)
    {
        writer.m_writer->m_solveStateInfo.add(sizeOfSolveState(manifold->m_numPoints), manifold->m_numPoints);
    }
    {
    hknpStreamContactJacobian* __restrict jh;
    {
    jh = writer.reserve<hknpStreamContactJacobian>();
    int type = runtimePathStaticB ? 1 : 0;
    type |= decidePathPure(bcfg.m_maxImpulse, manifold->m_collisionCache) ? 8 : 0;
    if (decidePathMulti())
    {
        type |= 2;
    }
    if (decidePathNonContig())
    {
        type |= 4;
    }
    jh->m_type = hkUint8(type);
    jh->m_flags = isLinkFlipped ? 1 : 0;
    jh->m_flags |= decidePathPairs() ? 4 : 0;
    jh->m_flags |= manifold->m_useIncreasedIterations ? 2 : 0;
    jh->m_numPoints = hkUint8(manifold->m_numPoints);
    jh->m_frictionType = frictionType;
    jh->m_manifoldCache = manifold->m_collisionCacheInMainMemory;
    jh->m_solverVelIdA = bodyA.m_motion->m_solverId;
    jh->m_solverVelIdB = bodyB.m_motion->m_solverId;
    jh->m_bodyA = bodyA.m_body->m_id;
    jh->m_bodyB = bodyB.m_body->m_id;

    const hknpMotion* motion = bodyB.m_motion->m_solverId.value() == 0 ? bodyA.m_motion : bodyB.m_motion;
    hkVector4f arm; arm.setSub(manifold->m_positions[0], motion->m_centerOfMassAndMassFactor);
    jh->m_normal.setXYZ_W(manifold->m_normal, arm.dot<3>(manifold->m_normal));
    hkVector4f planeNormal;
    if (manifold->m_numPoints >= 3)
    {
        const hkVector4f& position0 = manifold->m_positions[0];
        hkVector4f v0, v1;
        v0.setSub(manifold->m_positions[1], position0);
        v1.setSub(manifold->m_positions[2], position0);
        planeNormal.setCross(v0, v1);
        planeNormal.normalize<3>();
    }
    else
    {
        planeNormal = manifold->m_normal;
    }
    {
    jh->m_contactPlaneNormal.pack(planeNormal);
    jh->m_clipImpulseFraction = bcfg.m_clipImpulseFraction;
    jh->m_clipMaxImpulse = bcfg.m_maxImpulse;
    jh->m_modTypes = modTypes;
    // Q14: the named type is chosen by the code it gives
    const hkUint8 manifoldType = manifold->m_manifoldType;
    jh->m_manifoldType = manifoldType;
    writer.advance<hknpStreamContactJacobian>();
    }
    }

    {
    int numPoints = manifold->m_numPoints;
    int bi = 0;
    do {
        enum { step = 2 };
        switch (numPoints)
        {
        case 0:
            break;
        case 1:
        {
            JacAngular* __restrict ja0 = writer.reserve<JacAngular>();
            hkSimdFloat32 jacEffm;
            const hkVector4f& position = manifold->m_positions[bi];
            calcLinearJac<StaticB>(bcfg.m_comA, bcfg.m_orientA, cs.m_invInertiaA, bcfg.m_comB, bcfg.m_orientB, cs.m_invInertiaB,
                position, manifold->m_normal, si.m_damping, &ja0->m_angular[0], &ja0->m_angular[1], jacEffm);
            ja0->setEffMass(jacEffm);
            buildLinearRhs<StaticB>(si, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
                bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                *manifold, treatAsNew, bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi, ja0, cs.m_distanceOffsets, cs.m_prevFrameRhss);
            writer.advance<JacAngular>();
            break;
        }
        default:
        {
            JacAngular* __restrict ja0 = writer.reserveBatch<JacAngular>(2, 0); JacAngular* __restrict ja1 = ja0 + 1;
            buildPairLinearJac_sameDir<StaticB>(bcfg.m_comA, bcfg.m_orientA, cs.m_invInertiaA, bcfg.m_comB, bcfg.m_orientB, cs.m_invInertiaB,
                manifold->m_positions[bi], manifold->m_positions[bi + 1], manifold->m_normal, si.m_damping, ja0, ja1);
            buildLinearRhs<StaticB>(si, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
                bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                *manifold, treatAsNew, bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi, ja0, cs.m_distanceOffsets, cs.m_prevFrameRhss);
            buildLinearRhs<StaticB>(si, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
                bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                *manifold, treatAsNew, bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi + 1, ja1, cs.m_distanceOffsets, cs.m_prevFrameRhss);
            writer.advanceBatch<JacAngular>(2, 0);
            break;
        }
        }
        numPoints -= step;
        bi += step;
    } while (numPoints > 0);
    }

    if (frictionType)
    {
        Jac3dFriction* __restrict jf = writer.reserve<Jac3dFriction>();
        buildJac3dFriction<StaticB>(si, manifold, bcfg, cs.m_invInertiaA, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
            cs.m_invInertiaB, bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
            sumImpulses, cs.m_integratedFrictionRhs, jf);
        writer.advance<Jac3dFriction>();
    }
    if (modTypes)
    {
        JacModHdr* __restrict jm = writer.reserve<JacModHdr>(sizeoOfJacModData(modTypes, manifold->m_numPoints));
        buildModifierData(manifold, modTypes, bcfg.m_bodyFlags.get(), jm);
    }
    firePostBuildModifiers(bcfg.m_tc, bcfg.m_modManager, si, manifold, bodyA, bodyB, jh, manifold->m_collisionCache, bcfg.m_bodyFlags.get());
    writer.end();
    return jh;
    }
}

// src: PC_PDB_2019 0x1416d1b20
__forceinline hknpStreamContactJacobian* buildContactInplace(const hknpSolverInfo& solverInfo, const hknpManifold* manifold, const BuildConfig& bcfg,
    BuildState& bs, ConstraintState& cs, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, void* buffer)
{
    const int numPoints = manifold->m_numPoints;
    if (numPoints == 0)
    {
        return nullptr;
    }
    // Q14: the named motion is chosen by the code it gives
    const hknpMotion* motionB = cdBodyB.m_motion;
    // Q14: the named cell indices are chosen by the code they give
    const int cellIndexA = cdBodyA.m_motion->m_cellIndex;
    const int cellIndexB = motionB->m_cellIndex;
    const hkUint8 isLinkFlipped = static_cast<hkUint8>(hknpSpaceSplitter::isLinkFlipped(cellIndexA, cellIndexB));
    const bool pathStaticB = cdBodyB.m_motion->isStatic();
    const float sumImpulses = getSumImpulses(cs.m_appliedImpulses, numPoints);
    const hkUint8 frictionType = getFrictionType(bcfg.m_friction.getReal(), bcfg.m_qualityFlags, numPoints, 0, sumImpulses);
    const hkUint8 modTypes = getModifierTypes(bcfg, *manifold);
    WriterHelper<3> writer(buffer, sizeOfContact(manifold->m_numPoints, frictionType, modTypes));
    hknpStreamContactJacobian* jac;
    if (pathStaticB)
    {
        jac = buildContact<1, 1, 3>(pathStaticB, solverInfo, manifold, bcfg, bs, cs, cdBodyA, cdBodyB, isLinkFlipped, modTypes, frictionType, sumImpulses, writer);
    }
    else
    {
        jac = buildContact<1, 0, 3>(pathStaticB, solverInfo, manifold, bcfg, bs, cs, cdBodyA, cdBodyB, isLinkFlipped, modTypes, frictionType, sumImpulses, writer);
    }
    return jac;
}

// src: PC_PDB_2019 0x1416d5740
__forceinline void initContactBuildingParams(const hknpManifold& manifold, const hknpSolverInfo& solverInfo, const hknpModifierManager* modifierManager,
    float frictionIn, float maxImpulseIn, float clipImpulseFractionIn, hknpCollisionFlags bodyFlagsIn, unsigned short bodyQualityFlagsIn,
    const hknpBody* __restrict bodyA, const hknpMotion* motionA, const hknpMaterial* childMaterialA,
    const hknpBody* __restrict bodyB, const hknpMotion* motionB, const hknpMaterial* childMaterialB,
    hkVector4f* integratedFrictionRhs, float* distanceOffsets, float* prevFrameRhss, float* appliedImpulses,
    BuildConfig& bcfg, ConstraintState& cs, hknpCdBodyBase& cdBodyA, hknpCdBodyBase& cdBodyB)
{
    hkHalf maxImpulse; maxImpulse.setReal<false>(maxImpulseIn);
    hkHalf friction; friction.setReal<false>(frictionIn);
    const unsigned char clipImpulseFraction = (unsigned char)(clipImpulseFractionIn / 255.0f);
    hkHalf staticFrictionExtra; staticFrictionExtra.setZero();
    hkHalf frictionRhsMultiplier; frictionRhsMultiplier.setZero();
    bcfg.initMotion(motionA, motionB);
    // Q14: the two named values are chosen by the code they give
    const float linearRecoveryVel = 100.0f;
    const float exponentialRecoveryVel = -0.05f;
    bcfg.initConfig(manifold, linearRecoveryVel, exponentialRecoveryVel, maxImpulse, clipImpulseFraction, friction, staticFrictionExtra, frictionRhsMultiplier, bodyFlagsIn, bodyQualityFlagsIn, modifierManager);

    cs.initMass(motionA, motionB);
    {
        hkVector4f invMassSum; invMassSum.setAdd(cs.m_invInertiaA, cs.m_invInertiaB);
        hkSimdFloat32 combinedMass; combinedMass.setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(invMassSum.getComponent<3>());
        hkSimdFloat32 gravity; gravity.load<1>(&solverInfo.m_nominalGravityLength);
        hkSimdFloat32 impulse; impulse.setMul(gravity, solverInfo.m_subStepDeltaTime); impulse.mul(combinedMass);
        impulse.store<1>(&appliedImpulses[0]);
    }
    cs.initState(integratedFrictionRhs, distanceOffsets, prevFrameRhss, appliedImpulses);

    cdBodyA.m_body = bodyA;
    cdBodyA.m_motion = motionA;
    cdBodyA.m_rootShape = 0;
    cdBodyA.m_quality = 0;
    cdBodyA.m_material = childMaterialA;
    cdBodyA.m_shapeKey = 0xffffffff;

    cdBodyB.m_body = bodyB;
    cdBodyB.m_motion = motionB;
    cdBodyB.m_rootShape = 0;
    cdBodyB.m_quality = 0;
    cdBodyB.m_material = childMaterialB;
    cdBodyB.m_shapeKey = 0xffffffff;
}
}

// src: PC_PDB_2019 (hknpStreamContactSolver)
class hknpStreamContactSolver
{
public:
    static hknpStreamContactJacobian* buildJacobianInplace(const hknpManifold& manifold, const hknpSolverInfo& solverInfo, const hknpModifierManager* modifierManager,
        float frictionIn, float maxImpulseIn, float clipImpulseFractionIn, hknpCollisionFlags bodyFlagsIn, unsigned short bodyQualityFlagsIn,
        const hknpBody* __restrict bodyA, const hknpMotion* motionA, const hknpMaterial* childMaterialA,
        const hknpBody* __restrict bodyB, const hknpMotion* motionB, const hknpMaterial* childMaterialB, void* buffer);
};

// src: PC_PDB_2019 0x1416b3aa0
hknpStreamContactJacobian* hknpStreamContactSolver::buildJacobianInplace(const hknpManifold& manifold, const hknpSolverInfo& solverInfo, const hknpModifierManager* modifierManager,
    float frictionIn, float maxImpulseIn, float clipImpulseFractionIn, hknpCollisionFlags bodyFlagsIn, unsigned short bodyQualityFlagsIn,
    const hknpBody* __restrict bodyA, const hknpMotion* motionA, const hknpMaterial* childMaterialA,
    const hknpBody* __restrict bodyB, const hknpMotion* motionB, const hknpMaterial* childMaterialB, void* buffer)
{
    hknpStreamContactSolverTypes::BuildConfig bcfg;
    hknpStreamContactSolverTypes::BuildState bs;
    hknpStreamContactSolverTypes::ConstraintState cs;
    hknpCdBodyBase cdBodyA;
    hknpCdBodyBase cdBodyB;
    __declspec(align(16)) float prevImpulses[16];
    __declspec(align(16)) float zeroedPointData[16];
    hkString::memClear16(prevImpulses, sizeof(prevImpulses) / 16);
    hkString::memClear16(zeroedPointData, sizeof(zeroedPointData) / 16);
    hkVector4f integratedFrictionRhs; integratedFrictionRhs.setZero();
    StreamContactSolver::initContactBuildingParams(manifold, solverInfo, modifierManager, frictionIn, maxImpulseIn, clipImpulseFractionIn, bodyFlagsIn, bodyQualityFlagsIn,
        bodyA, motionA, childMaterialA, bodyB, motionB, childMaterialB,
        &integratedFrictionRhs, zeroedPointData, zeroedPointData, prevImpulses, bcfg, cs, cdBodyA, cdBodyB);
    return StreamContactSolver::buildContactInplace(solverInfo, &manifold, bcfg, bs, cs, cdBodyA, cdBodyB, buffer);
}
}   // namespace ns_hknpStreamContactSolver_buildJacobianInplace
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma pop_macro("hkPackedUnitVector_m_offset")
