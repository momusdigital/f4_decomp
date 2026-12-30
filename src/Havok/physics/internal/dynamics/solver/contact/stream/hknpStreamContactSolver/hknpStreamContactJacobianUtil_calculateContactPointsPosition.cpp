#include "f4_common.h"
#define hkPackedUnitVector_m_offset hkPackedUnitVector_m_offset_2
#include "hknpSolverInfo.h"

struct hknpManifoldCollisionCache;
struct hknpSolverIdDiscriminant;

// src: PC_PDB_2019 0x1416b3160
struct hknpBodyId
{
    hkUint32 m_value;
};

// src: PC_PDB_2019 0x1416b3160
struct hknpMotionPropertiesId
{
    hkUint16 m_value;
};

// src: PC_PDB_2019 0x1416b3160
typedef hkHandle<hkUint32, 0x7fffffff, hknpSolverIdDiscriminant> hknpSolverId;

// src: PC_PDB_2019 0x1416b3160
struct hknpStreamContactJacobian
{
    hkUint8 m_type;
    hkUint8 m_flags;
    hkUint8 m_numPoints;
    hkUint8 m_frictionType;
    hkUint8 m_modTypes;
    hkUint8 m_manifoldType;
    hkUint8 m_clipImpulseFraction;
    hkUint8 m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkUint32 m_solverVelIdA;
    hkUint32 m_solverVelIdB;
    hkReal m_clipMaxImpulse;
    hkUint32 m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    hkUint16 m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;

    const hkVector4f* getJacAng(int point) const
    {
        // The angular Jacobians for both bodies follow the header in point order.
        const hkVector4f* jacobian = reinterpret_cast<const hkVector4f*>(this + 1);
        return jacobian + 2 * point;
    }
};

// src: PC_PDB_2019 0x1416b3160
class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hknpSolverId m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    hkUint8 m_cellIndex;
    hkUint8 m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;

    bool isStatic() const
    {
        return m_solverId.valueUnchecked() == 0;
    }
};

// src: PC_PDB_2019 0x1416b3160
struct hkcdManifold4
{
    int m_numPoints;
    hkReal m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    hkReal m_distances[4];
    hkVector4f m_positions[4];
};

// src: PC_PDB_2019 0x1416b3160
struct hknpStreamContactJacobianUtil
{
    static void calculateContactPointsPosition(const hknpSolverInfo& si,
        const hknpStreamContactJacobian* jh, const hknpMotion& motionA,
        const hknpMotion& motionB, hkcdManifold4* __restrict manifoldOut);
};

// src: PC_PDB_2019 0x1416b3160
void hknpStreamContactJacobianUtil::calculateContactPointsPosition(const hknpSolverInfo& si,
    const hknpStreamContactJacobian* jh, const hknpMotion& motionA,
    const hknpMotion& motionB, hkcdManifold4* __restrict manifoldOut)
{
    const hknpMotion* motions[] = { &motionA, &motionB };
    const int refMotion = motionB.isStatic() ? 0 : 1;
    const hkSimdFloat32& f = refMotion == 0 ?
        hkSimdFloat32::getConstant<HK_QUADREAL_1>() : -hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    const hknpMotion& motion = *motions[refMotion];
    const hkVector4f& com = motion.m_centerOfMassAndMassFactor;
    hkVector4f planeNormal;
    jh->m_contactPlaneNormal.unpackAligned16(&planeNormal);
    if (planeNormal.allExactlyEqualZero<3>())
        planeNormal = jh->m_normal;

    const hkSimdFloat32 rhsFactorInv = -(hkSimdFloat32::fromFloat(si.m_dampDivTau) * si.m_subStepDeltaTime);
    // Q14: Keep the minimum-distance initialization before the output setup.
    hkSimdFloat32 minDist = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    const int numPoints = hkMath::min2(jh->m_numPoints, hkUint8(4));
    manifoldOut->m_normal = jh->m_normal;
    manifoldOut->m_numPoints = numPoints;
    const hkVector4f& normal = jh->m_normal;
    hkVector4f pos0;
    pos0.setZero();

    for (int i = 0; i < numPoints; ++i)
    {
        const hkVector4f* pointJacobians = jh->getJacAng(i);
        // Q14: Compute the body offset separately from the point stride.
        const hkLong referenceOffset = static_cast<hkLong>(refMotion) * sizeof(hkVector4f);
        const hkVector4f* jacAng = hkAddByteOffsetConst(pointJacobians, referenceOffset);
        hkVector4f angJacWs;
        angJacWs._setRotatedDir(motion.m_orientation, *jacAng);

        hkVector4f arm;
        arm.setCross(normal, angJacWs);
        arm.mul(f);

        hkVector4f pos;
        if (i == 0)
        {
            pos.setAddMul(arm, normal, jh->m_normal.getComponent<3>());
            pos0 = pos;
        }
        else
        {
            hkVector4f segment;
            segment.setSub(pos0, arm);
            hkSimdFloat32 normalDotProduct = normal.dot<3>(planeNormal);
            if (normalDotProduct.approxEqual(hkSimdFloat32::getConstant<HK_QUADREAL_0>(),
                hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
            {
                normalDotProduct.setFromFloat(1.0f);
            }

            pos.setAddMul(arm, normal, segment.dot<3>(planeNormal) / normalDotProduct);
        }

        manifoldOut->m_positions[i].setAdd(pos, com);
        const hkSimdFloat32 dist = rhsFactorInv * pointJacobians[1].getComponent<3>();
        minDist.setMin(minDist, dist);
        dist.store<1>(&manifoldOut->m_distances[i]);
    }

    manifoldOut->m_minimumDistance = minDist.getReal();
}
