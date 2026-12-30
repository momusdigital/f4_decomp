#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"

struct hknpManifoldCollisionCache;

struct hknpManifold
{
    int m_numPoints;                                // 0x00
    float m_minimumDistance;                        // 0x04
    hkUint64 m_unk08;                               // 0x08
    hkVector4f m_normal;                            // 0x10
    hkVector4f m_unk20;                             // 0x20
    float m_distances[4];                           // 0x30
    hkVector4f m_positions[4];                      // 0x40
    hkVector4f m_unk80;                             // 0x80
    hkUint8 m_manifoldType;                         // 0x90
    hkUint8 m_useIncreasedIterations;               // 0x91
    bool m_isNewManifold;                           // 0x92
    hkUint8 m_unk93;                                // 0x93
    hkUint32 m_unk94;                               // 0x94
    hkUint64 m_unk98;                               // 0x98
    hkUint32 m_shapeKeyA;                           // 0xa0
    hkUint32 m_shapeKeyB;                           // 0xa4
    hknpManifoldCollisionCache* m_collisionCache;   // 0xa8
    hknpManifoldCollisionCache* m_manifoldCache;    // 0xb0
    hkUint64 m_unkB8;                               // 0xb8
    hkVector4f m_unkC0;                             // 0xc0
    hkVector4f m_unkD0;                             // 0xd0
    hkVector4f m_massChangerA;                      // 0xe0
    hkVector4f m_massChangerB;                      // 0xf0
};

class hknpModifierManager;
struct hknpSimulationThreadContext;

namespace hknpStreamContactSolverTypes
{
    struct BuildConfig
    {
        hkVector4f m_comA;                          // 0x00
        hkVector4f m_comB;                          // 0x10
        hkRotationf m_orientA;                      // 0x20
        hkRotationf m_orientB;                      // 0x50
        hkSimdFloat32 m_linearRecoveryVel;          // 0x80
        hkSimdFloat32 m_exponentialRecoveryVel;     // 0x90
        hkHalf m_maxImpulse;                        // 0xa0
        hkUint8 m_clipImpulseFraction;              // 0xa2
        hkHalf m_friction;                          // 0xa4
        hkHalf m_staticFrictionExtra;               // 0xa6
        hkHalf m_frictionRhsMultiplier;             // 0xa8
        hkUint32 m_bodyFlags;                       // 0xac
        hkUint16 m_qualityFlags;                    // 0xb0
        const hknpModifierManager* m_modManager;    // 0xb8
        const hknpSimulationThreadContext* m_tc;    // 0xc0
    };
}

class hkp1Lin2AngJacobian
{
public:
    // Q14: stand-in bodies for the Havok jacobian accessors (w components carry the solver scalars)
    __forceinline void setRHS(hkSimdFloat32Parameter rhs) { m_linear0.setW(rhs); }
    __forceinline void setEffMass(hkSimdFloat32Parameter effMass) { m_angular[0].setW(effMass); }
    __forceinline const hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
    __forceinline void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setW(v); }

    hkVector4f m_linear0;                           // 0x00
    hkVector4f m_angular[2];                        // 0x10
};

class hkp2AngJacobian
{
public:
    // Q14: stand-in bodies for the Havok jacobian accessors
    __forceinline void setEffMass(hkSimdFloat32Parameter effMass) { m_angular[0].setW(effMass); }
    __forceinline void setAngularRhs(hkSimdFloat32Parameter rhs) { m_angular[1].setW(rhs); }

    hkVector4f m_angular[2];                        // 0x00
};

namespace StreamContactSolver
{
    struct Jac3dFriction
    {
        hkp1Lin2AngJacobian m_jacDir0;              // 0x00
        hkp1Lin2AngJacobian m_jacDir1;              // 0x30
        hkp2AngJacobian m_jacAng;                   // 0x60
        float m_invJac01;                           // 0x80
        float m_maxImpulse;                         // 0x84
        float m_contactRadius;                      // 0x88
        float m_iterativeFriction;                  // 0x8c
    };

    // Q14: stand-in bodies for the solver's inline helpers, written from the instruction sequence
    __forceinline const hkSimdFloat32 el0(hkVector4fParameter v) { return v.getComponent<0>(); }
    __forceinline const hkSimdFloat32 el1(hkVector4fParameter v) { return v.getComponent<1>(); }
    __forceinline const hkSimdFloat32 el2(hkVector4fParameter v) { return v.getComponent<2>(); }

    template <int NUM_DYN, typename JAC>
    __forceinline void buildPairEffMass(const hkVector4f& invInertiaA, const hkVector4f& invInertiaB,
        const hkSimdFloat32& effMassFactor, JAC* __restrict jac0, JAC* __restrict jac1)
    {
        hkVector4f e0, e1, invMass;
        hkVector4f a0; a0.setMul(jac0->m_angular[0], jac0->m_angular[0]); a0.zeroComponent<3>(); a0.mul(invInertiaA);
        hkVector4f a1; a1.setMul(jac1->m_angular[0], jac1->m_angular[0]); a1.zeroComponent<3>(); a1.mul(invInertiaA);
        if (NUM_DYN == 0)
        {
            hkVector4f b0; b0.setMul(jac0->m_angular[1], jac0->m_angular[1]); b0.zeroComponent<3>(); b0.mul(invInertiaB);
            hkVector4f b1; b1.setMul(jac1->m_angular[1], jac1->m_angular[1]); b1.zeroComponent<3>(); b1.mul(invInertiaB);
            e0.setAdd(a0, b0);
            e1.setAdd(a1, b1);
            invMass.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            e0 = a0;
            e1 = a1;
            invMass = invInertiaA;
        }
        e0.setXYZ_W(e0, invMass);
        e1.setXYZ_W(e1, invMass);
        hkSimdFloat32 m0; m0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effMassFactor, e0.horizontalAdd<4>());
        hkSimdFloat32 m1; m1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effMassFactor, e1.horizontalAdd<4>());
        jac0->setEffMass(m0);
        jac1->setEffMass(m1);
    }

    template <int NUM_DYN, typename JAC>
    __forceinline void buildPairLinearJac_fromAxes(const hkRotationf& orientA, const hkVector4f& invInertiaA,
        const hkRotationf& orientB, const hkVector4f& invInertiaB, const hkSimdFloat32& effMassFactor,
        const hkVector4f& angA0, const hkVector4f& angB0, const hkVector4f& angA1, const hkVector4f& angB1,
        JAC* __restrict jac0, JAC* __restrict jac1)
    {
        hkVector4f jA0; jA0._setRotatedInverseDir(orientA, angA0);
        jac0->m_angular[0] = jA0;
        hkVector4f jA1; jA1._setRotatedInverseDir(orientA, angA1);
        jac1->m_angular[0] = jA1;
        hkVector4f jB0; jB0._setRotatedInverseDir(orientB, angB0);
        jac0->m_angular[1] = jB0;
        hkVector4f jB1; jB1._setRotatedInverseDir(orientB, angB1);
        jac1->m_angular[1] = jB1;
        buildPairEffMass<NUM_DYN, JAC>(invInertiaA, invInertiaB, effMassFactor, jac0, jac1);
    }

    template <int NUM_DYN, int NUM_JAC, typename JAC>
    __forceinline void buildPairLinearJac_samePos(const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
        const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
        const hkVector4f& normal, const hkSimdFloat32& minDist, const hkVector4f& pos,
        const hkVector4f& dir0, const hkVector4f& dir1, const hkSimdFloat32& effMassFactor,
        JAC* __restrict jac0, JAC* __restrict jac1)
    {
        hkVector4f armA; armA.setSub(pos, comA);
        armA.addMul(normal, minDist);
        hkVector4f armB; armB.setSub(pos, comB);
        hkVector4f angA0; angA0.setCross(armA, dir0);
        hkVector4f angA1; angA1.setCross(armA, dir1);
        hkVector4f angB0; angB0.setCross(dir0, armB);
        hkVector4f angB1; angB1.setCross(dir1, armB);
        buildPairLinearJac_fromAxes<NUM_DYN, JAC>(orientA, invInertiaA, orientB, invInertiaB, effMassFactor,
            angA0, angB0, angA1, angB1, jac0, jac1);
    }

    template <int NUM_DYN>
    __forceinline void calcEffMassBlock2D(const hkVector4f& invInertiaA, const hkp1Lin2AngJacobian& jac0,
        const hkVector4f& invInertiaB, const hkp1Lin2AngJacobian& jac1, const hkSimdFloat32& effMassFactor,
        hkSimdFloat32& invA, hkSimdFloat32& invC, hkSimdFloat32& invD)
    {
        hkVector4f lin; lin.setMul(jac0.m_linear0, jac1.m_linear0);
        hkVector4f angA; angA.setMul(jac0.m_angular[0], jac1.m_angular[0]); angA.mul(invInertiaA);
        hkVector4f linA; linA.setMul(lin, invInertiaA.getW());
        if (NUM_DYN == 0)
        {
            hkVector4f angB; angB.setMul(jac0.m_angular[1], jac1.m_angular[1]); angB.mul(invInertiaB);
            hkVector4f linB; linB.setMul(lin, invInertiaB.getW());
            linA.add(linB);
            angA.add(angB);
        }
        linA.add(angA);
        const hkSimdFloat32 nonDiag = linA.horizontalAdd<3>();
        hkSimdFloat32 a; a.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(jac0.getEffMass()); a.mul(effMassFactor);
        hkSimdFloat32 c; c.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(jac1.getEffMass()); c.mul(effMassFactor);
        const hkSimdFloat32 det = c * a - nonDiag * nonDiag;
        hkSimdFloat32 invDet; invDet.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(effMassFactor, det);
        invA = invDet * c;
        invC = invDet * a;
        invD = -nonDiag * invDet;
    }

    template <int NUM_DYN>
    __forceinline void calcFrictionRhs(const hknpSolverInfo& si,
        const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
        const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
        const hkVector4f& frictPoint, const hkVector4f& frictNormal, const hkVector4f& tan0, const hkVector4f& tan1,
        const hkSimdFloat32& frictRhsMul, hkVector4f& ioRhs, hkVector4f& rhsOut)
    {
        hkVector4f diffVel, angDiff;
        if (NUM_DYN == 0)
        {
            hkVector4f armA; armA.setSub(frictPoint, comA);
            hkVector4f armB; armB.setSub(frictPoint, comB);
            hkVector4f angVelA; angVelA._setRotatedDir(orientA, prevAngVelA);
            hkVector4f angVelB; angVelB._setRotatedDir(orientB, prevAngVelB);
            hkVector4f velA; velA.setCross(angVelA, armA);
            hkVector4f velB; velB.setCross(angVelB, armB);
            hkVector4f linDiff; linDiff.setSub(prevLinVelA, prevLinVelB);
            angDiff.setSub(angVelA, angVelB);
            diffVel.setAdd(velA, linDiff);
            diffVel.sub(velB);
        }
        else
        {
            hkVector4f armA; armA.setSub(frictPoint, comA);
            hkVector4f angVelA; angVelA._setRotatedDir(orientA, prevAngVelA);
            hkVector4f velA; velA.setCross(angVelA, armA);
            diffVel.setAdd(velA, prevLinVelA);
            angDiff = angVelA;
        }
        const hkSimdFloat32 oldAngRhs = ioRhs.getComponent<3>();
        ioRhs.addMul(diffVel, si.m_deltaTime);
        ioRhs.mul(frictRhsMul);
        hkVector4f planeRhs; planeRhs.setSubMul(ioRhs, frictNormal, ioRhs.dot<3>(frictNormal));
        const hkSimdFloat32 angRhs = (angDiff.dot<3>(frictNormal) * si.m_deltaTime + oldAngRhs) * frictRhsMul;
        rhsOut.set(planeRhs.dot<3>(tan0), planeRhs.dot<3>(tan1), angRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        rhsOut.mul(si.m_frictionRhsFactor);
        ioRhs.setXYZ_W(planeRhs, angRhs);
    }

    template <int NUM_DYN>
    __forceinline void calcEffMass(const hkVector4f& jacA, const hkVector4f& invInertiaA,
        const hkVector4f& jacB, const hkVector4f& invInertiaB, const hkSimdFloat32& effMassFactor, hkSimdFloat32& jacEffm)
    {
        hkVector4f a; a.setMul(jacA, jacA); a.zeroComponent<3>();
        hkVector4f e; e.setMul(a, invInertiaA);
        if (NUM_DYN == 0)
        {
            hkVector4f b; b.setMul(jacB, jacB); b.zeroComponent<3>(); b.mul(invInertiaB);
            e.add(b);
        }
        jacEffm.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effMassFactor, e.horizontalAdd<3>());
    }

    template <int NUM_DYN>
    __forceinline void calcAngularJac(const hkRotationf& orientA, const hkVector4f& invInertiaA,
        const hkRotationf& orientB, const hkVector4f& invInertiaB,
        const hkVector4f& direction, const hkSimdFloat32& effMassFactor,
        hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
    {
        hkVector4f angA, angB;
        hkVector4f neg; neg.setNeg<4>(direction);
        angA._setRotatedInverseDir(orientA, direction);
        if (NUM_DYN == 0)
        {
            angB._setRotatedInverseDir(orientB, neg);
        }
        else
        {
            angB.setZero();
        }
        angA.store<4>(reinterpret_cast<hkReal*>(jacAngA));
        angB.store<4>(reinterpret_cast<hkReal*>(jacAngB));
        calcEffMass<NUM_DYN>(angA, invInertiaA, angB, invInertiaB, effMassFactor, jacEffm);
    }

    __forceinline void calcFrictCenter(const hknpManifold* manifold, hkVector4f& center)
    {
        center.setZero();
        const int numPoints = manifold->m_numPoints;
        for (int i = 0; i < numPoints; i++)
        {
            center.add(manifold->m_positions[i]);
        }
        hkSimdFloat32 n; n.setFromInt32(numPoints);
        hkSimdFloat32 invN; invN.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(n);
        center.mul(invN);
    }

    __forceinline const hkSimdFloat32 calcFrictContactRad(const hknpManifold* manifold, hkVector4fParameter center)
    {
        hkVector4f d; d.setSub(center, manifold->m_positions[0]);
        const hkSimdFloat32 r2 = d.lengthSquared<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();
        return r2.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    }

    template <int NUM_DYN>
    void buildJac3dFriction(const hknpSolverInfo& si, const hknpManifold* manifold,
        const hknpStreamContactSolverTypes::BuildConfig& bcfg,
        const hkVector4f& invInertiaA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
        const hkVector4f& invInertiaB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
        float sumImpulses, hkVector4f* integratedFrictionRhs, Jac3dFriction* jfOut)
    {
        hkVector4f frictApplyNormal; frictApplyNormal.m_quad = manifold->m_normal.m_quad;
        hkSimdFloat32 frictContactRadius;
        hkVector4f frictApplyPoint; calcFrictCenter(manifold, frictApplyPoint);
        frictContactRadius = calcFrictContactRad(manifold, frictApplyPoint);

        const float frictRhsMultiplier = bcfg.m_frictionRhsMultiplier.getReal();
        float friction; bcfg.m_friction.store(&friction);
        friction += bcfg.m_staticFrictionExtra.getReal() * frictRhsMultiplier;
        const float invNumSteps = si.m_invNumSteps;
        const float invNumMicroSteps = si.m_invNumMicroSteps;
        const float impulsePerStep = sumImpulses * invNumSteps * invNumMicroSteps;
        jfOut->m_iterativeFriction = friction;
        jfOut->m_maxImpulse = impulsePerStep * jfOut->m_iterativeFriction;
        frictContactRadius.store<1>(&jfOut->m_contactRadius);

        hkVector4f& tan0 = jfOut->m_jacDir0.m_linear0;
        hkVector4f& tan1 = jfOut->m_jacDir1.m_linear0;
        hkVector4UtilImpl<hkFloat32>::calculatePerpendicularNormalizedVectors<false>(frictApplyNormal, tan0, tan1);

        hkVector4f frictRhs;
        {
            hkSimdFloat32 frictRhsMul; frictRhsMul.setFromHalf(bcfg.m_frictionRhsMultiplier);
            calcFrictionRhs<NUM_DYN>(si, bcfg.m_comA, bcfg.m_orientA, prevLinVelA, prevAngVelA,
                bcfg.m_comB, bcfg.m_orientB, prevLinVelB, prevAngVelB,
                frictApplyPoint, frictApplyNormal, tan0, tan1, frictRhsMul, *integratedFrictionRhs, frictRhs);
        }

        const hkSimdFloat32& effMassFactor = si.m_damping;
        {
            hkSimdFloat32 minDist; minDist.load<1>(&manifold->m_minimumDistance);
            buildPairLinearJac_samePos<NUM_DYN, 1, hkp1Lin2AngJacobian>(bcfg.m_comA, bcfg.m_orientA, invInertiaA,
                bcfg.m_comB, bcfg.m_orientB, invInertiaB, frictApplyNormal, minDist, frictApplyPoint,
                tan0, tan1, effMassFactor, &jfOut->m_jacDir0, &jfOut->m_jacDir1);
        }
        jfOut->m_jacDir0.setRHS(el0(frictRhs));
        jfOut->m_jacDir1.setRHS(el1(frictRhs));

        {
            hkSimdFloat32 invA, invC, invD;
            calcEffMassBlock2D<NUM_DYN>(invInertiaA, jfOut->m_jacDir0, invInertiaB, jfOut->m_jacDir1, effMassFactor, invA, invC, invD);
            jfOut->m_jacDir0.setUserValue(invA);
            jfOut->m_jacDir1.setUserValue(invC);
            invD.store<1>(&jfOut->m_invJac01);
        }

        {
            hkSimdFloat32 invRadius; invRadius.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(frictContactRadius);
            const hkSimdFloat32 angFactor = invRadius * effMassFactor;
            hkSimdFloat32 jacEffm;
            calcAngularJac<NUM_DYN>(bcfg.m_orientA, invInertiaA, bcfg.m_orientB, invInertiaB, frictApplyNormal, angFactor,
                &jfOut->m_jacAng.m_angular[0], &jfOut->m_jacAng.m_angular[1], jacEffm);
            jfOut->m_jacAng.setEffMass(jacEffm);
            jfOut->m_jacAng.setAngularRhs(el2(frictRhs));
        }
    }

    // src: PC_PDB_2019 0x1416c4ef0
    template void buildJac3dFriction<0>(const hknpSolverInfo& si, const hknpManifold* manifold,
        const hknpStreamContactSolverTypes::BuildConfig& bcfg,
        const hkVector4f& invInertiaA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
        const hkVector4f& invInertiaB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
        float sumImpulses, hkVector4f* integratedFrictionRhs, Jac3dFriction* jfOut);
}
