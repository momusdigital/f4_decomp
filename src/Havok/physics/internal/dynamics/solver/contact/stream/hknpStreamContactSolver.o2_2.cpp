// Functions of Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hknpCollisionTypes.h"
#include "types/hknpSolverIdDiscriminant.h"

// @f4 0x1416b2ae0  Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver.cpp:2947


struct hkPackedUnitVector3 {
    unsigned short m_values[3];
};




struct hknpStreamContactJacobian {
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
    hkPackedUnitVector3 m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

struct hknpStreamContactJacobianUtil {
    // src: PC_PDB_2019 0x1416b2ae0
    static void getProjVelDiff(const hknpStreamContactJacobian* jh, int numPoints, const hknpMotion& motionA, const hknpMotion& motionB, hkSimdFloat32* dv);
};

// src: PC_PDB_2019 0x1416b2ae0
void hknpStreamContactJacobianUtil::getProjVelDiff(const hknpStreamContactJacobian* jh, int numPoints, const hknpMotion& motionA, const hknpMotion& motionB, hkSimdFloat32* dv)
{
    const hkVector4f* __restrict ja;
    ja = (const hkVector4f*)((const char*)jh + 0x40);
    for (int i = 0; numPoints > i; ++i) {
        hkVector4f v=(&motionA.m_linearVelocity)[0];
        hkVector4f d=ja[1];
        hkVector4f a=(&motionA.m_angularVelocity)[0];
        v.sub((&motionB.m_linearVelocity)[0]);
        d.mul((&motionB.m_angularVelocity)[0]);
        a.mul(ja[0]);
        v.mul(jh->m_normal);
        d.add(a);
        d.add(v);
        dv[i]=d.horizontalAdd<3>();
        ja += 2;
    }
}
