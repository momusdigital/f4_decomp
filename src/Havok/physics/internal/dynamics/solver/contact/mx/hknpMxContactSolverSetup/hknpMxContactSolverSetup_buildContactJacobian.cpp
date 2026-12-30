// Q14: Use the shared mask alignment, scalar comparisons and explicit vector interfaces.
#define HKMASKALIGN_SPECIAL_MEMBERS 1
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS 1
#define HK_DISABLE_MATH_CONSTRUCTORS 1
#define HK_DISABLE_OLD_VECTOR4_INTERFACE 1
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION 1
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpMxContactSolverSetup
#include "f4_common.h"
#include "hknpCollisionTypes.h"

// Our names include ContactSetupModifier, the free accessor adapters,
// getCombinedBodyFlagsSafe, the mode labels and the following locals:
// cache, flags, materialFlags, header, maxNumPoints, bodyIndexB, comA in
// the point builder, damp, avgPosition, mxCrossA, mxCrossB, jac and jacB.
struct hknpContactJacobian;
typedef hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> hknpSolverId;

class hknpSpaceSplitter
{
public:
    static inline hkUint8 isLinkFlipped(hkUint8 cellA, hkUint8 cellB)
    {
        return (hkUint8)((hkUint32)((int)cellB - (int)cellA) >> 31);
    }
};

// Our free versions of the accessors missing from the shared types.
static inline void getInverseInertiaLocal(const hknpMotion& motion, hkVector4f& out)
{
    out.load<4>(motion.m_inverseInertia);
}

static inline hkSimdFloat32 getDistance(const hknpManifold& manifold, int i)
{
    hkSimdFloat32 d;
    d.load<1>(&manifold.m_distances[i]);
    return d;
}

static inline hkSimdFloat32 getMinimumDistance(const hknpManifold& manifold)
{
    return hkSimdFloat32::fromFloat(manifold.m_minimumDistance);
}

class __declspec(align(16)) hknpSolverSumVelocity
{
public:
    float m_linearVelocity[3];
    float m_angularVelocity[3];
    hknpMotionId m_originalMotionId;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_angularSpeedLimit;

    // Q14: Read the aligned linear vector by reference and write the masked angular vector through an output parameter.
    inline const hkVector4f& getLinearVelocity() const
    {
        return *reinterpret_cast<const hkVector4f*>(m_linearVelocity);
    }

    inline void getAngularVelocity(hkVector4f& velOut) const
    {
        velOut.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
        velOut.zeroComponent<3>();
    }
};

// Our extension for the modifier callback used in build modes.
class ContactSetupModifier : public hknpModifier
{
public:
    enum { FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 2 };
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

// Q14: Save A's flags first. Combine both bodies in hkFlags, then fold them into the material flags.
static __forceinline hknpCollisionFlags getCombinedBodyFlagsSafe(const hknpModifierManager& manager,
    const hknpCdBodyBase& a, const hknpCdBodyBase& b)
{
    const int bodyA = a.m_body ? a.m_body->m_flags.get() : 0;
    hkFlags<void, int> flags(bodyA | (b.m_body ? b.m_body->m_flags.get() : 0));
    int materialFlags = (a.m_material ? a.m_material->m_flags.get() : 0) | (b.m_material ? b.m_material->m_flags.get() : 0);
    materialFlags |= flags.get();
    return hknpCollisionFlags(manager.m_globalBodyFlags.get() | materialFlags);
}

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
    __declspec(align(16)) hkHalf m_angular[M][8];  // 0x00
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

    // Q14: Scatter packed halves at the point stride and unpack the four aligned pairs separately.
    inline void packManifoldAngular(int cpIdx, const hkMxVectorf<M>& ang0, const hkMxVectorf<M>& ang1)
    {
        hkMxHalf8<M> packed;
        packed.pack(ang0, ang1);
        packed.scatter<32>(m_contactPointData[cpIdx].m_angular[0]);
    }

    inline void unpackManifoldAngular(int idx, hkMxVectorf<4>* ang0, hkMxVectorf<4>* ang1) const
    {
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(&m_contactPointData[0].m_angular[idx][0], &ang0->m_vec.v[0], &ang1->m_vec.v[0]);
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(&m_contactPointData[1].m_angular[idx][0], &ang0->m_vec.v[1], &ang1->m_vec.v[1]);
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(&m_contactPointData[2].m_angular[idx][0], &ang0->m_vec.v[2], &ang1->m_vec.v[2]);
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(&m_contactPointData[3].m_angular[idx][0], &ang0->m_vec.v[3], &ang1->m_vec.v[3]);
    }
};

struct hknpMxContactJacobian : public hknpMxContactJacobianBase<1>
{
};

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
extern const hkVector4f hknpMxContactJacobian_vectorMask[8];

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

    struct BuildContactInput
    {
        float m_friction;
        float m_maxImpulse;
        float m_fractionOfClippedImpulseToApply;
    };

    static void __cdecl buildContactJacobian(
        const hknpSimulationThreadContext* tl,
        const hknpManifold& manifold,
        const hknpSolverInfo& solverInfo,
        const BuildContactInput& input,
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
        int indexOfManifoldInJacobian);
};

// Q14: In the cache path, broadcast the scalar penetration limit and share the clamp across both branches.
static inline void __cdecl hknpCalculateCorrectedDistances(
    hkVector4fParameter velocities,
    hkVector4fParameter distance,
    hkVector4f& distanceOffset,
    hkVector4f& prevFrameRhs,
    const hknpSolverInfo& solverInfo,
    int addToPrevFrameRhs)
{
    hkVector4f maxPen;
    maxPen.setAll(solverInfo.m_unitScale * solverInfo.m_deltaTime);

    hkVector4f zero;
    zero.setZero();
    hkVector4f negFactor;
    negFactor.setAll(hkSimdFloat32::fromFloat(-0.05f));

    hkVector4f clampedOffset;
    hkVector4f newPrevRhs;
    if (addToPrevFrameRhs == 1)
    {
        clampedOffset.setMul(distance, negFactor);
        newPrevRhs = zero;
    }
    else
    {
        clampedOffset.setMul(distanceOffset, negFactor);
        newPrevRhs.setAddMul(prevFrameRhs, velocities, solverInfo.m_deltaTime);
    }

    clampedOffset.setMin(clampedOffset, maxPen);
    clampedOffset.setMax(clampedOffset, zero);
    // Q14: Update the previous RHS, offset, correction and selected delta in place.
    newPrevRhs.setMin(newPrevRhs, zero);
    hkVector4f distMinusClamp;
    distMinusClamp.setSub(distance, clampedOffset);
    hkVector4f thresh;
    thresh.setMul(clampedOffset, hkVector4f::getConstant<HK_QUADREAL_2>());
    thresh.add(maxPen);

    hkVector4f distMinusOffset;
    distMinusOffset.setSub(distance, distanceOffset);
    distanceOffset.add(clampedOffset);
    hkVector4f delta;
    delta.setSub(newPrevRhs, distMinusOffset);
    distMinusOffset.sub(clampedOffset);

    hkVector4fComparison cmp = delta.greater(thresh);
    delta.setSelect(cmp, delta, zero);

    hkVector4f negEps;
    negEps.setNeg<4>(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    distanceOffset.sub(delta);
    distMinusOffset.add(delta);
    distanceOffset.setMax(distanceOffset, distMinusClamp);
    distanceOffset.setMin(distanceOffset, negEps);
    prevFrameRhs = distMinusOffset;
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
    const hkVector4f& rhs,
    hkVector4f& updatedRhs)
{
    hkVector4f c;
    c.setSub(mALastLinearVelocity, mBLastLinearVelocity);
    hkMxSinglef<N> aLast;
    aLast.setVector(mALastAngularVelocity);
    hkMxSinglef<N> bLast;
    bLast.setVector(mBLastAngularVelocity);
    hkMxVectorf<N> b;
    b.setMul(angular1, bLast);
    hkMxVectorf<N> a;
    a.setAddMul(b, angular0, aLast);
    // Q14: Broadcast the velocity difference before the normal, after forming the angular products.
    hkMxSinglef<N> sc;
    sc.setVector(c);
    hkMxSinglef<N> l0;
    l0.setVector(linear0);
    a.addMul(l0, sc);
    hkVector4f vel;
    a.horizontalAdd<3>(vel);
    updatedRhs.setAdd(rhs, vel);
}

// Q14: Inline friction for each mode and keep the restricted output separate from the PPU pointer.
// src: PC_PDB_2019 0x14191f9e0, 0x141920040, 0x141920850, 0x141920eb0
template <int MODE>
static __forceinline void __cdecl hknpContactSolverSetup_buildFrictionJacobian(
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
    // Q14: Access the single header by reference.
    hknpContactJacobianTypes::HeaderData& header = mxJacobian->m_manifoldData[0];
    hknpContactFrictionJacobian* frictionJac = &mxJacobian->m_friction[0];

    hkVector4f friction0Lin0;
    hkVector4f friction1Lin0;
    hkVector4fUtil::calculatePerpendicularNormalizedVectors<false>(avgNormalInWorld, friction0Lin0, friction1Lin0);

    hkVector4f invInertia;
    getInverseInertiaLocal(motionA, invInertia);
    hkVector4f invInertiaB;
    getInverseInertiaLocal(motionB, invInertiaB);

    hknpManifoldCollisionCache* manifoldCache = manifold->m_collisionCache;
    {
        hkSimdFloat32 friction;
        // Q14: Handle the missing cache first and mask zero in the 12-bit reciprocal.
        if (!manifoldCache)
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
        else
        {
            if (MODE == hknpMxContactSolverSetup::BUILD_USING_CACHE)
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
        friction.store<1>(frictionJac->m_maxFrictionImpulse);
    }

    const hkSimdFloat32 minDistance = getMinimumDistance(*manifold);
    hkVector4f comA;
    comA.setAdd(manifold->m_comAOffset, motionA.m_centerOfMassAndMassFactor);
    hkVector4f massCenterRelative0;
    massCenterRelative0.setSub(avgPosition, comA);
    massCenterRelative0.addMul(minDistance, manifold->m_normal);
    hkVector4f comB;
    comB.setAdd(manifold->m_comBOffset, motionB.m_centerOfMassAndMassFactor);
    hkVector4f massCenterRelative1;
    massCenterRelative1.setSub(avgPosition, comB);
    // Q14: Write the radius after computing both lever arms.
    contactRadius.store<1>(frictionJac->m_frictionRadius);

    // Q14: Group the two torque triples in one array and moveLoad each triple before rotating.
    hkVector4f frictionTorqueDirections[2][3];
    {
        frictionTorqueDirections[0][0].setCross(massCenterRelative0, friction0Lin0);
        frictionTorqueDirections[0][1].setCross(massCenterRelative0, friction1Lin0);
        frictionTorqueDirections[0][2] = avgNormalInWorld;
    }
    {
        frictionTorqueDirections[1][0].setCross(friction0Lin0, massCenterRelative1);
        frictionTorqueDirections[1][1].setCross(friction1Lin0, massCenterRelative1);
        frictionTorqueDirections[1][2].setNeg<4>(avgNormalInWorld);
    }
    hkMxVectorf<3> mxCrossA;
    hkMxVectorf<3> mxCrossB;
    mxCrossA.moveLoad(frictionTorqueDirections[0]);
    mxCrossB.moveLoad(frictionTorqueDirections[1]);
    // Q14: Keep separate cache and rebuild blocks for their different packing and velocity updates.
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

        header.m_frictionEnabled = 1;
        // Q14: Load all four integrated RHS lanes immediately after enabling friction.
        hkVector4f frictionRhs;
        frictionRhs.load<4>(reinterpret_cast<const hkFloat32*>(&manifoldCache->m_integratedFrictionRhs));

        {
            // Q14: Pack the linear pair directly into the half storage.
            hkHalf8Util::pack<HK_ROUND_TRUNCATE, HK_IO_SIMD_ALIGNED>(friction0Lin0, friction1Lin0, frictionJac->m_friction01Lin0);
        }

        // Q14: Square the cached torque directions in place and update W directly.
        angA.mul(angA);
        angA.mul(hkMxSinglef<3>(invInertia));
        hkVector4f sumInvInertia;
        sumInvInertia.setAdd(invInertia, invInertiaB);
        angB.mul(angB);
        angB.mul(hkMxSinglef<3>(invInertiaB));
        angA.add(angB);
        angA.m_vec.v[0].setW(sumInvInertia);
        angA.m_vec.v[1].setW(sumInvInertia);
        angA.m_vec.v[2].zeroComponent<3>();
        angA.m_vec.v[2].mul(contactRadius);
        hkVector4f jacDiag;
        angA.horizontalAdd<4>(jacDiag);
        jacDiag.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        hkVector4f frictionEffMass;
        frictionEffMass.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(jacDiag);
        frictionEffMass.mul(solverInfo.m_damping);

        hkSimdFloat32 frictionAngularRhs = frictionRhs.getW();
        // Q14: Rotate the two previous angular velocities individually in the cache path.
        hkVector4f angVelA; angVelA._setRotatedDir(buildConfig.m_wRmotionA, motionA.m_previousStepAngularVelocity);
        hkVector4f angVelB; angVelB._setRotatedDir(buildConfig.m_wRmotionB, motionB.m_previousStepAngularVelocity);
        hkVector4f deltaRhs; deltaRhs.setSub(motionA.m_previousStepLinearVelocity, motionB.m_previousStepLinearVelocity);
        // Q14: Accumulate each torque term as soon as it is formed.
        hkVector4f tmp0; tmp0.setCross(angVelA, massCenterRelative0);
        deltaRhs.add(tmp0);
        hkVector4f tmp1; tmp1.setCross(angVelB, massCenterRelative1);
        deltaRhs.sub(tmp1);
        hkVector4f diffAngularVelocity; diffAngularVelocity.setSub(angVelA, angVelB);
        hkSimdFloat32 frictionRhsMultiplier; frictionRhsMultiplier.setFromHalf(manifoldCache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
        frictionRhs.addMul(deltaRhs, solverInfo.m_deltaTime);
        frictionRhs.mul(frictionRhsMultiplier);
        frictionRhs.subMul(avgNormalInWorld, frictionRhs.dot<3>(avgNormalInWorld));
        const hkSimdFloat32 frictionRhsForSolver0 = frictionRhs.dot<3>(friction0Lin0) * solverInfo.m_frictionRhsFactor;
        const hkSimdFloat32 frictionRhsForSolver1 = frictionRhs.dot<3>(friction1Lin0) * solverInfo.m_frictionRhsFactor;
        frictionAngularRhs.addMul(diffAngularVelocity.dot<3>(avgNormalInWorld), solverInfo.m_deltaTime);
        frictionAngularRhs.mul(frictionRhsMultiplier);
        // Q14: Set the integrated W component before scaling the angular RHS.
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

        header.m_frictionEnabled = 1;

        // Q14: Pack the linear pair directly into the half storage.
        hkHalf8Util::pack<HK_ROUND_TRUNCATE, HK_IO_SIMD_ALIGNED>(friction0Lin0, friction1Lin0, frictionJac->m_friction01Lin0);

        // Q14: Weight the squared torques separately, then sum inertias and update the W lanes directly.
        hkMxVectorf<3> jac;
        jac.setMul(angA, angA);
        jac.mul(hkMxSinglef<3>(invInertia));
        hkMxVectorf<3> jacB;
        jacB.setMul(angB, angB);
        jacB.mul(hkMxSinglef<3>(invInertiaB));
        hkVector4f sumInvInertia;
        sumInvInertia.setAdd(invInertia, invInertiaB);
        jac.add(jacB);
        jac.m_vec.v[0].setW(sumInvInertia);
        jac.m_vec.v[1].setW(sumInvInertia);
        jac.m_vec.v[2].zeroComponent<3>();
        jac.m_vec.v[2].mul(contactRadius);
        hkVector4f jacDiag;
        jac.horizontalAdd<4>(jacDiag);
        jacDiag.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        hkVector4f frictionEffMass;
        frictionEffMass.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(jacDiag);
        frictionEffMass.mul(solverInfo.m_damping);

        // Q14: Read integrated friction after mass scaling. Project with subMul and scale the angular RHS first.
        hkVector4f frictionRhs = manifoldCache->m_integratedFrictionRhs;
        const hkSimdFloat32 frictionAngularRhs = frictionRhs.getW();
        frictionRhs.subMul(frictionRhs.dot<3>(avgNormalInWorld), avgNormalInWorld);
        const hkSimdFloat32 frictionRhsForSolver2 = frictionAngularRhs * solverInfo.m_frictionRhsFactor;
        const hkSimdFloat32 frictionRhsForSolver0 = frictionRhs.dot<3>(friction0Lin0) * solverInfo.m_frictionRhsFactor;
        const hkSimdFloat32 frictionRhsForSolver1 = frictionRhs.dot<3>(friction1Lin0) * solverInfo.m_frictionRhsFactor;
        frictionEffMass.store<3>(frictionJac->m_frictionEffMass);
        frictionRhsForSolver0.store<1>(&frictionJac->m_frictionRhs[0]);
        frictionRhsForSolver1.store<1>(&frictionJac->m_frictionRhs[1]);
        frictionRhsForSolver2.store<1>(&frictionJac->m_frictionRhs[2]);
    }
}

// Q14: Keep the full build template and inline the no-cache build.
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
    // Q14: Access the single header by reference.
    hknpContactJacobianTypes::HeaderData& header = mxJacobian->m_manifoldData[0];
    const int numPoints = manifold->m_numPoints;
    if (numPoints == 0)
    {
        return;
    }

    const hknpManifoldCollisionCache* manifoldCache = manifold->m_collisionCache;
    // Q14: Align the fallback cache, its 64 bytes of property space and the point solver data as one buffer.
    __declspec(align(16)) char manifoldCacheBuffer[sizeof(hknpManifoldCollisionCache) + 64 + sizeof(hknpContactPointSolverProperties)];
    if (manifoldCache)
    {
        if (MODE == BUILD_USING_CACHE)
        {
            hknpManifoldCollisionCache* mc = const_cast<hknpManifoldCollisionCache*>(manifoldCache);
            mc->m_manifoldSolverInfo.m_manifoldIndex = 0;
            header.m_collisionCacheInMainMemory = manifold->m_collisionCacheInMainMemory;
            hkVector4f massDiff;
            massDiff.setSub(manifold->m_invInertiaAndMassFactorA, manifold->m_invInertiaAndMassFactorB);
            mxJacobian->m_massChangerData[0] = (massDiff.getComponent<3>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>()).getReal();
            hkSimdFloat32 maxImpulse;
            maxImpulse.setFromHalf(mc->m_maxImpulse);
            maxImpulse.store<1>(&mxJacobian->m_maxImpulsePerStep[0]);
            header.m_fractionOfClippedImpulseToApply = mc->m_fractionOfClippedImpulseToApply;
        }
        else if (MODE == BUILD_NO_CACHE)
        {
            header.m_collisionCacheInMainMemory = 0;
        }
    }
    else
    {
        hkString::memSet16<sizeof(manifoldCacheBuffer)>(manifoldCacheBuffer, &hkVector4f::getConstant<HK_QUADREAL_0>());
        manifoldCache = ((hknpGskCollisionCache*)manifoldCacheBuffer)->promoteTo<hknpManifoldCollisionCache>(sizeof(hknpManifoldCollisionCache));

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
            // Q14: Multiply the W difference by one half without a separate factor variable.
            hkSimdFloat32 massChangerData = massDiff.getComponent<3>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            maxImpulse.store<1>(&mxJacobian->m_maxImpulsePerStep[0]);
            header.m_fractionOfClippedImpulseToApply = fraction;
            massChangerData.store<1>(&mxJacobian->m_massChangerData[0]);
            header.m_collisionCacheInMainMemory = 0;
        }
    }

    // Q14: Save the normal for the header, velocity and point loop. Read the manifold again for the dot.
    const hkVector4f normalInWorld = manifold->m_normal;
    mxJacobian->m_useIncreasedIterations |= manifold->m_useIncreasedIterations;

    const hknpMotion* motionA = cdBodyA.m_motion;
    const hknpMotion* motionB = cdBodyB.m_motion;
    hkVector4f invInertiaA;
    getInverseInertiaLocal(*motionA, invInertiaA);
    invInertiaA.mul(manifold->m_invInertiaAndMassFactorA);
    hkVector4f invInertiaB;
    getInverseInertiaLocal(*motionB, invInertiaB);
    invInertiaB.mul(manifold->m_invInertiaAndMassFactorB);

    // Q14: Compute the byte maximum before writing the point count.
    const hkUint8 maxNumPoints = hkMath::max2(mxJacobian->m_maxNumContactPoints, (hkUint8)numPoints);
    header.m_numContactPoints = (hkUint8)numPoints;
    mxJacobian->m_maxNumContactPoints = maxNumPoints;

    if (MODE == BUILD_USING_CACHE || MODE == BUILD_NO_CACHE)
    {
        const hknpSolverId solverIdA = motionA->m_solverId;
        const hknpSolverId solverIdB = motionB->m_solverId;
        const hknpBodyId bodyIndexA = cdBodyA.m_body ? cdBodyA.m_body->m_id : hknpBodyId(hknpBodyId::InvalidValue);
        const hknpBodyId bodyIndexB = cdBodyB.m_body ? cdBodyB.m_body->m_id : hknpBodyId(hknpBodyId::InvalidValue);
        const hkUint8 cellIndexA = motionA->m_cellIndex;
        const hkUint8 cellIndexB = motionB->m_cellIndex;

        header.m_solverVelIdA = solverIdA.value();
        header.m_solverVelIdB = solverIdB.value();
        header.m_bodyIdA = bodyIndexA;
        header.m_bodyIdB = bodyIndexB;
        header.m_cellIndexA = cellIndexA;
        header.m_cellIndexB = cellIndexB;
        header.m_shapeKeyA = manifold->m_shapeKeyA;
        header.m_shapeKeyB = manifold->m_shapeKeyB;
        header.m_isLinkFlipped = hknpSpaceSplitter::isLinkFlipped(cellIndexA, cellIndexB);
    }

    // Q14: Reuse comA in the loop. Store the dot directly with store<1> before the linear vector.
    hkVector4f comA;
    comA.setAdd(motionA->m_centerOfMassAndMassFactor, manifold->m_comAOffset);
    hkVector4f pos0minusCom;
    pos0minusCom.setSub(manifold->m_positions[0], comA);
    pos0minusCom.dot<3>(manifold->m_normal).store<1>(&header.m_contactPointMinusComA_DotNormal);
    mxJacobian->m_linear0[0] = normalInWorld;

    // Q14: Collect the four inverse masses in one lane and read it with getVector<0>.
    hkMxVectorf<1> jacInvMass;
    // Q14: The sibling clears deltaRhs in every mode. Only the cache build consumes it.
    hkVector4f deltaRhs;
    deltaRhs.setZero();
    hkVector4f linVelDotVec;
    if (MODE == BUILD_USING_CACHE)
    {
        hkVector4f linDiff;
        // Q14: Load all four lanes of A and subtract B in place.
        linDiff.load<4>(reinterpret_cast<const hkFloat32*>(&motionA->m_previousStepLinearVelocity));
        linDiff.sub(motionB->m_previousStepLinearVelocity);
        linVelDotVec.setAll(linDiff.dot<3>(normalInWorld));
    }

    hkBool32 delayFriction = buildConfig->m_mergeFriction;
    // Q14: Use the manifold count as the loop bound. Test the distance against the negated constant after weighting the normal.
    for (int i = 0; i < numPoints; i++)
    {
        hkMxVectorf<1> tmpMul;
        // Q14: Use moveLoad for the weight at 4 - numPoints + i and for the position.
        tmpMul.moveLoad(hknpMxContactJacobian_vectorMask + 4 - numPoints + i);
        hkMxSinglef<1> nrm;
        nrm.setVector(normalInWorld);
        hkMxVectorf<1> normalInWorldMx;
        normalInWorldMx.setMul(tmpMul, nrm);
        delayFriction &= getDistance(*manifold, i).isGreater(-hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
        hkMxVectorf<1> position;
        position.moveLoad(&manifold->m_positions[i]);

        if (buildConfig->m_numPoints == 1)
        {
            // Q14: Store the impulse as a float before the average normal in both branches.
            buildConfig->m_contactAvgPosition = position.getVector<0>();
            buildConfig->m_numPoints = 2;
            hkSimdFloat32 previousImpulses;
            previousImpulses.load<1>(&manifoldCache->getImpulsesApplied()[i]);
            previousImpulses.store<1>(&buildConfig->m_previousImpulses);
            buildConfig->m_contactAvgNormal = normalInWorldMx.getVector<0>();
        }
        else
        {
            // Q14: Save the impulse and take the reciprocal before incrementing the count.
            const int num = buildConfig->m_numPoints;
            hkSimdFloat32 previousImpulses;
            previousImpulses.load<1>(&buildConfig->m_previousImpulses);
            hkSimdFloat32 numPointsSr;
            numPointsSr.setFromInt32(num);
            hkSimdFloat32 invNum;
            invNum.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(numPointsSr);
            buildConfig->m_numPoints = num + 1;
            hkVector4f delta;
            delta.setSub(position.getVector<0>(), buildConfig->m_contactAvgPosition);
            hkVector4f mu;
            mu.setAddMul(buildConfig->m_contactAvgPosition, delta, invNum);
            hkVector4f delta_1;
            delta_1.setSub(position.getVector<0>(), mu);
            // Q14: Compute the updated mean and second moment before writing either one.
            hkVector4f m2;
            m2.setAddMul(buildConfig->m_M2, delta_1, delta);
            buildConfig->m_contactAvgPosition = mu;
            buildConfig->m_M2 = m2;
            hkSimdFloat32 previousImpulses2;
            previousImpulses2.load<1>(&manifoldCache->getImpulsesApplied()[i]);
            previousImpulses2.add(previousImpulses);
            previousImpulses2.store<1>(&buildConfig->m_previousImpulses);
            // Q14: Read the mean position directly and accumulate the normal in place.
            buildConfig->m_contactAvgNormal.add(normalInWorldMx.getVector<0>());
        }

        comA.setAdd(motionA->m_centerOfMassAndMassFactor, manifold->m_comAOffset);
        hkMxSinglef<1> mxComA;
        mxComA.setVector(comA);
        hkVector4f comB;
        comB.setAdd(motionB->m_centerOfMassAndMassFactor, manifold->m_comBOffset);
        hkMxSinglef<1> mxComB;
        mxComB.setVector(comB);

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
            lastAng0.setVector(motionA->m_previousStepAngularVelocity);
            hkMxSinglef<1> lastAng1;
            lastAng1.setVector(motionB->m_previousStepAngularVelocity);
            hkMxVectorf<1> mulA;
            mulA.setMul(angular0, lastAng0);
            mulA.addMul(angular1, lastAng1);
            hkVector4f angVelSum;
            mulA.horizontalAdd<3>(angVelSum);
            hkVector4f drhs;
            drhs.setAdd(angVelSum, linVelDotVec);
            drhs.store<1>(&((float*)&deltaRhs)[i]);
        }
        mxJacobian->packManifoldAngular(i, angular0, angular1);

        // Q14: Use reducePrecision after packing and before squaring both angular rows.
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
        vInvMass.store<1>(&jacInvMass.m_vec.v[0](i));
    }

    hkVector4fComparison numPointsFilter;
    numPointsFilter.set((hkVector4ComparisonMask::Mask)(0xf >> (4 - manifold->m_numPoints)));
    numPointsFilter.setNot(numPointsFilter);
    hkVector4fComparison ignorePoint = jacInvMass.getVector<0>().equalZero();
    ignorePoint.setOr(numPointsFilter, ignorePoint);

    hkVector4f effMass;
    hkVector4f damp;
    // Q14: Broadcast damping before dividing by inverse mass. Store masses and RHS one component at a time.
    damp.setAll(solverInfo.m_damping);
    effMass.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(damp, jacInvMass.getVector<0>());
    effMass.zeroIfTrue(ignorePoint);

    effMass.getComponent<0>().store<1>(&mxJacobian->m_contactPointData[0].m_effectiveMass[0]);
    effMass.getComponent<1>().store<1>(&mxJacobian->m_contactPointData[1].m_effectiveMass[0]);
    effMass.getComponent<2>().store<1>(&mxJacobian->m_contactPointData[2].m_effectiveMass[0]);
    effMass.getComponent<3>().store<1>(&mxJacobian->m_contactPointData[3].m_effectiveMass[0]);

    hkVector4f distances;
    distances.load<4>(manifold->m_distances);
    hkVector4f rhs;
    // Q14: Handle rebuild before cache correction and subtract the offsets in place.
    if (MODE == REBUILD_WITH_CACHE || MODE == REBUILD_LINEAR_ONLY_WITH_CACHE)
    {
        hkVector4f distanceOffsets;
        distanceOffsets.load<4>(manifoldCache->getDistanceOffsets());
        distances.sub(distanceOffsets);
        rhs.setMul(-solverInfo.m_rhsFactor, distances);
        const hknpSolverSumVelocity* solverSumVelA;
        const hknpSolverSumVelocity* solverSumVelB;
        // Q14: Choose both streams with one link test.
        if (!header.m_isLinkFlipped)
        {
            solverSumVelA = &solverSumVelAStream[motionA->m_solverId.value()];
            solverSumVelB = &solverSumVelBStream[motionB->m_solverId.value()];
        }
        else
        {
            solverSumVelA = &solverSumVelBStream[motionA->m_solverId.value()];
            solverSumVelB = &solverSumVelAStream[motionB->m_solverId.value()];
        }
        // Q14: Load four lanes of linear A, read linear B at the call and write updatedRhs separately.
        hkVector4f solverSumVelALin;
        solverSumVelALin.load<4>(reinterpret_cast<const hkFloat32*>(&solverSumVelA->getLinearVelocity()));
        hkVector4f solverSumVelAAng;
        hkVector4f solverSumVelBAng;
        solverSumVelA->getAngularVelocity(solverSumVelAAng);
        solverSumVelB->getAngularVelocity(solverSumVelBAng);
        hkMxVectorf<4> angular0Mx;
        hkMxVectorf<4> angular1Mx;
        mxJacobian->unpackManifoldAngular(0, &angular0Mx, &angular1Mx);
        hkVector4f updatedRhs;
        hknpContactSolverSetup_setRhsSubLastVelocity<4, 1>(
            normalInWorld, angular0Mx, angular1Mx, solverSumVelALin, solverSumVelB->getLinearVelocity(), solverSumVelAAng, solverSumVelBAng, rhs, updatedRhs);
        rhs = updatedRhs;
    }
    else if (MODE == BUILD_USING_CACHE)
    {
        hkVector4f distanceOffset;
        distanceOffset.load<4>(manifoldCache->getDistanceOffsets());
        hkVector4f prevFrameRhs;
        prevFrameRhs.load<4>(manifoldCache->getPreviousFrameRhs());
        hknpCalculateCorrectedDistances(deltaRhs, distances, distanceOffset, prevFrameRhs, solverInfo, manifold->m_isNewSurface);
        prevFrameRhs.store<4>(manifoldCache->getPreviousFrameRhs());
        distanceOffset.store<4>(manifoldCache->getDistanceOffsets());
        rhs.setMul(-solverInfo.m_rhsFactor, prevFrameRhs);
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
                // Q14: Copy position and fallback normal before calculating the contact radius.
                const hkVector4f avgPosition = buildConfig->m_contactAvgPosition;
                const hkVector4f normal = manifold->m_normal;

                hkSimdFloat32 numPointsSr;
                numPointsSr.setFromInt32(buildConfig->m_numPoints);
                numPointsSr = numPointsSr - hkSimdFloat32::getConstant<HK_QUADREAL_1>();
                hkSimdFloat32 invNum;
                invNum.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(numPointsSr);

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

                // Q14: Reset the averages before building friction.
                buildConfig->_resetAvgPoint();

                hknpContactSolverSetup_buildFrictionJacobian<MODE>(
                    solverInfo, cdCacheForFrictionAndRestitutionOnly, manifold, manifoldCacheBuffer, *buildConfig,
                    static_cast<hknpMxContactJacobian*>(mxJacobian), static_cast<hknpMxContactJacobian*>(mxJacobianOnPpu),
                    indexOfManifoldInJacobian, *motionA, *motionB,
                    avgPosition, contactAvgNormal, contactRadius, previousNormalImpulse);
            }
        }
        else
        {
            header.m_manifoldType = manifold->m_manifoldType;
            mxJacobian->m_maxImpulsePerStep[0] = 0.0f;
            header.m_fractionOfClippedImpulseToApply = 0xff;
            mxJacobian->m_executeLastIterationOnly |= 1;
        }
    }

    if (MODE == BUILD_USING_CACHE || MODE == BUILD_NO_CACHE)
    {
        // Q14: Combine the flags before the cache check and look up each modifier in its entry.
        const hknpCollisionFlags combinedBodyFlags = getCombinedBodyFlagsSafe(*tl->m_modifierManager, cdBodyA, cdBodyB);
        header.m_enabledModifiers = combinedBodyFlags;

        if (manifold->m_collisionCache &&
            tl->m_modifierManager->isFunctionRegistered(ContactSetupModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP, combinedBodyFlags))
        {
            hkMonitorStream& mStream = *hkMonitorStream__m_instance.getData();
            if (mStream.m_end.val() < mStream.m_capacityMinus16.val())
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.m_end.val());
                h->m_commandAndMonitor = "StFirePostJacSetup";
                h->setTime();
                mStream.m_end = reinterpret_cast<char*>(h + 1);
            }
            const hknpModifierManager::ModifierEntries& modifiersPerFunction =
                tl->m_modifierManager->m_modifiersPerFunction[ContactSetupModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
            int uniqueIterator = 0;
            do
            {
                if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.get() & combinedBodyFlags.get())
                {
                    static_cast<ContactSetupModifier*>(modifiersPerFunction.m_entries[uniqueIterator].m_modifier)->postContactJacobianSetup(
                        *tl, solverInfo, cdBodyA, cdBodyB, manifoldCache,
                        manifold, (hknpContactJacobian*)mxJacobian, 0);
                }
            } while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
            if (mStream.m_end.val() < mStream.m_capacityMinus16.val())
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.m_end.val());
                h->m_commandAndMonitor = "StBuildJac";
                h->setTime();
                mStream.m_end = reinterpret_cast<char*>(h + 1);
            }
        }
    }

    if (MODE == BUILD_USING_CACHE)
    {
        const_cast<hknpManifoldCollisionCache*>(manifoldCache)->m_manifoldSolverInfo.m_frictionRhsMultiplier.setOne();
    }
}

// Q14: Keep the initializer visible to the caller.
// @f4-second-body 0x14191ce40
void hknpMxContactSolverSetup_BuildConfig_init(hknpMxContactSolverSetup::BuildConfig* self, const hknpMotion* motionA, const hknpMotion* motionB)
{
    self->m_mergeFriction = 0;
    hkVector4fUtil::convertQuaternionToRotation(motionA->m_orientation, self->m_wRmotionA);
    hkVector4fUtil::convertQuaternionToRotation(motionB->m_orientation, self->m_wRmotionB);
    self->_resetAvgPoint();
}

// Q14: The PDB lists all four modes of this template. The arms of the other modes are never taken here, and the
// compiler removes them. Dropping them changes the size, so they stay. The contents of the arms for modes 0, 2
// and 3 come from the sibling instances or are inferred.
// src: PC_PDB_2019 0x14191cf80
void __cdecl hknpMxContactSolverSetup::buildContactJacobian(
    const hknpSimulationThreadContext* tl,
    const hknpManifold& manifold,
    const hknpSolverInfo& solverInfo,
    const BuildContactInput& input,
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
    BuildConfig buildConfig;
    hknpMxContactSolverSetup_BuildConfig_init(&buildConfig, motionA, motionB);

    // Q14: Stage the three input fields in an aligned cache buffer.
    __declspec(align(16)) char manifoldCacheBuffer[sizeof(hknpManifoldCollisionCache)];
    hknpManifoldCollisionCache* cache = (hknpManifoldCollisionCache*)manifoldCacheBuffer;
    cache->m_friction.setReal<false>(input.m_friction);
    cache->m_maxImpulse.setReal<false>(input.m_maxImpulse);
    // The original scales by the reciprocal of 255 before truncation.
    cache->m_fractionOfClippedImpulseToApply = hkUint8(input.m_fractionOfClippedImpulseToApply * (1.0f / 255.0f));

    // Q14: Declare B before A. Fill A first, writing root shape before quality and motion.
    hknpCdBodyBase cdBodyB;
    hknpCdBodyBase cdBodyA;
    cdBodyA.m_body = bodyA;
    cdBodyA.m_rootShape = 0;
    cdBodyA.m_quality = 0;
    cdBodyA.m_motion = motionA;
    cdBodyA.m_material = childMaterialA;
    cdBodyA.m_shapeKey = 0xffffffff;

    cdBodyB.m_body = bodyB;
    cdBodyB.m_rootShape = 0;
    cdBodyB.m_quality = 0;
    cdBodyB.m_motion = motionB;
    cdBodyB.m_material = childMaterialB;
    cdBodyB.m_shapeKey = 0xffffffff;

    _buildContactJacobianForSingleManifold<BUILD_NO_CACHE>(
        tl, solverInfo, cache, &manifold, &buildConfig, cdBodyA, 0, cdBodyB, 0,
        mxJacobianOut, mxJacobianOnPpuOut, indexOfManifoldInJacobian);
}
