#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hknpSolverInfo.h"

// The game was built without assertions: they leave no code.
// Q14: INFERRED: where the original has assertions, their numbers and what they check are not known: the five in this file are ours.
// They change nothing in what the function does. They stand here because without them the operands of some products and sums come out in the other order.
#define HK_ASSERT(id, a) do { } while (0)

// Size of the friction block of a contact, by friction type.
extern const int StreamContactSolver_sizeoOfJacFriction_frictionDataSize[];

struct hknpBodyIdBaseDiscriminant;
struct hknpSolverIdDiscriminant;
// src: PC_PDB_2019 (hknpBodyId): the number of a body
struct hknpBodyId : hkHandle<hkUint32, 2147483647, hknpBodyIdBaseDiscriminant> {};
typedef hkHandle<hkUint32, 2147483647, hknpSolverIdDiscriminant> hknpSolverId;

// src: PC_PDB_2019 (hknpBody): only m_id is used here, the rest is left as bytes
class hknpBody
{
public:
    hkUint8 prefix[0x60];
    hknpBodyId m_id;
    hkUint8 remaining[0x2c];
};

// src: PC_PDB_2019 (hknpMotion)
class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hknpSolverId m_solverId;
    hkHalf m_linearVelocityCage[3], m_integrationFactor;
    hkUint16 m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep, m_maxRotationToPreventTunneling;
    hkUint8 m_cellIndex, m_spaceSplitterWeight;
    hkVector4f m_linearVelocity, m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity, m_previousStepAngularVelocity;

    // Solver velocity 0 belongs to the fixed world.
    __forceinline bool isStatic() const { return m_solverId == hknpSolverId(0); }
};

class hknpBodyQuality;
class hknpShape;
class hknpMaterial;
struct hknpManifoldCollisionCache;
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

    // src: PC_PDB_2019 0x1416d4df0
    // Q14: INFERRED: the game's symbols do not list the name of this function.
    __forceinline hkSimdFloat32 getDistance(int i) const { hkSimdFloat32 d; d.load<1>(&m_distances[i]); return d; }
};
// src: PC_PDB_2019 manifold base
struct hknpManifoldBase : hkcdManifold4 {};
// src: PC_PDB_2019 manifold template
template<int PaddingAmount>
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

// src: PC_PDB_2019 header of the contact Jacobians of one manifold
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
struct hknpContactJacobian;
struct hknpCdBody;
class hknpModifierSharedData;
// src: PC_PDB_2019 (hknpCollisionCacheDestructReason): its values are not needed here
struct hknpCollisionCacheDestructReason { enum Enum {}; };
// src: PC_PDB_2019 (hknpCollisionFlags)
// Q14: INFERRED: the conversion from a plain flag word is allowed here, because firePostBuildModifiers hands such a word to isFunctionRegistered.
struct hknpCollisionFlags : hkFlags<void, int>
{
    __forceinline hknpCollisionFlags() {}
    __forceinline hknpCollisionFlags(const int& flags) : hkFlags<void, int>(flags) {}
};
// src: PC_PDB_2019 contact modifier interface
class hknpModifier
{
public:
    // The index of postContactJacobianSetup in hknpModifierManager::m_modifiersPerFunction.
    enum FunctionType { FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 2 };
    struct ManifoldCreatedCallbackInput;
    virtual ~hknpModifier();
    virtual int getEnabledFunctions() = 0;
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext&, const hknpModifierSharedData&, const hknpCdBody&, const hknpCdBody&, ManifoldCreatedCallbackInput*);
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext&, const hknpModifierSharedData&, const hknpCdBody&, const hknpCdBody&, hknpManifold*);
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext&, const hknpModifierSharedData&, const hknpCdBodyBase&, const hknpCdBodyBase&, hknpManifoldCollisionCache*, hknpCollisionCacheDestructReason::Enum);
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext&, const hknpSolverInfo&, const hknpCdBodyBase&, const hknpCdBodyBase&, const hknpManifoldCollisionCache*, const hknpManifold*, hknpContactJacobian*, int);
};
// src: PC_PDB_2019 (hknpModifierManager): only its first member is used here, the rest is left out
class hknpModifierManager
{
public:
    // src: PC_PDB_2019 registered modifier
    struct ModifierEntry { hknpCollisionFlags m_enablingFlags; hknpModifier* m_modifier; };
    // src: PC_PDB_2019 per-function modifier list
    struct ModifierEntries { int m_allEnablingFlags, m_numModifiers; ModifierEntry m_entries[8]; };
    ModifierEntries m_modifiersPerFunction[10];

    // src: PC_PDB_2019 0x1416d5d80
    __forceinline unsigned int isFunctionRegistered(int function, hknpCollisionFlags flags) const
    {
        return m_modifiersPerFunction[function].m_allEnablingFlags & flags.get();
    }
};
// src: PC_PDB_2019 (hknpSimulationThreadContext): only m_modifierManager is used here
class hknpSimulationThreadContext
{
public:
    hkUint8 prefix[0x30];
    hkPadSpu<hknpModifierManager*> m_modifierManager;
};

// src: PC_PDB_2019 (hknpSpaceSplitter::isLinkFlipped, 0x1416d5db0)
class hknpSpaceSplitter
{
public:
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
    };
    struct BuildState;
    // src: PC_PDB_2019 constraint state
    struct ConstraintState
    {
        hkVector4f m_invInertiaA, m_invInertiaB;
        hkVector4f* m_integratedFrictionRhs;
        float *m_distanceOffsets, *m_prevFrameRhss, *m_appliedImpulses;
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
// src: PC_PDB_2019 (hknpCsContactJacWriter): writes contact Jacobians into the block stream
// Q14: INFERRED: m_blockStreamWriter stands for the 40 bytes of the block stream writer, which this function never touches.
class hknpCsContactJacWriter
{
public:
    // src: PC_PDB_2019 (hknpCsContactJacWriter::SolveStateInfo): how much solve state the written Jacobians will need
    // Q14: INFERRED: only the WriterNumJacs == 1 part of buildContact uses it; the names of the two fields are not known.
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
// src: PC_PDB_2019 (StreamContactSolver::SolveStateHdr): the solve state of one manifold, 4 bytes and then one impulse per contact point
// Q14: INFERRED: only its size is used here, and only when WriterNumJacs is 1; the names of the two fields are not known.
struct SolveStateHdr { float frictionFraction, firstNormalImpulse; };
__forceinline int sizeOfSolveState(int numPoints) { return sizeof(SolveStateHdr) + (numPoints - 1) * sizeof(float); }

// src: PC_PDB_2019 (StreamContactSolver::WriterHelper): where the Jacobians of one manifold are written: into a block stream (NumJacs is 1, not used by
// this function) or into a plain buffer (NumJacs is 3).
template <int NumJacs> struct WriterHelper;

// src: PC_PDB_2019 (StreamContactSolver::WriterHelper<3>)
// Q14: INFERRED: the names of the fields are not known. The game's constructor (0x1416d14c0) sets the first three to the buffer, then the size, then a zero
// pointer; that the last one is the stream writer is a guess, only the WriterNumJacs == 1 part of buildContact would use it.
// Q14: the locals in advance, reserveBatch and advanceBatch only hold a value until it is used; the plain expressions would say the same.
template <>
struct WriterHelper<3>
{
    void* m_buffer;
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
    template<class T> __forceinline void advance(int size) { void* current = m_current; void* next = hkAddByteOffset(current, size); m_current = next; }
    template<class T> __forceinline T* reserveBatch(int n, T* t)
    {
        const int size = n * sizeof(T);
        void* reserved = m_reserved;
        void* next = hkAddByteOffset(reserved, size);
        m_reserved = next;
        T* batch = reinterpret_cast<T*>(m_current);
        return batch;
    }
    template<class T> __forceinline void advanceBatch(int n, T* t) { void* current = m_current; m_current = hkAddByteOffset(current, n * sizeof(T)); }
    template<class T> __forceinline T* reserve() { return reserve<T>(sizeof(T)); }
    template<class T> __forceinline void advance() { advance<T>(sizeof(T)); }
    // A plain buffer has nothing to finish.
    __forceinline void end() {}
};

template <int I>
__forceinline hkSimdFloat32 el(const hkVector4f& v) { return v.getComponent<I>(); }
__forceinline hkSimdFloat32 el0(const hkVector4f& v) { return el<0>(v); }
__forceinline hkSimdFloat32 el1(const hkVector4f& v) { return el<1>(v); }
__forceinline hkSimdFloat32 el2(const hkVector4f& v) { return el<2>(v); }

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
    return dv + linDiff.dot<3>(jacLinA);
}

// ja is a parameter of the game's function that its body does not use.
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
    }
    else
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
        HK_ASSERT(0x2, rhs.isOk());

        // Q14: chosen spellings: names for the clamped estimate and the threshold below; using the expressions directly would say the same.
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
    const hkSimdFloat32 dist = manifold.getDistance(pi);   // Q14: a name for the distance; passing it directly would say the same.
    calcLinearRhs(si, reset, linRecovVel, expRecovVel, dist, dpv0, prevRhs, ja, &distOffset, &rhs);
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
        const hkSimdFloat32 angVel = normal.dot<3>(angVelWsA);   // Q14: a name for the product; passing it directly would say the same.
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
            hkVector4f lin; lin.setMul(_jacA.m_linear0, _jacB.m_linear0);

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

            return lin0.horizontalAdd<3>();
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

// src: PC_PDB_2019 0x1416c7fc0: the game's copy always returns true as well; buildJac3dFriction does not use the result.
template <class ManifoldT>
__forceinline bool calcFrictCenter(const ManifoldT* manifold, hkVector4f& normal, hkVector4f& center)
{
    normal = manifold->m_normal;
    center.setZero();
    for (int i = 0; i < manifold->m_numPoints; ++i)
    {
        const hkVector4f pos = manifold->m_positions[i];   // Q14: a copy of the position; adding it directly would say the same.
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
    enum { Block2D = 1 };   // the two directions of friction are solved together as a 2 x 2 block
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
    if (!Block2D)
    {
        // Q14: INFERRED: runs when the two friction directions are solved one by one instead of as a 2 x 2 block: the block's values are cleared.
        // Never runs here, because Block2D is 1. This text is not read from the game: only the operand order of the game's own copies of this
        // function (0x1416c47a0, 0x1416c4ef0) speaks for it.
        jfOut->m_jacDir0.setUserValue(hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        jfOut->m_jacDir1.setUserValue(hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        jfOut->m_invJac01 = 0.0f;
    }

    hkVector4f frictRhs;
    {
        hkSimdFloat32 frictRhsMul; frictRhsMul.setFromHalf(bcfg.m_frictionRhsMultiplier);
        calcFrictionRhs<StaticB>(si, bcfg.m_comA, bcfg.m_orientA, prevLinVelA, prevAngVelA, bcfg.m_comB, bcfg.m_orientB, prevLinVelB, prevAngVelB,
            frictApplyPoint, frictApplyNormal, frictTan1, frictTan2, frictRhsMul, *integratedFrictionRhs, frictRhs);
    }

    HK_ASSERT(0x3, frictRhs.isOk<3>());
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
    HK_ASSERT(0x5, frictContactRadius.isGreaterZero());

    hkSimdFloat32 invRadius; invRadius.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(frictContactRadius);
    const hkSimdFloat32 effMassFactor = si.m_damping * invRadius;
    hkSimdFloat32 jacEffm;
    calcAngularJac<StaticB>(bcfg.m_orientA, invInertiaA, bcfg.m_orientB, invInertiaB, frictApplyNormal, effMassFactor, &jfOut->m_jacAng.m_angular[0], &jfOut->m_jacAng.m_angular[1], jacEffm);
    jfOut->m_jacAng.setEffMass(jacEffm);
    jfOut->m_jacAng.setAngularRhs(el2(frictRhs));
}

// The offsets of the parts behind a JacModHdr: surface velocity, inertia factors, manifold data; a part that is not there takes no room.
// Q14: INFERRED: the game's symbols do not list the names of the size functions here and further below; the functions with an address are read from the game.
__forceinline int sizeoOfUpToSurfaceVel(const JacModHdr* jmh) { return jmh->m_modTypes ? sizeof(JacModHdr) : 0; }
__forceinline int sizeoOfUpToInertiaFactor(const JacModHdr* jmh) { return sizeoOfUpToSurfaceVel(jmh) + ((jmh->m_modTypes & 2) ? sizeof(JacModSurfaceVel) : 0); }
__forceinline int sizeoOfUpToMfoldData(const JacModHdr* jmh) { return sizeoOfUpToInertiaFactor(jmh) + ((jmh->m_modTypes & 1) ? sizeof(JacModInertiaFactor) : 0); }
// src: PC_PDB_2019 0x1416d6220
// Q14: INFERRED: nothing here depends on numPoints; that the game's function takes it as well is a guess from the operand order.
__forceinline int sizeoOfJacModData(hkUint8 modTypes, int numPoints)
{
    if (modTypes)
    {
        return sizeof(JacModHdr) + ((modTypes & 2) ? sizeof(JacModSurfaceVel) : 0) + ((modTypes & 1) ? sizeof(JacModInertiaFactor) : 0)
            + ((modTypes & 0x1c) ? sizeof(JacModMfoldData) : 0);
    }
    return 0;
}

// Q14: INFERRED: this helper and getJacModInertiaFactor are ours; how the original writes these offsets is not known.
template <class To, class From>
__forceinline To* byteOffset(From* base, int offset) { return reinterpret_cast<To*>(hk_size_t(base) + offset); }
__forceinline JacModInertiaFactor* getJacModInertiaFactor(const JacModHdr* jmh) { return byteOffset<JacModInertiaFactor>(jmh, sizeoOfUpToInertiaFactor(jmh)); }
}

// src: PC_PDB_2019 (hknpStreamContactJacobianUtil::getJacModSurfaceVel 0x1416b2a50, getJacModMfoldData 0x1416b2aa0)
class hknpStreamContactJacobianUtil
{
public:
    static __forceinline hknpStreamContactSolverTypes::JacModSurfaceVel* getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* jmh)
    {
        return StreamContactSolver::byteOffset<hknpStreamContactSolverTypes::JacModSurfaceVel>(jmh, StreamContactSolver::sizeoOfUpToSurfaceVel(jmh));
    }
    static __forceinline hknpStreamContactSolverTypes::JacModMfoldData* getJacModMfoldData(const hknpStreamContactSolverTypes::JacModHdr* jmh)
    {
        return StreamContactSolver::byteOffset<hknpStreamContactSolverTypes::JacModMfoldData>(jmh, StreamContactSolver::sizeoOfUpToMfoldData(jmh));
    }
};

namespace StreamContactSolver
{

__forceinline void buildModifierData(const hknpManifold* mfold, hkUint8 modTypes, unsigned int bodyFlags, JacModHdr* __restrict jmh)
{
    jmh->m_bodyFlags = bodyFlags;
    jmh->m_modTypes = modTypes;

    if (modTypes & 2)
    {
        JacModSurfaceVel* __restrict surfaceVel = hknpStreamContactJacobianUtil::getJacModSurfaceVel(jmh);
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
        JacModMfoldData* __restrict mfoldData = hknpStreamContactJacobianUtil::getJacModMfoldData(jmh);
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
            if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.get() & bodyFlags)
            {
                modifiersPerFunction.m_entries[uniqueIterator].m_modifier->postContactJacobianSetup(*tc, si, bodyA, bodyB, cache, manifold, reinterpret_cast<hknpContactJacobian*>(jh), 0);
            }
        } while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
        // A modifier may have limited the impulse: then the Jacobian is no longer of the pure type (8, see decidePathPure).
        if (jh->m_clipMaxImpulse <= 1.8446726e+019f)
            jh->m_type &= ~8;
    }
}

// src: PC_PDB_2019 0x1416d4880, 0x1416d4890, 0x1416d48a0
// Q14: INFERRED: the game has these three functions next to decidePathPure; they only return false, false and true. Their names are not known, A, B and C
// are ours. The bit of C (4) is read off the flag byte. A and B never set a bit: that buildContact asks them, and which bits they stand for, are guesses.
__forceinline bool decidePathA() { return false; }
__forceinline bool decidePathB() { return false; }
__forceinline bool decidePathC() { return true; }

// Pure: the manifold has a collision cache and no limit on its impulse.
__forceinline bool decidePathPure(const hkHalf& clipImpulseMax, const hknpManifoldCollisionCache* cache)
{
    return cache && clipImpulseMax.isMax();
}

// src: PC_PDB_2019 0x1416d5330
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

// src: PC_PDB_2019 0x1416d4ed0
// The friction block of a contact that has friction: 3 with an impulse, 4 without one when bit 13 of the quality flags is set. Else 0, no block.
// Q14: INFERRED: the game's function does not use its third and fourth parameter: their names, and the 0 that buildContactInplace passes, are guesses.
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

// src: PC_PDB_2019 0x1416d5110
// Q14: INFERRED: the game's symbols do not list the name of this function.
__forceinline hkUint8 getModTypes(const BuildConfig& bcfg, const hknpManifold* manifold)
{
    hkUint8 modTypes = bcfg.m_modManager->isFunctionRegistered(5, bcfg.m_bodyFlags) ? 8 : 0;
    modTypes |= bcfg.m_modManager->isFunctionRegistered(4, bcfg.m_bodyFlags) ? 4 : 0;
    if (bcfg.m_bodyFlags.get() & (1 << 25))
    {
        modTypes |= 2;
    }
    // Q14: a chosen spelling: a name for the constant; using it directly would say the same.
    const hkVector4f& one = hkVector4f::getConstant<HK_QUADREAL_1>();
    if (manifold->m_invInertiaAndMassFactorA.notEqual(one).anyIsSet() || manifold->m_invInertiaAndMassFactorB.notEqual(one).anyIsSet())
    {
        modTypes |= 1;
    }
    if (manifold->m_manifoldType == 2)   // hknpManifoldBase::TYPE_TOI
    {
        modTypes |= 0x10;
    }
    return modTypes;
}

// src: PC_PDB_2019 0x1416d6210
__forceinline int sizeoOfFriction(int frictionType) { return StreamContactSolver_sizeoOfJacFriction_frictionDataSize[frictionType]; }
// src: PC_PDB_2019 0x1416d6290
__forceinline int sizeoOfUpToFriction(int numPoints) { return sizeof(hknpStreamContactJacobian) + numPoints * sizeof(JacAngular); }
// src: PC_PDB_2019 0x1416d6310
__forceinline int sizeoOfUpToModData(int numPoints, hkUint8 frictionType) { return sizeoOfUpToFriction(numPoints) + sizeoOfFriction(frictionType); }
// src: PC_PDB_2019 0x1416d6130
__forceinline int sizeOfContact(int numPoints, hkUint8 frictionType, hkUint8 modTypes)
{
    return sizeoOfUpToModData(numPoints, frictionType) + sizeoOfJacModData(modTypes, numPoints);
}

// src: PC_PDB_2019 0x1416bf3a0 <1,1,1>, 0x1416c1930 <1,0,1>, 0x1416c0650 <1,1,3>, 0x1416c3040 <1,0,3>
// UsePairs and bs belong to the game's function; nothing in this body depends on them.
// Q14: this text is exact where it is inlined into buildContactInplace; the game's own copies of <1,1,3> and <1,0,3> differ from it in some instructions.
template <int UsePairs, int StaticB, int WriterNumJacs>
__forceinline hknpStreamContactJacobian* buildContact(bool runtimePathStaticB, const hknpSolverInfo& si, const hknpManifold* manifold,
    const BuildConfig& bcfg, BuildState& bs, ConstraintState& cs, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB,
    hkUint8 isLinkFlipped, hkUint8 modTypes, hkUint8 frictionType, float sumImpulses, WriterHelper<WriterNumJacs>& writer)
{
    const hkUint8 treatAsNew = manifold->m_isNewSurface;
    if (WriterNumJacs == 1)
    {
        // Q14: INFERRED: runs when WriterNumJacs is 1 (writing into the block stream): the stream also adds up the solve state it will need.
        // Never runs here, because buildContactInplace writes into a plain buffer. The game's <1,0,1> copy (0x1416c1930) has it.
        writer.m_writer->m_solveStateInfo.add(sizeOfSolveState(manifold->m_numPoints), manifold->m_numPoints);
    }
    {
        hknpStreamContactJacobian* __restrict jh;
        {
            jh = writer.reserve<hknpStreamContactJacobian>();
            // Type bits: 1 is a body B that is fixed to the world, 8 is the pure path.
            int type = runtimePathStaticB ? 1 : 0;
            type |= decidePathPure(bcfg.m_maxImpulse, manifold->m_collisionCache) ? 8 : 0;
            if (decidePathA())
            {
                type |= 2;
            }
            if (decidePathB())
            {
                type |= 4;
            }
            jh->m_type = hkUint8(type);
            jh->m_flags = isLinkFlipped ? 1 : 0;
            jh->m_flags |= decidePathC() ? 4 : 0;
            jh->m_flags |= manifold->m_useIncreasedIterations ? 2 : 0;
            jh->m_numPoints = hkUint8(manifold->m_numPoints);
            jh->m_frictionType = frictionType;
            jh->m_manifoldCache = manifold->m_collisionCacheInMainMemory;
            jh->m_solverVelIdA = bodyA.m_motion->m_solverId;
            jh->m_solverVelIdB = bodyB.m_motion->m_solverId;
            jh->m_bodyA = bodyA.m_body->m_id;
            jh->m_bodyB = bodyB.m_body->m_id;

            // Q14: a chosen spelling: hknpMotion::isStatic, written out; calling it would say the same.
            const hknpMotion* motion = bodyB.m_motion->m_solverId.value() == 0 ? bodyA.m_motion : bodyB.m_motion;
            hkVector4f arm; arm.setSub(manifold->m_positions[0], motion->m_centerOfMassAndMassFactor);
            // Q14: a chosen spelling: a name for the dot product; passing it directly would say the same.
            const hkSimdFloat32 armDotNormal = arm.dot<3>(manifold->m_normal);
            jh->m_normal.setXYZ_W(manifold->m_normal, armDotNormal);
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
            HK_ASSERT(0x7, planeNormal.isNormalized<3>());
            jh->m_contactPlaneNormal.pack(planeNormal);
            jh->m_clipImpulseFraction = bcfg.m_clipImpulseFraction;
            jh->m_clipMaxImpulse = bcfg.m_maxImpulse;
            jh->m_modTypes = modTypes;
            jh->m_manifoldType = manifold->m_manifoldType;
            writer.advance<hknpStreamContactJacobian>();
        }

        {
            int numPoints = manifold->m_numPoints;
            int bi = 0;
            do {
                enum { step = 2 };   // UsePairs: the contact points are built two at a time, a single one at the end alone
                switch (numPoints)
                {
                    case 0:
                        break;
                    case 1:
                    {
                        JacAngular* __restrict ja0 = writer.reserve<JacAngular>();
                        hkSimdFloat32 jacEffm;
                        const hkVector4f& position = manifold->m_positions[bi];   // Q14: a name for the point; passing it directly would say the same.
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
                        JacAngular* __restrict ja0 = writer.reserveBatch<JacAngular>(2, 0);
                        JacAngular* __restrict ja1 = ja0 + 1;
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
            HK_ASSERT(0x8, jf);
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
hknpStreamContactJacobian* buildContactInplace(const hknpSolverInfo& solverInfo, const hknpManifold* manifold, const BuildConfig& bcfg,
    BuildState& bs, ConstraintState& cs, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, void* buffer)
{
    const int numPoints = manifold->m_numPoints;
    if (numPoints == 0)
    {
        return nullptr;
    }
    const hkUint8 isLinkFlipped = static_cast<hkUint8>(hknpSpaceSplitter::isLinkFlipped(cdBodyA.m_motion->m_cellIndex, cdBodyB.m_motion->m_cellIndex));
    const bool pathStaticB = cdBodyB.m_motion->isStatic();
    const float sumImpulses = getSumImpulses(cs.m_appliedImpulses, numPoints);
    const hkUint8 frictionType = getFrictionType(bcfg.m_friction.getReal(), bcfg.m_qualityFlags, numPoints, 0, sumImpulses);
    const hkUint8 modTypes = getModTypes(bcfg, manifold);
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
}
