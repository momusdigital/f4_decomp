// src: rebuilt from the listing and PDB line map; hkQuaternionf.cpp (setSlerp body) is not in the 2014 SDK tree, declaration at hkQuaternionf.h
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#include "hkPlanarPrelude.h"

void hkQuaternionf::setSlerp(hkQuaternionfParameter q0, hkQuaternionfParameter q1, hkSimdFloat32Parameter t)
{
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    hkSimdFloat32 qdelta; qdelta.setFromFloat(hkFloat32(1.0f - 1e-3f));

    hkSimdFloat32 cosTheta = q0.m_vec.dot<4>(q1.m_vec);

    const hkVector4fComparison cosThetaLessZero = cosTheta.lessZero();
    cosTheta.setFlipSign(cosTheta, cosThetaLessZero);

    hkSimdFloat32 t0,t1;

    if (cosTheta.isLess(qdelta))
    {
        hkSimdFloat32 theta;
        theta.m_real = hkMath::quadAcos(cosTheta.m_real);

        const hkSimdFloat32 sinSqr = one - cosTheta*cosTheta;
        const hkSimdFloat32 iSinTheta = sinSqr.sqrtInverse<HK_ACC_23_BIT,HK_SQRT_IGNORE>();
        const hkSimdFloat32 tTheta = t * theta;

        hkSimdFloat32 s0,s1;
        hkSimdFloat32 nDivs;
        const hkSimdFloat32 angle0 = hkVector4fUtil::toRange(theta - tTheta, hkSimdFloat32::getConstant<HK_QUADREAL_PI>(), hkSimdFloat32::getConstant<HK_QUADREAL_TWO_PI>(), nDivs);
        const hkSimdFloat32 angle1 = hkVector4fUtil::toRange(tTheta, hkSimdFloat32::getConstant<HK_QUADREAL_PI>(), hkSimdFloat32::getConstant<HK_QUADREAL_TWO_PI>(), nDivs);
        s0.setFromFloat(hkMath::sin(angle0.getReal()));
        s1.setFromFloat(hkMath::sin(angle1.getReal()));
        t0 = s0 * iSinTheta;
        t1 = s1 * iSinTheta;
    }
    else
    {
        t0 = one - t;
        t1 = t;
    }

    t1.setFlipSign(t1, cosThetaLessZero);

    hkVector4f slerp;
    slerp.setMul( t0, q0.m_vec);
    slerp.addMul( t1, q1.m_vec);
    slerp.normalize<4>();

    m_vec = slerp;
}


