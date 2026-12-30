#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hknpSolverInfo.h"
#include "shared/hkBlockStreamBase.h"
#include "types/hknpBodyIdBaseDiscriminant.h"


struct hknpSolverIdDiscriminant;
struct hknpMotionPropertiesIdBaseDiscriminant;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMaterial;

// src: PDB 1.10.155 (class, bases, members and size)
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (class, bases, members and size)
struct hknpMotionPropertiesId : public hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (class, members, the method and its parameter name, and size)
class hknpMotion
{
public:
    void getInverseInertiaLocal(hkVector4f& invInertiaOut) const { invInertiaOut.load<4>(m_inverseInertia); }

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
};

// src: PDB 1.10.155 (class, members, the method and size)
struct hkcdManifold4
{
    hkSimdFloat32 getMinimumDistance() const { return hkSimdFloat32::fromFloat(m_minimumDistance); }

    int m_numPoints;
    float m_minimumDistance;
    unsigned int unk08;
    unsigned int unk0c;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];
};

// src: PDB 1.10.155 (class, base, members and size)
struct hknpManifoldCollisionCache
{
    unsigned int m_bodyA;
    unsigned int m_bodyB;
    unsigned char m_type;
    unsigned char m_sizeDiv16;
    unsigned short m_scratch;
    unsigned short m_linearTim;
    unsigned short m_qualityFlagsOrTriggerFlags;
    unsigned char m_vertexIds[4];
    unsigned char m_dimAb;
    unsigned char m_propertyKeysUsed;
    unsigned short m_shapeBmaterialId;
    unsigned int m_propertyOffsets;
    unsigned int m_separatingNormal_m_packed;
    hkHalf m_frictionRhsMultiplier;
    unsigned char m_manifoldIndex;
    unsigned char m_solverInfoFlags;
    int m_collisionFlags;
    void* m_contactJacobianBlock;
    unsigned short m_contactJacobianOffset;
    hkHalf m_friction;
    hkHalf m_staticFrictionExtra;
    hkHalf m_restitution;
    hkHalf m_maxImpulse;
    unsigned char m_fractionOfClippedImpulseToApply;
    unsigned char m_numContactPoints;
    unsigned int m_scratch2;
    hkVector4f m_integratedFrictionRhs;
};

// src: PDB 1.10.155 (class, base, members and size)
struct hknpManifold : public hkcdManifold4
{
    hkVector4f m_gskPosition;
    unsigned char m_manifoldType;
    unsigned char m_useIncreasedIterations;
    unsigned char m_isNewSurface;
    unsigned char m_isNewManifold;
    int m_numVerticesOfQuad;
    const hknpMaterial* m_materialB;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    hknpManifoldCollisionCache* m_collisionCache;
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
    unsigned __int64 unkb8;
    hkVector4f m_comAOffset;
    hkVector4f m_comBOffset;
    hkVector4f m_invInertiaAndMassFactorA;
    hkVector4f m_invInertiaAndMassFactorB;
};

// src: PDB 1.10.155 (class, the nested class, members and size)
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
        unsigned int unk6c;
        hkVector4f m_contactAvgPosition;
        hkVector4f m_contactAvgNormal;
        hkVector4f m_M2;
    };
};

namespace hknpContactJacobianTypes
{

// src: PDB 1.10.155 (class, members and size)
struct HeaderData
{
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    unsigned char m_cellIndexA;
    unsigned char m_cellIndexB;
    unsigned char m_manifoldType;
    unsigned char m_isLinkFlipped;
    unsigned char m_numContactPoints;
    unsigned char m_frictionEnabled;
    unsigned char m_fractionOfClippedImpulseToApply;
    unsigned char m_padding;
    int m_enabledModifiers;
    float m_contactPointMinusComA_DotNormal;
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
};

// src: PDB 1.10.155 (class, members and size)
struct ContactPointData
{
    hkHalf m_angular[1][8];
    float m_effectiveMass[1];
    float m_rhs[1];
    unsigned __int64 unk18;
};

} // namespace hknpContactJacobianTypes

// src: PDB 1.10.155 (class, members and size)
struct hknpContactFrictionJacobian
{
    float m_frictionEffMass[3];
    float m_frictionRadius[1];
    float m_frictionRhs[3];
    float m_maxFrictionImpulse[1];
    hkHalf m_deltaFictionRhs[3];
    hkHalf m_padding;
    unsigned __int64 unk28;
    hkHalf m_friction01Lin0[8];
    hkHalf m_friction0Ang01[8];
    hkHalf m_friction1Ang01[8];
    hkHalf m_frictionAngularAng01[8];
};

// src: PDB 1.10.155 (class, members and size)
struct hknpMxContactJacobian
{
    hknpContactJacobianTypes::HeaderData m_manifoldData[1];
    unsigned char m_disableNegImpulseClip;
    unsigned char m_useIncreasedIterations;
    unsigned char m_maxNumContactPoints;
    unsigned char m_executeLastIterationOnly;
    float m_maxImpulsePerStep[1];
    unsigned __int64 unk38;
    float m_massChangerData[1];
    unsigned int unk44;
    unsigned __int64 unk48;
    hkVector4f m_linear0[1];
    hknpContactJacobianTypes::ContactPointData m_contactPointData[4];
    hknpContactFrictionJacobian m_friction[1];
};

template <int N>
void hknpContactSolverSetup_buildFrictionJacobian(const hknpSolverInfo& solverInfo, const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly, const hknpManifold* manifold, char* manifoldCacheBuffer, const hknpMxContactSolverSetup::BuildConfig& buildConfig, hknpMxContactJacobian* __restrict mxJacobian, hknpMxContactJacobian* mxJacobianOnPpu, int indexOfManifoldInJacobian, const hknpMotion& motionA, const hknpMotion& motionB, const hkVector4f& avgPosition, const hkVector4f& avgNormalInWorld, const hkSimdFloat32& contactRadius, const hkSimdFloat32& previousNormalImpulse);


// src: PC_PDB_2019 0x141920040
template <>
void hknpContactSolverSetup_buildFrictionJacobian<0>(const hknpSolverInfo& solverInfo, const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly, const hknpManifold* manifold, char* manifoldCacheBuffer, const hknpMxContactSolverSetup::BuildConfig& buildConfig, hknpMxContactJacobian* __restrict mxJacobian, hknpMxContactJacobian* mxJacobianOnPpu, int indexOfManifoldInJacobian, const hknpMotion& motionA, const hknpMotion& motionB, const hkVector4f& avgPosition, const hkVector4f& avgNormalInWorld, const hkSimdFloat32& contactRadius, const hkSimdFloat32& previousNormalImpulse)
{

    hkVector4f friction0Lin0;
    hkVector4f friction1Lin0;
    hkVector4fUtil::calculatePerpendicularNormalizedVectors<false>(avgNormalInWorld, friction0Lin0, friction1Lin0);
    // Q14: statement order, the jacobian pointer is formed after the friction directions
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
            hkSimdFloat32 frictionRhsMultiplier;
            frictionRhsMultiplier.setFromHalf(manifoldCache->m_frictionRhsMultiplier);
            // Q14: statement order, the base friction is read before the step factor
            friction.load<1>(&manifoldCache->m_friction);
            const hkSimdFloat32 prevImpulsePerStep = hkSimdFloat32::fromFloat(solverInfo.m_invNumSteps) * hkSimdFloat32::fromFloat(solverInfo.m_invNumMicroSteps) * previousNormalImpulse;
            hkSimdFloat32 extraStatic;
            extraStatic.load<1>(&manifoldCache->m_staticFrictionExtra);
            friction = (friction + extraStatic * frictionRhsMultiplier) * prevImpulsePerStep;
        }
        else
        {
            hkVector4f sumInvInertia;
            sumInvInertia.setAdd(invInertia, invInertiaB);
            hkSimdFloat32 effMass;
            effMass.setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(sumInvInertia.getW());
            hkSimdFloat32 accPerSubStep; accPerSubStep.setMul(hkSimdFloat32::fromFloat(solverInfo.m_nominalGravityLength), solverInfo.m_subStepDeltaTime);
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
    hkVector4f comA;
    comA.setAdd(manifold->m_comAOffset, motionA.m_centerOfMassAndMassFactor);
    hkVector4f massCenterRelative0;
    massCenterRelative0.setSub(avgPosition, comA);
    massCenterRelative0.addMul(minDistance, manifold->m_normal);
    hkVector4f comB;
    comB.setAdd(manifold->m_comBOffset, motionB.m_centerOfMassAndMassFactor);
    hkVector4f massCenterRelative1;
    massCenterRelative1.setSub(avgPosition, comB);
    // Q14: statement order, the radius is stored after both relative positions
    contactRadius.store<1>(frictionJac->m_frictionRadius);

    hkMxVectorf<3> angA;
    hkMxVectorf<3> angB;
    {
        const hkVector4f& f1 = friction1Lin0;
        const hkVector4f& f0 = friction0Lin0;
        hkVector4f f1p; f1p.setPermutation<hkVectorPermutation::YZXW>(f1);
        hkVector4f r0p; r0p.setPermutation<hkVectorPermutation::YZXW>(massCenterRelative0);
        hkVector4f r1p; r1p.setPermutation<hkVectorPermutation::YZXW>(massCenterRelative1);
        hkVector4f t;
        t.setCross(massCenterRelative0, f0); angA.setVector<0>(t);
        {
            hkVector4f c0; c0.setMul(f1p, massCenterRelative0);
            hkVector4f c1; c1.setMul(r0p, f1);
            hkVector4f d; d.setSub(c0, c1);
            t.setPermutation<hkVectorPermutation::YZXW>(d);
            angA.setVector<1>(t);
        }
        angA.setVector<2>(avgNormalInWorld);
        t.setCross(f0, massCenterRelative1); angB.setVector<0>(t);
        {
            hkVector4f c0; c0.setMul(r1p, f1);
            hkVector4f c1; c1.setMul(f1p, massCenterRelative1);
            hkVector4f d; d.setSub(c0, c1);
            t.setPermutation<hkVectorPermutation::YZXW>(d);
            angB.setVector<1>(t);
        }
        t.setNeg<4>(avgNormalInWorld); angB.setVector<2>(t);
    }
    hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionA), angA, angA);
    hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionB), angB, angB);
    angA.zeroComponent<3>();
    angB.zeroComponent<3>();

    {
        hkMxHalf8<3> frictionAng;
        frictionAng.pack(angA, angB);
        frictionAng.scatter<16>(frictionJac->m_friction0Ang01);
    }

    mxJacobian->m_manifoldData[0].m_frictionEnabled = 1;
    // Q14: statement order, the integrated rhs is read right after the friction flag store
    hkVector4f frictionRhs = manifoldCache->m_integratedFrictionRhs;

    {
        hkMxVectorf<1> lin0;
        lin0.setVector<0>(friction0Lin0);
        hkMxVectorf<1> lin1;
        lin1.setVector<0>(friction1Lin0);
        // Q14: the linear pair is packed straight into the jacobian's half storage
        reinterpret_cast<hkMxHalf8<1>*>(frictionJac->m_friction01Lin0)->pack(lin0, lin1);
    }

    // Q14: squared torque directions formed in place
    angA.mul(angA);
    angA.mul(hkMxSinglef<3>(invInertia));
    hkVector4f sumInvInertia;
    sumInvInertia.setAdd(invInertia, invInertiaB);
    angB.mul(angB);
    angB.mul(hkMxSinglef<3>(invInertiaB));
    angA.add(angB);
    hkMxVectorf<3> jac;
    {
        hkVector4f d;
        d.setXYZ_W(angA.getVector<0>(), sumInvInertia); jac.setVector<0>(d);
        d.setXYZ_W(angA.getVector<1>(), sumInvInertia); jac.setVector<1>(d);
        d = angA.getVector<2>(); d.zeroComponent<3>(); d.mul(contactRadius); jac.setVector<2>(d);
    }
    hkVector4f jacDiag;
    jac.horizontalAdd<4>(jacDiag);
    jacDiag.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    hkVector4f frictionEffMass;
    frictionEffMass.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(jacDiag);
    frictionEffMass.mul(solverInfo.m_damping);

    hkSimdFloat32 frictionAngularRhs = frictionRhs.getW();
    hkVector4f angVelA;
    {
        const hkVector4f& c0 = buildConfig.m_wRmotionA.getColumn<0>();
        const hkVector4f& c1 = buildConfig.m_wRmotionA.getColumn<1>();
        const hkVector4f& c2 = buildConfig.m_wRmotionA.getColumn<2>();
        const hkVector4f& b = motionA.m_previousStepAngularVelocity;
        hkVector4f b0; b0.setBroadcast<0>(b);
        hkVector4f b1; b1.setBroadcast<1>(b);
        hkVector4f b2; b2.setBroadcast<2>(b);
        hkVector4f r0; r0.setMul(c0, b0);
        hkVector4f r1; r1.setMul(c1, b1);
        hkVector4f r2; r2.setMul(c2, b2);
        r0.add(r1);
        angVelA.setAdd(r0, r2);
    }
    hkVector4f angVelB; hkVector4fUtil::rotatePoints(buildConfig.m_wRmotionB, &motionB.m_previousStepAngularVelocity, 1, &angVelB);
    hkVector4f deltaRhs; deltaRhs.setSub(motionA.m_previousStepLinearVelocity, motionB.m_previousStepLinearVelocity);
    // Q14: statement order, each torque term is added as soon as it is formed
    hkVector4f tmp0; tmp0.setCross(angVelA, massCenterRelative0);
    deltaRhs.add(tmp0);
    hkVector4f tmp1; tmp1.setCross(angVelB, massCenterRelative1);
    deltaRhs.sub(tmp1);
    hkVector4f diffAngularVelocity; diffAngularVelocity.setSub(angVelA, angVelB);
    hkSimdFloat32 frictionRhsMultiplier; frictionRhsMultiplier.setFromHalf(manifoldCache->m_frictionRhsMultiplier);
    frictionRhs.addMul(deltaRhs, solverInfo.m_deltaTime);
    frictionRhs.mul(frictionRhsMultiplier);
    frictionRhs.subMul(avgNormalInWorld, frictionRhs.dot<3>(avgNormalInWorld));
    const hkSimdFloat32 frictionRhsForSolver0 = frictionRhs.dot<3>(friction0Lin0) * solverInfo.m_frictionRhsFactor;
    const hkVector4f& tangentDir1 = friction1Lin0;
    const hkSimdFloat32& frictionRhsFactor = solverInfo.m_frictionRhsFactor;
    const hkSimdFloat32 frictionRhsForSolver1 = frictionRhs.dot<3>(tangentDir1) * frictionRhsFactor;
    frictionAngularRhs.addMul(diffAngularVelocity.dot<3>(avgNormalInWorld), solverInfo.m_deltaTime);
    frictionAngularRhs.mul(frictionRhsMultiplier);
    // Q14: statement order, the integrated rhs takes its angular part before the solver rhs is scaled
    frictionRhs.setXYZ_W(frictionRhs, frictionAngularRhs);
    const hkSimdFloat32 frictionRhsForSolver2 = frictionAngularRhs * solverInfo.m_frictionRhsFactor;
    frictionEffMass.store<3>(frictionJac->m_frictionEffMass);
    frictionRhsForSolver0.store<1>(&frictionJac->m_frictionRhs[0]);
    frictionRhsForSolver1.store<1>(&frictionJac->m_frictionRhs[1]);
    frictionRhsForSolver2.store<1>(&frictionJac->m_frictionRhs[2]);
    manifoldCache->m_integratedFrictionRhs = frictionRhs;
}
