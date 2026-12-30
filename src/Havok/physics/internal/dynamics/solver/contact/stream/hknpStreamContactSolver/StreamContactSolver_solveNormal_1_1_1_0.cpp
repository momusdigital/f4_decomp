#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

// Havok 2014.1 contact solver types, as far as this function needs them.
// src: PC_PDB_2019 (type names, member names and template parameters), reasoned layouts (offsets from the game's code)

struct hknpBodyIdBaseDiscriminant;
struct hknpSolverVelocity;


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
    hkVector4f m_normal;                          // 20
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    // the angular Jacobians of one contact point; w of the first holds the effective mass, w of the second the rhs
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    struct PairVelocities
    {
        hkVector4f m_angVelA;   // 00
        hkVector4f m_angVelB;   // 10
        hkVector4f m_linVelA;   // 20
        hkVector4f m_linVelB;   // 30
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;                 // 40
        hkVector4f m_invMassB;                 // 50
        hknpSolverVelocity* m_velA;            // 60
        hknpSolverVelocity* m_velB;            // 68
        hkSimdFloat32 m_iterSumImpulses;       // 70
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;     // 00
        hkSimdFloat32 maxImpulseToAppply;      // 10
        float sumUnclipped;                    // 20
        float sumClipped;                      // 24
        unsigned int wasClipped;               // 28
        bool hasModifier;                      // 2c
        bool enableSticky;                     // 2d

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

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    struct Stats
    {
        int iter;
        unsigned int id;
    };

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        hkVector4f c;
        if (SINGLE_BODY)
        {
            a.setMul(angVelA, aj->m_angular[0]);
            c.setMul(linVelA, normal);
            a.add(c);
            return a.horizontalAdd<3>();
        }
        c = aj->m_angular[1];
        c.mul(angVelB);
        c.addMul(angVelA, aj->m_angular[0]);
        hkVector4f d;
        d.setSub(linVelA, linVelB);
        d.mul(normal);
        c.add(d);
        return c.horizontalAdd<3>();
    }

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        // Q14: the velocity difference is taken into a local before the rhs is read (read inside the expression, the rhs
        // load moves after the dot product and the impulse takes another register)
        const hkSimdFloat32 velDiff = calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
        return aj->getRhs() - velDiff;
    }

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
        hkSimdFloat32 result;
        result.setAdd(impulse, accum.m_iterSumImpulses);
        accum.m_iterSumImpulses = result;
    }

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

    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solveNormal(const hknpStreamContactJacobian* header, const JacAngular* aj, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv = calcNormalVelDiff<BODY_A_ONLY>(header, aj, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv);
        }
        hkSimdFloat32 impulse;
        impulse.load<1>(state->normalImpulse(pi));
        hkSimdFloat32 checkdv;
        checkdv.setMax(impulse, dv);
        if (!checkdv.isLessEqualZero())
        {
            hkSimdFloat32 imp = aj->getEffMass() * dv;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, imp, state->normalImpulse(pi));
            applyImpulseBroadscast<BODY_A_ONLY>(imp, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
        }
    }

    // src: PC_PDB_2019 0x1416cd8f0
    template void solveNormal<1, 1, 1, 0>(const hknpStreamContactJacobian* header, const JacAngular* aj, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);
}
