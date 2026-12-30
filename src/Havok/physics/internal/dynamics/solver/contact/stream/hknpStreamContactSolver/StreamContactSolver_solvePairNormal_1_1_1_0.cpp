#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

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
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    hkVector4f m_normal;
};

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];
    };

    struct PairVelocities
    {
        hkVector4f angularA;  // src: reasoned, from the velocity update
        hkVector4f angularB;  // src: reasoned
        hkVector4f linearA;  // src: reasoned
        hkVector4f linearB;  // src: reasoned
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;
    };

    struct ConvergeState;
    struct Stats;

    // src: PC_PDB_2019 0x1416ced60
    template <int SINGLE_BODY, int, int, int>
    void solvePairNormal(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi,
                         VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state,
                         ConvergeState&, Stats&)
    {
        hkSimdFloat32 dv0;
        {
            hkVector4f projectedVelocity;
            projectedVelocity.setMul(accum.angularA, aj0[0].m_angular[0]);
            projectedVelocity.addMul(accum.linearA, header->m_normal);
            dv0 = aj0[0].m_angular[1].getW() - projectedVelocity.horizontalAdd<3>();
        }
        hkSimdFloat32 dv1;
        {
            hkVector4f projectedVelocity;
            projectedVelocity.setMul(accum.angularA, aj0[1].m_angular[0]);
            projectedVelocity.addMul(accum.linearA, header->m_normal);
            dv1 = aj0[1].m_angular[1].getW() - projectedVelocity.horizontalAdd<3>();
        }

        hkSimdFloat32 impulse0 = aj0[0].m_angular[0].getW() * dv0;
        {
            hkSimdFloat32 prevImpulse;
            prevImpulse.load<1>(&state->firstNormalImpulse + pi);
            hkSimdFloat32 minImpulse;
            minImpulse.setZero();
            if (clipper.enableSticky)
                minImpulse.sub(prevImpulse);
            impulse0.setMax(minImpulse, impulse0);
            clipper.wasClipped |= impulse0.isGreater(clipper.maxImpulseThreshold);
            hkSimdFloat32 sumClipped;
            sumClipped.load<1>(&clipper.sumClipped);
            hkSimdFloat32 sumUnclipped;
            sumUnclipped.load<1>(&clipper.sumUnclipped);
            sumUnclipped.add(impulse0);
            const hkVector4fComparison over = clipper.maxImpulseThreshold.less(impulse0);
            impulse0.setSelect(over, clipper.maxImpulseToAppply, impulse0);
            sumClipped.add(impulse0);
            sumUnclipped.store<1>(&clipper.sumUnclipped);
            sumClipped.store<1>(&clipper.sumClipped);
            const hkSimdFloat32 impulseApplied = prevImpulse + impulse0;
            impulseApplied.store<1>(&state->firstNormalImpulse + pi);
        }
        {
            hkVector4f velocityImpulse;
            velocityImpulse.setMul(accum.m_invMassA, impulse0);
            accum.linearA.addMul(velocityImpulse.getComponent<3>(), header->m_normal);
            accum.angularA.addMul(velocityImpulse, aj0[0].m_angular[0]);
            if (!SINGLE_BODY)
            {
                hkVector4f velocityImpulseB;
                velocityImpulseB.setMul(accum.m_invMassB, impulse0);
                accum.linearB.subMul(velocityImpulseB.getComponent<3>(), header->m_normal);
                accum.angularB.addMul(aj0[0].m_angular[1], velocityImpulseB);
            }
            accum.m_iterSumImpulses.add(impulse0);
        }

        // The second point sees the velocity change from the first impulse.
        hkVector4f dependency;
        dependency.setMul(aj0[0].m_angular[0], aj0[1].m_angular[0]);
        dependency.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        const hkSimdFloat32 pairDependency = dependency.dot<4>(accum.m_invMassA);
        dv1.subMul(pairDependency, impulse0);

        const int nextPoint = pi + 1;
        hkSimdFloat32 previousImpulse1;
        previousImpulse1.load<1>(&state->firstNormalImpulse + nextPoint);
        hkSimdFloat32 checkdv1;
        checkdv1.setMax(previousImpulse1, dv1);
        if (checkdv1.isLessEqualZero())
            return;

        hkSimdFloat32 impulse1 = aj0[1].m_angular[0].getW() * dv1;
        {
            hkSimdFloat32 minImpulse;
            minImpulse.setZero();
            if (clipper.enableSticky)
                minImpulse.sub(previousImpulse1);
            impulse1.setMax(minImpulse, impulse1);
            clipper.wasClipped |= impulse1.isGreater(clipper.maxImpulseThreshold);
            hkSimdFloat32 sumClipped;
            sumClipped.load<1>(&clipper.sumClipped);
            hkSimdFloat32 sumUnclipped;
            sumUnclipped.load<1>(&clipper.sumUnclipped);
            sumUnclipped.add(impulse1);
            const hkVector4fComparison over = clipper.maxImpulseThreshold.less(impulse1);
            impulse1.setSelect(over, clipper.maxImpulseToAppply, impulse1);
            sumClipped.add(impulse1);
            sumUnclipped.store<1>(&clipper.sumUnclipped);
            sumClipped.store<1>(&clipper.sumClipped);
            const hkSimdFloat32 impulseApplied = previousImpulse1 + impulse1;
            impulseApplied.store<1>(&state->firstNormalImpulse + nextPoint);
        }
        {
            hkVector4f velocityImpulse;
            velocityImpulse.setMul(accum.m_invMassA, impulse1);
            accum.linearA.addMul(velocityImpulse.getComponent<3>(), header->m_normal);
            accum.angularA.addMul(velocityImpulse, aj0[1].m_angular[0]);
            if (!SINGLE_BODY)
            {
                hkVector4f velocityImpulseB;
                velocityImpulseB.setMul(accum.m_invMassB, impulse1);
                accum.linearB.subMul(velocityImpulseB.getComponent<3>(), header->m_normal);
                accum.angularB.addMul(aj0[1].m_angular[1], velocityImpulseB);
            }
            accum.m_iterSumImpulses.add(impulse1);
        }
    }

    template void solvePairNormal<1, 1, 1, 0>(const hknpStreamContactJacobian*, const JacAngular*, int,
                                             VelocityAccumulator&, ImpulseClipper&, SolveStateHdr*, ConvergeState&, Stats&);
}
