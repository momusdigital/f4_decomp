#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpMxContactSolver
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hknpCollisionTypes.h"

// src: PC_PDB_2019 hknpContactFrictionJacobian, hknpSolverStep and contact data layouts.
// The one-body specialization at 0x1417b6820 supplies the template structure.
// Helper signatures, template parameters and names within the helpers are our reconstruction.
// Both m_padding fields are part of the recorded layouts.
struct hknpContactFrictionJacobian {
    float m_frictionEffMass[3], m_frictionRadius[1];
    float m_frictionRhs[3], m_maxFrictionImpulse[1];
    hkHalf m_deltaFictionRhs[3], m_padding;
    __declspec(align(16)) hkHalf m_friction01Lin0[8];
    hkHalf m_friction0Ang01[8], m_friction1Ang01[8], m_frictionAngularAng01[8];
};

struct hknpSolverStep {
    hkPadSpu<int> m_currentStep;
    hkSimdFloat32 m_intregratePositionFactor;
    hkPadSpu<int> m_flags;
};

struct hknpManifoldCollisionCache;
struct hknpContactJacobianTypes {
    struct HeaderData {
        hkUint32 m_solverVelIdA, m_solverVelIdB;
        hknpBodyId m_bodyIdA, m_bodyIdB;
        hkUint32 m_shapeKeyA, m_shapeKeyB;
        hkUint8 m_cellIndexA, m_cellIndexB, m_manifoldType, m_isLinkFlipped;
        hkUint8 m_numContactPoints, m_frictionEnabled, m_fractionOfClippedImpulseToApply, m_padding[1];
        hknpCollisionFlags m_enabledModifiers;
        float m_contactPointMinusComA_DotNormal;
        hknpManifoldCollisionCache *m_collisionCacheInMainMemory;
    };
    template <int N> struct __declspec(align(16)) ContactPointData {
        hkHalf m_angular[N][8];
        float m_effectiveMass[N], m_rhs[N];
    };
};

template <int N> struct hknpMxContactJacobianBase {
    hknpContactJacobianTypes::HeaderData m_manifoldData[N];
    hkUint8 m_disableNegImpulseClip, m_useIncreasedIterations, m_maxNumContactPoints, m_executeLastIterationOnly;
    float m_maxImpulsePerStep[N];
    __declspec(align(16)) float m_massChangerData[N];
    hkVector4f m_linear0[N];
    hknpContactJacobianTypes::ContactPointData<N> m_contactPointData[4];
    hknpContactFrictionJacobian m_friction[N];
};

// Q14: Inline the batch, friction and export helpers at their call sites.
// NumLanes is our name for the build-time stride in the solver temp.
// Q14: Specialize the indexed Mx operations for this stride and the dynamic-body flag.
// The wider cases are inferred from the Mx layout. Only the one-lane instance is defined below.
enum { NumLanes = 1 };

struct hknpContactSolverTemp {
    float m_impulseApplied[4][NumLanes];
};

// Our adapter for the single-lane scalar and the Mx array of scalars.
template <int N> struct ContactSums {
    typedef hkMxRealf<N> Type;
    static __forceinline hkSimdFloat32 &at(Type &value, int lane) { return value.m_real.r[lane]; }
};

template <> struct ContactSums<1> {
    typedef hkSimdFloat32 Type;
    static __forceinline hkSimdFloat32 &at(Type &value, int) { return value; }
};

template <int N, int DynamicB> struct VelocitiesForContactPoints {
    const hknpMxContactJacobianBase<N> *m_jac;
    int m_jacobianId;
    hknpContactSolverTemp *m_temps;
    hkMxVector<N> m_linear0, m_linearVelocityA, m_angularVelocityA, m_invInertiaA;
    hkMxVector<N> m_linearVelocityB, m_angularVelocityB, m_invInertiaB;
    typename ContactSums<N>::Type m_sumImpulses, m_sumImpulsesUnclipped;

    // Q14: Load the RHS after the angular pair. Form the linear difference and B's spin
    // before accumulating the angular projections and adding the linear term.
    __forceinline void getLinearDv0ForBatch(int point, hkMxVector<N> &relative, hkMxVector<N> &angularA,
                                            hkMxVector<N> &angularB, hkMxRealf<N> &rhs) const {
        reinterpret_cast<const hkMxHalf8<N> *>(m_jac->m_contactPointData[point].m_angular)
            ->unpack(angularA, angularB);
        rhs.load(m_jac->m_contactPointData[point].m_rhs);
        hkMxVector<N> linear, spinB;
        if (DynamicB) {
            linear.setSub(m_linearVelocityA, m_linearVelocityB);
            spinB.setMul(m_angularVelocityB, angularB);
        }
        relative.setMul(m_angularVelocityA, angularA);
        if (DynamicB) {
            relative.add(spinB);
            relative.addMul(linear, m_linear0);
        } else {
            relative.addMul(m_linearVelocityA, m_linear0);
        }
    }

    // Q14: Index the sums and the Jacobian directly with Lane. Select the limit
    // from the vector before clipping the scalar impulse.
    template <int Lane> __forceinline void clipImpulse(hkSimdFloat32 &impulse) {
        ContactSums<N>::at(m_sumImpulsesUnclipped, Lane).add(impulse);
        hkVector4f limits;
        limits.load<N>(m_jac->m_maxImpulsePerStep);
        hkSimdFloat32 threshold = limits.getComponent<Lane>();
        hkVector4fComparison clipped = impulse.greater(threshold);
        if (clipped.anyIsSet()) {
            hkSimdFloat32 fraction =
                hkSimdFloat32::fromInt32(m_jac->m_manifoldData[Lane].m_fractionOfClippedImpulseToApply) *
                hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>();
            impulse.setSelect(clipped, fraction * threshold, impulse);
        }
        ContactSums<N>::at(m_sumImpulses, Lane).add(impulse);
    }

    // Q14: Keep separate changes for A and B. Scale both inertias, broadcast both inverse
    // masses and project both linear changes before the angular ones. Add angular changes first.
    __forceinline void applyImpulseBatch(const hkMxVector<N> &angular, const hkMxVector<N> &angularB,
                                         const hkMxRealf<N> &applied) {
        hkMxVector<N> linearDv, angularDv, linearDvB, angularDvB;
        angularDv.setMul(applied, m_invInertiaA);
        if (DynamicB)
            angularDvB.setMul(applied, m_invInertiaB);
        linearDv.setScalarBroadcast<3>(angularDv);
        if (DynamicB)
            linearDvB.setScalarBroadcast<3>(angularDvB);
        linearDv.mul(m_linear0);
        if (DynamicB)
            linearDvB.mul(m_linear0);
        angularDv.mul(angular);
        if (DynamicB)
            angularDvB.mul(angularB);
        m_angularVelocityA.add(angularDv);
        m_linearVelocityA.add(linearDv);
        if (DynamicB) {
            m_angularVelocityB.add(angularDvB);
            m_linearVelocityB.sub(linearDvB);
        }
    }

    // Q14: Unroll the normal projections by lane, then apply the batch before accumulating the totals.
    template <bool Track> __forceinline void calculateAndApplyNormalForces(int contactPointIdx, hkVector4f &maxDv) {
        hkMxVector<N> angular, angularB, relative;
        hkMxRealf<N> rhs;
        getLinearDv0ForBatch(contactPointIdx, relative, angular, angularB, rhs);
        hkMxRealf<N> impulses;
        typename ContactSums<N>::Type totals;
        bool active = solveLane<Track, 0>(contactPointIdx, maxDv, relative, rhs, impulses, totals);
        if (N > 1)
            active |= solveLane<Track, 1>(contactPointIdx, maxDv, relative, rhs, impulses, totals);
        if (N > 2)
            active |= solveLane<Track, 2>(contactPointIdx, maxDv, relative, rhs, impulses, totals);
        if (N > 3)
            active |= solveLane<Track, 3>(contactPointIdx, maxDv, relative, rhs, impulses, totals);
        if (active) {
            applyImpulseBatch(angular, angularB, impulses);
            for (int lane = 0; lane < N; ++lane) {
                (ContactSums<N>::at(totals, lane) + impulses.m_real.r[lane])
                    .store<1>(m_temps->m_impulseApplied[contactPointIdx] + lane);
            }
        }
    }

    // Our solveLane factors the per-contact calculation out of the batch.
    template <bool Track, int Lane>
    __forceinline bool solveLane(int contactPointIdx, hkVector4f &maxDv, const hkMxVector<N> &relative,
                                 hkMxRealf<N> &rhsBatch, hkMxRealf<N> &impulses,
                                 typename ContactSums<N>::Type &totals) {
        hkSimdFloat32 rhs, impulseApplied, maxcheck;
        hkSimdFloat32 dv = relative.m_vec.v[Lane].template horizontalAdd<3>();
        rhs = rhsBatch.m_real.r[Lane];
        rhs.sub(dv);
        impulseApplied.load<1>(m_temps->m_impulseApplied[contactPointIdx] + Lane);
        ContactSums<N>::at(totals, Lane) = impulseApplied;
        maxcheck.setMax(rhs, impulseApplied);
        if (maxcheck.isGreaterZero()) {
            if (Track) {
                hkVector4f delta;
                delta.setAll(rhs);
                maxDv.setMax(maxDv, delta);
            }
            // Q14: Bind the four-word comparison mask by reference to this unit's Havok table.
            const int mask = -m_jac->m_disableNegImpulseClip & 15;
            const hkVector4fComparison &disableClip =
                *reinterpret_cast<const hkVector4fComparison *>(&HK_MASKTOCMP_F[mask * 4]);
            hkSimdFloat32 lower, effMass, impulse;
            lower.setSelect(disableClip, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), -impulseApplied);
            effMass.load<1>(m_jac->m_contactPointData[contactPointIdx].m_effectiveMass + Lane);
            impulse.setMax(lower, effMass * rhs);
            clipImpulse<Lane>(impulse);
            impulses.m_real.r[Lane] = impulse;
            return true;
        }
        impulses.m_real.r[Lane].setZero();
        return false;
    }
};

template <int N> struct ExportRhs {
    const hknpMxContactJacobianBase<N> *m_jac;
    hknpContactSolverTemp *m_temps;
    hkVector4f m_frictionMultiplier;
    float *m_impulseApplied[N];
    hknpManifoldSolverInfo *m_manifoldSolverInfo[N];

    // Our getImpulses returns the contiguous column directly for a single manifold.
    static __forceinline const hkVector4f &getImpulses(const hknpContactSolverTemp *temps, int lane,
                                                       hkVector4f &column) {
        if (N == 1)
            return *reinterpret_cast<const hkVector4f *>(temps->m_impulseApplied);
        for (int point = 0; point < 4; ++point)
            column(point) = temps->m_impulseApplied[point][lane];
        return column;
    }
};

// src: PC_PDB_2019 hknpContactSolverFunctions. Helper signatures and local names are reconstructed.
namespace hknpContactSolverFunctions {
// Q14: Unpack all four pairs before projection. Multiply B's angular axes in place,
// then form the linear difference. Transpose and sum before correcting the friction RHS.
template <int Lane, int N, int DynamicB>
static __forceinline void
calcFrictionImpulse3(const hknpContactFrictionJacobian *jac, const hknpSolverStep &solverStep,
                     const VelocitiesForContactPoints<N, DynamicB> &cp, hkVector4f &error) {
    const hkVector4f &wa = cp.m_angularVelocityA.m_vec.v[Lane];
    hkVector4f ax, bx, x;
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &ax, &bx);
    hkVector4f ay, by, y;
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &ay, &by);
    hkVector4f az, bz, z;
    // Q14: Load the aligned twist pair once and expand B's high half before A's low half.
    hkIntVector spin;
    spin.m_quad = _mm_load_si128(reinterpret_cast<const __m128i *>(jac->m_frictionAngularAng01));
    hkIntVector zero, high, low;
    zero.setZero();
    high.setCombineTail16To32(spin, zero);
    low.setCombineHead16To32(spin, zero);
    high.storeAsFloat32BitRepresentation(bz);
    low.storeAsFloat32BitRepresentation(az);
    hkVector4f lx, ly;
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &lx, &ly);
    x.setMul(ax, wa);
    if (DynamicB) {
        bx.mul(cp.m_angularVelocityB.m_vec.v[Lane]);
        x.add(bx);
    }
    y.setMul(ay, wa);
    if (DynamicB) {
        by.mul(cp.m_angularVelocityB.m_vec.v[Lane]);
        y.add(by);
    }
    z.setMul(az, wa);
    if (DynamicB) {
        bz.mul(cp.m_angularVelocityB.m_vec.v[Lane]);
        z.add(bz);
    }
    hkVector4f linear = cp.m_linearVelocityA.m_vec.v[Lane];
    if (DynamicB)
        linear.sub(cp.m_linearVelocityB.m_vec.v[Lane]);
    x.addMul(lx, linear);
    y.addMul(ly, linear);
    hkVector4Util::transpose(x, y, z);
    hkVector4f vel;
    vel.setAdd(x, y);
    vel.add(z);
    hkVector4f bias, frictionRhs;
    frictionRhs.load<4>(jac->m_frictionRhs);
    bias.load<4>(jac->m_deltaFictionRhs);
    frictionRhs.addMul(bias, solverStep.m_intregratePositionFactor);
    error.setSub(frictionRhs, vel);
}

template <int Lane, int N, int DynamicB>
static __forceinline void applyFrictionImpulse3(const hknpContactFrictionJacobian *jac,
                                                VelocitiesForContactPoints<N, DynamicB> &cp,
                                                const hkVector4f &impulse) {
    // Q14: Unpack each axis again at application time. Keep both inertia references
    // and scale by inertia first. Accumulate the tangents with addMul and subMul,
    // then multiply the twist separately before adding it.
    hkVector4f lx, ly;
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &lx, &ly);
    const hkVector4f &inertia = cp.m_invInertiaA.m_vec.v[Lane];
    const hkVector4f &inertiaB = cp.m_invInertiaB.m_vec.v[Lane];
    hkVector4f linear = cp.m_linearVelocityA.m_vec.v[Lane];
    hkVector4f angular = cp.m_angularVelocityA.m_vec.v[Lane];
    hkVector4f linearB, angularB;
    if (DynamicB) {
        linearB = cp.m_linearVelocityB.m_vec.v[Lane];
        angularB = cp.m_angularVelocityB.m_vec.v[Lane];
    }
    hkVector4f ax, bx, delta;
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &ax, &bx);
    hkSimdFloat32 x = impulse.getComponent<0>();
    ax.mul(inertia);
    delta.setBroadcast<3>(inertia);
    delta.mul(lx);
    linear.addMul(x, delta);
    angular.addMul(x, ax);
    if (DynamicB) {
        bx.mul(inertiaB);
        delta.setBroadcast<3>(inertiaB);
        delta.mul(lx);
        linearB.subMul(x, delta);
        angularB.addMul(x, bx);
    }

    hkVector4f ay, by;
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &ay, &by);
    hkSimdFloat32 y = impulse.getComponent<1>();
    ay.mul(inertia);
    delta.setBroadcast<3>(inertia);
    delta.mul(ly);
    linear.addMul(y, delta);
    angular.addMul(y, ay);
    if (DynamicB) {
        by.mul(inertiaB);
        delta.setBroadcast<3>(inertiaB);
        delta.mul(ly);
        linearB.subMul(y, delta);
        angularB.addMul(y, by);
    }

    hkVector4f az, bz;
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &az, &bz);
    hkSimdFloat32 radius;
    radius.load<1>(jac->m_frictionRadius);
    hkSimdFloat32 twist = impulse.getComponent<2>();
    twist.mul(radius);
    az.mul(inertia);
    az.mul(twist);
    angular.add(az);
    cp.m_linearVelocityA.m_vec.v[Lane] = linear;
    cp.m_angularVelocityA.m_vec.v[Lane] = angular;
    if (DynamicB) {
        bz.mul(inertiaB);
        bz.mul(twist);
        angularB.add(bz);
        cp.m_linearVelocityB.m_vec.v[Lane] = linearB;
        cp.m_angularVelocityB.m_vec.v[Lane] = angularB;
    }
}

template <int Lane, int N, int DynamicB>
static __forceinline void calculateAndApplyFriction(VelocitiesForContactPoints<N, DynamicB> &cp,
                                                    const hknpContactFrictionJacobian *__restrict jac,
                                                    const hknpSolverStep &solverStep, ExportRhs<N> &exporter) {
    if (!cp.m_jac->m_manifoldData[Lane].m_frictionEnabled) {
        exporter.m_frictionMultiplier(Lane) = 0.0f;
        return;
    }
    hkSimdFloat32 limit;
    limit.load<1>(jac->m_maxFrictionImpulse);
    if (!(limit > hkSimdFloat32::getConstant<HK_QUADREAL_0>())) {
        exporter.m_frictionMultiplier(Lane) = 0.0f;
        return;
    }
    hkVector4f error, impulse;
    calcFrictionImpulse3<Lane>(jac, solverStep, cp, error);
    hkVector4f effMass;
    effMass.load<4>(jac->m_frictionEffMass);
    impulse.setMul(effMass, error);
    // Q14: Keep separate three- and two-component norms. Compute the linear norm before the absolute
    // twist impulse and the angular limit before the two multipliers.
    if (impulse.lengthSquared<3>() > limit * limit) {
        hkSimdFloat32 radius;
        radius.load<1>(jac->m_frictionRadius);
        hkSimdFloat32 spin = error.getComponent<2>() * radius;
        hkSimdFloat32 angVelSqr = spin * spin;
        hkSimdFloat32 linear = error.lengthSquared<2>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
        hkSimdFloat32 ratio;
        ratio.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(linear, angVelSqr);
        ratio.setMin(ratio, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        ratio.setMax(ratio, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
        hkSimdFloat32 sumSqrLinFrictionImpulses = impulse.lengthSquared<2>();
        hkSimdFloat32 absSpin;
        absSpin.setAbs(impulse.getComponent<2>());
        hkSimdFloat32 invLen = sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
        hkSimdFloat32 complement = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - ratio;
        complement.setMax(complement, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
        hkSimdFloat32 maxAngFriction = complement * limit;
        hkSimdFloat32 translationScale, spinScale;
        translationScale.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), ratio * limit * invLen);
        spinScale.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngFriction, absSpin);
        spinScale.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), spinScale);
        hkVector4f scale;
        scale.set(translationScale, translationScale, spinScale, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        impulse.mul(scale);
        if (solverStep.m_flags & 2) {
            hkSimdFloat32 lo, hi;
            lo.setMin(translationScale, spinScale);
            hi.setMax(translationScale, spinScale);
            lo.setMin(lo * hkSimdFloat32::getConstant<HK_QUADREAL_15>(), hi);
            // Q14: Write one SIMD component straight into the exporter.
            lo.store<1>(&exporter.m_frictionMultiplier(Lane));
        } else
            exporter.m_frictionMultiplier(Lane) = 0.0f;
    } else
        exporter.m_frictionMultiplier(Lane) = 1.0f;
    applyFrictionImpulse3<Lane>(jac, cp, impulse);
}

} // namespace hknpContactSolverFunctions
// Q14: Read the packed velocity through its three views. Write angular X with the linear vector
// and the remaining two components from the same permutation.
class hknpSolverVelocity {
public:
    __forceinline void getLinearVelocity(hkVector4 &v) const {
        v.load<4, HK_IO_SIMD_ALIGNED>(&m_linearVelocity[0]);
    }
    __forceinline void getAngularVelocity(hkVector4 &v) const {
        v.load<4, HK_IO_NATIVE_ALIGNED>(&m_angularVelocity[0]);
        v.zeroComponent<3>();
    }
    __forceinline void getInvInertias(hkVector4 &v) const {
        const hkVector4 &packed = *reinterpret_cast<const hkVector4 *>(&m_angularVelocity[1]);
        hkHalf8Util::unpackSecond(packed, v);
    }
    __forceinline void setVelocity(const hkVector4 &linVel, const hkVector4 &angVel) {
        hkVector4 angYZX;
        angYZX.setPermutation<hkVectorPermutation::YZXX>(angVel);
        reinterpret_cast<hkVector4 *>(m_linearVelocity)->setXYZ_W(linVel, angYZX);
        angYZX.store<2, HK_IO_NATIVE_ALIGNED>(&m_angularVelocity[1]);
    }

    float m_linearVelocity[3], m_angularVelocity[3];
    hkHalf m_invInertiaTensor[3], m_invMassIntertia;
};

template <int N> struct SolverVelocityPointers {
    const hknpMxContactJacobianBase<N> *m_jac;
    hkPadSpu<hknpSolverVelocity *> m_solverVel[2 * N];
    hknpSolverVelocity *m_solverVelA[N], *m_solverVelB[N];
    hkUint32 m_isAnyDynamicB;
};

// Q14: Construct the command through its event bases with the two body IDs passed by value.
class hkCommand {
public:
    __forceinline hkCommand(hkUint8 type, hkUint16 subtype, int sizeInBytes) {
        m_filterBits = 0;
        m_primaryType = type;
        m_secondaryType = subtype;
        m_sizePaddedTo16 = (sizeInBytes + 15) & ~15;
    }
    hkUint16 m_sizePaddedTo16;
    hkUint8 m_filterBits, m_primaryType;
    hkUint16 m_secondaryType;
};

struct hknpEvent : hkCommand {
    __forceinline hknpEvent(hkUint16 type, int size) : hkCommand(2, type, size) {}
};

struct hknpBinaryBodyEvent : hknpEvent {
    hknpBodyId m_bodyIds[2];
    __forceinline hknpBinaryBodyEvent(hkUint16 type, hknpBodyId a, hknpBodyId b, int size) : hknpEvent(type, size) {
        m_bodyIds[0] = a;
        m_bodyIds[1] = b;
    }
};

struct hknpContactSolverEvent : hknpBinaryBodyEvent {
    const hknpMxContactJacobianBase<NumLanes> *m_contactJacobian;
    hkUint8 m_manifoldIndex, m_contactSolverType;
    __forceinline hknpContactSolverEvent(hknpBodyId a, hknpBodyId b, const hknpMxContactJacobianBase<NumLanes> *jac,
                                         int lane)
        : hknpBinaryBodyEvent(3, a, b, sizeof(*this)) {
        m_contactJacobian = jac;
        m_manifoldIndex = lane;
        m_contactSolverType = 1;
    }
};

// slot1 to slot3 and slot5 to slot6 are our names for uncalled virtual entries.
class hkBlockStreamCommandWriter {
public:
    virtual ~hkBlockStreamCommandWriter();
    virtual void slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void exec(const hkCommand &command);
};

// Our extension names the solver slots after the five methods in the shared header.
class ContactSolverModifier : public hknpModifier {
public:
    struct ContactSolverCallbackInput {
        const hknpMxContactJacobianBase<NumLanes> *m_contactJacobian, *m_contactJacobianInMainMemory;
        hknpManifoldCollisionCache *m_collisionCache;
        int m_manifoldIndex;
        hkUint32 m_wasImpulseClipped;
    };
    virtual void postContactJacobianSetup();
    virtual void postContactJacobianReused();
    virtual void postContactSolve(const hknpSimulationThreadContext &, const ContactSolverCallbackInput &,
                                  const hkVector4f &, float);
    virtual void postContactImpulseClipped(const hknpSimulationThreadContext &, const ContactSolverCallbackInput &,
                                           const float &, const float &);
};

// exportLane and exportImpulses are our helpers.
// Q14: Snapshot the integer mask before clipping callbacks and pass its per-lane flag object
// by value to the registration check. Broadcast the multiplier for the final half store.
template <int N, int DynamicB>
static __forceinline void exportLane(const hknpSimulationThreadContext &tl, const hknpMxContactJacobianBase<N> *jac,
                                     VelocitiesForContactPoints<N, DynamicB> &cp, ExportRhs<N> &exporter,
                                     hknpCollisionFlags *enabled, int lane) {
    hknpManifoldCollisionCache *cache = jac->m_manifoldData[lane].m_collisionCacheInMainMemory;
    const int enabledModifiers = cp.m_jac->m_manifoldData[lane].m_enabledModifiers.get();
    if (cache) {
        exporter.m_impulseApplied[lane] = cache->getImpulsesApplied();
        exporter.m_manifoldSolverInfo[lane] = &cache->m_manifoldSolverInfo;
    } else {
        exporter.m_impulseApplied[lane] = 0;
        exporter.m_manifoldSolverInfo[lane] = 0;
    }
    int clipped = ContactSums<N>::at(cp.m_sumImpulses, lane)
                      .less(ContactSums<N>::at(cp.m_sumImpulsesUnclipped, lane))
                      .getMask();
    if (clipped) {
        ContactSolverModifier::ContactSolverCallbackInput callbackInput;
        callbackInput.m_contactJacobian = cp.m_jac;
        callbackInput.m_contactJacobianInMainMemory = cp.m_jac;
        callbackInput.m_wasImpulseClipped = 1;
        if (clipped & 1) {
            callbackInput.m_manifoldIndex = lane;
            const hknpMxContactJacobianBase<N> *j = cp.m_jac;
            if (j->m_manifoldData[lane].m_manifoldType == 2) {
                hknpContactSolverEvent event(j->m_manifoldData[lane].m_bodyIdA, j->m_manifoldData[lane].m_bodyIdB,
                                             j, lane);
                tl.m_commandWriter.val()->exec(event);
            }
            callbackInput.m_collisionCache = cp.m_jac->m_manifoldData[lane].m_collisionCacheInMainMemory;
            hknpCollisionFlags flags = j->m_manifoldData[lane].m_enabledModifiers;
            if (tl.m_modifierManager.val()->isFunctionRegistered(5, flags)) {
                float sumImpulsesF4 = ContactSums<N>::at(cp.m_sumImpulses, lane).getReal();
                float sumImpulsesUnclippedF4 = ContactSums<N>::at(cp.m_sumImpulsesUnclipped, lane).getReal();
                const hknpModifierManager::ModifierEntries &group =
                    tl.m_modifierManager.val()->m_modifiersPerFunction[5];
                int i = 0;
                do {
                    const hknpModifierManager::ModifierEntry &entry = group.m_entries[i];
                    if (entry.m_enablingFlags.get() & flags.get())
                        static_cast<ContactSolverModifier *>(entry.m_modifier)
                            ->postContactImpulseClipped(tl, callbackInput, sumImpulsesUnclippedF4, sumImpulsesF4);
                } while (++i < group.m_numModifiers);
            }
        }
    }
    enabled[lane] = hknpCollisionFlags(enabledModifiers);
    if (tl.m_modifierManager.val()->isFunctionRegistered(4, enabled[lane])) {
        ContactSolverModifier::ContactSolverCallbackInput callbackInput;
        callbackInput.m_contactJacobian = cp.m_jac;
        callbackInput.m_contactJacobianInMainMemory = cp.m_jac;
        callbackInput.m_wasImpulseClipped = clipped != 0;
        callbackInput.m_manifoldIndex = lane;
        callbackInput.m_collisionCache = cp.m_jac->m_manifoldData[lane].m_collisionCacheInMainMemory;
        hkVector4f column;
        const hkVector4f &impulses = ExportRhs<N>::getImpulses(cp.m_temps, lane, column);
        const hknpModifierManager::ModifierEntries &group = tl.m_modifierManager.val()->m_modifiersPerFunction[4];
        int i = 0;
        do {
            const hknpModifierManager::ModifierEntry &entry = group.m_entries[i];
            if (entry.m_enablingFlags.get() & enabledModifiers)
                static_cast<ContactSolverModifier *>(entry.m_modifier)
                    ->postContactSolve(tl, callbackInput, impulses, exporter.m_frictionMultiplier(lane));
        } while (++i < group.m_numModifiers);
    }
    if (exporter.m_jac->m_manifoldData[lane].m_collisionCacheInMainMemory) {
        hkVector4f friction;
        if (N == 1)
            friction.setBroadcast<0>(exporter.m_frictionMultiplier);
        else
            friction.setAll(exporter.m_frictionMultiplier(lane));
        hkVector4f column;
        *reinterpret_cast<hkVector4f *>(exporter.m_impulseApplied[lane]) =
            ExportRhs<N>::getImpulses(exporter.m_temps, lane, column);
        friction.store<1>(&exporter.m_manifoldSolverInfo[lane]->m_frictionRhsMultiplier);
    }
}

template <int N, int DynamicB>
static __forceinline void exportImpulses(const hknpSimulationThreadContext &tl,
                                         const hknpMxContactJacobianBase<N> *jac,
                                         VelocitiesForContactPoints<N, DynamicB> &cp, ExportRhs<N> &exporter) {
    hknpCollisionFlags enabled[N];
    exporter.m_jac = cp.m_jac;
    exporter.m_temps = cp.m_temps;
    // Q14: Export lane zero directly and guard the loop over any remaining manifolds.
    exportLane(tl, jac, cp, exporter, enabled, 0);
    if (N > 1) {
        for (int lane = 1; lane < N; ++lane)
            exportLane(tl, jac, cp, exporter, enabled, lane);
    }
}

// Our storeLane writes the solver velocity for one manifold.
template <int N, int DynamicB>
static __forceinline void storeLane(SolverVelocityPointers<N> &solverVelPtr,
                                    const VelocitiesForContactPoints<N, DynamicB> &cp, int lane) {
    solverVelPtr.m_solverVelA[lane]->setVelocity(cp.m_linearVelocityA.m_vec.v[lane],
                                                 cp.m_angularVelocityA.m_vec.v[lane]);
    if (DynamicB)
        solverVelPtr.m_solverVelB[lane]->setVelocity(cp.m_linearVelocityB.m_vec.v[lane],
                                                     cp.m_angularVelocityB.m_vec.v[lane]);
}

// src: PC_PDB_2019 0x1417b5b20
template <int N, int DynamicB>
void solveMxContactJacobian(const hknpSimulationThreadContext &tl, const hknpSolverInfo *__restrict solverInfo,
                            const hknpSolverStep &solverStep, SolverVelocityPointers<N> &solverVelPtr,
                            const hknpMxContactJacobianBase<N> *jac, const hknpMxContactJacobianBase<N> *jacPpu,
                            hknpContactSolverTemp *__restrict temps) {
    static_assert(N >= 1 && N <= 4 && N == NumLanes, "solver temp stride");
    ExportRhs<N> exporter;
    VelocitiesForContactPoints<N, DynamicB> cp;
    cp.m_jac = jac;
    cp.m_temps = temps;
    // Q14: Gather through the velocity pointers in a loop, then broadcast the mass adjustment.
    for (int lane = 0; lane < N; ++lane) {
        solverVelPtr.m_solverVelA[lane]->getLinearVelocity(cp.m_linearVelocityA.m_vec.v[lane]);
        solverVelPtr.m_solverVelA[lane]->getAngularVelocity(cp.m_angularVelocityA.m_vec.v[lane]);
        solverVelPtr.m_solverVelA[lane]->getInvInertias(cp.m_invInertiaA.m_vec.v[lane]);
        if (DynamicB) {
            solverVelPtr.m_solverVelB[lane]->getLinearVelocity(cp.m_linearVelocityB.m_vec.v[lane]);
            solverVelPtr.m_solverVelB[lane]->getAngularVelocity(cp.m_angularVelocityB.m_vec.v[lane]);
            solverVelPtr.m_solverVelB[lane]->getInvInertias(cp.m_invInertiaB.m_vec.v[lane]);
        }
    }
    hkVector4f mc;
    // Q14: Initialize the whole mass vector before the partial load, as at 0x1417b6820.
    // Read the mass adjustment and contact count through cp. Share one across both factors
    // and add the adjustment to the first factor in place.
    mc.setZero();
    mc.load<N>(cp.m_jac->m_massChangerData);
    const hkVector4f &one = hkVector4f::getConstant<HK_QUADREAL_1>();
    hkVector4f factor = one;
    factor.add(mc);
    hkMxRealf<N> massFactor;
    massFactor.setBroadcast(factor);
    cp.m_invInertiaA.mul(massFactor);
    if (DynamicB) {
        factor.setSub(one, mc);
        massFactor.setBroadcast(factor);
        cp.m_invInertiaB.mul(massFactor);
    }
    cp.m_linear0.gather<sizeof(hkVector4f)>(jac->m_linear0);
    for (int lane = 0; lane < N; ++lane) {
        ContactSums<N>::at(cp.m_sumImpulses, lane).setZero();
        ContactSums<N>::at(cp.m_sumImpulsesUnclipped, lane).setZero();
    }
    hkMath::prefetch128(hkAddByteOffsetConst(temps, 128));
    const int num = cp.m_jac->m_maxNumContactPoints;
    hkVector4f maxDv;
    for (int i = 0; i < num; ++i)
        cp.calculateAndApplyNormalForces<false>(i, maxDv);

    // Q14: Expand the indexed friction calls and velocity stores for the active lanes.
    // Keep the initial velocity and normal gathers on their incoming pointers.
    using namespace hknpContactSolverFunctions;
    calculateAndApplyFriction<0>(cp, cp.m_jac->m_friction, solverStep, exporter);
    if (N > 1)
        calculateAndApplyFriction<1>(cp, cp.m_jac->m_friction + 1, solverStep, exporter);
    if (N > 2)
        calculateAndApplyFriction<2>(cp, cp.m_jac->m_friction + 2, solverStep, exporter);
    if (N > 3)
        calculateAndApplyFriction<3>(cp, cp.m_jac->m_friction + 3, solverStep, exporter);

    if (cp.m_jac->m_useIncreasedIterations) {
        for (int iteration = 0; iteration < 16; ++iteration) {
            maxDv.setZero();
            for (int j = 0; j < num; ++j)
                cp.calculateAndApplyNormalForces<true>(j, maxDv);
            if (maxDv.horizontalMax<N>() <
                hkSimdFloat32::fromFloat(solverInfo->m_maxApproachSpeedForHighQualitySolver))
                break;
        }
    }
    storeLane(solverVelPtr, cp, 0);
    if (N > 1)
        storeLane(solverVelPtr, cp, 1);
    if (N > 2)
        storeLane(solverVelPtr, cp, 2);
    if (N > 3)
        storeLane(solverVelPtr, cp, 3);
    if (solverStep.m_flags & 2)
        exportImpulses(tl, jac, cp, exporter);
}

// src: PC_PDB_2019 0x1417b5b20
template void solveMxContactJacobian<1, 1>(const hknpSimulationThreadContext &, const hknpSolverInfo *__restrict,
                                           const hknpSolverStep &, SolverVelocityPointers<1> &,
                                           const hknpMxContactJacobianBase<1> *,
                                           const hknpMxContactJacobianBase<1> *, hknpContactSolverTemp *__restrict);
