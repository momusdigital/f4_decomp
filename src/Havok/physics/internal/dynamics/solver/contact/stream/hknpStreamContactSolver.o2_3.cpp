// Functions of Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

// @f4 0x1416d06e0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:905
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok 2014.1 contact solver types, as far as this function needs them.
// src: PC_PDB_2019 (type names, member names and template parameters), reasoned layouts (offsets from the game's code)

struct hknpBodyIdBaseDiscriminant;
class hknpCsUint8Reader;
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
            // Q14: the zero is set in each branch; one setZero before the if makes the zero that a caller's loop hoists
            // take xmm7 instead of the game's xmm5 (solvePairNormals); the bytes of the other instances do not change
            hkSimdFloat32 minImpulse;
            if (enableSticky)
            {
                minImpulse.setZero();
                minImpulse.sub(prevImpulse);
            }
            else
            {
                minImpulse.setZero();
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
        hkVector4f impB;
        if (!SINGLE_BODY)
        {
            impB.setMul(accum.m_invMassB, impulse);
        }
        accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
        if (!SINGLE_BODY)
        {
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
        }
        accum.m_angVelA.addMul(impA, angJacA);
        if (!SINGLE_BODY)
        {
            accum.m_angVelB.addMul(angJacB, impB);
        }
        accum.m_iterSumImpulses.add(impulse);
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

    // The coupling of the pair's two points through body A's inverse mass and inertia (w = 1 adds the linear part).
    // Q14: written as one specialization per body count; the one-body instances need the bare return, and a shared body
    // with a test of BODY_A_ONLY changes the registers of the standalone instances
    template <int BODY_A_ONLY>
    inline hkSimdFloat32 calcPairDependency(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum);

    template <>
    inline hkSimdFloat32 calcPairDependency<1>(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum)
    {
        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], aj1->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        return dependency.dot<4>(accum.m_invMassA);
    }

    template <>
    inline hkSimdFloat32 calcPairDependency<0>(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum)
    {
        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], aj1->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        // Q14: as the game computes it for two bodies: the W lane is set again and the same body-A product is dotted
        // with body A's inverse mass twice (no body-B angular or inverse-mass read appears in the code)
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        return dependency.dot<4>(accum.m_invMassA) + dependency.dot<4>(accum.m_invMassA);
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormal(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv0 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv0);
        }
        hkSimdFloat32 dv1 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0 + 1, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv1);
        }

        hkSimdFloat32 impulse0 = aj0->getEffMass() * dv0;
        clipAndStoreImpulse<CLIP_ABOVE>(clipper, impulse0, state->normalImpulse(pi));
        applyImpulseBroadscast<BODY_A_ONLY>(impulse0, header->m_normal, aj0->m_angular[0], aj0->m_angular[1], accum);

        dv1.subMul(calcPairDependency<BODY_A_ONLY>(aj0, aj0 + 1, accum), impulse0);

        hkSimdFloat32 impulse1;
        impulse1.load<1>(state->normalImpulse(pi + 1));
        hkSimdFloat32 checkdv1;
        checkdv1.setMax(impulse1, dv1);
        if (!checkdv1.isLessEqualZero())
        {
            hkSimdFloat32 imp = (aj0 + 1)->getEffMass() * dv1;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, imp, state->normalImpulse(pi + 1));
            applyImpulseBroadscast<BODY_A_ONLY>(imp, header->m_normal, (aj0 + 1)->m_angular[0], (aj0 + 1)->m_angular[1], accum);
        }
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        const JacAngular* aj0 = reinterpret_cast<const JacAngular*>(header + 1);
        for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
        {
            solvePairNormal<BODY_A_ONLY, NORMAL_MODE, CLIP_ABOVE, UPDATE_CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
        }
    }

    // src: PC_PDB_2019 0x1416d06e0
    template void solvePairNormals<0, 1, 1, 1>(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
