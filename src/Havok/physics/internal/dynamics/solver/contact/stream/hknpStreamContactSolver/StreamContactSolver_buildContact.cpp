// Q14: Use the explicit SIMD interface and inline the solver helpers in both body paths.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define hkPackedUnitVector_m_offset hkPackedUnitVector_m_offset_2
#include "hknpCollisionTypes.h"

// The PDB identifies the target and the types marked below. We chose the remaining helper and local names.
// Size of the friction block of a contact, by friction type.
extern const int StreamContactSolver_sizeoOfJacFriction_frictionDataSize[];

// src: PC_PDB_2019 (hknpSpaceSplitter::isLinkFlipped, 0x1416d5db0)
class hknpSpaceSplitter
{
public:
    // Q14: Cast the cell difference to unsigned before taking its sign bit.
    static __forceinline hkUint32 isLinkFlipped(int cellIndexA, int cellIndexB)
    {
        return static_cast<hkUint32>(cellIndexB - cellIndexA) >> 31;
    }
};

// src: PC_PDB_2019 (hknpMotion::isStatic): solver velocity 0 belongs to the fixed world. A free function here, because the shared class does not declare it.
__forceinline bool isStatic(const hknpMotion* motion)
{
    return motion->m_solverId == hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant>(0);
}

// Q14: Use accessors for solver IDs, the friction normal, plane edges and friction points.
__forceinline hkUint32 getSolverId(const hknpCdBodyBase& body)
{
    return body.m_motion->m_solverId.value();
}

__forceinline const hkVector4f& getNormal(const hknpManifold* manifold)
{
    return manifold->m_normal;
}

__forceinline const hkVector4f& getPosition(const hknpManifold* manifold, int index)
{
    return manifold->m_positions[index];
}

// src: PC_PDB_2019 header of the contact Jacobians of one manifold
struct hknpStreamContactJacobian
{
    hkUint8 m_type, m_flags, m_numPoints, m_frictionType;
    hkUint8 m_modTypes, m_manifoldType, m_clipImpulseFraction, m_padding0;
    unsigned int m_bodyA, m_bodyB;
    unsigned int m_solverVelIdA, m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

struct hknpContactJacobian;
// src: PC_PDB_2019 hknpModifier: the function after manifoldDestroyedCallback in its table.
// Q14: Extend the shared modifier through its next virtual slot. The subclass name is ours.
class hknpModifierContactJacobianSlot : public hknpModifier
{
public:
    // The callback index of postContactJacobianSetup in hknpModifierManager::m_modifiersPerFunction.
    enum FunctionType
    {
        FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 2
    };
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext& tl, const hknpSolverInfo& solverInfo,
                                          const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
                                          const hknpManifoldCollisionCache* cache, const hknpManifold* manifold,
                                          hknpContactJacobian* jacobian, int manifoldIndex);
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
struct JacModHdr
{
    unsigned m_bodyFlags;
    hkUint8 m_modTypes, m_pad1[11];
};
// src: PC_PDB_2019 surface velocity data
struct JacModSurfaceVel
{
    hkVector4f m_deltaRhs;
};
// src: PC_PDB_2019 inertia factors
struct JacModInertiaFactor
{
    hkHalf m_inertiaFactorA[4], m_inertiaFactorB[4];
};
// src: PC_PDB_2019 manifold modifier data
struct JacModMfoldData
{
    unsigned m_shapeKeyA, m_shapeKeyB;
    unsigned m_pad[2];
};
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

    // Q14: Read linear and angular friction axes by reference and update the W lanes through setters.
    __forceinline const hkVector4f& getAngular(int body) const { return m_angular[body]; }
    __forceinline const hkVector4f& getLinear() const { return m_linear0; }
    __forceinline hkVector4f& getLinear() { return m_linear0; }
    __forceinline void setEffMass(const hkSimdFloat32& mass) { m_angular[0].setComponent<3>(mass); }
    __forceinline void setRHS(const hkSimdFloat32& rhs) { m_linear0.setComponent<3>(rhs); }
    __forceinline void setUserValue(const hkSimdFloat32& x) { m_angular[1].setComponent<3>(x); }
    __forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
};
namespace hkBlockStreamBase
{
// src: PC_PDB_2019 one block of a stream: 32 bytes of header, then the data
struct Block
{
    enum
    {
        BLOCK_DATA_SIZE = 0xfe0
    };
    __declspec(align(16)) hkUint32 m_numElementsAndBytesUsed;
    int m_blockIndexInStream;
    Block* m_next;
    hkBlockStreamAllocator* m_allocator;
    Stream* m_blockStream;
    __declspec(align(16)) hkUint8 m_data[BLOCK_DATA_SIZE];
    __forceinline void* begin() { return &m_data[0]; }
};
// src: PC_PDB_2019 appends elements to a stream
class Writer
{
public:
    // src: PC_PDB_2019 0x1416d5ed0
    __forceinline void* reserve(int numBytes)
    {
        if (m_currentByteLocation + numBytes <= Block::BLOCK_DATA_SIZE)
        {
            return hkAddByteOffset(m_currentBlock->begin(), m_currentByteLocation);
        }
        return allocateAndAccessNewBlock();
    }
    // src: PC_PDB_2019 0x1416d4950
    __forceinline void advance(int numBytes)
    {
        // Q14: Increment the byte cursor before storing the updated element count.
        const int numElems = m_currentBlockNumElems + 1;
        m_currentByteLocation += numBytes;
        m_currentBlockNumElems = numElems;
    }
    Stream* m_blockStream;
    Block* m_currentBlock;
    int m_currentByteLocation, m_currentBlockNumElems;
    void* m_tlAllocator;
    hkBool m_finalized;
    int m_accessSize;

protected:
    void* allocateAndAccessNewBlock();
};
}
// src: PC_PDB_2019 contact Jacobian stream writer
class hknpCsContactJacWriter : public hkBlockStreamBase::Writer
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
    // Q14: Use setW to store mass and RHS in the angular contact row.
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
struct SolveStateHdr
{
    float frictionFraction, firstNormalImpulse;
};
__forceinline int sizeOfSolveState(int numPoints)
{
    return sizeof(SolveStateHdr) + (numPoints - 1) * sizeof(float);
}

// src: PC_PDB_2019 (StreamContactSolver::WriterHelperBasic): writing at a plain pointer
struct WriterHelperBasic
{
    // Q14: Use typed reservations and advance a byte cursor for each row or pair.
    template <class T> static __forceinline T* reserve(void* current, int size) { return reinterpret_cast<T*>(current); }
    template <class T> static __forceinline T* reserveBatch(void* current, int n, T*) { return reinterpret_cast<T*>(current); }
    template <class T> static __forceinline void advance(void*& current, int size) { current = hkAddByteOffset(current, size); }
    template <class T> static __forceinline void advanceBatch(void*& current, int n, T*)
    {
        current = hkAddByteOffset(current, n * sizeof(T));
    }
};

template <int NumJacs> struct WriterHelper;

// src: PC_PDB_2019 (StreamContactSolver::WriterHelper<1>): one jacobian of a stream, its full size is reserved at once
template <> struct WriterHelper<1>
{
    hknpCsContactJacWriter* m_writer;
    void* m_address;
    int m_fullSize;

    // src: PC_PDB_2019 0x1416d1470
    __forceinline WriterHelper(hknpCsContactJacWriter* writer, bool pathStaticB, int fullSize)
    {
        m_writer = writer;
        m_fullSize = fullSize;
        m_address = writer->reserve(fullSize);
    }
    template <class T> __forceinline T* reserve(int size) { return WriterHelperBasic::reserve<T>(m_address, size); }
    template <class T> __forceinline void advance(int size) { WriterHelperBasic::advance<T>(m_address, size); }
    template <class T> __forceinline T* reserveBatch(int n, T* t)
    {
        return WriterHelperBasic::reserveBatch<T>(m_address, n, t);
    }
    template <class T> __forceinline void advanceBatch(int n, T* t) { WriterHelperBasic::advanceBatch<T>(m_address, n, t); }
    template <class T> __forceinline T* reserve() { return reserve<T>(sizeof(T)); }
    template <class T> __forceinline void advance() { advance<T>(sizeof(T)); }
    // src: PC_PDB_2019 0x1416d4920
    __forceinline void end() { m_writer->advance(m_fullSize); }
};

// Q14: Extract the three friction components through inline lane helpers.
template <int I> __forceinline hkSimdFloat32 el(const hkVector4f& v)
{
    return v.getComponent<I>();
}
__forceinline hkSimdFloat32 el0(const hkVector4f& v)
{
    return el<0>(v);
}
__forceinline hkSimdFloat32 el1(const hkVector4f& v)
{
    return el<1>(v);
}
__forceinline hkSimdFloat32 el2(const hkVector4f& v)
{
    return el<2>(v);
}

// Q14: Keep row outputs disjoint and square the axes from the stored rows before weighting each body.
template <int StaticB, class Jac>
__forceinline void buildPairEffMass(const hkVector4f& invInertiaA, const hkVector4f& invInertiaB,
                                    const hkSimdFloat32& effmFactor, Jac* __restrict ja0, Jac* __restrict ja1)
{
    hkVector4f angA0;
    angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]);
    angA0.zeroComponent<3>();
    angA0.mul(invInertiaA);
    hkVector4f angA1;
    angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]);
    angA1.zeroComponent<3>();
    angA1.mul(invInertiaA);
    hkVector4f sum0, sum1, sm;
    if (!StaticB)
    {
        hkVector4f angB0;
        angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]);
        angB0.zeroComponent<3>();
        angB0.mul(invInertiaB);
        hkVector4f angB1;
        angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]);
        angB1.zeroComponent<3>();
        angB1.mul(invInertiaB);
        sum0.setAdd(angA0, angB0);
        sum1.setAdd(angA1, angB1);
        sm.setAdd(invInertiaA, invInertiaB);
    }
    else
    {
        sum0 = angA0;
        sum1 = angA1;
        sm = invInertiaA;
    }
    sum0.setW(sm);
    sum1.setW(sm);
    hkSimdFloat32 effm0, effm1;
    effm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, sum0.horizontalAdd<4>());
    effm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, sum1.horizontalAdd<4>());
    ja0->setEffMass(effm0);
    ja1->setEffMass(effm1);
}

template <int StaticB, class Jac>
__forceinline void buildPairLinearJac_fromAxes(const hkRotationf& orientA, const hkVector4f& invInertiaA,
                                               const hkRotationf& orientB, const hkVector4f& invInertiaB,
                                               const hkSimdFloat32& effmFactor, const hkVector4f& angAxisA0,
                                               const hkVector4f& angAxisB0, const hkVector4f& angAxisA1,
                                               const hkVector4f& angAxisB1, Jac* __restrict ja0, Jac* __restrict ja1)
{
    ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
    ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
    // Q14: Bind both B outputs by reference after rotating the two A axes.
    hkVector4f& axisB0 = ja0->m_angular[1];
    hkVector4f& axisB1 = ja1->m_angular[1];
    if (!StaticB)
        axisB0._setRotatedInverseDir(orientB, angAxisB0);
    else
        axisB0.setZero();
    if (!StaticB)
        axisB1._setRotatedInverseDir(orientB, angAxisB1);
    else
        axisB1.setZero();

    buildPairEffMass<StaticB>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
}

template <int StaticB, class Jac>
__forceinline void buildPairLinearJac_sameDir(const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
                                              const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
                                              const hkVector4f& position0, const hkVector4f& position1,
                                              const hkVector4f& direction, const hkSimdFloat32& effmFactor, Jac* __restrict ja0,
                                              Jac* __restrict ja1)
{
    hkVector4f armA0;
    armA0.setSub(position0, comA);
    hkVector4f armA1;
    armA1.setSub(position1, comA);
    hkVector4f armB0;
    if (!StaticB)
        armB0.setSub(position0, comB);
    hkVector4f armB1;
    if (!StaticB)
        armB1.setSub(position1, comB);

    hkVector4f angAxisA0;
    angAxisA0.setCross(armA0, direction);
    hkVector4f angAxisA1;
    angAxisA1.setCross(armA1, direction);
    hkVector4f angAxisB0;
    if (!StaticB)
        angAxisB0.setCross(direction, armB0);
    hkVector4f angAxisB1;
    if (!StaticB)
        angAxisB1.setCross(direction, armB1);

    buildPairLinearJac_fromAxes<StaticB>(orientA, invInertiaA, orientB, invInertiaB, effmFactor, angAxisA0, angAxisB0,
                                         angAxisA1, angAxisB1, ja0, ja1);
}

template <int StaticB, int Projected, class Jac>
__forceinline void buildPairLinearJac_samePos(const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
                                              const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
                                              const hkVector4f& projDirA, const hkSimdFloat32& projDistA,
                                              const hkVector4f& position, const hkVector4f& direction0,
                                              const hkVector4f& direction1, const hkSimdFloat32& effmFactor,
                                              Jac* __restrict ja0, Jac* __restrict ja1)
{
    hkVector4f armA;
    armA.setSub(position, comA);
    // Q14: Project the first arm before computing the second arm and the cross products.
    if (Projected)
        armA.addMul(projDirA, projDistA);
    hkVector4f armB;
    if (!StaticB)
        armB.setSub(position, comB);

    hkVector4f angAxisA0;
    angAxisA0.setCross(armA, direction0);
    hkVector4f angAxisA1;
    angAxisA1.setCross(armA, direction1);
    hkVector4f angAxisB0;
    if (!StaticB)
        angAxisB0.setCross(direction0, armB);
    hkVector4f angAxisB1;
    if (!StaticB)
        angAxisB1.setCross(direction1, armB);

    buildPairLinearJac_fromAxes<StaticB>(orientA, invInertiaA, orientB, invInertiaB, effmFactor, angAxisA0, angAxisB0,
                                         angAxisA1, angAxisB1, ja0, ja1);
}

template <int StaticB, int AngularOnly>
__forceinline void calcEffMass(const hkVector4f& invInertiaA, const hkVector4f& axisAL, const hkVector4f& invInertiaB,
                               const hkVector4f& axisBL, const hkSimdFloat32& effmFactor, hkSimdFloat32* effm)
{
    // Q14: Accumulate weighted angular terms in A and include the mass lane only for linear rows.
    hkVector4f angA;
    angA.setMul(axisAL, axisAL);
    angA.zeroComponent<3>();
    hkVector4f angB;
    if (!StaticB)
    {
        angB.setMul(axisBL, axisBL);
        angB.zeroComponent<3>();
    }

    angA.mul(invInertiaA);
    if (!StaticB)
        angB.mul(invInertiaB);
    if (!StaticB)
        angA.add(angB);

    if (AngularOnly)
    {
        effm->setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, angA.horizontalAdd<3>());
    }
    else
    {
        hkVector4f sm;
        if (!StaticB)
            sm.setAdd(invInertiaA, invInertiaB);
        else
            sm = invInertiaA;
        angA.setW(sm);
        effm->setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, angA.horizontalAdd<4>());
    }
}

// Q14: Rotate into locals and store the axes before evaluating each single row mass.
template <int StaticB>
__forceinline void calcLinearJac(const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
                                 const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
                                 const hkVector4f& position, const hkVector4f& direction, const hkSimdFloat32& effmFactor,
                                 hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
{
    hkVector4f armA;
    armA.setSub(position, comA);
    hkVector4f armB;
    if (!StaticB)
        armB.setSub(position, comB);

    hkVector4f angAxisA;
    angAxisA.setCross(armA, direction);
    hkVector4f angAxisB;
    if (!StaticB)
        angAxisB.setCross(direction, armB);

    hkVector4f angAxisAL;
    angAxisAL._setRotatedInverseDir(orientA, angAxisA);
    hkVector4f angAxisBL;
    if (!StaticB)
        angAxisBL._setRotatedInverseDir(orientB, angAxisB);

    *jacAngA = angAxisAL;
    if (!StaticB)
        *jacAngB = angAxisBL;
    else
        jacAngB->setZero();

    calcEffMass<StaticB, 0>(invInertiaA, angAxisAL, invInertiaB, angAxisBL, effmFactor, &jacEffm);
}

template <int StaticB>
__forceinline void calcAngularJac(const hkRotationf& orientA, const hkVector4f& invInertiaA, const hkRotationf& orientB,
                                  const hkVector4f& invInertiaB, const hkVector4f& direction, const hkSimdFloat32& effmFactor,
                                  hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
{
    hkVector4f negDir;
    if (!StaticB)
        negDir.setNeg<4>(direction);

    hkVector4f angAxisAL;
    angAxisAL._setRotatedInverseDir(orientA, direction);
    hkVector4f angAxisBL;
    if (!StaticB)
        angAxisBL._setRotatedInverseDir(orientB, negDir);

    *jacAngA = angAxisAL;
    if (!StaticB)
        *jacAngB = angAxisBL;
    else
        jacAngB->setZero();

    calcEffMass<StaticB, 1>(invInertiaA, angAxisAL, invInertiaB, angAxisBL, effmFactor, &jacEffm);
}

template <int StaticB>
__forceinline hkSimdFloat32 diffPointVelsForJac(const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB,
                                                const hkVector4f& angVelB, const hkVector4f& jacLinA, const hkVector4f& jacAngA,
                                                const hkVector4f& jacAngB)
{
    // Q14: Accumulate angular products in A and add the linear dot product to the horizontal sum.
    hkVector4f mulA;
    mulA.setMul(jacAngA, angVelA);
    hkVector4f mulB;
    if (!StaticB)
        mulB.setMul(jacAngB, angVelB);
    if (!StaticB)
        mulA.add(mulB);
    hkVector4f linDiff;
    if (!StaticB)
        linDiff.setSub(linVelA, linVelB);
    else
        linDiff = linVelA;
    return mulA.horizontalAdd<3>() + linDiff.dot<3>(jacLinA);
}

template <class Jac>
__forceinline void calcLinearRhs(const hknpSolverInfo& si, hkUint8 reset, const hkSimdFloat32& linRecovVel,
                                 const hkSimdFloat32& expRecovVel, const hkSimdFloat32& dist, const hkSimdFloat32& prevVel,
                                 const hkSimdFloat32& prevRhs, const Jac* ja, hkSimdFloat32* __restrict distOffsetInOut,
                                 hkSimdFloat32* __restrict rhsOut)
{
    // Q14: Use scalar operators for recovery and the threshold, with setSub for the second order error.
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

        hkSimdFloat32 negEstimRhs;
        negEstimRhs.setMin(estimRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        hkSimdFloat32 secondOrderError;
        secondOrderError.setSub(negEstimRhs, rhs);

        distOffset = distOffset + recoveryDist;
        rhs.sub(recoveryDist);

        secondOrderError.setSelect(
            secondOrderError.greater(linRecoveryDist + recoveryDist * hkSimdFloat32::getConstant<HK_QUADREAL_2>()),
            secondOrderError, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

        distOffset.sub(secondOrderError);
        rhs.add(secondOrderError);

        distOffset.setMax(distOffset, dist - recoveryDist);
        distOffset.setMin(distOffset, -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());

        *distOffsetInOut = distOffset;
        *rhsOut = rhs;
    }
}

// src: PC_PDB_2019 (hkcdManifold4::getDistance, 0x1416d4df0)
__forceinline hkSimdFloat32 getDistance(const hkcdManifold4& manifold, int i)
{
    hkSimdFloat32 d;
    d.load<1>(&manifold.m_distances[i]);
    return d;
}

template <int StaticB, class Jac>
__forceinline void buildLinearRhs(const hknpSolverInfo& si, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
                                  const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB, const hknpManifold& manifold,
                                  hkUint8 reset, const hkSimdFloat32& linRecovVel, const hkSimdFloat32& expRecovVel, int pi,
                                  Jac* ja, float* __restrict distanceOffsets, float* __restrict prevFrameRhss)
{
    // Q14: Load both history scalars before projecting velocity and store them before setting the row RHS.
    hkSimdFloat32 distOffset;
    distOffset.load<1>(&distanceOffsets[pi]);
    hkSimdFloat32 prevRhs;
    prevRhs.load<1>(&prevFrameRhss[pi]);

    const hkSimdFloat32 dpv0 = diffPointVelsForJac<StaticB>(prevLinVelA, prevAngVelA, prevLinVelB, prevAngVelB,
                                                            manifold.m_normal, ja->m_angular[0], ja->m_angular[1]);
    hkSimdFloat32 rhs;
    calcLinearRhs(si, reset, linRecovVel, expRecovVel, getDistance(manifold, pi), dpv0, prevRhs, ja, &distOffset, &rhs);
    distOffset.store<1>(&distanceOffsets[pi]);
    rhs.store<1>(&prevFrameRhss[pi]);
    ja->setRhs(-si.m_rhsFactor * rhs);
}

template <bool STATIC_B>
__forceinline void calcFrictionRhs(const hknpSolverInfo& si, const hkVector4f& comA, const hkRotationf& orientA,
                                   const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& comB,
                                   const hkRotationf& orientB, const hkVector4f& linVelB, const hkVector4f& angVelB,
                                   const hkVector4f& point, const hkVector4f& normal, const hkVector4f& dir0,
                                   const hkVector4f& dir1, const hkSimdFloat32& rhsMul, hkVector4f& integratedRhs,
                                   hkVector4f& rhsOut)
{
    hkVector4f armA;
    armA.setSub(point, comA);
    hkVector4f armB;
    if (!STATIC_B)
    {
        armB.setSub(point, comB);
    }
    // Q14: Share the world rotations and split the point velocity calculation by body type.
    hkVector4f angVelWsA;
    angVelWsA._setRotatedDir(orientA, angVelA);
    hkVector4f angVelWsB;
    if (!STATIC_B)
    {
        angVelWsB._setRotatedDir(orientB, angVelB);
    }
    hkVector4f vel;
    if (STATIC_B)
    {
        hkVector4f velA;
        velA.setCross(angVelWsA, armA);
        vel.setAdd(linVelA, velA);
    }
    else
    {
        hkVector4f velA, velB;
        velA.setCross(angVelWsA, armA);
        velB.setCross(angVelWsB, armB);
        hkVector4f linVel;
        linVel.setSub(linVelA, linVelB);
        vel.setAdd(linVel, velA);
        vel.sub(velB);
        angVelWsA.sub(angVelWsB);
    }
    // Q14: Integrate angular velocity with addMul and scale it in place.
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
__forceinline void calcEffMassBlock2D(const hkVector4f& invInertiaA, const hkp1Lin2AngJacobian& jacA,
                                      const hkVector4f& invInertiaB, const hkp1Lin2AngJacobian& jacB,
                                      const hkSimdFloat32& effmFactor, hkSimdFloat32& invA, hkSimdFloat32& invC,
                                      hkSimdFloat32& invD)
{
    // Q14: Combine the off-diagonal products in a local helper and invert the symmetric block with a scaled reciprocal.
    struct Internal
    {
        static __forceinline hkSimdFloat32 calcNonDiag(const hkVector4f& _invInertiaA, const hkVector4f& _invInertiaB,
                                                       const hkp1Lin2AngJacobian& _jacA, const hkp1Lin2AngJacobian& _jacB)
        {
            hkVector4f lin;
            lin.setMul(_jacA.getLinear(), _jacB.getLinear());

            hkVector4f ang0;
            ang0.setMul(_jacA.getAngular(0), _jacB.getAngular(0));
            hkVector4f ang1;
            if (!StaticB)
                ang1.setMul(_jacA.getAngular(1), _jacB.getAngular(1));

            hkVector4f lin0;
            lin0.setBroadcast<3>(_invInertiaA);
            hkVector4f lin1;
            if (!StaticB)
                lin1.setBroadcast<3>(_invInertiaB);
            lin0.setMul(lin0, lin);
            if (!StaticB)
                lin1.setMul(lin1, lin);

            ang0.mul(_invInertiaA);
            if (!StaticB)
                ang1.mul(_invInertiaB);

            if (!StaticB)
                lin0.add(lin1);
            if (!StaticB)
                ang0.add(ang1);

            lin0.add(ang0);

            return lin0.horizontalAdd<3>();
        }
    };

    const hkSimdFloat32 nonDiag = Internal::calcNonDiag(invInertiaA, invInertiaB, jacA, jacB);
    const hkSimdFloat32 a = effmFactor * jacA.getEffMassSr().reciprocal();
    const hkSimdFloat32 b = effmFactor * jacB.getEffMassSr().reciprocal();

    const hkSimdFloat32 det = a * b - nonDiag * nonDiag;
    hkSimdFloat32 idet;
    idet.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(effmFactor, det);

    invA = b * idet;
    invC = a * idet;
    invD = -nonDiag * idet;
}

// Q14: Return the normal and center through references and compute the radius by value.
template <class ManifoldT> __forceinline void calcFrictCenter(const ManifoldT* manifold, hkVector4f& normal, hkVector4f& center)
{
    normal = getNormal(manifold);
    center.setZero();
    for (int i = 0; i < manifold->m_numPoints; ++i)
    {
        const hkVector4f pos = getPosition(manifold, i);
        center.add(pos);
    }
    hkSimdFloat32 invCount;
    invCount.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(hkSimdFloat32::fromInt32(manifold->m_numPoints));
    center.mul(invCount);
}

__forceinline hkSimdFloat32 calcFrictContactRad(const hknpManifold* manifold, const hkVector4f& applPoint)
{
    hkVector4f vec;
    vec.setSub(applPoint, getPosition(manifold, 0));
    const hkSimdFloat32 lengthSqrd = vec.lengthSquared<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();
    return lengthSqrd.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
}

template <int StaticB>
__forceinline void buildJac3dFriction(const hknpSolverInfo& si, const hknpManifold* manifold, const BuildConfig& bcfg,
                                      const hkVector4f& invInertiaA, const hkVector4f& prevLinVelA,
                                      const hkVector4f& prevAngVelA, const hkVector4f& invInertiaB,
                                      const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB, float sumImpulses,
                                      hkVector4f* integratedFrictionRhs, Jac3dFriction* jfOut)
{
    hkVector4f frictApplyNormal;
    hkVector4f frictApplyPoint;
    hkSimdFloat32 frictContactRadius;
    calcFrictCenter(manifold, frictApplyNormal, frictApplyPoint);
    frictContactRadius = calcFrictContactRad(manifold, frictApplyPoint);

    {
        // Q14: Convert the scalar and SIMD multipliers separately and store the impulse cap before friction.
        const float frictRhsMul = bcfg.m_frictionRhsMultiplier.getReal();
        float friction = bcfg.m_friction.getReal();
        friction += bcfg.m_staticFrictionExtra.getReal() * frictRhsMul;
        jfOut->m_maxImpulse = sumImpulses * si.m_invNumSteps * si.m_invNumMicroSteps * friction;
        jfOut->m_iterativeFriction = friction;
    }
    frictContactRadius.store<1>(&jfOut->m_contactRadius);

    // Q14: Bind the second tangent before the first and pass them to the basis calculation in row order.
    hkVector4f& frictTan2 = jfOut->m_jacDir1.getLinear();
    hkVector4f& frictTan1 = jfOut->m_jacDir0.getLinear();
    hkVector4UtilImpl<float>::calculatePerpendicularNormalizedVectors<false>(frictApplyNormal, frictTan1, frictTan2);
    hkVector4f frictRhs;
    {
        hkSimdFloat32 frictRhsMul;
        frictRhsMul.setFromHalf(bcfg.m_frictionRhsMultiplier);
        calcFrictionRhs<StaticB>(si, bcfg.m_comA, bcfg.m_orientA, prevLinVelA, prevAngVelA, bcfg.m_comB, bcfg.m_orientB,
                                 prevLinVelB, prevAngVelB, frictApplyPoint, frictApplyNormal, frictTan1, frictTan2, frictRhsMul,
                                 *integratedFrictionRhs, frictRhs);
    }

    hkSimdFloat32 minDist;
    minDist.load<1>(&manifold->m_minimumDistance);
    buildPairLinearJac_samePos<StaticB, 1>(bcfg.m_comA, bcfg.m_orientA, invInertiaA, bcfg.m_comB, bcfg.m_orientB, invInertiaB,
                                           frictApplyNormal, minDist, frictApplyPoint, frictTan1, frictTan2, si.m_damping,
                                           &jfOut->m_jacDir0, &jfOut->m_jacDir1);
    jfOut->m_jacDir0.setRHS(el0(frictRhs));
    jfOut->m_jacDir1.setRHS(el1(frictRhs));
    {
        hkSimdFloat32 invA, invC, invD;
        calcEffMassBlock2D<StaticB>(invInertiaA, jfOut->m_jacDir0, invInertiaB, jfOut->m_jacDir1, si.m_damping, invA, invC,
                                    invD);
        jfOut->m_jacDir0.setUserValue(invA);
        jfOut->m_jacDir1.setUserValue(invC);
        invD.store<1>(&jfOut->m_invJac01);
    }

    // Q14: Bind the twist row by reference and scale the reciprocal radius by damping.
    hkp2AngJacobian& twist = jfOut->m_jacAng;
    hkSimdFloat32 invRadius;
    invRadius.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(frictContactRadius);
    const hkSimdFloat32 effMassFactor = si.m_damping * invRadius;
    hkSimdFloat32 jacEffm;
    calcAngularJac<StaticB>(bcfg.m_orientA, invInertiaA, bcfg.m_orientB, invInertiaB, frictApplyNormal, effMassFactor,
                            &twist.m_angular[0], &twist.m_angular[1], jacEffm);
    twist.setEffMass(jacEffm);
    twist.setAngularRhs(el2(frictRhs));
}

__forceinline int sizeoOfUpToSurfaceVel(const JacModHdr* jmh)
{
    return jmh->m_modTypes ? sizeof(JacModHdr) : 0;
}
__forceinline int sizeoOfUpToInertiaFactor(const JacModHdr* jmh)
{
    return sizeoOfUpToSurfaceVel(jmh) + ((jmh->m_modTypes & 2) ? sizeof(JacModSurfaceVel) : 0);
}
__forceinline int sizeoOfUpToMfoldData(const JacModHdr* jmh)
{
    return sizeoOfUpToInertiaFactor(jmh) + ((jmh->m_modTypes & 1) ? sizeof(JacModInertiaFactor) : 0);
}
__forceinline int sizeoOfJacModData(hkUint8 modTypes, int numPoints)
{
    if (modTypes)
    {
        // Q14: Select the optional sizes and mask the manifold record size at native width.
        return sizeof(JacModHdr) + ((modTypes & 2) ? sizeof(JacModSurfaceVel) : 0) +
               ((modTypes & 1) ? sizeof(JacModInertiaFactor) : 0) +
               (((modTypes & 0x1c) ? ~size_t(0) : 0) & sizeof(JacModMfoldData));
    }
    return 0;
}

template <class To, class From> __forceinline To* byteOffset(From* base, int offset)
{
    return reinterpret_cast<To*>(hk_size_t(base) + offset);
}
__forceinline JacModInertiaFactor* getJacModInertiaFactor(const JacModHdr* jmh)
{
    return byteOffset<JacModInertiaFactor>(jmh, sizeoOfUpToInertiaFactor(jmh));
}
}

// src: PC_PDB_2019 (hknpStreamContactJacobianUtil): finds the parts of a finished stream contact Jacobian
class hknpStreamContactJacobianUtil
{
public:
    static __forceinline hknpStreamContactSolverTypes::JacModSurfaceVel* getJacModSurfaceVel(
        const hknpStreamContactSolverTypes::JacModHdr* jmh)
    {
        return StreamContactSolver::byteOffset<hknpStreamContactSolverTypes::JacModSurfaceVel>(
            jmh, StreamContactSolver::sizeoOfUpToSurfaceVel(jmh));
    }
    static __forceinline hknpStreamContactSolverTypes::JacModMfoldData* getJacModMfoldData(
        const hknpStreamContactSolverTypes::JacModHdr* jmh)
    {
        return StreamContactSolver::byteOffset<hknpStreamContactSolverTypes::JacModMfoldData>(
            jmh, StreamContactSolver::sizeoOfUpToMfoldData(jmh));
    }
};

namespace StreamContactSolver
{

// Q14: Keep record initialization and the post-build callbacks in separate helpers.
__forceinline void buildModifierData(const hknpManifold* mfold, hkUint8 modTypes, unsigned int bodyFlags,
                                     JacModHdr* __restrict jmh)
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

// Q14: Bind the raw flags by reference and pass the converted flags by value. The wrapper name is ours.
// The shared hknpCollisionFlags constructor is explicit.
struct hknpBodyFlagsArg : hknpCollisionFlags
{
    __forceinline hknpBodyFlagsArg(const int& f) : hknpCollisionFlags(f) {}
};

__forceinline unsigned int isFunctionRegistered(const hknpModifierManager* m, int function, hknpBodyFlagsArg flags)
{
    return m->m_modifiersPerFunction[function].m_allEnablingFlags & flags.get();
}

__forceinline void firePostBuildModifiers(const hknpSimulationThreadContext* tc, const hknpModifierManager* modMan,
                                          const hknpSolverInfo& si, const hknpManifold* manifold, const hknpCdBodyBase& bodyA,
                                          const hknpCdBodyBase& bodyB, hknpStreamContactJacobian* jh,
                                          hknpManifoldCollisionCache* cache, unsigned int bodyFlags)
{
    if (isFunctionRegistered(modMan, hknpModifierContactJacobianSlot::FUNCTION_POST_CONTACT_JACOBIAN_SETUP, bodyFlags))
    {
        const hknpModifierManager::ModifierEntries& modifiersPerFunction =
            tc->m_modifierManager
                ->m_modifiersPerFunction[hknpModifierContactJacobianSlot::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
        int uniqueIterator = 0;
        do
        {
            if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.get() & bodyFlags)
            {
                static_cast<hknpModifierContactJacobianSlot*>(modifiersPerFunction.m_entries[uniqueIterator].m_modifier)
                    ->postContactJacobianSetup(*tc, si, bodyA, bodyB, cache, manifold,
                                               reinterpret_cast<hknpContactJacobian*>(jh), 0);
            }
        } while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
        // Q14: Compare the updated impulse cap against the Havok huge value in single precision.
        if (jh->m_clipMaxImpulse <= 1.8446726e+019f)
            jh->m_type &= ~8;
    }
}

__forceinline int decidePathPure(const hkHalf& clipImpulseMax, const hknpManifoldCollisionCache* cache)
{
    return cache && clipImpulseMax.isMax() ? 1 : 0;
}

// src: PC_PDB_2019 0x1416bf3a0 <1,1,1>, 0x1416c1930 <1,0,1>, 0x1416c0650 <1,1,3>, 0x1416c3040 <1,0,3>
template <int UsePairs, int StaticB, int WriterNumJacs>
__forceinline hknpStreamContactJacobian* buildContact(bool runtimePathStaticB, const hknpSolverInfo& si,
                                                      const hknpManifold* manifold, const BuildConfig& bcfg, BuildState& bs,
                                                      ConstraintState& cs, const hknpCdBodyBase& bodyA,
                                                      const hknpCdBodyBase& bodyB, hkUint8 isLinkFlipped, hkUint8 modTypes,
                                                      hkUint8 frictionType, float sumImpulses,
                                                      WriterHelper<WriterNumJacs>& writer)
{
    const hkUint8 treatAsNew = manifold->m_isNewSurface;
    // Only the writer for one Jacobian counts the solve state.
    if (WriterNumJacs == 1)
    {
        writer.m_writer->m_solveStateInfo.add(sizeOfSolveState(manifold->m_numPoints), manifold->m_numPoints);
    }
    // Q14: Reserve one header and keep its pointer across the callback and writer update.
    hknpStreamContactJacobian* __restrict jh = writer.reserve<hknpStreamContactJacobian>();
    {
        // Q14: Test the low byte, select the pure bit and combine it with the runtime static bit.
        const int pure = hkUint8(decidePathPure(bcfg.m_maxImpulse, manifold->m_collisionCache)) ? 8 : 0;
        jh->m_type = hkUint8(runtimePathStaticB ? pure | 1 : pure);
        // Q14: Set the base flags before ORing in the increased iteration bit.
        const hkUint8 flags = hkUint8((isLinkFlipped ? 1 : 0) | 4);
        jh->m_flags = flags;
        const hkUint8 converge = manifold->m_useIncreasedIterations ? 2 : 0;
        jh->m_flags |= converge;
        jh->m_numPoints = hkUint8(manifold->m_numPoints);
        jh->m_frictionType = frictionType;
        jh->m_manifoldCache = manifold->m_collisionCacheInMainMemory;
        jh->m_solverVelIdA = getSolverId(bodyA);
        jh->m_solverVelIdB = getSolverId(bodyB);
        jh->m_bodyA = bodyA.m_body->m_id.m_value;
        jh->m_bodyB = bodyB.m_body->m_id.m_value;

        // Q14: Choose the motion before projecting the first arm and form plane edges in point order.
        const hknpMotion* motion;
        if (isStatic(bodyB.m_motion))
        {
            motion = bodyA.m_motion;
        }
        else
        {
            motion = bodyB.m_motion;
        }
        hkVector4f arm;
        arm.setSub(manifold->m_positions[0], motion->m_centerOfMassAndMassFactor);
        jh->m_normal.setXYZ_W(manifold->m_normal, arm.dot<3>(manifold->m_normal));
        hkVector4f planeNormal;
        if (manifold->m_numPoints >= 3)
        {
            hkVector4f v0, v1;
            v0.setSub(getPosition(manifold, 1), getPosition(manifold, 0));
            v1.setSub(getPosition(manifold, 2), getPosition(manifold, 0));
            planeNormal.setCross(v0, v1);
            planeNormal.normalize<3>();
        }
        else
        {
            planeNormal = manifold->m_normal;
        }
        jh->m_contactPlaneNormal.pack(planeNormal);
        jh->m_clipImpulseFraction = bcfg.m_clipImpulseFraction;
        jh->m_clipMaxImpulse = bcfg.m_maxImpulse;
        jh->m_modTypes = modTypes;
        jh->m_manifoldType = manifold->m_manifoldType;
        writer.advance<hknpStreamContactJacobian>();
    }

    int numPoints = manifold->m_numPoints;
    // Q14: Handle zero and one before the pair in a two-point loop with separate row pointers per case.
    int bi = 0;
    do
    {
        enum
        {
            step = 2
        };
        switch (numPoints)
        {
        case 0:
            break;
        case 1:
        {
            JacAngular* __restrict ja0 = writer.reserve<JacAngular>();
            hkSimdFloat32 jacEffm;
            calcLinearJac<StaticB>(bcfg.m_comA, bcfg.m_orientA, cs.m_invInertiaA, bcfg.m_comB, bcfg.m_orientB, cs.m_invInertiaB,
                                   manifold->m_positions[bi], manifold->m_normal, si.m_damping, &ja0->m_angular[0],
                                   &ja0->m_angular[1], jacEffm);
            ja0->setEffMass(jacEffm);
            buildLinearRhs<StaticB>(si, bodyA.m_motion->m_previousStepLinearVelocity,
                                    bodyA.m_motion->m_previousStepAngularVelocity, bodyB.m_motion->m_previousStepLinearVelocity,
                                    bodyB.m_motion->m_previousStepAngularVelocity, *manifold, treatAsNew,
                                    bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi, ja0, cs.m_distanceOffsets,
                                    cs.m_prevFrameRhss);
            writer.advance<JacAngular>();
            break;
        }
        default:
        {
            JacAngular* __restrict ja0 = writer.reserveBatch<JacAngular>(2, 0);
            JacAngular* __restrict ja1 = ja0 + 1;
            buildPairLinearJac_sameDir<StaticB>(bcfg.m_comA, bcfg.m_orientA, cs.m_invInertiaA, bcfg.m_comB, bcfg.m_orientB,
                                                cs.m_invInertiaB, manifold->m_positions[bi], manifold->m_positions[bi + 1],
                                                manifold->m_normal, si.m_damping, ja0, ja1);
            buildLinearRhs<StaticB>(si, bodyA.m_motion->m_previousStepLinearVelocity,
                                    bodyA.m_motion->m_previousStepAngularVelocity, bodyB.m_motion->m_previousStepLinearVelocity,
                                    bodyB.m_motion->m_previousStepAngularVelocity, *manifold, treatAsNew,
                                    bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi, ja0, cs.m_distanceOffsets,
                                    cs.m_prevFrameRhss);
            buildLinearRhs<StaticB>(si, bodyA.m_motion->m_previousStepLinearVelocity,
                                    bodyA.m_motion->m_previousStepAngularVelocity, bodyB.m_motion->m_previousStepLinearVelocity,
                                    bodyB.m_motion->m_previousStepAngularVelocity, *manifold, treatAsNew,
                                    bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi + 1, ja1, cs.m_distanceOffsets,
                                    cs.m_prevFrameRhss);
            writer.advanceBatch<JacAngular>(2, 0);
            break;
        }
        }
        numPoints -= step;
        bi += step;
    } while (numPoints > 0);

    if (frictionType)
    {
        Jac3dFriction* __restrict jf = writer.reserve<Jac3dFriction>();
        buildJac3dFriction<StaticB>(si, manifold, bcfg, cs.m_invInertiaA, bodyA.m_motion->m_previousStepLinearVelocity,
                                    bodyA.m_motion->m_previousStepAngularVelocity, cs.m_invInertiaB,
                                    bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                                    sumImpulses, cs.m_integratedFrictionRhs, jf);
        writer.advance<Jac3dFriction>();
    }
    if (modTypes)
    {
        JacModHdr* __restrict jm = writer.reserve<JacModHdr>(sizeoOfJacModData(modTypes, manifold->m_numPoints));
        buildModifierData(manifold, modTypes, bcfg.m_bodyFlags.get(), jm);
    }
    firePostBuildModifiers(bcfg.m_tc, bcfg.m_modManager, si, manifold, bodyA, bodyB, jh, manifold->m_collisionCache,
                           bcfg.m_bodyFlags.get());
    writer.end();
    return jh;
}

// src: PC_PDB_2019 0x1416d5330
__forceinline float getSumImpulses(const float* impulses, int numPoints)
{
    float sum = 0.0f;
    // Q14: Reduce aligned groups of four horizontally and use a scalar sum for other counts.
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
// The friction block a contact needs: none, the full rows, or the rows that only a contact without impulse uses.
__forceinline unsigned char getFrictionType(float friction, unsigned short qualityFlags, int numPoints, unsigned char modTypes,
                                            float sumImpulses)
{
    const bool hasImpulse = (sumImpulses != 0.0f);
    unsigned char frictionType = 0;
    if (friction != 0.0f)
    {
        if (hasImpulse)
        {
            frictionType = 3;
        }
        else
        {
            frictionType = static_cast<unsigned char>((qualityFlags >> 11) & 4);
        }
    }
    return frictionType;
}

// src: PC_PDB_2019 0x1416d5110
__forceinline hkUint8 getModTypes(const BuildConfig& bcfg, const hknpManifold* manifold)
{
    hkUint8 modTypes = 0;
    modTypes |= bcfg.m_modManager->isFunctionRegistered(5, bcfg.m_bodyFlags) ? 8 : 0;
    modTypes |= bcfg.m_modManager->isFunctionRegistered(4, bcfg.m_bodyFlags) ? 4 : 0;
    if (bcfg.m_bodyFlags.get() & (1 << 25))
    {
        modTypes |= 2;
    }
    // Q14: Short-circuit the two inertia checks in body order.
    if (manifold->m_invInertiaAndMassFactorA.notEqual(hkVector4f::getConstant<HK_QUADREAL_1>()).anyIsSet() ||
        manifold->m_invInertiaAndMassFactorB.notEqual(hkVector4f::getConstant<HK_QUADREAL_1>()).anyIsSet())
    {
        modTypes |= 1;
    }
    if (manifold->m_manifoldType == hknpManifoldBase::TYPE_TOI)
    {
        modTypes |= 0x10;
    }
    return modTypes;
}

// src: PC_PDB_2019 0x1416d6210
__forceinline int sizeoOfFriction(int frictionType)
{
    return StreamContactSolver_sizeoOfJacFriction_frictionDataSize[frictionType];
}
// src: PC_PDB_2019 0x1416d6290
__forceinline int sizeoOfUpToFriction(int numPoints)
{
    return sizeof(hknpStreamContactJacobian) + numPoints * sizeof(JacAngular);
}
// src: PC_PDB_2019 0x1416d6310
__forceinline int sizeoOfUpToModData(int numPoints, hkUint8 frictionType)
{
    return sizeoOfUpToFriction(numPoints) + sizeoOfFriction(frictionType);
}
// src: PC_PDB_2019 0x1416d6130
__forceinline int sizeOfContact(int numPoints, hkUint8 frictionType, hkUint8 modTypes)
{
    return sizeoOfUpToModData(numPoints, frictionType) + sizeoOfJacModData(modTypes, numPoints);
}

// src: PC_PDB_2019 0x1416bc0b0
hknpStreamContactJacobian* buildContact(const hknpSolverInfo& solverInfo, const hknpManifold* manifold, const BuildConfig& bcfg,
                                        BuildState& bs, ConstraintState& cs, const hknpCdBodyBase& cdBodyA,
                                        const hknpCdBodyBase& cdBodyB, hknpCsContactJacWriter* writer)
{
    if (manifold->m_numPoints == 0)
    {
        return 0;
    }
    const hkUint8 isLinkFlipped =
        hkUint8(hknpSpaceSplitter::isLinkFlipped(cdBodyA.m_motion->m_cellIndex, cdBodyB.m_motion->m_cellIndex));
    const bool pathStaticB = isStatic(cdBodyB.m_motion);
    const int numPoints = manifold->m_numPoints;
    const float sumImpulses = getSumImpulses(cs.m_appliedImpulses, numPoints);
    const hkUint8 frictionType = getFrictionType(bcfg.m_friction, bcfg.m_qualityFlags, numPoints, 0, sumImpulses);
    const hkUint8 modTypes = getModTypes(bcfg, manifold);
    // Q14: Reserve the full stream entry in one writer and return both specializations through one exit.
    WriterHelper<1> writerHelper(writer, pathStaticB, sizeOfContact(manifold->m_numPoints, frictionType, modTypes));
    hknpStreamContactJacobian* jac;
    if (pathStaticB)
    {
        jac = buildContact<1, 1, 1>(pathStaticB, solverInfo, manifold, bcfg, bs, cs, cdBodyA, cdBodyB, isLinkFlipped, modTypes,
                                    frictionType, sumImpulses, writerHelper);
    }
    else
    {
        jac = buildContact<1, 0, 1>(pathStaticB, solverInfo, manifold, bcfg, bs, cs, cdBodyA, cdBodyB, isLinkFlipped, modTypes,
                                    frictionType, sumImpulses, writerHelper);
    }
    return jac;
}
}
