#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// src: Havok 2014.1.0 SDK, hkVector4f.h (hkVector4f / hkSimdFloat32 forms below)
extern int32_t StreamContactSolver_sizeoOfJacFriction_frictionDataSize[]; // src: PC_PDB_2019 0x1416cac90
extern hkSimdFloat32 g_vectorfConstants_11_m128_f32_0; // src: PC_PDB_2019 0x1416cac90
extern hkSimdFloat32 g_vectorfConstants_18_m128_f32_0; // src: PC_PDB_2019 0x1416cac90
extern hkSimdFloat32 g_vectorfConstants_25_m128_f32_0; // src: PC_PDB_2019 0x1416cac90

// src: REASONED from the reader, solver velocity and Jacobian accesses at 0x1416cac90.
// The offsets describe the fields used by this specialization.
namespace hkBlockStreamBase
{
    struct Block;

    class Reader
    {
    public:
        const Block* m_currentBlock;              // 0x00
        const char* m_currentByteLocation;        // 0x08
        int m_numElementsToReadInOtherBlocks;     // 0x10
        int m_numElementsToReadInThisBlock;       // 0x14
        const void* advanceAndAccessNext(int size)
        {
            if (--m_numElementsToReadInThisBlock > 0)
            {
                m_currentByteLocation += size;
                return m_currentByteLocation;
            }
            return advanceToNewBlock();
        }
    protected:
        const void* advanceToNewBlock(); // src: PC_PDB_2019 0x14175e5b0
    };
}

template <typename T>
class hkBlockStream
{
public:
    class Reader : public hkBlockStreamBase::Reader
    {
    };
};

struct hknpSolverStep
{
    hkPadSpu<int> m_currentStep;                  // 0x00
    hkUint8 unknown008[8];                        // 0x08
    hkSimdFloat32 m_intregratePositionFactor;     // 0x10
    int m_flags;                                  // 0x20
    hkUint8 unknown024[12];                       // 0x24
    unsigned int isLastIteration() const
    {
        return m_flags & 2;
    }
};

class hknpSolverVelocity
{
public:
    float m_linearVelocity[3];                    // 0x00
    float m_angularVelocity[3];                   // 0x0c
    hkHalf m_invInertiaTensor[3];                 // 0x18
    hkHalf m_invMassIntertia;                     // 0x1e
    void getAngularVelocity(hkVector4f& out) const
    {
        out.load<4, HK_IO_BYTE_ALIGNED>(m_angularVelocity);
        out.setXYZ_0(out);
    }
    void getInvInertias(hkVector4f& out) const
    {
        hkHalf8Util::unpackSecond(*vector1(), out);
    }
    void setVelocity(const hkVector4f& linVel, const hkVector4f& angVel)
    {
        hkVector4f angPerm;
        angPerm.setPermutation<hkVectorPermutation::YZXX>(angVel);
        hkVector4f merged;
        merged.setXYZ_W(linVel, angPerm);
        *vector0() = merged;
        angPerm.store<2>(&m_angularVelocity[1]);
    }
    hkVector4f* vector0()
    {
        return reinterpret_cast<hkVector4f*>(m_linearVelocity);
    }
    const hkVector4f* vector0() const
    {
        return reinterpret_cast<const hkVector4f*>(m_linearVelocity);
    }
    hkVector4f* vector1()
    {
        return reinterpret_cast<hkVector4f*>(&m_angularVelocity[1]);
    }
    const hkVector4f* vector1() const
    {
        return reinterpret_cast<const hkVector4f*>(&m_angularVelocity[1]);
    }
};

class hknpCsUint8Reader : public hkBlockStream<unsigned char>::Reader
{
};

typedef hkUint32 hknpBodyId;

class hknpManifoldCollisionCache;
struct hknpStreamContactJacobian
{
    hkUint8 m_type;                               // 0x00
    hkUint8 m_flags;                              // 0x01
    hkUint8 m_numPoints;                          // 0x02
    hkUint8 m_frictionType;                       // 0x03
    hkUint8 m_modTypes;                           // 0x04
    hkUint8 m_manifoldType;                       // 0x05
    hkUint8 m_clipImpulseFraction;                // 0x06
    hkUint8 m_padding0;                           // 0x07
    hknpBodyId m_bodyA;                           // 0x08
    hknpBodyId m_bodyB;                           // 0x0c
    hkUint32 m_solverVelIdA;                      // 0x10
    hkUint32 m_solverVelIdB;                      // 0x14
    float m_clipMaxImpulse;                       // 0x18
    hkUint32 m_padding1;                          // 0x1c
    hkVector4f m_normal;                          // 0x20
    hkPackedUnitVector<3> m_contactPlaneNormal;   // 0x30
    hkUint16 m_padding2;                          // 0x36
    hknpManifoldCollisionCache* m_manifoldCache;                        // 0x38
};

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }

    inline const hkSimdFloat32 getEffMassSr() const
    {
        return m_angular[0].getW();
    }

    inline void setRHS(hkSimdFloat32Parameter rhs)
    {
        m_linear0.setW(rhs);
    }

    inline void setUserValue(hkSimdFloat32Parameter v)
    {
        m_angular[1].setW(v);
    }
};

class hkp2AngJacobian
{
public:
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }

    inline hkSimdFloat32 getUserValueSr() const { return m_angular[1].getW(); }
    inline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getW(); }

    inline void setAngularRhs(hkSimdFloat32Parameter rhs)
    {
        m_angular[1].setW(rhs);
    }
};

namespace StreamContactSolver
{
    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;        // 0x00
        hkSimdFloat32 maxImpulseToAppply;         // 0x10
        float sumUnclipped;                       // 0x20
        float sumClipped;                         // 0x24
        hkUint32 wasClipped;                      // 0x28
        bool hasModifier;                         // 0x2c
        bool enableSticky;                        // 0x2d
        hkUint8 unknown02e[2];                    // 0x2e
        void init(const hknpStreamContactJacobian& header)
        {
            enableSticky = ((header.m_flags >> 2) & 1) != 0;
        }
        void clipBelow(const hkSimdFloat32& impulse, hkSimdFloat32& correction) const
        {
            hkSimdFloat32 lower;
            lower.setZero();
            if (enableSticky)
            {
                lower = -impulse;
            }
            correction.setMax(lower, correction);
        }
    };

    struct SolveStateHdr
    {
        float m_frictionMultiplier;               // 0x00
        float m_normalImpulses[16];               // 0x04
    };

    struct Stats
    {
        hkUint8 unknown000[8];                    // 0x00
    };

    struct Jac3dFriction
    {
        hkp1Lin2AngJacobian m_jacDir0;              // 0x00
        hkp1Lin2AngJacobian m_jacDir1;              // 0x30
        hkp2AngJacobian m_jacAng;                   // 0x60
        hkReal m_invJac01;                          // 0x80
        hkReal m_maxImpulse;                        // 0x84
        hkReal m_contactRadius;                     // 0x88
        hkReal m_iterativeFriction;                 // 0x8c
    };

    struct PairVelocities
    {
        hkVector4f m_angularVelocityA;            // 0x00
        hkVector4f m_angularVelocityB;            // 0x10
        hkVector4f m_linearVelocityA;             // 0x20
        hkVector4f m_linearVelocityB;             // 0x30
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;                    // 0x40
        hkVector4f m_invMassB;                    // 0x50
        hknpSolverVelocity* m_velA;               // 0x60
        hknpSolverVelocity* m_velB;               // 0x68
        hkSimdFloat32 m_iterSumImpulses;          // 0x70
        hkSimdFloat32 m_iterSumImpulsesB;
        void read(hknpSolverVelocity* velA)
        {
            m_velA = velA;
            velA->getAngularVelocity(m_angularVelocityA);
            m_linearVelocityA = *reinterpret_cast<const hkVector4f*>(velA->m_linearVelocity);
            velA->getInvInertias(m_invMassA);
            m_iterSumImpulses.setZero();
        }
        void applyImpulse(const hkVector4f& linear, const hkVector4f& angular, hkSimdFloat32Parameter impulse)
        {
            hkVector4f mass; mass.setBroadcast<3>(m_invMassA);
            hkVector4f ang = angular; ang.mul(m_invMassA);
            hkVector4f lin; lin = mass; lin.mul(linear);
            lin.mul(impulse); m_linearVelocityA.add(lin);
            m_angularVelocityA.addMul(ang, impulse);
        }
        void applyAngularImpulse(const hkVector4f& axis, hkSimdFloat32Parameter impulse)
        {
            hkVector4f ang = m_invMassA; ang.mul(axis);
            m_angularVelocityA.addMul(ang, impulse);
        }
        void write()
        {
            m_velA->setVelocity(m_linearVelocityA, m_angularVelocityA);
        }
    };

    struct ConvergeState
    {
        hkSimdFloat32 m_maxImpulse;
        void reset()
        {
            m_maxImpulse.setZero();
        }
        void update(const hkSimdFloat32& dv)
        {
            m_maxImpulse.setMax(m_maxImpulse, dv);
        }
        bool operator>=(const hkSimdFloat32& value) const
        {
            return m_maxImpulse >= value;
        }
    };

    struct JacModHdr
    {
        hkUint8 unknown000[4];                    // 0x00
        hkUint8 unknown004;                       // 0x04
    };

    inline int sizeOfUpToFriction(const hknpStreamContactJacobian& header)
    {
        return (header.m_numPoints + 2) * 32;
    }

    inline const Jac3dFriction* frictionOf(const hknpStreamContactJacobian& header)
    {
        return reinterpret_cast<const Jac3dFriction*>(reinterpret_cast<const char*>(&header) + sizeOfUpToFriction(header));
    }

    inline const JacModHdr* getJacModHdr(const hknpStreamContactJacobian& header)
    {
        return reinterpret_cast<const JacModHdr*>(reinterpret_cast<const char*>(&header) + (sizeOfUpToFriction(header) + StreamContactSolver_sizeoOfJacFriction_frictionDataSize[header.m_frictionType]));
    }

    struct JacModInertiaFactor
    {
        hkHalf m_inertiaFactors[8];               // 0x00
    };

    inline const JacModInertiaFactor* getJacModInertiaFactor(const hknpStreamContactJacobian& header)
    {
        const JacModHdr* jmh = getJacModHdr(header);
        int offset = int(((hkUlong(jmh->unknown004) << 3) & 16)) + (jmh->unknown004 ? 16 : 0);
        return reinterpret_cast<const JacModInertiaFactor*>(reinterpret_cast<const char*>(jmh) + offset);
    }

    inline const hkVector4f* getJacModSurfaceVel(const hknpStreamContactJacobian& header)
    {
        const JacModHdr* jmh = getJacModHdr(header);
        return reinterpret_cast<const hkVector4f*>(reinterpret_cast<const char*>(jmh) + (jmh->unknown004 ? 16 : 0));
    }

    __forceinline unsigned sizeOfJacModData(hkUint8 flags)
    {
        return (((flags & 0x1c) ? 16 : 0) + ((hkUlong(flags) << 3) & 16)) + (16 + int(((hkUlong(flags) << 4) & 16)));
    }

    __forceinline int sizeOf(const hknpStreamContactJacobian& header)
    {
        const int frictionBytes = StreamContactSolver_sizeoOfJacFriction_frictionDataSize[header.m_frictionType];
        unsigned modifiers = 0; if (header.m_modTypes) modifiers = sizeOfJacModData(header.m_modTypes);
        return int(frictionBytes + sizeOfUpToFriction(header) + modifiers);
    }

    inline void modify(VelocityAccumulator& accum, const hknpStreamContactJacobian& header)
    {
        const JacModInertiaFactor* jmif = getJacModInertiaFactor(header);
        hkVector4f factors;
        factors.load<4>(jmif->m_inertiaFactors);
        accum.m_invMassA.mul(factors);
    }

    inline void applyNormalImpulse(VelocityAccumulator& accum, const hkp2AngJacobian& aj, const hkVector4f& normal, const hkSimdFloat32& impulseApplied)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulseApplied);
        hkVector4f linImp;
        linImp.setBroadcast<3>(impA);
        linImp.mul(normal);
        accum.m_linearVelocityA.add(linImp);
        hkVector4f angImp;
        angImp.setMul(impA, aj.m_angular[0]);
        accum.m_angularVelocityA.add(angImp);
    }


    inline hkSimdFloat32 calcNormalVelDiff(const VelocityAccumulator& accum, const hkp2AngJacobian& aj, const hkVector4f& normal)
    {
        hkVector4f a; a.setMul(accum.m_angularVelocityA, aj.m_angular[0]);
        hkVector4f c; c.setMul(normal, accum.m_linearVelocityA);
        a.add(c);
        hkSimdFloat32 dv; dv.setSub(aj.getUserValueSr(), a.horizontalAdd<3>());
        return dv;
    }

    __forceinline void solveNormal(VelocityAccumulator& accum, const hkp2AngJacobian& aj, const hkVector4f& normal, int pi, SolveStateHdr* state, ImpulseClipper& clipper, ConvergeState* converge)
    {
        hkSimdFloat32 dv = calcNormalVelDiff(accum, aj, normal);
        float& stateImpulse = state->m_normalImpulses[pi]; hkSimdFloat32 impulse; impulse.load<1>(&stateImpulse);
        if (converge != 0)
        {
            converge->update(dv);
        }
        hkSimdFloat32 checkdv;
        checkdv.setMax(impulse, dv);
        if (!checkdv.isLessEqualZero())
        {
            hkSimdFloat32 impulseApplied = aj.getEffMassSr(); impulseApplied.mul(dv);
            clipper.clipBelow(impulse, impulseApplied);
            impulse.add(impulseApplied);
            impulse.store<1>(&state->m_normalImpulses[pi]);
            applyNormalImpulse(accum, aj, normal, impulseApplied);
            accum.m_iterSumImpulses.add(impulseApplied);
        }
    }

    // Q14: Pass the current angular Jacobian directly to the shared point update.
    // The convergence pass also tracks the maximum normal velocity difference.
    __forceinline void solveNormals(VelocityAccumulator& accum, const hknpStreamContactJacobian* header, SolveStateHdr* state, ImpulseClipper& clipper, ConvergeState* converge)
    {
        const hkp2AngJacobian* point = reinterpret_cast<const hkp2AngJacobian*>(header + 1);
        for (int pi = 0; pi < header->m_numPoints; ++pi, ++point)
        {
            solveNormal(accum, *point, header->m_normal, pi, state, clipper, converge);
        }
    }

    inline const hkSimdFloat32 projectedVelocity(const hkp1Lin2AngJacobian& jac, const hkVector4f& linVel, const hkVector4f& angVel)
    {
        hkVector4f angular; angular.setMul(angVel, jac.m_angular[0]);
        angular.addMul(linVel, jac.m_linear0);
        return angular.horizontalAdd<3>();
    }

    struct FrictionImpulse
    {
        hkSimdFloat32 angularImp, tangent1, tangent0;
    };

    __forceinline bool computeFriction(FrictionImpulse& result, SolveStateHdr* state, const Jac3dFriction* friction, VelocityAccumulator& accum, const hknpStreamContactJacobian* header, const hknpSolverStep& step)
    {
        hkSimdFloat32 iterFrict;
        if (header->m_frictionType == 4)
        {
            iterFrict.load<1>(&friction->m_iterativeFriction);
            iterFrict.mul(accum.m_iterSumImpulses);
        }
        else
        {
            iterFrict.load<1>(&friction->m_maxImpulse);
        }
        hkSimdFloat32 dv0;
        hkSimdFloat32 dv1;
        hkSimdFloat32 dv2;
        if (header->m_modTypes & 2)
        {
            const hkVector4f surfaceVel = *getJacModSurfaceVel(*header);
            const hkSimdFloat32 factor = step.m_intregratePositionFactor;
            dv0.setMul(surfaceVel.getComponent<0>(), factor);
            dv0.add(friction->m_jacDir0.m_linear0.getW());
            dv0.sub(projectedVelocity(friction->m_jacDir0, accum.m_linearVelocityA, accum.m_angularVelocityA));
            dv1.setMul(surfaceVel.getComponent<1>(), factor);
            dv1.add(friction->m_jacDir1.m_linear0.getW());
            dv1.sub(projectedVelocity(friction->m_jacDir1, accum.m_linearVelocityA, accum.m_angularVelocityA));
            dv2.setMul(surfaceVel.getComponent<2>(), factor);
            dv2.add(friction->m_jacAng.m_angular[1].getW());
            hkVector4f proj2;
            proj2 = accum.m_angularVelocityA;
            proj2.mul(friction->m_jacAng.m_angular[0]);
            dv2.sub(proj2.horizontalAdd<3>());
        }
        else
        {
            dv0 = friction->m_jacDir0.m_linear0.getW();
            dv0.sub(projectedVelocity(friction->m_jacDir0, accum.m_linearVelocityA, accum.m_angularVelocityA));
            dv1 = friction->m_jacDir1.m_linear0.getW();
            dv1.sub(projectedVelocity(friction->m_jacDir1, accum.m_linearVelocityA, accum.m_angularVelocityA));
            dv2 = friction->m_jacAng.m_angular[1].getW();
            hkVector4f proj2;
            proj2 = accum.m_angularVelocityA;
            proj2.mul(friction->m_jacAng.m_angular[0]);
            dv2.sub(proj2.horizontalAdd<3>());
        }
        hkSimdFloat32 invJac01;
        invJac01.load<1>(&friction->m_invJac01);
        result.angularImp.setMul(friction->m_jacAng.m_angular[0].getW(), dv2);
        result.tangent0.setMul(friction->m_jacDir0.m_angular[1].getW(), dv0);
        result.tangent0.addMul(invJac01, dv1);
        result.tangent1.setMul(friction->m_jacDir1.m_angular[1].getW(), dv1);
        result.tangent1.addMul(invJac01, dv0);
        hkSimdFloat32 maxSquared;
        maxSquared.setMul(iterFrict, iterFrict);
        hkSimdFloat32 linearSq; linearSq.setMul(result.tangent0, result.tangent0); linearSq.addMul(result.tangent1, result.tangent1);
        hkSimdFloat32 impSquared = linearSq; impSquared.addMul(result.angularImp, result.angularImp);
        if (impSquared.isGreater(maxSquared))
        {
            // At +0x42f the zero limit skips both tangential impulses and the angular impulse.
            if (maxSquared.isEqualZero())
            {
                state->m_frictionMultiplier = 0.0f;
                return false;
            }
            else
            {
                hkSimdFloat32 contactRadius;
                hkSimdFloat32 ones = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
                hkSimdFloat32 dva;
                contactRadius.load<1>(&friction->m_contactRadius);
                hkSimdFloat32 linFrictionMultiplier;
                dva.setMul(contactRadius, dv2);
                hkSimdFloat32 sumSqrLinFrictionImpulses;
                sumSqrLinFrictionImpulses.setMul(dv0, dv0);
                sumSqrLinFrictionImpulses.addMul(dv1, dv1);
                sumSqrLinFrictionImpulses.mul(g_vectorfConstants_18_m128_f32_0);
                hkSimdFloat32 relLinFrictionImportance;
                const hkSimdFloat32 angularSq = dva * dva;
                relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(sumSqrLinFrictionImpulses, angularSq);
                const hkSimdFloat32 invLinear = linearSq.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
                linFrictionMultiplier.setMin(relLinFrictionImportance, ones);
                linFrictionMultiplier.setMax(linFrictionMultiplier, g_vectorfConstants_25_m128_f32_0);
                hkSimdFloat32 angFrictionMultiplier;
                angFrictionMultiplier.setSub(ones, linFrictionMultiplier);
                angFrictionMultiplier.setMax(angFrictionMultiplier, g_vectorfConstants_25_m128_f32_0);
                linFrictionMultiplier.mul(iterFrict);
                angFrictionMultiplier.mul(iterFrict);
                linFrictionMultiplier.mul(invLinear);
                hkSimdFloat32 absAngularImp;
                absAngularImp.setAbs(result.angularImp);
                hkSimdFloat32 relAngFrictionImportance;
                relAngFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(angFrictionMultiplier, absAngularImp);
                hkSimdFloat32 minMultiplier;
                minMultiplier.setMin(ones, linFrictionMultiplier);
                hkSimdFloat32 maxMultiplier;
                maxMultiplier.setMin(ones, relAngFrictionImportance);
                result.tangent0.mul(minMultiplier);
                result.tangent1.mul(minMultiplier);
                result.angularImp.mul(maxMultiplier);
                if (!step.isLastIteration()) return true;
                hkSimdFloat32 multiplier;
                multiplier.setMin(minMultiplier, maxMultiplier);
                hkSimdFloat32 upper;
                upper.setMax(minMultiplier, maxMultiplier);
                multiplier.mul(g_vectorfConstants_11_m128_f32_0);
                multiplier.setMin(multiplier, upper);
                multiplier.store<1>(&state->m_frictionMultiplier);
            }
        }
        else
        {
            state->m_frictionMultiplier = 1.0f;
        }
        return true;
    }

    // Q14: Keep the impulse parameters by reference while applying the three friction terms.
    __forceinline void solve3dFriction(const hknpSolverStep& step, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, const Jac3dFriction* friction, SolveStateHdr* state)
    {
        FrictionImpulse result;
        if (!computeFriction(result, state, friction, accum, header, step)) return;
        accum.applyImpulse(friction->m_jacDir0.m_linear0, friction->m_jacDir0.m_angular[0], result.tangent0);
        accum.applyImpulse(friction->m_jacDir1.m_linear0, friction->m_jacDir1.m_angular[0], result.tangent1);
        hkSimdFloat32 contactRadius;
        contactRadius.load<1>(&friction->m_contactRadius);
        const hkSimdFloat32 angularImpulse = result.angularImp * contactRadius;
        accum.applyAngularImpulse(friction->m_jacAng.m_angular[0], angularImpulse);
    }

    // src: PC_PDB_2019 0x1416cac90
    template <bool A, bool B, int C, bool D, int E>
    void solveContact(const hknpSolverStep& step, hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, hknpSolverVelocity** const sv, ImpulseClipper& clipper, SolveStateHdr* state, Stats& stats);

    template <>
    void solveContact<1, 1, 0, 1, 0>(const hknpSolverStep& step, hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, hknpSolverVelocity** const sv, ImpulseClipper& clipper, SolveStateHdr* state, Stats& stats)
    {
        clipper.init(*header);
        VelocityAccumulator accum;
        accum.read(sv[header->m_flags & 1] + header->m_solverVelIdA);
        if (header->m_modTypes & 1)
        {
            modify(accum, *header);
        }
        solveNormals(accum, header, state, clipper, 0);
        if (header->m_frictionType)
        {
            const Jac3dFriction* friction = frictionOf(*header);
            solve3dFriction(step, header, accum, friction, state);
        }
        if (header->m_flags & 2)
        {
            ConvergeState converge; converge.reset();
            int z = 0;
            do
            {
                solveNormals(accum, header, state, clipper, &converge);
                ++z;
            } while (z < 16 && converge.m_maxImpulse >= hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        }
        accum.write();
        reader.advanceAndAccessNext(sizeOf(*header));
    }
}
