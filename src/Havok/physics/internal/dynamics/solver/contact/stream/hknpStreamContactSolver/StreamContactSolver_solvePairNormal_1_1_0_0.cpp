#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

// src: PDB 1.10.155 (class and members)
struct hknpBodyIdBaseDiscriminant;
struct hknpSolverVelocity;


// src: PDB 1.10.155 (class and members)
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

namespace StreamContactSolver
{
    // src: PDB 1.10.155 (class and members)
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    // src: PDB 1.10.155 (class and members)
    struct PairVelocities
    {
        hkVector4f m_angVelA;
        hkVector4f m_angVelB;
        hkVector4f m_linVelA;
        hkVector4f m_linVelB;
    };

    // src: PDB 1.10.155 (class, base and members)
    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    // src: PDB 1.10.155 (class and members)
    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            hkSimdFloat32 minImpulse;
            minImpulse.setZero();
            if (enableSticky)
            {
                minImpulse.sub(prevImpulse);
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    // src: PDB 1.10.155 (class and members)
    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    // src: PDB 1.10.155 (class and members)
    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    // src: PDB 1.10.155 (class and members)
    struct Stats
    {
        int iter;
        unsigned int id;
        unsigned int solveJacCallCount;
        unsigned int manifoldCount;
        unsigned int contactPointCount;
        unsigned int contactPairPointCount;
        unsigned int solveSingleNoEarlyOutCount;
        unsigned int contiguousManifoldCount;
        unsigned int staticManifoldCount;
        unsigned int staticContactPointCount;
    };

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        a.setMul(angVelA, aj->m_angular[0]);
        hkVector4f c;
        if (SINGLE_BODY)
        {
            c.setMul(linVelA, normal);
        }
        else
        {
            hkVector4f b;
            b.setMul(angVelB, aj->m_angular[1]);
            c.setSub(linVelA, linVelB);
            c.mul(normal);
            a.add(b);
        }
        a.add(c);
        return a.horizontalAdd<3>();
    }

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        return aj->getRhs() - calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
    }

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulse);
        if (SINGLE_BODY)
        {
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
        }
        else
        {
            hkVector4f impB;
            impB.setMul(accum.m_invMassB, impulse);
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
            accum.m_angVelB.addMul(angJacB, impB);
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    // src: PDB 1.10.155
    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcPairDependency(const hkVector4f& angJac0A, const hkVector4f& angJac0B, const hkVector4f& angJac1A, const hkVector4f& angJac1B, const hkVector4f& invMassA, const hkVector4f& invMassB)
    {
        hkVector4f va;
        va.setMul(angJac0A, angJac1A);
        va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        hkSimdFloat32 result = va.dot<4>(invMassA);
        if (!SINGLE_BODY)
        {
            hkVector4f vb;
            vb.setMul(angJac0B, angJac1B);
            vb.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            result.add(vb.dot<4>(invMassB));
        }
        return result;
    }

    template <int BODY_A_ONLY, int APPLY_A_ONLY, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormal(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);

    // src: PC_PDB_2019 0x1416cf170
    template <>
    void solvePairNormal<1, 1, 0, 0>(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv0 = calcNormalVelDiff<1>(header, aj0, accum);
        hkSimdFloat32 dv1 = calcNormalVelDiff<1>(header, aj0 + 1, accum);

        hkSimdFloat32 impulse0 = aj0[0].getEffMass() * dv0;
        clipAndStoreImpulse<0>(clipper, impulse0, state->normalImpulse(pi));
        applyImpulseBroadscast<1>(impulse0, header->m_normal, aj0[0].m_angular[0], aj0[0].m_angular[1], accum);

        hkSimdFloat32 dep = calcPairDependency<1>(aj0[0].m_angular[0], aj0[0].m_angular[1], aj0[1].m_angular[0], aj0[1].m_angular[1], accum.m_invMassA, accum.m_invMassB);
        dv1.subMul(dep, impulse0);

        hkSimdFloat32 impulse1;
        impulse1.load<1>(state->normalImpulse(pi + 1));
        hkSimdFloat32 checkdv1;
        checkdv1.setMax(impulse1, dv1);
        if (!checkdv1.isLessEqualZero())
        {
            hkSimdFloat32 impulse = aj0[1].getEffMass() * dv1;
            clipAndStoreImpulse<0>(clipper, impulse, state->normalImpulse(pi + 1));
            applyImpulseBroadscast<1>(impulse, header->m_normal, aj0[1].m_angular[0], aj0[1].m_angular[1], accum);
        }
    }
}
