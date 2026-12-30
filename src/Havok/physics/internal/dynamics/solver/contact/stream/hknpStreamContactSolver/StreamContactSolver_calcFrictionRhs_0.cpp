#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hkPlanarPrelude.h"

namespace StreamContactSolver
{
    template <int N>
    void calcFrictionRhs(const hknpSolverInfo& solverInfo,
        const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
        const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
        const hkVector4f& frictPoint, const hkVector4f& frictNormal, const hkVector4f& frictTan1, const hkVector4f& frictTan2,
        const hkSimdFloat32& frictRhsMultiplier, hkVector4f& ioRhsVec, hkVector4f& rhs)
    {
        hkVector4f armA; armA.setSub(frictPoint, comA);
        hkVector4f armB; armB.setSub(frictPoint, comB);
        hkVector4f angVelA; angVelA._setRotatedDir(orientA, prevAngVelA);
        hkVector4f angVelB; angVelB._setRotatedDir(orientB, prevAngVelB);
        hkVector4f diffAngVel; diffAngVel.setSub(angVelA, angVelB);
        hkVector4f va; va.setCross(angVelA, armA);
        hkVector4f vb; vb.setCross(angVelB, armB);
        hkVector4f diffVel; diffVel.setSub(prevLinVelA, prevLinVelB);
        diffVel.add(va);
        diffVel.sub(vb);
        const hkSimdFloat32 oldAngRhs = ioRhsVec.getW();
        ioRhsVec.addMul(diffVel, solverInfo.m_deltaTime);
        ioRhsVec.mul(frictRhsMultiplier);
        hkVector4f planeRhsVec; planeRhsVec.setSubMul(ioRhsVec, frictNormal, ioRhsVec.dot<3>(frictNormal));
        const hkSimdFloat32 angRhs = (oldAngRhs + frictNormal.dot<3>(diffAngVel) * solverInfo.m_deltaTime) * frictRhsMultiplier;
        rhs.set(frictTan1.dot<3>(planeRhsVec), frictTan2.dot<3>(planeRhsVec), angRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        rhs.mul(solverInfo.m_frictionRhsFactor);
        ioRhsVec.setXYZ_W(planeRhsVec, angRhs);
    }

    // src: PC_PDB_2019 0x1416c8190
    template void calcFrictionRhs<0>(const hknpSolverInfo& solverInfo,
        const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
        const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
        const hkVector4f& frictPoint, const hkVector4f& frictNormal, const hkVector4f& frictTan1, const hkVector4f& frictTan2,
        const hkSimdFloat32& frictRhsMultiplier, hkVector4f& ioRhsVec, hkVector4f& rhs);
}
