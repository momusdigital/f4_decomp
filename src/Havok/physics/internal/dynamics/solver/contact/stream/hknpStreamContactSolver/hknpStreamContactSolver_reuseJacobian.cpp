// Q14: Use explicit vector initialization and scalar conversions throughout the solver.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hknpCollisionTypes.h"
// The friction block has two tangent rows and one twist row.
// Layouts, signatures and published names follow the PDB. Other names are ours,
// including the flag constants, getContactRows, calcProjVel4, calcProjVel6,
// hknpContactJacobianModifier and local names absent from the symbols.
// The writer and injector declarations cover only the fields accessed here.
// src: PC_PDB_2019 (hknpStreamContactSolver.cpp)

// src: PC_PDB_2019 (hkp1Lin2AngJacobian: one linear and two angular directions; the w components carry scalars)
class hkp1Lin2AngJacobian
{
public:
    // Q14: Set RHS values with setXYZ_W and mass and user values with setComponent.
    __forceinline void setRHS(hkSimdFloat32Parameter rhs) { m_linear0.setXYZ_W(m_linear0, rhs); }
    __forceinline void setEffMass(hkSimdFloat32Parameter effMass) { m_angular[0].setComponent<3>(effMass); }
    __forceinline const hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
    __forceinline void setUserValue(hkSimdFloat32Parameter value) { m_angular[1].setComponent<3>(value); }

    hkVector4f m_linear0;       // w: right-hand side
    hkVector4f m_angular[2];    // w: effective mass, user value
};

// src: PC_PDB_2019 (hkp2AngJacobian: angular directions only)
class hkp2AngJacobian
{
public:
    __forceinline void setEffMass(hkSimdFloat32Parameter effMass) { m_angular[0].setComponent<3>(effMass); }
    __forceinline void setAngularRhs(hkSimdFloat32Parameter rhs) { m_angular[1].setXYZ_W(m_angular[1], rhs); }

    hkVector4f m_angular[2];    // w: effective mass, right-hand side
};

namespace hknpStreamContactSolverTypes
{
    // src: PC_PDB_2019 (hknpStreamContactSolverTypes::BuildConfig, 0xd0)
    struct BuildConfig
    {
        hkVector4f m_comA;                              // 0x0
        hkVector4f m_comB;                              // 0x10
        hkRotationf m_orientA;                          // 0x20
        hkRotationf m_orientB;                          // 0x50
        hkSimdFloat32 m_linearRecoveryVel;              // 0x80
        hkSimdFloat32 m_exponentialRecoveryVel;         // 0x90
        hkHalf m_maxImpulse;                            // 0xa0
        unsigned char m_clipImpulseFraction;            // 0xa2
        hkHalf m_friction;                              // 0xa4
        hkHalf m_staticFrictionExtra;                   // 0xa6
        hkHalf m_frictionRhsMultiplier;                 // 0xa8
        hknpCollisionFlags m_bodyFlags;                 // 0xac
        unsigned short m_qualityFlags;                  // 0xb0
        const hknpModifierManager* m_modManager;        // 0xb8
        const hknpSimulationThreadContext* m_tc;        // 0xc0
    };
}

// Q14: Combine body and material flag objects before folding in the global flags.
__forceinline hknpCollisionFlags hknpModifierManager::getCombinedBodyFlags(const hknpCdBodyBase& cdBodyA,
                                                                           const hknpCdBodyBase& cdBodyB) const
{
    const hknpCollisionFlags bodyFlags(cdBodyA.m_body->m_flags.get() | cdBodyB.m_body->m_flags.get());
    const hknpCollisionFlags materialFlags(cdBodyA.m_material->m_flags.get() |
                                           cdBodyB.m_material->m_flags.get());
    const hknpCollisionFlags combined(bodyFlags.get() | materialFlags.get());
    return hknpCollisionFlags(m_globalBodyFlags.get() | combined.get());
}

class hknpSpaceSplitter
{
public:
    // src: PC_PDB_2019 0x1416d5db0
    static __forceinline hkUint32 isLinkFlipped(int cellIndexA, int cellIndexB)
    {
        return static_cast<hkUint32>(cellIndexB - cellIndexA) >> 31;
    }
};

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];
    };

    // src: PC_PDB_2019 (StreamContactSolver::Jac3dFriction, 0x90)
    struct Jac3dFriction
    {
        hkp1Lin2AngJacobian m_jacDir0;  // 0x0
        hkp1Lin2AngJacobian m_jacDir1;  // 0x30
        hkp2AngJacobian m_jacAng;       // 0x60
        float m_invJac01;               // 0x80
        float m_maxImpulse;             // 0x84
        float m_contactRadius;          // 0x88
        float m_iterativeFriction;      // 0x8c
    };

    __forceinline hkSimdFloat32 el0(const hkVector4f& v) { return v.getComponent<0>(); }
    __forceinline hkSimdFloat32 el1(const hkVector4f& v) { return v.getComponent<1>(); }
    __forceinline hkSimdFloat32 el2(const hkVector4f& v) { return v.getComponent<2>(); }
    __forceinline hkSimdFloat32 el3(const hkVector4f& v) { return v.getComponent<3>(); }

    // The relative velocity along an angular row. The w components are zero in the velocities.
    __forceinline hkSimdFloat32 dot2X(const hkVector4f& angJacA, const hkVector4f& angVelA, const hkVector4f& angJacB,
        const hkVector4f& angVelB)
    {
        // Q14: Reduce B plus A for twist. Use dot3X for each linear row.
        hkVector4f projA;
        projA.setMul(angJacA, angVelA);
        hkVector4f projB;
        projB.setMul(angJacB, angVelB);
        projB.add(projA);
        return projB.horizontalAdd<4>();
    }

    // The relative velocity along a row with a linear part.
    __forceinline hkSimdFloat32 calcProjVel6(const hkVector4f& linJac, const hkVector4f& linVel, const hkVector4f& angJacA,
        const hkVector4f& angVelA, const hkVector4f& angJacB, const hkVector4f& angVelB)
    {
        return hkVector4fUtil::dot3X<4>(linJac, linVel, angJacA, angVelA, angJacB, angVelB);
    }

    // The normal and the average of the contact points.
    __forceinline void calcFrictCenter(const hknpManifold* manifold, hkVector4f& normal, hkVector4f& center)
    {
        // Q14: Copy the normal first and convert the point count inside the reciprocal.
        normal = manifold->m_normal;
        center.setZero();
        for (int i = 0; i < manifold->m_numPoints; i++)
        {
            center.add(manifold->m_positions[i]);
        }
        hkSimdFloat32 invNumPoints;
        invNumPoints.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(hkSimdFloat32::fromInt32(manifold->m_numPoints));
        center.mul(invNumPoints);
    }

    // The distance from the average point to the first contact point.
    __forceinline void calcFrictContactRad(const hknpManifold* manifold, hkVector4fParameter center, hkSimdFloat32& radius)
    {
        hkVector4f arm;
        arm.setSub(center, manifold->m_positions[0]);
        hkSimdFloat32 radiusSqrd = arm.lengthSquared<3>();
        radiusSqrd.add(hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>());
        radius = radiusSqrd.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    }

    template<bool STATIC_B>
    __forceinline void calcFrictionRhs(const hknpSolverInfo& si, const hkVector4f& comA, const hkRotationf& orientA,
        const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& comB, const hkRotationf& orientB,
        const hkVector4f& linVelB, const hkVector4f& angVelB, const hkVector4f& point, const hkVector4f& normal,
        const hkVector4f& dir0, const hkVector4f& dir1, const hkSimdFloat32& rhsMul, hkVector4f& integratedRhs,
        hkVector4f& rhsOut)
    {
        // Q14: Form each lever arm next to its rotation. Start with relative linear velocity before adding the crosses.
        hkVector4f armA;
        armA.setSub(point, comA);
        hkVector4f angVelWsA;
        angVelWsA._setRotatedDir(orientA, angVelA);
        hkVector4f armB;
        if (!STATIC_B)
        {
            armB.setSub(point, comB);
        }
        hkVector4f angVelWsB;
        if (!STATIC_B)
        {
            angVelWsB._setRotatedDir(orientB, angVelB);
        }
        hkVector4f vel;
        if (STATIC_B)
            vel = linVelA;
        else
            vel.setSub(linVelA, linVelB);
        hkVector4f velA;
        velA.setCross(angVelWsA, armA);
        vel.add(velA);
        if (!STATIC_B)
        {
            hkVector4f velB;
            velB.setCross(angVelWsB, armB);
            vel.sub(velB);
        }

        // Q14: Save W just before integration. Form the angular difference after projecting onto the plane.
        hkSimdFloat32 angRhs = el3(integratedRhs);
        integratedRhs.addMul(vel, si.m_deltaTime);
        integratedRhs.mul(rhsMul);

        hkVector4f linRhs;
        linRhs.setSubMul(integratedRhs, normal, normal.dot<3>(integratedRhs));
        hkVector4f diffAngVel;
        if (STATIC_B)
            diffAngVel = angVelWsA;
        else
            diffAngVel.setSub(angVelWsA, angVelWsB);
        // Q14: Name the normal speed and use scalar operators for the angular update.
        const hkSimdFloat32 angVel = diffAngVel.dot<3>(normal);
        angRhs = (angRhs + angVel * si.m_deltaTime) * rhsMul;

        // Q14: Bind the second tangent here. Use dot on the first and reduce the second product explicitly.
        const hkVector4f& tangent = dir1;
        hkVector4f proj1;
        proj1.setMul(tangent, linRhs);
        rhsOut.set(linRhs.dot<3>(dir0), proj1.horizontalAdd<3>(), angRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        rhsOut.mul(si.m_frictionRhsFactor);
        integratedRhs.setXYZ_W(linRhs, angRhs);
    }

    // Q14: Keep the two output rows distinct with restricted pointers throughout the pair builders.
    template<bool STATIC_B, typename JAC>
    __forceinline void buildPairEffMass(const hkVector4f& invInertiaA, const hkVector4f& invInertiaB,
        const hkSimdFloat32& effMassFactor, JAC* __restrict jac0, JAC* __restrict jac1)
    {
        // Q14: Clear W on both A squares before weighting either one. Weight B one axis at a time.
        hkVector4f angA0;
        angA0.setMul(jac0->m_angular[0], jac0->m_angular[0]);
        angA0.zeroComponent<3>();
        hkVector4f angA1;
        angA1.setMul(jac1->m_angular[0], jac1->m_angular[0]);
        angA1.zeroComponent<3>();
        angA0.mul(invInertiaA);
        angA1.mul(invInertiaA);
        hkVector4f sm;
        if (!STATIC_B)
        {
            hkVector4f angB0;
            angB0.setMul(jac0->m_angular[1], jac0->m_angular[1]);
            angB0.zeroComponent<3>();
            angB0.mul(invInertiaB);
            hkVector4f angB1;
            angB1.setMul(jac1->m_angular[1], jac1->m_angular[1]);
            angB1.zeroComponent<3>();
            angB1.mul(invInertiaB);
            // Q14: Accumulate into B before inserting the summed inverse masses. Use setW for static B.
            angB0.add(angA0);
            angB1.add(angA1);
            sm.setAdd(invInertiaA, invInertiaB);
            angA0.setXYZ_W(angB0, sm);
            angA1.setXYZ_W(angB1, sm);
        }
        else
        {
            angA0.setW(invInertiaA);
            angA1.setW(invInertiaA);
        }
        hkSimdFloat32 effm0;
        effm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effMassFactor, angA0.horizontalAdd<4>());
        hkSimdFloat32 effm1;
        effm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effMassFactor, angA1.horizontalAdd<4>());
        jac0->setEffMass(effm0);
        jac1->setEffMass(effm1);
    }

    template<bool STATIC_B, typename JAC>
    __forceinline void buildPairLinearJac_fromAxes(const hkRotationf& orientA, const hkVector4f& invInertiaA,
        const hkRotationf& orientB, const hkVector4f& invInertiaB, const hkSimdFloat32& effMassFactor,
        const hkVector4f& axisA0, const hkVector4f& axisB0, const hkVector4f& axisA1, const hkVector4f& axisB1,
        JAC* __restrict jac0, JAC* __restrict jac1)
    {
        jac0->m_angular[0]._setRotatedInverseDir(orientA, axisA0);
        jac1->m_angular[0]._setRotatedInverseDir(orientA, axisA1);
        if (STATIC_B)
        {
            jac0->m_angular[1].setZero();
            jac1->m_angular[1].setZero();
        }
        else
        {
            jac0->m_angular[1]._setRotatedInverseDir(orientB, axisB0);
            jac1->m_angular[1]._setRotatedInverseDir(orientB, axisB1);
        }
        buildPairEffMass<STATIC_B>(invInertiaA, invInertiaB, effMassFactor, jac0, jac1);
    }

    // Our crossPair computes arm cross dir0 and arm cross dir1 with one shuffle of the common lever arm.
    // Q14: Use the pair only for static B. Read the tangents through getQuad and the arm and outputs through m_quad.
    __forceinline void crossPair(hkVector4fParameter arm, hkVector4fParameter dir0, hkVector4fParameter dir1,
        hkVector4f& cross0, hkVector4f& cross1)
    {
        const hkQuadFloat32 a0 = _mm_mul_ps(arm.m_quad,
            _mm_shuffle_ps(dir0.getQuad(), dir0.getQuad(), _MM_SHUFFLE(3, 0, 2, 1)));
        const hkQuadFloat32 armYzx = _mm_shuffle_ps(arm.m_quad, arm.m_quad, _MM_SHUFFLE(3, 0, 2, 1));
        const hkQuadFloat32 b0 = _mm_mul_ps(dir0.getQuad(), armYzx);
        const hkQuadFloat32 diff0 = _mm_sub_ps(a0, b0);
        cross0.m_quad = _mm_shuffle_ps(diff0, diff0, _MM_SHUFFLE(3, 0, 2, 1));

        const hkQuadFloat32 a1 = _mm_mul_ps(arm.m_quad,
            _mm_shuffle_ps(dir1.getQuad(), dir1.getQuad(), _MM_SHUFFLE(3, 0, 2, 1)));
        const hkQuadFloat32 b1 = _mm_mul_ps(dir1.getQuad(), armYzx);
        const hkQuadFloat32 diff1 = _mm_sub_ps(a1, b1);
        cross1.m_quad = _mm_shuffle_ps(diff1, diff1, _MM_SHUFFLE(3, 0, 2, 1));
    }

    template<bool STATIC_B, bool USE_DISTANCE, typename JAC>
    __forceinline void buildPairLinearJac_samePos(const hkVector4f& comA, const hkRotationf& orientA,
        const hkVector4f& invInertiaA, const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
        const hkVector4f& normal, const hkSimdFloat32& distance, const hkVector4f& pos, const hkVector4f& dir0,
        const hkVector4f& dir1, const hkSimdFloat32& effMassFactor, JAC* __restrict jac0, JAC* __restrict jac1)
    {
        hkVector4f armA;
        armA.setSub(pos, comA);
        if (USE_DISTANCE)
        {
            armA.addMul(distance, normal);
        }
        // Q14: Form both crosses per body before rotating either pair.
        hkVector4f crossA0;
        hkVector4f crossA1;
        hkVector4f crossB0;
        hkVector4f crossB1;
        if (STATIC_B)
        {
            crossPair(armA, dir0, dir1, crossA0, crossA1);
        }
        else
        {
            hkVector4f armB;
            armB.setSub(pos, comB);
            crossA0.setCross(armA, dir0);
            crossA1.setCross(armA, dir1);
            crossB0.setCross(dir0, armB);
            crossB1.setCross(dir1, armB);
        }
        buildPairLinearJac_fromAxes<STATIC_B>(orientA, invInertiaA, orientB, invInertiaB, effMassFactor, crossA0, crossB0, crossA1,
            crossB1, jac0, jac1);
    }

    template<bool STATIC_B>
    __forceinline void calcEffMassBlock2D(const hkVector4f& invInertiaA, const hkp1Lin2AngJacobian& jac0,
        const hkVector4f& invInertiaB, const hkp1Lin2AngJacobian& jac1, const hkSimdFloat32& effMassFactor,
        hkSimdFloat32& invJac00, hkSimdFloat32& invJac11, hkSimdFloat32& invJac01)
    {
        hkVector4f linear;
        linear.setMul(jac0.m_linear0, jac1.m_linear0);
        hkVector4f angular;
        // Q14: Bind both A axes by reference and compute both angular products before weighting them.
        const hkVector4f& axis0 = jac0.m_angular[0];
        const hkVector4f& axis1 = jac1.m_angular[0];
        angular.setMul(axis0, axis1);
        hkVector4f sum;
        hkVector4f angularB;
        if (!STATIC_B)
            angularB.setMul(jac0.m_angular[1], jac1.m_angular[1]);
        angular.mul(invInertiaA);
        // Q14: Accumulate the B linear term with addMul and add the angular sum last.
        sum.setMul(linear, invInertiaA.getComponent<3>());
        if (!STATIC_B)
        {
            angularB.mul(invInertiaB);
            angular.add(angularB);
            sum.addMul(linear, invInertiaB.getComponent<3>());
        }
        sum.add(angular);
        const hkSimdFloat32 jac01 = sum.horizontalAdd<3>();

        // Q14: Take each reciprocal separately before multiplying by the damping factor.
        hkSimdFloat32 invEffMass0;
        invEffMass0.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(jac0.getEffMassSr());
        const hkSimdFloat32 jac00 = effMassFactor * invEffMass0;
        hkSimdFloat32 invEffMass1;
        invEffMass1.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(jac1.getEffMassSr());
        const hkSimdFloat32 jac11 = effMassFactor * invEffMass1;
        const hkSimdFloat32 det = jac00 * jac11 - jac01 * jac01;
        hkSimdFloat32 invDet;
        invDet.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(effMassFactor, det);
        invJac00 = jac11 * invDet;
        invJac11 = jac00 * invDet;
        invJac01 = -jac01 * invDet;
    }

    template<bool STATIC_B>
    __forceinline void calcEffMass(const hkVector4f& invInertiaA, const hkVector4f& angularA, const hkVector4f& invInertiaB,
        const hkVector4f& angularB, const hkSimdFloat32& effMassFactor, hkSimdFloat32& effMass)
    {
        // Q14: Square the twist axes in place, clear W by index and initialize the sum from the A contribution.
        hkVector4f massA = angularA;
        massA.mul(angularA);
        massA.zeroComponent(3);
        massA.mul(invInertiaA);
        hkVector4f mass = massA;
        if (!STATIC_B)
        {
            hkVector4f massB = angularB;
            massB.mul(angularB);
            massB.zeroComponent(3);
            massB.mul(invInertiaB);
            mass.add(massB);
        }
        effMass.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effMassFactor, mass.horizontalAdd<3>());
    }

    template<bool STATIC_B>
    __forceinline void calcAngularJac(const hkRotationf& orientA, const hkVector4f& invInertiaA, const hkRotationf& orientB,
        const hkVector4f& invInertiaB, const hkVector4f& axis, const hkSimdFloat32& effMassFactor,
        hkVector4f* __restrict angularA, hkVector4f* __restrict angularB, hkSimdFloat32& effMass)
    {
        hkVector4f angA;
        hkVector4f angB;
        if (!STATIC_B)
        {
            // Q14: Negate the twist axis before rotating A and assign both output vectors before computing mass.
            hkVector4f negAxis;
            negAxis.setNeg<4>(axis);
            angA._setRotatedInverseDir(orientA, axis);
            angB._setRotatedInverseDir(orientB, negAxis);
        }
        else
        {
            angA._setRotatedInverseDir(orientA, axis);
            angB.setZero();
        }
        *angularA = angA;
        *angularB = angB;
        calcEffMass<STATIC_B>(invInertiaA, angA, invInertiaB, angB, effMassFactor, effMass);
    }

    template<bool STATIC_B>
    __forceinline void buildJac3dFriction(const hknpSolverInfo& si, const hknpManifold* manifold,
        const hknpStreamContactSolverTypes::BuildConfig& bcfg, const hkVector4f& invInertiaA,
        const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA, const hkVector4f& invInertiaB,
        const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB, float sumImpulses,
        hkVector4f* integratedFrictionRhs, Jac3dFriction* jfOut)
    {
        hkVector4f frictApplyNormal;
        hkVector4f frictApplyPoint;
        calcFrictCenter(manifold, frictApplyNormal, frictApplyPoint);
        hkSimdFloat32 frictContactRadius;
        calcFrictContactRad(manifold, frictApplyPoint, frictContactRadius);
        // Q14: Read the half multiplier separately for scalar and vector math. Scale the impulse in step order.
        const float rhsMul = bcfg.m_frictionRhsMultiplier.getReal();
        float friction = bcfg.m_friction.getReal();
        friction += bcfg.m_staticFrictionExtra.getReal() * rhsMul;
        jfOut->m_maxImpulse = sumImpulses * si.m_invNumSteps * si.m_invNumMicroSteps * friction;
        jfOut->m_iterativeFriction = friction;
        frictContactRadius.store<1>(&jfOut->m_contactRadius);
        hkVector4fUtil::calculatePerpendicularNormalizedVectors<false>(frictApplyNormal, jfOut->m_jacDir0.m_linear0,
            jfOut->m_jacDir1.m_linear0);
        hkSimdFloat32 frictRhsMul;
        frictRhsMul.setFromHalf(bcfg.m_frictionRhsMultiplier);
        hkVector4f frictRhs;
        calcFrictionRhs<STATIC_B>(si, bcfg.m_comA, bcfg.m_orientA, prevLinVelA, prevAngVelA, bcfg.m_comB, bcfg.m_orientB,
            prevLinVelB, prevAngVelB, frictApplyPoint, frictApplyNormal, jfOut->m_jacDir0.m_linear0,
            jfOut->m_jacDir1.m_linear0, frictRhsMul, *integratedFrictionRhs, frictRhs);
        // Q14: Load minimum distance with load<1> and pass row addresses to the pair builder.
        hkSimdFloat32 minDist;
        minDist.load<1>(&manifold->m_minimumDistance);
        buildPairLinearJac_samePos<STATIC_B, true>(bcfg.m_comA, bcfg.m_orientA, invInertiaA, bcfg.m_comB, bcfg.m_orientB,
            invInertiaB, frictApplyNormal, minDist, frictApplyPoint, jfOut->m_jacDir0.m_linear0,
            jfOut->m_jacDir1.m_linear0, si.m_damping, &jfOut->m_jacDir0, &jfOut->m_jacDir1);
        jfOut->m_jacDir0.setRHS(el0(frictRhs));
        jfOut->m_jacDir1.setRHS(el1(frictRhs));
        hkSimdFloat32 invJac00;
        hkSimdFloat32 invJac11;
        hkSimdFloat32 invJac01;
        calcEffMassBlock2D<STATIC_B>(invInertiaA, jfOut->m_jacDir0, invInertiaB, jfOut->m_jacDir1, si.m_damping,
            invJac00, invJac11, invJac01);
        jfOut->m_jacDir0.setUserValue(invJac00);
        jfOut->m_jacDir1.setUserValue(invJac11);
        invJac01.store<1>(&jfOut->m_invJac01);
        hkSimdFloat32 effMassFactor;
        effMassFactor.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(frictContactRadius);
        hkSimdFloat32 jacEffm;
        // Q14: Bind the twist row while constructing its two axes.
        hkp2AngJacobian& jacAng = jfOut->m_jacAng;
        calcAngularJac<STATIC_B>(bcfg.m_orientA, invInertiaA, bcfg.m_orientB, invInertiaB, frictApplyNormal, effMassFactor * si.m_damping,
            &jacAng.m_angular[0], &jacAng.m_angular[1], jacEffm);
        jfOut->m_jacAng.setEffMass(jacEffm);
        jfOut->m_jacAng.setAngularRhs(el2(frictRhs));
    }
}

class hknpCsUint8Reader;

// src: PC_PDB_2019 (hknpCsContactJacWriter: a block stream writer; only the current block is read here)
class hknpCsContactJacWriter
{
public:
    hkBlockStreamBase::Stream* m_blockStream;  // 0x0
    hkBlockStreamBase::Block* m_currentBlock;   // 0x8
};

struct hknpCsContactJacInjector
{
    hknpCsContactJacWriter* m_writer;                            // 0x0
    hknpStreamContactSolverTypes::BuildConfig m_buildConfig;     // 0x10
};

// src: PC_PDB_2019 (hknpStreamContactJacobian, 0x40). The rows follow the header.
struct hknpStreamContactJacobian
{
    enum FlagsEnum
    {
        IS_LINK_FLIPPED = 0x1,
        WAS_REUSED = 0x8
    };

    __forceinline StreamContactSolver::JacAngular* getContactRows() { return reinterpret_cast<StreamContactSolver::JacAngular*>(this + 1); }
    __forceinline StreamContactSolver::Jac3dFriction* getJacFriction(int numPoints)
    {
        return reinterpret_cast<StreamContactSolver::Jac3dFriction*>(hkAddByteOffset(this,
            (numPoints + 2) * static_cast<int>(sizeof(StreamContactSolver::JacAngular))));
    }
    __forceinline StreamContactSolver::Jac3dFriction* getJacFriction() { return getJacFriction(m_numPoints); }

    hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes;
    hkUint8 m_manifoldType, m_clipImpulseFraction, m_padding0;
    hknpBodyId m_bodyA, m_bodyB;
    unsigned m_solverVelIdA, m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    hkUint16 m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

static_assert(sizeof(hknpStreamContactJacobian) == 0x40, "Stream contact header size");
static_assert(sizeof(StreamContactSolver::JacAngular) == 0x20, "Angular row stride");
static_assert(sizeof(StreamContactSolver::Jac3dFriction) == 0x90, "Friction block size");

class hknpStreamContactJacobianUtil
{
public:
    static void calculateContactPointsPosition(const hknpSolverInfo& solverInfo, const hknpStreamContactJacobian* jacobian,
        const hknpMotion& motionA, const hknpMotion& motionB, hkcdManifold4* __restrict manifold);
};

struct hknpContactJacobian;

// The two contact Jacobian callbacks, which follow the manifold callbacks in the modifier's table.
class hknpContactJacobianModifier : public hknpModifier
{
public:
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext& tl, const hknpSolverInfo& solverInfo,
        const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, const hknpManifoldCollisionCache* cache,
        const hknpManifold* manifold, hknpContactJacobian* jacobian, int pointIndex);
    virtual void postContactJacobianReused(const hknpSimulationThreadContext& tl, const hknpSolverInfo& solverInfo,
        const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* cache,
        hknpStreamContactJacobian* jacobian);
};

class hknpStreamContactSolver
{
public:
    static hknpStreamContactJacobian* copyJacobianIntoStream(const void* jacobian, hknpManifoldCollisionCache* collisionCache,
        int numPoints, unsigned char frictionType, unsigned char modTypes, hknpCsUint8Reader* __restrict reader,
        hknpCsContactJacWriter* __restrict writer, hkBlockStreamBase::Block** newBlock);
    static hkResult reuseJacobian(const hknpSimulationThreadContext* tc, const hknpSolverInfo& solverInfo,
        const void* jacobian, hknpManifoldCollisionCache* collisionCacheInMainMemory, const hknpCdBodyBase& cdBodyA,
        const hknpCdBodyBase& cdBodyB, hknpCsUint8Reader* jacReader, hknpCsContactJacInjector* jacInjector);

};

extern const float StreamContactSolver_kLinearRhs_LinRecoveryVel;
extern const float StreamContactSolver_kLinearRhs_ExpRecoveryVel;

namespace
{
    // Q14: Use the four-wide reduction only when the count is divisible by four.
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
    __forceinline unsigned char getFrictionType(float friction, unsigned short qualityFlags, float sumImpulses)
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

    __forceinline void setContactJacobian(hknpManifoldCollisionCache* collisionCache, const hknpCsContactJacWriter* writer,
        const hknpStreamContactJacobian* jacobian)
    {
        hkBlockStreamBase::Block* block = writer->m_currentBlock;
        const ptrdiff_t offset = reinterpret_cast<const char*>(jacobian) - reinterpret_cast<const char*>(block);
        collisionCache->m_contactJacobianBlock = block;
        collisionCache->m_contactJacobianOffset = static_cast<unsigned short>(offset);
    }
}

// src: PC_PDB_2019 0x1416b6cf0
hkResult hknpStreamContactSolver::reuseJacobian(const hknpSimulationThreadContext* tc, const hknpSolverInfo& solverInfo,
    const void* jacobian, hknpManifoldCollisionCache* collisionCacheInMainMemory, const hknpCdBodyBase& cdBodyA,
    const hknpCdBodyBase& cdBodyB, hknpCsUint8Reader* jacReader, hknpCsContactJacInjector* jacInjector)
{
    const hknpStreamContactJacobian* prevJh = static_cast<const hknpStreamContactJacobian*>(jacobian);
    const int numPoints = prevJh->m_numPoints;
    float friction;
    // Q14: Expand friction into the scalar slot and pass the low word of the collision flags.
    collisionCacheInMainMemory->m_friction.store(&friction);
    const float sumImp = getSumImpulses(collisionCacheInMainMemory->getImpulsesApplied(), numPoints);
    const unsigned char frictionType = getFrictionType(friction, static_cast<unsigned short>(collisionCacheInMainMemory->m_collisionFlags.get()), sumImp);
    const unsigned char modTypes = prevJh->m_modTypes;
    hkBlockStreamBase::Block* newJacBlock;
    hknpStreamContactJacobian* jh = copyJacobianIntoStream(jacobian, collisionCacheInMainMemory, numPoints, frictionType,
        modTypes, jacReader, jacInjector->m_writer, &newJacBlock);
    const bool shouldBuildFriction = (prevJh->m_frictionType == 0) && (jh->m_frictionType != 0);

    setContactJacobian(collisionCacheInMainMemory, jacInjector->m_writer, jh);

    const hknpMotion* motionA = cdBodyA.m_motion;
    const hknpMotion* motionB = cdBodyB.m_motion;
    // Q14: Keep the shifted sign unsigned until packing the flag.
    const unsigned int isLinkFlipped = hknpSpaceSplitter::isLinkFlipped(motionA->m_cellIndex, motionB->m_cellIndex);
    jh->m_solverVelIdA = motionA->m_solverId.value();
    jh->m_solverVelIdB = motionB->m_solverId.value();
    jh->m_flags = static_cast<unsigned char>((jh->m_flags & ~hknpStreamContactJacobian::IS_LINK_FLIPPED) | (isLinkFlipped != 0));

    // Q14: Read angular A, subtract the linear velocities, then read angular B.
    hkVector4f angVelA;
    angVelA = motionA->m_previousStepAngularVelocity;
    hkVector4f linVelAMinusB;
    linVelAMinusB.setSub(motionA->m_previousStepLinearVelocity, motionB->m_previousStepLinearVelocity);
    hkVector4f angVelB;
    angVelB = motionB->m_previousStepAngularVelocity;
    linVelAMinusB.zeroComponent<3>();
    angVelA.zeroComponent<3>();
    angVelB.zeroComponent<3>();
    hkVector4f linProjected;
    linProjected.setMul(jh->m_normal, linVelAMinusB);
    linProjected.zeroComponent<3>();
    // Q14: Bind time and RHS scale by reference and negate the scale before multiplication.
    const hkSimdFloat32& deltaTime = solverInfo.m_deltaTime;
    const hkSimdFloat32& rhsScale = solverInfo.m_rhsFactor;
    const hkSimdFloat32 rhsFactor = -rhsScale * deltaTime;

    hkVector4f sumImpulses;
    sumImpulses = hkVector4f::getConstant<HK_QUADREAL_0>();
    // Q14: Take the cache pointer with the point arrays and share it across all friction paths.
    hkVector4f* integratedFrictionRhs = &collisionCacheInMainMemory->m_integratedFrictionRhs;
    float* pimp = collisionCacheInMainMemory->getImpulsesApplied();
    float* prhs = collisionCacheInMainMemory->getPreviousFrameRhs();
    float* pdistanceOffset = collisionCacheInMainMemory->getDistanceOffsets();

    // Q14: Align the four fixups for the vector store and broadcast the recovery constants with fromFloat.
    __declspec(align(16)) float rhsFixups[4];
    const hkSimdFloat32 expRv = hkSimdFloat32::fromFloat(StreamContactSolver_kLinearRhs_ExpRecoveryVel);
    const hkSimdFloat32 linRv = hkSimdFloat32::fromFloat(StreamContactSolver_kLinearRhs_LinRecoveryVel);
    hkSimdFloat32 linRecoveryDist;
    linRecoveryDist.setMul(solverInfo.m_unitScale, deltaTime);
    linRecoveryDist.mul(linRv);
    hkVector4f linRecoveryDists;
    linRecoveryDists.setAll(linRecoveryDist);
    int i = 0;
    do
    {
        hkVector4f distanceOffset;
        distanceOffset.load<4, HK_IO_SIMD_ALIGNED>(pdistanceOffset + i);
        hkVector4f expRecoveryDist;
        expRecoveryDist.setMul(distanceOffset, expRv);
        hkVector4f recoveryDist;
        recoveryDist.setMin(expRecoveryDist, linRecoveryDists);
        distanceOffset.add(recoveryDist);
        distanceOffset.store<4, HK_IO_SIMD_ALIGNED>(pdistanceOffset + i);
        recoveryDist.mul(rhsScale);
        recoveryDist.store<4, HK_IO_SIMD_ALIGNED>(rhsFixups + i);
        i += 4;
    } while (i < jh->m_numPoints);

    StreamContactSolver::JacAngular* rows = jh->getContactRows();
    for (int p = 0; p < jh->m_numPoints; p++)
    {
        // Q14: Copy B, broadcast the prior RHS and sum A, linear and B terms before reducing.
        hkVector4f angJacB = rows[p].m_angular[1];
        hkSimdFloat32 prevRhs = hkSimdFloat32::fromFloat(prhs[p]);
        hkVector4f projected;
        projected.setMul(rows[p].m_angular[0], angVelA);
        projected.add(linProjected);
        hkVector4f projectedB;
        projectedB.setMul(angJacB, angVelB);
        projected.add(projectedB);
        const hkSimdFloat32 projectedVel = projected.horizontalAdd<4>();

        prevRhs.add(projectedVel * deltaTime);

        // Q14: Use fromFloat and scalar operators for the correction. Add it through a vector with only W set.
        const hkSimdFloat32 rhsFixup = hkSimdFloat32::fromFloat(rhsFixups[p]) + projectedVel * rhsFactor;

        hkVector4f a;
        a.setZero();
        a.setComponent<3>(rhsFixup);
        angJacB.add(a);
        // Q14: Load and broadcast the impulse before storing the updated fields.
        hkSimdFloat32 imp;
        imp.load<1>(&pimp[p]);
        hkVector4f impulse;
        impulse.setAll(imp);
        sumImpulses.add(impulse);
        rows[p].m_angular[1] = angJacB;
        prevRhs.store<1>(&prhs[p]);
    }

    hkSimdFloat32 frictRhsMul;
    frictRhsMul.setFromHalf(collisionCacheInMainMemory->m_manifoldSolverInfo.m_frictionRhsMultiplier);
    hkSimdFloat32 fric;
    fric.load<1, HK_IO_NATIVE_ALIGNED>(&collisionCacheInMainMemory->m_friction);
    hkSimdFloat32 extraStatic;
    extraStatic.load<1, HK_IO_NATIVE_ALIGNED>(&collisionCacheInMainMemory->m_staticFrictionExtra);
    fric.add(extraStatic * frictRhsMul);
    // Q14: Multiply the two broadcast step factors before scaling the vector sum.
    hkVector4f maxImpulse;
    maxImpulse.setMul(hkSimdFloat32::fromFloat(solverInfo.m_invNumSteps) * hkSimdFloat32::fromFloat(solverInfo.m_invNumMicroSteps),
        sumImpulses);
    maxImpulse.mul(fric);

    if (shouldBuildFriction)
    {
        hknpManifold manifold;
        hknpStreamContactJacobianUtil::calculateContactPointsPosition(solverInfo, jh, *cdBodyA.m_motion, *cdBodyB.m_motion,
            &manifold);
        jacInjector->m_buildConfig.m_friction = collisionCacheInMainMemory->m_friction;
        jacInjector->m_buildConfig.m_staticFrictionExtra = collisionCacheInMainMemory->m_staticFrictionExtra;
        jacInjector->m_buildConfig.m_frictionRhsMultiplier = collisionCacheInMainMemory->m_manifoldSolverInfo.m_frictionRhsMultiplier;

        // Q14: Read both motions again after rebuilding the manifold. Extract the impulse sum once.
        const bool pathStaticB = (cdBodyB.m_motion->m_solverId.value() == 0);
        hkVector4f invInertiaA;
        invInertiaA.load<4, HK_IO_NATIVE_ALIGNED>(cdBodyA.m_motion->m_inverseInertia);
        hkVector4f invInertiaB;
        invInertiaB.load<4, HK_IO_NATIVE_ALIGNED>(cdBodyB.m_motion->m_inverseInertia);
        const float sumImpulse = sumImpulses.getComponent<0>().getReal();
        if (pathStaticB)
        {
            StreamContactSolver::buildJac3dFriction<true>(solverInfo, &manifold, jacInjector->m_buildConfig, invInertiaA,
                cdBodyA.m_motion->m_previousStepLinearVelocity, cdBodyA.m_motion->m_previousStepAngularVelocity, invInertiaB,
                cdBodyB.m_motion->m_previousStepLinearVelocity, cdBodyB.m_motion->m_previousStepAngularVelocity,
                sumImpulse, integratedFrictionRhs, jh->getJacFriction());
        }
        else
        {
            StreamContactSolver::buildJac3dFriction<false>(solverInfo, &manifold, jacInjector->m_buildConfig, invInertiaA,
                cdBodyA.m_motion->m_previousStepLinearVelocity, cdBodyA.m_motion->m_previousStepAngularVelocity, invInertiaB,
                cdBodyB.m_motion->m_previousStepLinearVelocity, cdBodyB.m_motion->m_previousStepAngularVelocity,
                sumImpulse, integratedFrictionRhs, jh->getJacFriction());
        }
    }
    else if (jh->m_frictionType == 3 || jh->m_frictionType == 4)
    {
        StreamContactSolver::Jac3dFriction* jf = jh->getJacFriction();
        maxImpulse.getComponent<0>().store<1>(&jf->m_maxImpulse);

        hkp1Lin2AngJacobian& jacDir0 = jf->m_jacDir0;
        hkp1Lin2AngJacobian& jacDir1 = jf->m_jacDir1;
        hkp2AngJacobian& jacAng = jf->m_jacAng;
        const hkSimdFloat32 v0 = StreamContactSolver::calcProjVel6(jacDir0.m_linear0, linVelAMinusB,
            jacDir0.m_angular[0], angVelA, jacDir0.m_angular[1], angVelB);
        const hkSimdFloat32 v1 = StreamContactSolver::calcProjVel6(jacDir1.m_linear0, linVelAMinusB,
            jacDir1.m_angular[0], angVelA, jacDir1.m_angular[1], angVelB);
        const hkSimdFloat32 v2 = StreamContactSolver::dot2X(jacAng.m_angular[1], angVelB,
            jacAng.m_angular[0], angVelA);
        // Q14: Form the step factor after all projections. Scale each updated RHS and store only W.
        const hkSimdFloat32 frhsFactor = solverInfo.m_frictionRhsFactor * deltaTime;
        hkSimdFloat32 newRhs0 = StreamContactSolver::el3(jacDir0.m_linear0) + v0 * frhsFactor;
        hkSimdFloat32 newRhs1 = StreamContactSolver::el3(jacDir1.m_linear0) + v1 * frhsFactor;
        hkSimdFloat32 newRhs2 = StreamContactSolver::el3(jacAng.m_angular[1]) + v2 * frhsFactor;
        newRhs0 = frictRhsMul * newRhs0;
        newRhs1 = frictRhsMul * newRhs1;
        newRhs2 = frictRhsMul * newRhs2;
        newRhs0.store<1>(&jacDir0.m_linear0(3));
        newRhs1.store<1>(&jacDir1.m_linear0(3));
        newRhs2.store<1>(&jacAng.m_angular[1](3));
        hkVector4f friction0Lin0;
        hkVector4f friction1Lin0;
        hkVector4fUtil::calculatePerpendicularNormalizedVectors<false>(jh->m_normal, friction0Lin0, friction1Lin0);
        // Q14: Scale each tangent separately and insert the twist speed into W after adding them.
        friction0Lin0.mul(v0);
        friction1Lin0.mul(v1);
        friction0Lin0.add(friction1Lin0);
        friction0Lin0.setXYZ_W(friction0Lin0, v2);
        // Q14: Reuse the first tangent for the projection. Load and store all four lanes through intFriction.
        hkVector4f& velocityProjected = friction0Lin0;
        hkVector4f deltaFriction;
        deltaFriction.setMul(velocityProjected, deltaTime);
        hkVector4f intFriction;
        intFriction.load<4, HK_IO_SIMD_ALIGNED>(&(*integratedFrictionRhs)(0));
        intFriction.add(deltaFriction);
        intFriction.mul(frictRhsMul);
        intFriction.store<4, HK_IO_SIMD_ALIGNED>(&(*integratedFrictionRhs)(0));
    }

    const hknpCollisionFlags combinedBodyAndMaterialFlags = tc->m_modifierManager->getCombinedBodyFlags(cdBodyA, cdBodyB);
    jh->m_flags |= hknpStreamContactJacobian::WAS_REUSED;

    if (tc->m_modifierManager->isFunctionRegistered(3, combinedBodyAndMaterialFlags))
    {
        const hknpModifierManager::ModifierEntries& modifiers = tc->m_modifierManager->m_modifiersPerFunction[3];
        int uniqueIterator = 0;
        do
        {
            if (modifiers.m_entries[uniqueIterator].m_enablingFlags.anyIsSet(combinedBodyAndMaterialFlags.get()))
            {
                hknpModifier* modifier = modifiers.m_entries[uniqueIterator].m_modifier;
                static_cast<hknpContactJacobianModifier*>(modifier)->postContactJacobianReused(*tc, solverInfo, cdBodyA,
                    cdBodyB, collisionCacheInMainMemory, jh);
            }
            uniqueIterator++;
        } while (uniqueIterator < modifiers.m_numModifiers);
    }
    return HK_SUCCESS;
}
